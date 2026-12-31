#include "rete_postazioni.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstring>
#include <mutex>
#include <optional>
#include <random>
#include <stdexcept>
#include <thread>
#include <utility>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>
#endif

#include "grafica/palette.hpp"
#include "grafica/tela.hpp"
#include "lz4_semplice.hpp"

namespace m688 {

namespace {

using Orologio = std::chrono::steady_clock;
double adesso() { return std::chrono::duration<double>(Orologio::now().time_since_epoch()).count(); }

#ifdef _WIN32
using Presa = SOCKET;
const Presa NIENTE = INVALID_SOCKET;
void chiudi(Presa s) { closesocket(s); }
bool riprova() { return WSAGetLastError() == WSAEWOULDBLOCK; }
void senza_attese(Presa s) { u_long si = 1; ioctlsocket(s, FIONBIO, &si); }
int guarda(pollfd* v, std::size_t n, int ms) { return WSAPoll(v, static_cast<ULONG>(n), ms); }
constexpr int NO_SEGNALE = 0;
using Lungo = int;
struct Winsock {
    Winsock() { WSADATA d; if (WSAStartup(MAKEWORD(2, 2), &d)) throw std::runtime_error("la rete di Windows non parte"); }
    ~Winsock() { WSACleanup(); }
};
void accendi_rete() { static const Winsock w; }
#else
using Presa = int;
constexpr Presa NIENTE = -1;
void chiudi(Presa s) { ::close(s); }
bool riprova() { return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR; }
void senza_attese(Presa s) { fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK); }
int guarda(pollfd* v, std::size_t n, int ms) { return ::poll(v, static_cast<nfds_t>(n), ms); }
constexpr int NO_SEGNALE = MSG_NOSIGNAL;
using Lungo = std::size_t;
void accendi_rete() {}
#endif

struct Chiusa {   // una presa che si chiude da sola
    Presa s = NIENTE;
    explicit Chiusa(Presa x = NIENTE) : s(x) {}
    ~Chiusa() { if (s != NIENTE) chiudi(s); }
    Chiusa(Chiusa&& o) noexcept : s(std::exchange(o.s, NIENTE)) {}
    Chiusa& operator=(Chiusa&& o) noexcept { std::swap(s, o.s); return *this; }
};

sockaddr_in indirizzo_di(std::uint32_t ip, int porta) {
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(ip);
    a.sin_port = htons(static_cast<std::uint16_t>(porta));
    return a;
}
sockaddr* come(sockaddr_in& a) { return reinterpret_cast<sockaddr*>(&a); }

using Byte = std::vector<std::uint8_t>;
void metti(Byte& b, std::uint32_t v, int byte) { for (int k = byte - 1; k >= 0; --k) b.push_back(static_cast<std::uint8_t>(v >> (8 * k))); }
std::uint32_t leggi(const std::uint8_t* p, int byte) { std::uint32_t v = 0; for (int k = 0; k < byte; ++k) v = v << 8 | p[k]; return v; }

constexpr std::size_t PUNTI = static_cast<std::size_t>(RetePostazioni::LARGO) * static_cast<std::size_t>(RetePostazioni::ALTO);
constexpr std::size_t PALETTE = 768, MESSAGGIO_MASSIMO = 64, CONNESSIONI = 4;
constexpr double PRESENTARSI_S = 5.0, SILENZIO_S = 6.0, OGNI = 1.0 / 30.0;
constexpr int IN_VIAGGIO = 2;   // immagini mandate e non ancora mostrate

struct Immagine {
    Byte punti, colori;
    std::uint32_t tocco = 0;
    int stazione = 0;
    int vuoto = 0;   // != 0: al posto dell'immagine
};

struct Connessione {
    Chiusa presa;
    bool dentro = false, da_chiudere = false;
    double nata = 0, sentita = 0, parlato = 0;
    Byte arrivo, uscita;
    std::size_t mandati = 0;
    std::uint32_t numero = 0, mostrata = 0;
    Byte punti, colori;   // quello che il dispositivo ha gia'
    std::uint32_t tocco = 0;
    int stazione = -1, vuoto = 0;
    std::string nome;
};

}  // namespace

