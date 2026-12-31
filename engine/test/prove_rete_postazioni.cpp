#include <doctest.h>

#include <chrono>
#include <cstring>
#include <functional>
#include <random>
#include <thread>

#ifndef _WIN32
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#endif

#include "grafica/palette.hpp"
#include "grafica/tela.hpp"
#include "lz4_semplice.hpp"
#include "rete_postazioni.hpp"

// Le postazioni in rete (app/rete_postazioni, docs/33): il protocollo visto dal tablet, sulla rete interna del PC

using namespace m688;

TEST_CASE("postazioni in rete: il compressore torna indietro uguale, e i blocchi rotti si rifiutano") {
    std::mt19937 g(7);
    std::vector<std::vector<std::uint8_t>> v{{}, {1}, std::vector<std::uint8_t>(12, 3), std::vector<std::uint8_t>(13, 3), std::vector<std::uint8_t>(518400, 0)};
    for (const int valori : {2, 7, 256})
        for (const std::size_t n : {17u, 300u, 70000u, 200001u}) {
            std::vector<std::uint8_t> x(n);
            for (auto& b : x) b = static_cast<std::uint8_t>(static_cast<int>(g() % 1000) * valori / 1000);
            v.push_back(x);
            for (std::size_t i = n / 3; i < n / 2; ++i) x[i] = 9;   // un tratto uguale in mezzo
            v.push_back(x);
        }
    for (const auto& x : v) {
        CAPTURE(x.size());
        std::vector<std::uint8_t> z;
        lz4::comprimi(x.data(), x.size(), z);
        const auto y = lz4::espandi(z.data(), z.size(), x.size());
        REQUIRE(y);
        CHECK(*y == x);
        CHECK_FALSE(lz4::espandi(z.data(), z.size(), x.size() + 1));
        if (!x.empty()) CHECK_FALSE(lz4::espandi(z.data(), z.size() - 1, x.size()));
        for (int k = 0; k < 20; ++k) {   // byte cambiati a caso: mai fuori dalla memoria
            auto r = z;
            r[g() % r.size()] ^= static_cast<std::uint8_t>(1 + g() % 255);
            (void)lz4::espandi(r.data(), r.size(), x.size());
        }
    }
    std::vector<std::uint8_t> z;
    lz4::comprimi(v[4].data(), v[4].size(), z);
    CHECK(z.size() < 2200);
}

TEST_CASE("postazioni in rete: solo gli indirizzi privati") {
    const auto ip = [](unsigned a, unsigned b, unsigned c, unsigned d) { return a << 24 | b << 16 | c << 8 | d; };
    CHECK(RetePostazioni::privato(ip(192, 168, 1, 9)));
    CHECK(RetePostazioni::privato(ip(10, 0, 2, 2)));
    CHECK(RetePostazioni::privato(ip(172, 16, 0, 1)));
    CHECK(RetePostazioni::privato(ip(172, 31, 255, 1)));
    CHECK(RetePostazioni::privato(ip(127, 0, 0, 1)));
    CHECK_FALSE(RetePostazioni::privato(ip(172, 32, 0, 1)));
    CHECK_FALSE(RetePostazioni::privato(ip(8, 8, 8, 8)));
    CHECK_FALSE(RetePostazioni::privato(ip(192, 169, 0, 1)));
}

