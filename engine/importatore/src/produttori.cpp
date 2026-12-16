#include "importatore/importatore.hpp"

#include "importatore/produttori_base.hpp"
#include "importatore/produttori_musica.hpp"
#include "importatore/produttori_scene.hpp"

namespace m688::importatore {

std::vector<Produttore> produttori() {
    std::vector<std::string> campioni;
    for (const auto& n : campioni_classici()) {
        std::string m;
        for (char c : n) m += static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
        campioni.push_back("motore/suoni_classici/" + m + ".t");
    }
    std::vector<Produttore> p{
        {"palette", {"motore/palette/giorno.pal", "motore/palette/notte.pal"}, produci_palette},
        {"schermata dei titoli", {"motore/immagini/TITLE.img", "motore/immagini/TITLE.pal"}, produci_titolo},
        {"schermata principale", {"motore/immagini/MAIN.img", "motore/immagini/MAIN.pal"}, produci_main},
        {"font", {"motore/font/originale.fnt"}, produci_font},
        {"campioni del classico", campioni, produci_campioni},
        {"messaggi di bordo", {"motore/testi/messaggi_bordo.tsv", "motore/testi/messaggi_bordo_en.tsv"}, produci_messaggi},
        {"interfaccia del Classico in inglese", {"motore/lingua/en/classico.tsv"}, produci_classico_en},
    };
    for (auto& x : produttori_scene()) p.push_back(std::move(x));
    for (auto& x : produttori_musica()) p.push_back(std::move(x));
    return p;
}

}  // namespace m688::importatore