struct RetePostazioni::Dentro {
    Chiusa ascolto, sveglia;   // la sveglia e' una presa UDP collegata a se stessa: va su ogni sistema
    int porta = 0;
    double attesa_sbagli;
    std::vector<Connessione> tutte;
    int sbagliati = 0;
    double chiuso_fino = 0;
    std::mt19937 caso{std::random_device{}()};

    mutable std::mutex m;   // da qui in giu', condiviso col gioco
    std::string codice, nome;
    int stazione = 3;
    std::vector<std::pair<double, Tocco>> tocchi;
    std::uint32_t servito = 0;
    std::optional<Immagine> casella;
    Byte riciclo, riciclo_colori;
    double ultima = 0;
    bool da_rispondere = false;   // c'e' un tocco servito: l'immagine dopo non aspetta il suo turno

    std::atomic<bool> fine{false};
    std::thread filo;

    explicit Dentro(int p, double attesa) : attesa_sbagli(attesa) {
        accendi_rete();
        ascolto = Chiusa(::socket(AF_INET, SOCK_STREAM, 0));
        sveglia = Chiusa(::socket(AF_INET, SOCK_DGRAM, 0));
        if (ascolto.s == NIENTE || sveglia.s == NIENTE) throw std::runtime_error("postazioni in rete: nessuna presa disponibile");
#ifndef _WIN32   // su Windows SO_REUSEADDR lascerebbe entrare un altro programma sulla stessa porta
        const int si = 1;
        setsockopt(ascolto.s, SOL_SOCKET, SO_REUSEADDR, &si, sizeof si);
#endif
        sockaddr_in a = indirizzo_di(INADDR_ANY, p), u = indirizzo_di(INADDR_LOOPBACK, 0);
        socklen_t n = sizeof a, nu = sizeof u;
        if (::bind(ascolto.s, come(a), sizeof a) || ::listen(ascolto.s, 4) || ::getsockname(ascolto.s, come(a), &n))
            throw std::runtime_error("postazioni in rete: la porta " + std::to_string(p) + " e' occupata");
        if (::bind(sveglia.s, come(u), sizeof u) || ::getsockname(sveglia.s, come(u), &nu) || ::connect(sveglia.s, come(u), sizeof u))
            throw std::runtime_error("postazioni in rete: la rete locale non risponde");
        porta = ntohs(a.sin_port);
        senza_attese(ascolto.s);
        senza_attese(sveglia.s);
        nuovo_codice();
        filo = std::thread([this] { gira(); });
    }
    ~Dentro() {
        fine = true;
        svegliati();
        filo.join();
    }
    void svegliati() const { const char c = 0; (void)::send(sveglia.s, &c, 1, NO_SEGNALE); }
    void nuovo_codice() {   // sotto il lucchetto, o prima del filo
        codice = std::to_string(std::uniform_int_distribution<int>(100000, 999999)(caso));
        sbagliati = 0;
    }

    // --- il filo della rete
    static void messaggio(Connessione& c, char tipo, const Byte& corpo = {}) {
        metti(c.uscita, static_cast<std::uint32_t>(corpo.size() + 1), 4);
        c.uscita.push_back(static_cast<std::uint8_t>(tipo));
        c.uscita.insert(c.uscita.end(), corpo.begin(), corpo.end());
        c.parlato = adesso();
    }
    static void rifiuta(Connessione& c, std::uint8_t motivo) { messaggio(c, 'N', {motivo}); c.da_chiudere = true; }