#ifndef _WIN32
namespace {
using Byte = std::vector<std::uint8_t>;
std::uint32_t u32(const Byte& b, std::size_t i) { return static_cast<std::uint32_t>(b[i]) << 24 | static_cast<std::uint32_t>(b[i + 1]) << 16 | static_cast<std::uint32_t>(b[i + 2]) << 8 | b[i + 3]; }
void metti(Byte& b, std::uint32_t v) { for (int k = 3; k >= 0; --k) b.push_back(static_cast<std::uint8_t>(v >> (8 * k))); }

struct Dispositivo {   // il tablet, in piccolo
    int s;
    Byte punti = Byte(518400, 0), colori;
    std::uint32_t numero = 0, tocco = 0;
    explicit Dispositivo(int porta) : s(::socket(AF_INET, SOCK_STREAM, 0)) {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        a.sin_port = htons(static_cast<std::uint16_t>(porta));
        const timeval t{3, 0};
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t);
        REQUIRE(::connect(s, reinterpret_cast<sockaddr*>(&a), sizeof a) == 0);
    }
    ~Dispositivo() { ::close(s); }
    Dispositivo(const Dispositivo&) = delete;
    Dispositivo& operator=(const Dispositivo&) = delete;
    void manda(char tipo, const Byte& corpo = {}) const {
        Byte b;
        metti(b, static_cast<std::uint32_t>(corpo.size() + 1));
        b.push_back(static_cast<std::uint8_t>(tipo));
        b.insert(b.end(), corpo.begin(), corpo.end());
        (void)::send(s, b.data(), b.size(), MSG_NOSIGNAL);
    }
    void saluta(const std::string& codice, std::uint8_t versione = 1) const {
        Byte b{'M', '6', '8', '8', versione};
        metti(b, static_cast<std::uint32_t>(std::stoul(codice)));
        for (const char c : std::string("PROVA")) b.push_back(static_cast<std::uint8_t>(c));
        manda('H', b);
    }
    bool prendi(std::uint8_t* p, std::size_t n) const {
        while (n) {
            const auto k = ::recv(s, p, n, 0);
            if (k <= 0) return false;
            p += k, n -= static_cast<std::size_t>(k);
        }
        return true;
    }
    // il prossimo messaggio che non sia il battito; tipo 0: chiusa (o silenzio per 3 s)
    std::pair<char, Byte> senti() {
        for (;;) {
            Byte l(4);
            if (!prendi(l.data(), 4)) return {0, {}};
            Byte b(u32(l, 0));
            if (!prendi(b.data(), b.size())) return {0, {}};
            const char tipo = static_cast<char>(b[0]);
            b.erase(b.begin());
            if (tipo != 'V') return {tipo, b};
        }
    }
    bool immagine() {
        const auto [tipo, b] = senti();
        if (tipo != 'F') return false;
        numero = u32(b, 0), tocco = u32(b, 4);
        const std::uint8_t segni = b[9];
        std::size_t i = 10;
        if (segni & 2) colori.assign(b.begin() + 10, b.begin() + 10 + 768), i += 768;
        const auto x = lz4::espandi(b.data() + i, b.size() - i, punti.size());
        REQUIRE(x);
        for (std::size_t k = 0; k < punti.size(); ++k) punti[k] = segni & 1 ? (*x)[k] : static_cast<std::uint8_t>(punti[k] ^ (*x)[k]);
        return true;
    }
    void mostrata() const { Byte b; metti(b, numero); manda('A', b); }
    void tocca(std::uint8_t fase, int x, int y, std::uint32_t n) const {
        Byte b{fase, static_cast<std::uint8_t>(x >> 8), static_cast<std::uint8_t>(x), static_cast<std::uint8_t>(y >> 8), static_cast<std::uint8_t>(y)};
        metti(b, n);
        manda('T', b);
    }
};
bool aspetta(const std::function<bool()>& f) {
    for (int k = 0; k < 600; ++k) {
        if (f()) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    return false;
}
Byte punti(const Tela& t) { return {t.dati(), t.dati() + 518400}; }
}  // namespace

