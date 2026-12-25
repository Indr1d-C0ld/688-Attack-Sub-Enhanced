#include "rilievo_vista.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace m688 {

namespace {

constexpr double FONDO_M = -12.0;   // il mare, per la media con la terra: conta la costa, non quanto e' profondo davanti

double caso(int x, int y, std::uint32_t seme) {   // 0-1, sempre lo stesso per lo stesso nodo
    std::uint32_t h = static_cast<std::uint32_t>(x) * 0x9E3779B1u ^ static_cast<std::uint32_t>(y) * 0x85EBCA77u ^ seme * 0xC2B2AE3Du;
    h = (h ^ (h >> 15)) * 0x2C1B3C6Du;
    h = (h ^ (h >> 12)) * 0x297A2D39u;
    return static_cast<double>(h ^ (h >> 15)) / 4294967296.0;
}
double pieghe(double x, double y, std::uint32_t seme) {   // rumore liscio, -1..+1
    const double fx = std::floor(x), fy = std::floor(y), u = x - fx, v = y - fy, a = u * u * (3.0 - 2.0 * u), b = v * v * (3.0 - 2.0 * v);
    const int i = static_cast<int>(fx), j = static_cast<int>(fy);
    const double alto = caso(i, j, seme) * (1.0 - a) + caso(i + 1, j, seme) * a, basso = caso(i, j + 1, seme) * (1.0 - a) + caso(i + 1, j + 1, seme) * a;
    return 2.0 * (alto * (1.0 - b) + basso * b) - 1.0;
}

}  // namespace

RilievoVista::RilievoVista(const Fondale& f) : f_(f) {
    passo_ = f.cella_m() / FITTO;
    ox_ = -f.larghezza() * f.cella_m() / 2.0;
    oy_ = f.altezza() * f.cella_m() / 2.0;
    colonne_ = f.larghezza() * FITTO / LATO + 1;
    righe_ = f.altezza() * FITTO / LATO + 1;
    tasselli_.resize(static_cast<std::size_t>(colonne_) * static_cast<std::size_t>(righe_));
    double alta = 0.0;
    for (int r = 0; r < f.altezza(); ++r)
        for (int c = 0; c < f.larghezza(); ++c) alta = std::max(alta, -f.profondita_cella(c, r));
    massima_ = std::max(1.5, alta * 1.26);        // le pieghe di `liscia` aggiungono al piu' un quarto
}

double RilievoVista::liscia(double x, double y) const {
    const double cella = f_.cella_m();
    // il punto si sposta di mezza cella qua e la': i crinali non corrono piu' lungo le file della griglia
    const double wx = x / (cella * 2.3), wy = y / (cella * 2.3);
    const double c = (x + 0.45 * cella * pieghe(wx, wy, 11) - ox_) / cella - 0.5, r = (oy_ - y - 0.45 * cella * pieghe(wx, wy, 23)) / cella - 0.5;
    const double c0 = std::floor(c), r0 = std::floor(r), u = c - c0, v = r - r0;
    const auto pesi = [](double t, double (&w)[4]) {   // B-spline cubica
        const double s = 1.0 - t;
        w[0] = s * s * s / 6.0, w[3] = t * t * t / 6.0;
        w[1] = (3.0 * t * t * t - 6.0 * t * t + 4.0) / 6.0, w[2] = 1.0 - w[0] - w[1] - w[3];
    };
    double a[4], b[4], q = 0.0;
    pesi(u, a), pesi(v, b);
    for (int j = 0; j < 4; ++j)
        for (int i = 0; i < 4; ++i) {
            const int col = std::clamp(static_cast<int>(c0) + i - 1, 0, f_.larghezza() - 1), riga = std::clamp(static_cast<int>(r0) + j - 1, 0, f_.altezza() - 1);
            q += a[i] * b[j] * std::max(-f_.profondita_cella(col, riga), FONDO_M);
        }
    // valloni e spuntoni piu' piccoli della cella: tanto piu' alti quanto piu' e' alta la terra
    return q * (1.0 + 0.17 * pieghe(x / (cella * 0.85), y / (cella * 0.85), 37) + 0.08 * pieghe(x / (cella * 0.40), y / (cella * 0.40), 41));
}

double RilievoVista::quota(Vec2 p) const {
    const double q = f_.quota(p);
    if (!(q > 0.0)) return q;
    const double gx = (p.x - ox_) / passo_, gy = (oy_ - p.y) / passo_;
    const int ix = std::clamp(static_cast<int>(gx), 0, colonne_ * LATO - 1), iy = std::clamp(static_cast<int>(gy), 0, righe_ * LATO - 1);
    const int tc = ix / LATO, tr = iy / LATO;
    auto& t = tasselli_[static_cast<std::size_t>(tr) * static_cast<std::size_t>(colonne_) + static_cast<std::size_t>(tc)];
    if (!t) {
        t = std::make_unique<Tassello>();
        for (int j = 0; j <= LATO; ++j)
            for (int i = 0; i <= LATO; ++i)
                (*t)[static_cast<std::size_t>(j * (LATO + 1) + i)] = static_cast<float>(liscia(ox_ + (tc * LATO + i) * passo_, oy_ - (tr * LATO + j) * passo_));
    }
    const double u = gx - ix, v = gy - iy;
    const float* z = t->data() + (iy - tr * LATO) * (LATO + 1) + (ix - tc * LATO);
    return std::max((z[0] * (1.0 - u) + z[1] * u) * (1.0 - v) + (z[LATO + 1] * (1.0 - u) + z[LATO + 2] * u) * v, 1.5);
}

}  // namespace m688
