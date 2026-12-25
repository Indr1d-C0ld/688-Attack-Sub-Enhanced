#pragma once
// La terraferma come la mostra il periscopio a 960x540: il fondale della missione ha celle di centinaia di metri, e a 6x la
// costa e' una scala di gradini. Qui la stessa terra, liscia da una cella all'altra e con le pieghe piu' piccole della
// griglia. Solo da guardare: dov'e' terra e dov'e' mare lo dice sempre il fondale, e la simulazione non la vede.
//
// La vista chiede centinaia di migliaia di quote a fotogramma: il rilievo sta in tasselli, calcolati quando servono

#include <array>
#include <memory>
#include <vector>

#include "nucleo/fondale.hpp"

namespace m688 {

class RilievoVista {
public:
    explicit RilievoVista(const Fondale& f);      // il fondale deve vivere quanto il rilievo
    const Fondale* fondale() const { return &f_; }
    double quota(Vec2 p) const;                   // metri sul mare; <= 0 (o -inf, fuori dalla mappa) dove il fondale non ha terra
    double massima_m() const { return massima_; } // piu' in alto di cosi' la terra non arriva

private:
    static constexpr int LATO = 32, FITTO = 4;    // un tassello: 32 passi, quattro per cella
    using Tassello = std::array<float, (LATO + 1) * (LATO + 1)>;
    double liscia(double x, double y) const;      // in un nodo, anche in mare (dove conta solo per la terra accanto)
    const Fondale& f_;
    double passo_ = 1.0, ox_ = 0.0, oy_ = 0.0, massima_ = 0.0;
    int colonne_ = 0, righe_ = 0;
    mutable std::vector<std::unique_ptr<Tassello>> tasselli_;
};

}  // namespace m688
