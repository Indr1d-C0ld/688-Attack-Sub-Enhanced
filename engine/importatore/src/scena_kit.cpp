// I kit delle missioni rapide, portati da tools/rapide/estrai_kit.py: dalle missioni convertite prende i gestori dei
// comandi del giocatore, i gestori di lancio delle armi e gli script che richiamano, con le etichette rinominate.

#include "scena_lua.hpp"

#include <regex>
#include <set>
#include <sstream>

namespace m688::importatore::scena {

namespace {

const std::regex& etichetta() {
    static const std::regex e(R"(\bL_([0-9a-f]{4})\b)");
    return e;
}

std::vector<std::string> linee(const std::string& t) {   // str.splitlines() per testi con soli \n
    std::vector<std::string> r;
    std::size_t a = 0;
    while (a < t.size()) {
        const auto b = t.find('\n', a);
        if (b == std::string::npos) { r.push_back(t.substr(a)); break; }
        r.push_back(t.substr(a, b - a));
        a = b + 1;
    }
    return r;
}

struct Letta {
    std::map<std::string, std::string> funzioni;
    std::vector<std::string> gestori, armi;
};

std::vector<std::string> blocco(const std::string& testo, const std::string& nome) {
    // re.search(r"^  nome = \{\n(.*?)\n  \},$", testo, re.S | re.M)
    const std::string apertura = "  " + nome + " = {\n";
    std::size_t p = 0;
    for (;;) {
        p = testo.find(apertura, p);
        if (p == std::string::npos) return {};
        if (p == 0 || testo[p - 1] == '\n') break;
        ++p;
    }
    const std::size_t inizio = p + apertura.size();
    for (std::size_t q = inizio;; ++q) {
        q = testo.find("\n  },", q);
        if (q == std::string::npos) return {};
        const std::size_t f = q + 5;
        if (f == testo.size() || testo[f] == '\n') return linee(testo.substr(inizio, q - inizio));
    }
}

Letta leggi(const std::string& testo) {
    static const std::regex inizio(R"(^script\.(L_[0-9a-f]{4}) = function)");
    Letta l;
    std::string corrente;
    std::vector<std::string> righe;
    for (const auto& r : linee(testo)) {
        std::smatch m;
        if (std::regex_search(r, m, inizio)) {
            corrente = m[1].str();
            righe = {r};
            continue;
        }
        if (!corrente.empty()) {
            righe.push_back(r);
            if (r == "end") {
                std::string f;
                for (std::size_t i = 0; i < righe.size(); ++i) f += (i ? "\n" : "") + righe[i];
                l.funzioni[corrente] = f;
                corrente.clear();
            }
        }
    }
    l.gestori = blocco(testo, "gestori_giocatore");
    l.armi = blocco(testo, "armi");
    return l;
}

std::vector<std::string> etichette_in(const std::string& s) {
    std::vector<std::string> r;
    for (std::sregex_iterator it(s.begin(), s.end(), etichetta()), fine; it != fine; ++it) r.push_back("L_" + (*it)[1].str());
    return r;
}

std::vector<std::string> chiusura(const std::map<std::string, std::string>& funzioni, std::vector<std::string> coda) {
    std::set<std::string> visti;
    while (!coda.empty()) {
        const std::string n = coda.back();
        coda.pop_back();
        if (visti.count(n) || !funzioni.count(n)) continue;
        visti.insert(n);
        for (const auto& e : etichette_in(funzioni.at(n))) coda.push_back(e);
    }
    return {visti.begin(), visti.end()};
}

std::string rinomina(const std::string& s, const std::string& pref) { return std::regex_replace(s, etichetta(), pref + "$1"); }

std::string kit(const std::string& scena, const std::string& testo, const std::set<std::string>& tipi_armi, const std::string& prefisso,
                const std::string& nota, const std::vector<std::string>& alias) {
    const Letta l = leggi(testo);
    std::vector<std::string> radici, gestori = l.gestori, armi, script;
    for (const auto& r : gestori)
        for (const auto& e : etichette_in(r)) radici.push_back(e);
    for (const auto& r : l.armi) {
        const auto a = r.find_first_not_of(" \t\n\r\f\v");
        const std::string s = a == std::string::npos ? std::string{} : r.substr(a);
        const std::string tipo = s.substr(0, s.find(' '));
        if (tipi_armi.count(tipo)) {
            armi.push_back(r);
            for (const auto& e : etichette_in(r)) radici.push_back(e);
        }
    }
    const std::string pref = prefisso + scena.substr(5) + "_";
    for (const auto& n : chiusura(l.funzioni, radici)) script.push_back(rinomina(l.funzioni.at(n), pref));
    for (auto& r : gestori) r = rinomina(r, pref);
    for (auto& r : armi)
        if (r.find("L_") != std::string::npos) r = rinomina(r, pref);
    armi.insert(armi.end(), alias.begin(), alias.end());
    std::vector<std::string> t = {"-- " + nota, "-- Generato da tools/rapide/estrai_kit.py dalle missioni convertite: non modificare a mano.",
                                  "--@ gestori_giocatore"};
    t.insert(t.end(), gestori.begin(), gestori.end());
    t.push_back("--@ armi");
    t.insert(t.end(), armi.begin(), armi.end());
    t.push_back("--@ script");
    t.insert(t.end(), script.begin(), script.end());
    t.push_back("");
    std::string o;
    for (std::size_t i = 0; i < t.size(); ++i) o += (i ? "\n" : "") + t[i];
    return o + "\n";
}

}  // namespace

std::string kit_usa(const std::string& scene1a) {
    return kit("SCENE1A", scene1a, {"mk48", "harpoon", "esca"}, "KU",
               "Kit del 688 (comandi del giocatore, Mk 48, Harpoon, esca da SCENE1A; il Tomahawk antinave come l'Harpoon)",
               {"    tomahawk = { gestore = \"KU1A_03cc\" },   -- TASM antinave: il gestore dell'Harpoon"});
}

std::string kit_urss(const std::string& scene3b) {
    return kit("SCENE3B", scene3b, {"type53", "esca"}, "KR", "Kit dell'Alfa (comandi del giocatore, siluri da 533 mm, esca da SCENE3B)", {});
}

}  // namespace m688::importatore::scena