    void entra(Connessione& c, const std::uint8_t* p, std::size_t n) {
        if (n < 9 || n > 9 + 32 || std::memcmp(p, "M688", 4)) { c.da_chiudere = true; return; }
        if (p[4] != VERSIONE) return rifiuta(c, 3);
        if (adesso() < chiuso_fino) return rifiuta(c, 2);
        const std::lock_guard l(m);
        if (std::to_string(leggi(p + 5, 4)) != codice) {
            if (++sbagliati >= TENTATIVI) nuovo_codice(), chiuso_fino = adesso() + attesa_sbagli;
            return rifiuta(c, 1);
        }
        sbagliati = 0;
        for (auto& o : tutte) if (&o != &c && o.dentro) o.dentro = false, o.da_chiudere = true;   // uno alla volta: vale l'ultimo
        c.dentro = true;
        for (std::size_t k = 9; k < n; ++k) c.nome.push_back(p[k] >= 32 && p[k] < 127 ? static_cast<char>(p[k]) : '?');
        if (c.nome.empty()) c.nome = "?";
        nome = c.nome;
        casella.reset();
        tocchi.clear();
        servito = 0;
        Byte b{VERSIONE};
        metti(b, LARGO, 2), metti(b, ALTO, 2);
        messaggio(c, 'B', b);
    }
    void ricevuto(Connessione& c, char tipo, const std::uint8_t* p, std::size_t n) {
        if (!c.dentro) return tipo == 'H' ? entra(c, p, n) : void(c.da_chiudere = true);
        if (tipo == 'T' && n == 9 && p[0] <= 2) {
            Tocco t{static_cast<Tocco::Fase>(p[0]), static_cast<int>(leggi(p + 1, 2)), static_cast<int>(leggi(p + 3, 2)), leggi(p + 5, 4)};
            if (t.x < LARGO && t.y < ALTO) {
                const std::lock_guard l(m);
                if (tocchi.size() < 256) tocchi.emplace_back(adesso(), t);
                return;
            }
        } else if (tipo == 'S' && n == 1 && p[0] >= 2 && p[0] <= 9) {
            const std::lock_guard l(m);
            stazione = p[0];
            return;
        } else if (tipo == 'A' && n == 4) {
            const std::uint32_t k = leggi(p, 4);
            if (k <= c.numero && k >= c.mostrata) { c.mostrata = k; return; }
        } else if (tipo == 'V' && n == 0) {
            return;
        }
        c.da_chiudere = true;   // un messaggio che non torna: fuori
    }
    void leggi_da(Connessione& c) {
        std::uint8_t b[2048];
        for (;;) {
            const auto n = ::recv(c.presa.s, reinterpret_cast<char*>(b), sizeof b, 0);
            if (n < 0 && riprova()) return;
            if (n <= 0) { c.da_chiudere = true; c.uscita.clear(); return; }
            c.sentita = adesso();
            c.arrivo.insert(c.arrivo.end(), b, b + n);
            std::size_t i = 0;
            while (!c.da_chiudere && c.arrivo.size() - i >= 4) {
                const std::size_t lungo = leggi(c.arrivo.data() + i, 4);
                if (lungo < 1 || lungo > MESSAGGIO_MASSIMO) { c.da_chiudere = true; break; }
                if (c.arrivo.size() - i < 4 + lungo) break;
                ricevuto(c, static_cast<char>(c.arrivo[i + 4]), c.arrivo.data() + i + 5, lungo - 1);
                i += 4 + lungo;
            }
            c.arrivo.erase(c.arrivo.begin(), c.arrivo.begin() + static_cast<std::ptrdiff_t>(i));
            if (c.da_chiudere) return;
        }
    }
    static void scrivi_a(Connessione& c) {
        while (c.mandati < c.uscita.size()) {
            const auto n = ::send(c.presa.s, reinterpret_cast<const char*>(c.uscita.data() + c.mandati), static_cast<Lungo>(c.uscita.size() - c.mandati), NO_SEGNALE);
            if (n < 0 && riprova()) return;
            if (n <= 0) { c.da_chiudere = true; break; }
            c.mandati += static_cast<std::size_t>(n);
        }
        c.uscita.clear();
        c.mandati = 0;
    }
    void prepara_immagine(Connessione& c) {
        if (!c.uscita.empty() || c.numero - c.mostrata >= static_cast<std::uint32_t>(IN_VIAGGIO)) return;
        std::optional<Immagine> im;
        {
            const std::lock_guard l(m);
            im.swap(casella);
        }
        if (!im) return;
        if (im->vuoto) {
            if (c.vuoto != im->vuoto) messaggio(c, 'Z', {static_cast<std::uint8_t>(im->vuoto)});
            c.vuoto = im->vuoto;
            c.punti.clear();   // la prossima immagine va intera
            return;
        }
        const bool intera = c.punti.empty(), colori = intera || c.colori != im->colori;
        if (intera || colori || c.tocco != im->tocco || c.stazione != im->stazione || c.punti != im->punti) {
            Byte b;
            b.reserve(16384);
            metti(b, ++c.numero, 4), metti(b, im->tocco, 4), metti(b, static_cast<std::uint32_t>(im->stazione), 1);
            b.push_back(static_cast<std::uint8_t>((intera ? 1 : 0) | (colori ? 2 : 0)));
            if (colori) b.insert(b.end(), im->colori.begin(), im->colori.end());
            if (!intera) for (std::size_t i = 0; i < PUNTI; ++i) c.punti[i] ^= im->punti[i];
            lz4::comprimi(intera ? im->punti.data() : c.punti.data(), PUNTI, b);
            messaggio(c, 'F', b);
            c.punti.swap(im->punti);
            c.colori.swap(im->colori);
            c.tocco = im->tocco, c.stazione = im->stazione, c.vuoto = 0;
        }
        const std::lock_guard l(m);
        riciclo.swap(im->punti), riciclo_colori.swap(im->colori);
    }
    void accetta() {
        for (;;) {
            sockaddr_in a{};
            socklen_t n = sizeof a;
            Chiusa s(::accept(ascolto.s, come(a), &n));
            if (s.s == NIENTE) return;
            if (!privato(ntohl(a.sin_addr.s_addr)) || tutte.size() >= CONNESSIONI) continue;
            senza_attese(s.s);
            const int si = 1;
            setsockopt(s.s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&si), sizeof si);
            Connessione c;
            c.presa = std::move(s);
            c.nata = c.sentita = c.parlato = adesso();
            tutte.push_back(std::move(c));
        }
    }
    void gira() {
        std::vector<pollfd> v;
        while (!fine) {
            v.assign(2, {});
            v[0].fd = ascolto.s, v[1].fd = sveglia.s;
            v[0].events = v[1].events = POLLIN;
            for (const auto& c : tutte) {
                pollfd q{};
                q.fd = c.presa.s;
                q.events = static_cast<short>(POLLIN | (c.uscita.empty() ? 0 : POLLOUT));
                v.push_back(q);
            }
            guarda(v.data(), v.size(), 250);
            if (v[1].revents) { char b[64]; while (::recv(sveglia.s, b, sizeof b, 0) > 0) {} }
            for (std::size_t k = 0; k < tutte.size(); ++k)
                if (v[k + 2].revents & (POLLIN | POLLERR | POLLHUP)) leggi_da(tutte[k]);
            if (v[0].revents) accetta();
            const double t = adesso();
            for (auto& c : tutte) {
                if (t - (c.dentro ? c.sentita : c.nata) > (c.dentro ? SILENZIO_S : PRESENTARSI_S)) { c.da_chiudere = true; c.uscita.clear(); }
                if (c.da_chiudere) { if (!c.uscita.empty()) scrivi_a(c); continue; }
                if (c.dentro) prepara_immagine(c);
                if (c.dentro && t - c.parlato > 1.0 && c.uscita.empty()) messaggio(c, 'V');
                if (!c.uscita.empty()) scrivi_a(c);
            }
            std::erase_if(tutte, [](const Connessione& c) { return c.da_chiudere; });
            std::string chi;
            for (const auto& c : tutte) if (c.dentro) chi = c.nome;
            const std::lock_guard l(m);
            nome = chi;
        }
    }
};

