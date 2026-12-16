#include <doctest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#include "nucleo/lingua.hpp"
#include "nucleo/testi.hpp"

using namespace m688;

namespace {

// rimette la lingua com'era alla fine della prova
struct LinguaProvvisoria {
    Lingua prima = lingua();
    explicit LinguaProvvisoria(Lingua l) { imposta_lingua(l); }
    ~LinguaProvvisoria() { imposta_lingua(prima); }
};

std::vector<std::string> segnaposto(const std::string& s) {
    static const std::regex r(R"(\{\d?\}|\{[A-Z_]+\})");
    std::vector<std::string> out;
    for (auto i = std::sregex_iterator(s.begin(), s.end(), r); i != std::sregex_iterator(); ++i)
        out.push_back(std::regex_match(i->str(), std::regex(R"(\{\d?\})")) ? "{}" : i->str());
    std::sort(out.begin(), out.end());
    return out;
}

}  // namespace

TEST_CASE("lingua: in italiano tr non cerca e restituisce il testo com'e'") {
    svuota_catalogo();
    carica_catalogo_testo("Siluro lanciato\tTorpedo away\nSTATO\tSTATUS\tclassico\nSTATO\tSTATE\n# commento\nVuota\t\n");
    LinguaProvvisoria l(Lingua::it);
    const char* k = "Siluro lanciato";
    CHECK(tr(k) == k);   // lo stesso puntatore
    CHECK(tr(std::string("STATO")) == "STATO");
    CHECK(trf("{} e {}", 1, "due") == "1 e due");
    CHECK(num(3.25, 1) == "3,2");
    CHECK(decimali("1,5 nodi, 2") == "1,5 nodi, 2");
    CHECK(bil("ciao", "hello") == "ciao");
}

TEST_CASE("lingua: in inglese il catalogo, il contesto e la ricaduta sull'italiano") {
    svuota_catalogo();
    carica_catalogo_testo("Siluro lanciato\tTorpedo away\nSTATO\tSTATUS\tclassico\nSTATO\tSTATE\nVuota\t\nA\\nB\tC\\tD\n"
                          "{0} colpito da {1}\t{1} hit {0}\n");
    LinguaProvvisoria l(Lingua::en);
    CHECK(std::string(tr("Siluro lanciato")) == "Torpedo away");
    CHECK(std::string(tr("STATO")) == "STATE");
    CHECK(std::string(trc("classico", "STATO")) == "STATUS");
    CHECK(std::string(trc("altro", "STATO")) == "STATE");      // il contesto che non c'e': la voce comune
    CHECK(std::string(tr("Vuota")) == "Vuota");                // inglese vuoto: l'italiano
    CHECK(std::string(tr("Mai vista")) == "Mai vista");
    CHECK(tr(std::string("A\nB")) == "C\tD");
    CHECK(trf("{0} colpito da {1}", "Perry", "Mk 48") == "Mk 48 hit Perry");
    CHECK(trf("{} di {COMANDANTE}", 5) == "5 di {COMANDANTE}");   // i segnaposto con un nome restano
    CHECK(num(3.25, 2) == "3.25");
    CHECK(decimali("1,5 nodi, 2") == "1.5 nodi, 2");
    CHECK(bil("ciao", "hello") == "hello");
    CHECK(bil("ciao", "") == "ciao");
    Lingua x;
    CHECK(lingua_da_nome("EN", x));
    CHECK(x == Lingua::en);
    CHECK_FALSE(lingua_da_nome("fr", x));
    svuota_catalogo();
}

