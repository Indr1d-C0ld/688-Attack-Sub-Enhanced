#pragma once
// Lo sfondo di una consolle a 960x540 (roadmap 40): il rilievo gia' illuminato e portato sui suoi colori da
// engine/strumenti/consolle_*.cpp (tools/anteprime/consolle_960.sh), in data/motore/consolle/*.con. Dentro c'e' il pezzo
// «sfondo» e i pezzi che cambiano (un tasto acceso, una manopola girata, la sfera che rotola), ognuno col suo posto.
// Il file non ha scritte: le incide qui il gioco, nella lingua della partita, mescolando l'inchiostro coi colori che ci
// sono sotto e tenendo il piu' vicino della consolle, cosi' la palette non cresce.

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "grafica/font.hpp"
#include "grafica/palette.hpp"
#include "grafica/tela.hpp"

namespace m688 {

class ConsolleLarga {
public:
    struct Pezzo {
        int x = 0, y = 0, w = 0, h = 0;
        std::vector<std::uint8_t> indici;
    };
    using Rgb = std::array<std::uint8_t, 3>;

    // Lancia std::runtime_error. `indici`: dove va ogni colore del file, quando la palette ha posti liberi solo a pezzi
    // (la carta tiene i suoi); vuoto, di fila da primo()
    static ConsolleLarga carica(const std::string& percorso, const std::vector<std::uint8_t>& indici = {});

    int larghezza() const { return w_; }
    int altezza() const { return h_; }
    int primo() const { return primo_; }                        // i suoi indici: primo() .. primo() + colori() - 1, se non sparsi
    int colori() const { return static_cast<int>(rgb_.size()); }
    void applica(Palette& p) const;
    bool ha(const std::string& nome) const { return pezzi_.count(nome) != 0; }
    const Pezzo* pezzo(const std::string& nome) const;
    // un pezzo che non c'e' non disegna niente; lo 0 e' trasparente. `dx`, `dy`: spostato a destra e in giu' (un carrello
    // che scorre): chi lo sposta lo tiene dentro la tela
    void posa(Tela& t, const std::string& nome, int dx = 0, int dy = 0) const;
    // Il testo stampato sulla consolle: il tratto con tutta la forza, le estremita' ammorbidite del font al 40%
    void incidi(Tela& t, const Font& f, int x, int y, const std::string& s, Rgb inchiostro, double forza = 1.0) const;
    void tingi(Tela& t, int x, int y, Rgb inchiostro, double forza) const;   // un punto solo: il segno di un pennino

private:
    // per un inchiostro e una forza, dove va ogni colore della consolle
    const std::array<std::uint8_t, 256>& mescola(Rgb inchiostro, double forza) const;
    int w_ = 0, h_ = 0, primo_ = 0;
    std::vector<Rgb> rgb_;
    std::vector<std::uint8_t> indici_;                          // l'indice di ogni colore
    std::map<std::string, Pezzo> pezzi_;
    mutable std::map<std::uint32_t, std::array<std::uint8_t, 256>> mescole_;
};

}  // namespace m688