RetePostazioni::RetePostazioni(int porta, double attesa_sbagli_s) : d_(std::make_unique<Dentro>(porta, attesa_sbagli_s)) {}
RetePostazioni::~RetePostazioni() = default;
int RetePostazioni::porta() const { return d_->porta; }
std::string RetePostazioni::codice() const { const std::lock_guard l(d_->m); return d_->codice; }
std::string RetePostazioni::dispositivo() const { const std::lock_guard l(d_->m); return d_->nome; }
int RetePostazioni::stazione() const { const std::lock_guard l(d_->m); return d_->stazione; }

bool RetePostazioni::privato(std::uint32_t ip) {
    return ip >> 24 == 10 || ip >> 24 == 127 || ip >> 20 == (172u << 4 | 1) || ip >> 16 == (192u << 8 | 168) || ip >> 16 == (169u << 8 | 254);
}
std::string RetePostazioni::indirizzo() {   // da dove si uscirebbe verso fuori: connect su UDP non manda niente
    accendi_rete();
    const Chiusa s(::socket(AF_INET, SOCK_DGRAM, 0));
    sockaddr_in a = indirizzo_di(0xC0000201u, 9);   // 192.0.2.1, riservato agli esempi
    socklen_t n = sizeof a;
    if (s.s == NIENTE || ::connect(s.s, come(a), sizeof a) || ::getsockname(s.s, come(a), &n)) return {};
    char b[INET_ADDRSTRLEN] = {};
    return inet_ntop(AF_INET, &a.sin_addr, b, sizeof b) ? b : "";
}

