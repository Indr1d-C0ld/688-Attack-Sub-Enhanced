#include "importatore/importatore.hpp"

#include "importatore/impronte.hpp"

#include <toml.hpp>

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iterator>
#include <set>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace fs = std::filesystem;

namespace m688::importatore {

namespace {

Byte leggi(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return {};
    return Byte(std::istreambuf_iterator<char>(f), {});
}

void scrivi(const fs::path& p, const Byte& b) {
    fs::create_directories(p.parent_path());
    std::ofstream f(p, std::ios::binary | std::ios::trunc);
    f.write(reinterpret_cast<const char*>(b.data()), static_cast<std::streamsize>(b.size()));
    if (!f) throw std::runtime_error("non si scrive " + p.string());
}

std::string virgolette(const std::string& s) {
    std::string o = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') o += '\\';
        if (c == '\n') { o += "\\n"; continue; }
        o += c;
    }
    return o + "\"";
}

// D4: stesso numero di campioni e scarto massimo di pochi passi su 32768 (i filtri rifatti differiscono negli
// arrotondamenti, non nel suono)
}  // namespace

bool uguale_a_tolleranza(const Byte& b, const Atteso& atteso, std::string& nota) {
    // il blocco «data» di un WAV PCM a 16 bit mono
    std::size_t p = 12, inizio = 0, n = 0;
    while (p + 8 <= b.size()) {
        const std::string id(b.begin() + static_cast<std::ptrdiff_t>(p), b.begin() + static_cast<std::ptrdiff_t>(p + 4));
        const std::size_t len = b[p + 4] | (b[p + 5] << 8) | (b[p + 6] << 16) | (std::size_t{b[p + 7]} << 24);
        if (id == "data") { inizio = p + 8; n = std::min(len, b.size() - inizio) / 2; break; }
        p += 8 + len + (len & 1);
    }
    if (!inizio || atteso.blocco == 0) { nota = "non e' un WAV a 16 bit leggibile"; return false; }
    if (n != atteso.campioni) { nota = std::to_string(n) + " campioni invece di " + std::to_string(atteso.campioni); return false; }
    std::size_t k = 0;
    for (std::size_t i = 0; i < n; i += atteso.blocco, ++k) {
        const std::size_t f = std::min(n, i + atteso.blocco);
        double s = 0;
        for (std::size_t j = i; j < f; ++j) {
            const double v = static_cast<std::int16_t>(b[inizio + 2 * j] | (b[inizio + 2 * j + 1] << 8));
            s += v * v;
        }
        const long long r = std::llround(10 * std::sqrt(s / static_cast<double>(f - i)));
        if (k >= atteso.firma.size() || std::llabs(r - atteso.firma[k]) > 2) {
            nota = "il blocco " + std::to_string(k) + " non torna con la firma";
            return false;
        }
    }
    if (k != atteso.firma.size()) { nota = "firma di lunghezza diversa"; return false; }
    nota = "uguale a tolleranza (D4)";
    return true;
}

Ricette carica_ricette(const fs::path& cartella) {
    Ricette r;
    r.cartella = cartella;
    const auto a = toml::parse_file((cartella / "attesi.toml").string());
    if (const auto* file = a["file"].as_array())
        for (const auto& v : *file) {
            const auto& t = *v.as_table();
            Atteso x;
            x.percorso = t["percorso"].value_or(std::string{});
            x.byte = static_cast<std::size_t>(t["byte"].value_or(std::int64_t{0}));
            x.sha256 = t["sha256"].value_or(std::string{});
            x.tolleranza_campioni = t["tolleranza"].value_or(std::string{}) == "campioni";
            x.campioni = static_cast<std::size_t>(t["campioni"].value_or(std::int64_t{0}));
            x.blocco = static_cast<std::size_t>(t["blocco"].value_or(std::int64_t{0}));
            if (const auto* f = t["firma"].as_array())
                for (const auto& e : *f) x.firma.push_back(e.value_or(std::int64_t{0}));
            r.attesi.push_back(std::move(x));
        }
    if (fs::exists(cartella / "versioni.toml")) {
        const auto v = toml::parse_file((cartella / "versioni.toml").string());
        if (const auto* vv = v["versione"].as_array())
            for (const auto& e : *vv) {
                const auto& t = *e.as_table();
                VersioneNota n;
                n.id = t["id"].value_or(std::string{});
                n.nome = t["nome"].value_or(std::string{});
                if (const auto* s = t["sha256"].as_table())
                    for (const auto& [k, x] : *s) n.sha256[std::string(k.str())] = x.value_or(std::string{});
                r.versioni.push_back(std::move(n));
            }
    }
    if (r.attesi.empty()) throw std::runtime_error("ricette dell'importatore vuote: " + cartella.string());
    return r;
}

std::string riconosci_versione(const CopiaOriginale& c, const Ricette& r) {
    for (const auto& v : r.versioni) {
        bool tutte = !v.sha256.empty();
        for (const auto& [nome, sha] : v.sha256)
            if (!c.ha(nome) || sha256_esadecimale(c[nome]) != sha) { tutte = false; break; }
        if (tutte) return v.id;
    }
    return {};
}

const char* nome_esito(Esito e) {
    switch (e) {
        case Esito::installato: return "installato";
        case Esito::gia_presente: return "gia_presente";
        case Esito::diverso: return "diverso";
        case Esito::errore: return "errore";
    }
    return "?";
}

int Rapporto::quanti(Esito e) const {
    int n = 0;
    for (const auto& v : voci) n += v.esito == e;
    return n;
}

