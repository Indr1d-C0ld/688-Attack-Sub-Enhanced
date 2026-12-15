#include "nucleo/testi.hpp"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <utility>

#include "nucleo/lingua.hpp"

namespace m688 {

namespace {

std::map<int, std::string> leggi_testi(const std::string& percorso) {
    std::ifstream f(percorso);
    if (!f) throw std::runtime_error("impossibile aprire " + percorso);
    std::map<int, std::string> out;
    std::string riga;
    while (std::getline(f, riga)) {
        const auto tab = riga.find('\t');
        if (tab == std::string::npos || tab == 0) continue;
        out[std::stoi(riga.substr(0, tab))] = riga.substr(tab + 1);
    }
    return out;
}

bool finisce_con(const std::string& s, const std::string& f) { return s.size() >= f.size() && s.compare(s.size() - f.size(), f.size(), f) == 0; }

}  // namespace

std::map<int, std::string> carica_testi(const std::string& percorso) {
    auto out = leggi_testi(percorso);
    if (!inglese()) return out;
    const std::filesystem::path p(percorso);
    const auto en = p.parent_path() / (p.stem().string() + "_en" + p.extension().string());
    std::error_code e;
    if (!std::filesystem::exists(en, e)) return out;
    for (auto& [codice, testo] : leggi_testi(en.string()))
        if (!testo.empty()) out[codice] = forma_1989(testo);
    return out;
}

std::string forma_1989(const std::string& testo) {
    std::string s = testo;
    // i refusi dell'originale (docs/traduzione/README.md: la traduzione non li riproduce)
    static const std::pair<const char*, const char*> REFUSI[] = {{"analzyer", "analyzer"}, {"analzye", "analyze"}, {"missles", "missiles"},
                                                                {"auxilary", "auxiliary"}, {" jim", " Jim"}, {"times up", "time's up"}};
    for (const auto& [da, a] : REFUSI)
        for (auto k = s.find(da); k != std::string::npos; k = s.find(da, k + std::string(a).size())) s.replace(k, std::string(da).size(), a);
    while (!s.empty() && s.back() == ' ') s.pop_back();
    std::string fine;   // la punteggiatura in coda
    while (!s.empty() && (s.back() == '!' || s.back() == '?' || s.back() == '.') && !finisce_con(s, ".....sir?")) fine.insert(fine.begin(), s.back()), s.pop_back();
    if (s.rfind("captain, ", 0) == 0) s = "{COMANDANTE}, " + s.substr(9);
    for (const char* a : {", captain", " captain", " sir"})
        if (finisce_con(s, a) && s.size() > std::string(a).size()) {
            s = s.substr(0, s.size() - std::string(a).size()) + ", {COMANDANTE}";
            break;
        }
    if (finisce_con(s, ".....sir?")) s = s.substr(0, s.size() - 4) + " {COMANDANTE}?";
    if (!s.empty() && std::islower(static_cast<unsigned char>(s[0]))) s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
    if (fine.empty() && !s.empty() && s.back() != '?' && s.back() != '!' && s.back() != '.') fine = ".";
    return s + fine;
}

std::string componi_messaggio(const std::string& testo, bool lato_sovietico) {
    std::string s = testo;
    const std::string segnaposto = "{COMANDANTE}";
    for (auto p = s.find(segnaposto); p != std::string::npos; p = s.find(segnaposto, p))
        s.replace(p, segnaposto.size(), inglese() ? (lato_sovietico ? "Comrade Captain" : "Captain")
                                                  : (lato_sovietico ? "Compagno comandante" : "Comandante"));
    return s;
}

}  // namespace m688
