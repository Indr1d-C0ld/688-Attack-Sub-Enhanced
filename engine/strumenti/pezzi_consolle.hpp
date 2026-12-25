#pragma once
// I pezzi che le consolle a 960x540 hanno in comune oltre al rilievo (roadmap 40): i materiali degli strumenti, i tratti
// dipinti, le piastre con le viti, i quadranti tondi, i display, i vetrini. Li usano consolle_manovra_688, consolle_radio_688 e consolle_stato_688.
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "rilievo.hpp"

namespace m688::rilievo {

inline const Font *scritte = nullptr, *piccole = nullptr;   // il corpo 7 e il corpo 5 delle incisioni

inline const Materiale QUADRO{rgb(16, 17, 19), 0.10f, 0.02f};            // il nero opaco dei quadranti
inline const Materiale CIFRE{rgb(20, 6, 8), 0.7f, 0.0f};
inline const Materiale LATTE{rgb(226, 226, 212), 0.30f, 0.015f};          // il fondo smaltato del manometro
inline const Materiale PLASTICA{rgb(33, 34, 38), 0.42f, 0.03f};           // le cloche
inline const C3 BIANCO_INCISO = rgb(222, 224, 214), INCHIOSTRO = rgb(24, 26, 30);

inline float f(int v) { return static_cast<float>(v); }
inline float rad(float g) { return g * 0.0174533f; }

inline void punto_col(Scena& s, float x, float y, C3 c, float forza = 1.0f) {   // un tratto dipinto, coi bordi morbidi
    const int x0 = static_cast<int>(std::floor(x - 0.5f)), y0 = static_cast<int>(std::floor(y - 0.5f));
    for (int j = 0; j < 2; ++j)
        for (int i = 0; i < 2; ++i) {
            if (!Scena::dentro(x0 + i, y0 + j)) continue;
            const float w = (1 - std::fabs(x - 0.5f - f(x0 + i))) * (1 - std::fabs(y - 0.5f - f(y0 + j)));
            Punto& q = s.at(x0 + i, y0 + j);
            q.col = mix(q.col, c, std::clamp(w * forza, 0.0f, 1.0f));
        }
}
inline void tacca(Scena& s, float cx, float cy, float gradi, float r0, float r1, C3 c, float forza = 1.0f) {   // 0 in alto, orario
    const float a = rad(gradi);
    for (float q = r0; q <= r1; q += 0.5f) punto_col(s, cx + std::sin(a) * q, cy - std::cos(a) * q, c, forza * 0.75f);
}
// un numero all'interno delle sue tacche, che finiscono al raggio r: largo o stretto, non le tocca
inline void numero(Scena& s, float cx, float cy, float gradi, float r, const std::string& n, C3 c, float forza = 0.9f, const Font* font = nullptr) {
    const Font& k = font ? *font : *piccole;
    const float a = rad(gradi), w = f(largo(k, n)), h = f(k.righe()), q = r - 2.0f - std::fabs(std::sin(a)) * w / 2 - std::fabs(std::cos(a)) * h / 2;
    stampa(s, k, static_cast<int>(std::lround(cx + std::sin(a) * q - w / 2 + 0.5f)), static_cast<int>(std::lround(cy - std::cos(a) * q - h / 2)), n, c, forza);
}
inline void riga(Scena& s, float x0, float y0, float x1, float y1, C3 c, float forza = 1.0f) {
    const float l = std::max(1.0f, std::hypot(x1 - x0, y1 - y0));
    for (float q = 0; q <= l; q += 0.5f) punto_col(s, x0 + (x1 - x0) * q / l, y0 + (y1 - y0) * q / l, c, forza * 0.75f);
}
// un'ombra morbida, spostata come la fa la luce della sala
inline void ombra(Scena& s, float x, float y, float w, float h, float r, float dx, float dy, float sfuma, float forza) {
    for (int py = static_cast<int>(y + dy - sfuma) - 1; py < static_cast<int>(y + h + dy + sfuma) + 1; ++py)
        for (int px = static_cast<int>(x + dx - sfuma) - 1; px < static_cast<int>(x + w + dx + sfuma) + 1; ++px) {
            if (!Scena::dentro(px, py)) continue;
            const float d = sd(f(px) + 0.5f, f(py) + 0.5f, x + dx, y + dy, w, h, r);
            s.at(px, py).ombra *= 1.0f - forza * liscio((sfuma - d) / (2 * sfuma));
        }
}
inline void display(Scena& s, Rettangolo r, std::vector<Lampada>& luci, float forza = 0.35f) {
    pezzo(s, f(r.x - 2), f(r.y - 2), f(r.w + 4), f(r.h + 4), 3, 1.2f, 1.2f, CORNICE);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 2, -4.0f, 1.8f, CIFRE);
    luci.push_back({f(r.x) + f(r.w) / 2, f(r.y) + f(r.h) / 2, 8, rgb(255, 50, 36), forza, 18.0f + f(r.h) * 0.2f});
}
inline void viti(Scena& s, Rettangolo r, float dentro, int seme, float raggio = 2.0f) {
    for (int k = 0; k < 4; ++k) vite(s, k % 2 ? f(r.x + r.w) - dentro - 0.5f : f(r.x) + dentro + 0.5f, k / 2 ? f(r.y + r.h) - dentro - 0.5f : f(r.y) + dentro + 0.5f, seme + k, raggio);
}
inline void piastra(Scena& s, Rettangolo r, int seme) {
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 4, 2.5f, 2.2f, LAMIERA_CHIARA);
    viti(s, r, 5, seme, 1.8f);
}
// un quadrante tondo: l'ombra sulla lamiera, la ghiera tornita, il fondo incassato, il velo del vetro
inline void quadrante(Scena& s, float cx, float cy, float r, const Materiale& fondo, float ghiera = 6.0f, const Materiale& metallo = CORNICE) {
    ombra(s, cx - r - ghiera, cy - r - ghiera, 2 * (r + ghiera), 2 * (r + ghiera), r + ghiera, 3, 4, 4, 0.45f);
    disco(s, cx, cy, r + ghiera, 5.0f, 2.6f, metallo, true);
    disco(s, cx, cy, r + 1.5f, -1.5f, 1.5f, {metallo.col * 0.6f, 0.5f, 0.02f});
    disco(s, cx, cy, r, -4.5f, 2.0f, fondo);
}
inline void velo(Scena& s, float cx, float cy, float r) {   // il neon specchiato nel vetro, in alto a sinistra
    for (int y = static_cast<int>(cy - r); y <= static_cast<int>(cy + r); ++y)
        for (int x = static_cast<int>(cx - r); x <= static_cast<int>(cx + r); ++x) {
            const float u = (f(x) + 0.5f - cx) / r, v = (f(y) + 0.5f - cy) / r, d = std::hypot(u, v);
            if (d > 0.97f || !Scena::dentro(x, y)) continue;
            const float arco = std::exp(-std::pow((d - 0.86f) / 0.055f, 2.0f)) * liscio((0.35f - std::fabs(std::atan2(-u - 0.35f * v, -v + 0.35f * u) - 0.35f)) / 0.25f);
            Punto& q = s.at(x, y);
            q.emette = q.emette + C3{0.055f, 0.060f, 0.066f} * arco;
        }
}
inline void vetrino(Scena& s, Rettangolo r) {   // una finestra incassata, il fondo scuro
    pezzo(s, f(r.x - 2), f(r.y - 2), f(r.w + 4), f(r.h + 4), 2.5f, 1.4f, 1.2f, CORNICE);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1.0f, -3.4f, 1.4f, {rgb(12, 15, 19), 0.5f, 0.0f});
}
// uno schermo rettangolare nel suo mobile, con la gemma dell'accensione; il fosforo rischiara i dintorni
inline void monitor(Scena& s, Rettangolo m, Rettangolo q, std::vector<Lampada>& luci, int seme) {
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 5, 5.0f, 3.5f, CORNICE, true);
    pezzo(s, f(q.x - 3), f(q.y - 3), f(q.w + 6), f(q.h + 6), 4, -6.0f, 4.0f, CORNICE_DENTRO);
    for (int y = q.y; y < q.y + q.h; ++y)
        for (int x = q.x; x < q.x + q.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = (f(x) + 0.5f - f(q.x)) / f(q.w) * 2 - 1; p.ny = (f(y) + 0.5f - f(q.y)) / f(q.h) * 2 - 1;
        }
    viti(s, m, 6, seme, 2.2f);
    gemma(s, f(m.x + m.w - 20), f(m.y + m.h) - 9.5f, 2.2f, rgb(96, 240, 140), true, luci);
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 6; ++i) luci.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 4, 34, C3{0.012f, 0.070f, 0.060f}, 2.5f, 24});
}
// una manopola che gira senza fermi: zigrinata, col cappello d'alluminio e la fossetta per il dito; `giro` 0-1
inline void manopola_continua(Scena& s, float cx, float cy, float r, float giro) {
    disco(s, cx, cy, r + 3.5f, -1.0f, 1.0f, LAMIERA);
    disco(s, cx, cy, r, 7.0f, 2.2f, BACHELITE);
    for (int py = static_cast<int>(cy - r); py <= static_cast<int>(cy + r); ++py)
        for (int px = static_cast<int>(cx - r); px <= static_cast<int>(cx + r); ++px) {
            const float dx = f(px) + 0.5f - cx, dy = f(py) + 0.5f - cy, d = std::hypot(dx, dy);
            if (d > r || d < r * 0.62f) continue;
            s.at(px, py).z += std::sin((std::atan2(dy, dx) - giro * 6.283185f) * 18.0f) * 0.9f;
        }
    disco(s, cx, cy, r * 0.62f, 1.0f, 1.2f, {rgb(150, 154, 158), 0.8f, 0.05f});
    const float a = giro * 6.283185f;
    disco(s, cx + std::sin(a) * 4.2f, cy - std::cos(a) * 4.2f, 2.0f, -1.2f, 1.0f, NERO_OPACO);   // la fossetta per il dito
}
// Una targhetta luminosa: un cappuccio basso di plastica, spento o acceso, sulla sua lampada
inline void targa_luce(Scena& s, Rettangolo r, C3 c, bool su, std::vector<Lampada>& l, float forza = 0.45f) {
    pezzo(s, f(r.x - 2), f(r.y - 2), f(r.w + 4), f(r.h + 4), 2, -1.8f, 1.2f, NERO_OPACO);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1.5f, 3.0f, 1.5f, {su ? c * 0.6f : mix(rgb(58, 60, 60), c, 0.05f), 0.45f, 0.02f});
    if (!su) return;
    const float cy = f(r.y) + f(r.h) / 2;
    for (int y = r.y + 1; y < r.y + r.h - 1; ++y) for (int x = r.x + 1; x < r.x + r.w - 1; ++x) s.at(x, y).emette = c * (0.52f - 0.02f * std::fabs(f(y) + 0.5f - cy));
    const int n = std::max(1, r.w / 30);
    for (int k = 0; k < n; ++k) l.push_back({f(r.x) + f(r.w) * (f(k) + 0.5f) / f(n), cy, 7, c, forza, 16});
}
// una spia tonda piccola, senza ghiera lucida: sta in fila con le altre
inline void spia_tonda(Scena& s, float x, float y, float r, C3 c, bool su, std::vector<Lampada>& l) {
    disco(s, x, y, r + 1.4f, -1.2f, 1.0f, NERO_OPACO);
    disco(s, x, y, r, 2.0f, r * 0.7f, {su ? c * 0.7f : c * 0.13f, 0.7f, 0}, true);
    if (!su) return;
    for (int j = static_cast<int>(y - r) - 1; j <= static_cast<int>(y + r) + 1; ++j)
        for (int i = static_cast<int>(x - r) - 1; i <= static_cast<int>(x + r) + 1; ++i)
            if (const float d = std::hypot(f(i) + 0.5f - x, f(j) + 0.5f - y) / r; d < 1 && Scena::dentro(i, j)) s.at(i, j).emette = c * (1.15f - 0.65f * d);
    l.push_back({x, y, 5, c, 0.30f, 9});
}
// la luce della camera di controllo: bianca di giorno, rossa di notte
inline Sala sala(bool notte) {
    if (notte) return {{0.92f, 0.085f, 0.045f}, {0.060f, 0.012f, 0.012f}, {0.10f, 0.020f, 0.014f}, 1.10f, {0.60f, 0.06f, 0.02f}, 0.0f};
    return {{0.98f, 1.00f, 0.98f}, {0.075f, 0.080f, 0.088f}, {0.07f, 0.055f, 0.045f}, 1.12f, {0.34f, 0.32f, 0.26f}, 0.0f};
}
using Gruppo = std::vector<std::vector<Lampada>>;
inline std::vector<const std::vector<Lampada>*> tutte(std::initializer_list<const Gruppo*> gruppi, const std::vector<Lampada>* meno = nullptr) {
    std::vector<const std::vector<Lampada>*> v;
    for (const Gruppo* g : gruppi) for (const auto& x : *g) if (&x != meno) v.push_back(&x);
    return v;
}

}  // namespace m688::rilievo