Rapporto importa(const CopiaOriginale& copia, const Ricette& ricette, const fs::path& destinazione, const Avanzamento& avanzamento) {
    Rapporto r;
    { std::error_code e; const auto a = fs::absolute(copia.origine, e); r.origine = e ? copia.origine : a; }
    r.destinazione = destinazione;
    r.versione = riconosci_versione(copia, ricette);
    for (const auto& [nome, dati] : copia.file) r.impronte[nome] = sha256_esadecimale(dati);
    r.mancanti = copia.mancanti;
    std::map<std::string, const Atteso*> attesi;
    for (const auto& a : ricette.attesi) attesi[a.percorso] = &a;
    const fs::path in_corso = destinazione / ".in_corso";
    std::error_code ec;
    fs::remove_all(in_corso, ec);
    fs::create_directories(in_corso);
    const auto passi = produttori();
    std::set<std::string> fatti;
    int k = 0;
    for (const auto& p : passi) {
        if (avanzamento) avanzamento(k, static_cast<int>(passi.size()), p.nome);
        ++k;
        Prodotti prodotti;
        std::string errore;
        try {
            prodotti = p.fai(copia, ricette);
        } catch (const std::exception& e) {
            errore = e.what();
        }
        for (const auto& u : p.uscite) {
            fatti.insert(u);
            VoceRapporto v{u, Esito::errore, errore};
            const auto it = prodotti.find(u);
            const auto at = attesi.find(u);
            if (it == prodotti.end()) {
                if (v.nota.empty()) v.nota = "non prodotto";
            } else if (at == attesi.end()) {
                v.nota = "non e' fra i file attesi";
            } else {
                const Byte& b = it->second;
                const fs::path finale = destinazione / u;
                bool ok = b.size() == at->second->byte && sha256_esadecimale(b) == at->second->sha256;
                bool a_tolleranza = false;
                if (!ok && at->second->tolleranza_campioni) a_tolleranza = ok = uguale_a_tolleranza(b, *at->second, v.nota);
                if (!ok) {
                    v.esito = Esito::diverso;
                    // per la diagnosi: M688_IMPORTATORE_DIVERSI=CARTELLA vi lascia i file che non tornano
                    if (const char* dd = std::getenv("M688_IMPORTATORE_DIVERSI"); dd && *dd) scrivi(fs::path(dd) / u, b);
                    if (v.nota.empty()) v.nota = "impronta " + sha256_esadecimale(b) + ", " + std::to_string(b.size()) + " byte";
                } else if (fs::exists(finale, ec) && leggi(finale) == b) {
                    v.esito = Esito::gia_presente;
                    if (!a_tolleranza) v.nota.clear();
                } else {
                    const fs::path tmp = in_corso / u;
                    scrivi(tmp, b);
                    fs::create_directories(finale.parent_path());
                    fs::rename(tmp, finale);
                    v.esito = Esito::installato;
                    if (!a_tolleranza) v.nota.clear();
                }
            }
            r.voci.push_back(std::move(v));
        }
    }
    // gli attesi che nessun passo produce ancora
    for (const auto& a : ricette.attesi)
        if (!fatti.count(a.percorso)) r.voci.push_back({a.percorso, Esito::errore, "nessun passo dell'importatore lo produce"});
    if (avanzamento) avanzamento(k, static_cast<int>(passi.size()), "fine");
    fs::remove_all(in_corso, ec);
    const std::string t = rapporto_toml(r);
    scrivi(destinazione / "importazione.toml", Byte(t.begin(), t.end()));
    return r;
}

fs::path cartella_importazione_predefinita() {
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) return fs::path(x) / "melchior688" / "originale";
    if (const char* h = std::getenv("HOME"); h && *h) return fs::path(h) / ".local" / "share" / "melchior688" / "originale";
    return fs::path("melchior688") / "originale";
}

std::string rapporto_toml(const Rapporto& r) {
    std::ostringstream o;
    const std::time_t ora = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    char quando[32];
    std::strftime(quando, sizeof quando, "%Y-%m-%d %H:%M:%S", std::localtime(&ora));
    o << "# File ricavati dal gioco originale del giocatore (docs/30_importatore_originale.md). Non ridistribuirli.\n"
      << "data = " << virgolette(quando) << "\n"
      << "origine = " << virgolette(r.origine.string()) << "\n"
      << "versione = " << virgolette(r.versione.empty() ? "sconosciuta" : r.versione) << "\n"
      << "installati = " << r.quanti(Esito::installato) + r.quanti(Esito::gia_presente) << "\n"
      << "totale = " << r.voci.size() << "\n"
      << "completo = " << (r.completo() ? "true" : "false") << "\n";
    if (!r.mancanti.empty()) {
        o << "mancanti = [";
        for (std::size_t i = 0; i < r.mancanti.size(); ++i) o << (i ? ", " : "") << virgolette(r.mancanti[i]);
        o << "]\n";
    }
    o << "\n[impronte]   # SHA-256 dei file letti dalla copia\n";
    for (const auto& [n, h] : r.impronte) o << virgolette(n) << " = " << virgolette(h) << "\n";
    for (const auto& v : r.voci) {
        o << "\n[[file]]\npercorso = " << virgolette(v.percorso) << "\nesito = " << virgolette(nome_esito(v.esito)) << "\n";
        if (!v.nota.empty()) o << "nota = " << virgolette(v.nota) << "\n";
    }
    return o.str();
}

}  // namespace m688::importatore