// Il catalogo vero: si carica, e ogni traduzione ha gli stessi segnaposto dell'italiano. Le chiavi ancora senza
// inglese si contano e si elencano (tools/lingua/catalogo.py --controlla le cerca anche nel codice)
TEST_CASE("lingua: il catalogo inglese del gioco") {
    const std::filesystem::path cartella = M688_DATI "/lingua/en";
    REQUIRE(std::filesystem::is_directory(cartella));
    std::vector<std::string> sbagliate, senza;
    std::size_t voci = 0;
    for (const auto& v : std::filesystem::directory_iterator(cartella)) {
        if (v.path().extension() != ".tsv" || v.path().filename() == "obsolete.tsv") continue;
        std::ifstream f(v.path());
        std::string riga;
        while (std::getline(f, riga)) {
            if (riga.empty() || riga[0] == '#') continue;
            const auto t1 = riga.find('\t');
            if (t1 == std::string::npos) continue;
            const auto t2 = riga.find('\t', t1 + 1);
            const std::string it = riga.substr(0, t1), en = riga.substr(t1 + 1, t2 == std::string::npos ? std::string::npos : t2 - t1 - 1);
            ++voci;
            if (en.empty()) senza.push_back(v.path().filename().string() + ": " + it);
            else if (segnaposto(it) != segnaposto(en)) sbagliate.push_back(v.path().filename().string() + ": " + it + " -> " + en);
        }
    }
    MESSAGE(voci << " voci nel catalogo, " << senza.size() << " ancora senza inglese");
    for (const auto& s : sbagliate) MESSAGE("segnaposto diversi: " << s);
    CHECK(sbagliate.empty());
    svuota_catalogo();
    CHECK(carica_catalogo(cartella) == voci);
    svuota_catalogo();
}

TEST_CASE("lingua: i messaggi di bordo inglesi hanno gli stessi codici e segnaposto degli italiani") {
    const auto it = carica_testi(M688_DATI "/testi/messaggi_bordo.tsv");
    const std::filesystem::path p = M688_DATI "/testi/messaggi_bordo_en.tsv";
    if (!std::filesystem::exists(p)) return;   // nel pacchetto base prima dell'importazione
    const auto en = carica_testi(p.string());
    std::vector<int> mancano;
    for (const auto& [codice, testo] : it) {
        const auto e = en.find(codice);
        if (e == en.end() || e->second.empty()) mancano.push_back(codice);
        else {   // {COMANDANTE} puo' mancare in una delle due (l'originale non sempre si rivolge al comandante)
            auto a = segnaposto(testo), b = segnaposto(forma_1989(e->second));
            std::erase(a, "{COMANDANTE}");
            std::erase(b, "{COMANDANTE}");
            CHECK_MESSAGE(a == b, "messaggio " << codice);
        }
    }
    for (int c : mancano) MESSAGE("messaggio senza inglese: " << c);
    CHECK(mancano.empty());
}

TEST_CASE("lingua: i messaggi del 1989 messi in forma per la barra") {
    CHECK(forma_1989("torpedo launched captain") == "Torpedo launched, {COMANDANTE}.");
    CHECK(forma_1989("towed array deployed sir") == "Towed array deployed, {COMANDANTE}.");
    CHECK(forma_1989("underwater explosion captain!") == "Underwater explosion, {COMANDANTE}!");
    CHECK(forma_1989("captain, emergency surface!!!!!") == "{COMANDANTE}, emergency surface!!!!!");
    CHECK(forma_1989("can't launch another yet, captain") == "Can't launch another yet, {COMANDANTE}.");
    CHECK(forma_1989("we just hit a friendly.....sir?") == "We just hit a friendly..... {COMANDANTE}?");
    CHECK(forma_1989("signal analzyer damaged") == "Signal analyzer damaged.");
    CHECK(forma_1989("she canna stand the strain jim") == "She canna stand the strain Jim.");
    CHECK(forma_1989("Sonar: new contact, {COMANDANTE}.") == "Sonar: new contact, {COMANDANTE}.");   // gia' in forma
    LinguaProvvisoria l(Lingua::en);
    CHECK(componi_messaggio("Torpedo launched, {COMANDANTE}.", true) == "Torpedo launched, Comrade Captain.");
    const auto t = carica_testi(M688_DATI "/testi/messaggi_bordo.tsv");
    CHECK(componi_messaggio(t.at(2), false) == "Torpedo launched, Captain.");
    CHECK(t.at(310) == "Sonar: new contact, {COMANDANTE}.");
}