TEST_CASE("postazioni in rete: codice, immagini a differenze, palette, tocchi e stazione") {
    RetePostazioni r(0);
    CHECK(r.codice().size() == 6);
    CHECK_FALSE(r.vuole_immagine());
    Dispositivo d(r.porta());
    d.saluta(r.codice());
    const auto [tipo, b] = d.senti();
    REQUIRE(tipo == 'B');
    CHECK(b == Byte{1, 960 >> 8, 960 & 255, 540 >> 8, 540 & 255});
    REQUIRE(aspetta([&] { return r.vuole_immagine(); }));
    CHECK(r.dispositivo() == "PROVA");

    Tela t(960, 540);
    Palette p;
    for (int i = 0; i < 256; ++i) p.imposta(i, static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(255 - i), 7);
    std::mt19937 g(3);
    for (int y = 0; y < 540; ++y) for (int x = 0; x < 960; ++x) t.pixel(x, y, static_cast<std::uint8_t>(g() % 5));
    r.immagine(t, p, 3);
    REQUIRE(d.immagine());
    CHECK(d.punti == punti(t));
    CHECK(d.colori[3 * 9] == 9);
    d.mostrata();
    // un tocco: arriva una volta sola, e l'immagine dopo dice d'averlo servito
    d.tocca(0, 500, 300, 41);
    d.tocca(2, 501, 302, 42);
    std::vector<Tocco> v;
    REQUIRE(aspetta([&] { for (const auto& x : r.tocchi()) v.push_back(x); return v.size() == 2; }));
    CHECK(v[0].fase == Tocco::Fase::giu);
    CHECK(v[0].x == 500);
    CHECK(v[1].y == 302);
    CHECK(r.tocchi().empty());
    t.rettangolo_pieno(100, 100, 50, 20, 9);
    REQUIRE(aspetta([&] { return r.vuole_immagine(); }));
    r.immagine(t, p, 3);
    REQUIRE(d.immagine());
    CHECK(d.punti == punti(t));
    CHECK(d.tocco == 42);
    // senza conferme il gioco si ferma a due immagini in viaggio, e non aspetta
    for (int k = 0; k < 6; ++k) {
        t.pixel(k, 0, 77);
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
        if (r.vuole_immagine()) r.immagine(t, p, 3);
    }
    CHECK_FALSE(r.vuole_immagine());
    REQUIRE(d.immagine());
    CHECK(d.numero == 3);
    d.mostrata();
    REQUIRE(d.immagine());
    d.manda('S', {8});
    CHECK(aspetta([&] { return r.stazione() == 8; }));
    d.mostrata();
    REQUIRE(aspetta([&] { return r.vuole_immagine(); }));
    r.niente(RetePostazioni::Vuoto::stazione_assente);
    CHECK(d.senti() == std::pair<char, Byte>{'Z', {2}});
    REQUIRE(aspetta([&] { return r.vuole_immagine(); }));
    r.immagine(t, p, 3);   // dopo un vuoto l'immagine e' intera
    std::fill(d.punti.begin(), d.punti.end(), std::uint8_t{0});
    REQUIRE(d.immagine());
    CHECK(d.punti == punti(t));
}

TEST_CASE("postazioni in rete: i codici sbagliati, la versione, i messaggi che non tornano") {
    RetePostazioni r(0, 0.4);
    const std::string primo = r.codice();
    const std::string falso = primo == "111111" ? "222222" : "111111";
    {
        Dispositivo d(r.porta());
        d.saluta(primo, 9);
        CHECK(d.senti() == std::pair<char, Byte>{'N', {3}});
        CHECK(d.senti().first == 0);
    }
    for (int k = 0; k < RetePostazioni::TENTATIVI; ++k) {
        Dispositivo d(r.porta());
        d.saluta(falso);
        CHECK(d.senti() == std::pair<char, Byte>{'N', {1}});
        CHECK(d.senti().first == 0);
    }
    CHECK(r.codice() != primo);   // cinque sbagli: un altro codice, e si aspetta
    {
        Dispositivo d(r.porta());
        d.saluta(r.codice());
        CHECK(d.senti() == std::pair<char, Byte>{'N', {2}});
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(450));
    const std::vector<std::function<void(Dispositivo&)>> storti{
        [](Dispositivo& d) { d.tocca(3, 1, 1, 1); }, [](Dispositivo& d) { d.tocca(0, 960, 1, 1); }, [](Dispositivo& d) { d.manda('S', {1}); },
        [](Dispositivo& d) { d.manda('A', {0, 0, 0, 9}); }, [](Dispositivo& d) { d.manda('X'); }, [](Dispositivo& d) { d.manda('T', Byte(200, 0)); }};
    for (const auto& f : storti) {
        Dispositivo d(r.porta());
        d.saluta(r.codice());
        REQUIRE(d.senti().first == 'B');
        f(d);
        CHECK(d.senti().first == 0);
    }
    CHECK(r.tocchi().empty());
    {   // senza presentarsi non si comanda
        Dispositivo d(r.porta());
        d.tocca(0, 5, 5, 1);
        CHECK(d.senti().first == 0);
        CHECK(r.tocchi().empty());
    }
    // un secondo dispositivo prende il posto del primo
    Dispositivo a(r.porta());
    a.saluta(r.codice());
    REQUIRE(a.senti().first == 'B');
    Dispositivo c(r.porta());
    c.saluta(r.codice());
    REQUIRE(c.senti().first == 'B');
    CHECK(a.senti().first == 0);
    CHECK(aspetta([&] { return r.dispositivo() == "PROVA"; }));
}
#endif