std::vector<Tocco> RetePostazioni::tocchi() {
    const std::lock_guard l(d_->m);
    std::vector<Tocco> v;
    const double t = adesso();
    for (const auto& [quando, x] : d_->tocchi) {
        d_->servito = x.numero;
        if (t - quando < 1.0 || x.fase == Tocco::Fase::su) v.push_back(x);
    }
    if (!d_->tocchi.empty()) d_->da_rispondere = true;
    d_->tocchi.clear();
    return v;
}
bool RetePostazioni::vuole_immagine() const {
    const std::lock_guard l(d_->m);
    return !d_->nome.empty() && !d_->casella && (d_->da_rispondere || adesso() - d_->ultima >= OGNI);
}
void RetePostazioni::immagine(const Tela& t, const Palette& p, int stazione) {
    if (t.larghezza() != LARGO || t.altezza() != ALTO) throw std::logic_error("postazioni in rete: la tela e' 960x540");
    Immagine im;
    {
        const std::lock_guard l(d_->m);
        im.punti.swap(d_->riciclo), im.colori.swap(d_->riciclo_colori);
        im.tocco = d_->servito;
        d_->da_rispondere = false;
    }
    im.punti.assign(t.dati(), t.dati() + PUNTI);
    im.colori.resize(PALETTE);
    for (int i = 0; i < 256; ++i) {
        const auto c = p.rgb(i);
        std::copy(c.begin(), c.end(), im.colori.begin() + 3 * i);
    }
    im.stazione = stazione;
    {
        const std::lock_guard l(d_->m);
        d_->casella = std::move(im);
        d_->ultima = adesso();
    }
    d_->svegliati();
}
void RetePostazioni::niente(Vuoto perche) {
    Immagine im;
    im.vuoto = static_cast<int>(perche);
    {
        const std::lock_guard l(d_->m);
        d_->casella = std::move(im);
        d_->ultima = adesso();
    }
    d_->svegliati();
}

}  // namespace m688
