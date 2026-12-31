#pragma once
// I pezzi delle consolle dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.5): lo smalto crema e il verde giallino, la
// lacca rossa delle targhette, la bachelite, le lampade a cifre, i tasti di plexiglas, la luce del posto centrale.
// Li usano consolle_sonar_alfa e consolle_carta_alfa.
#include "pezzi_consolle.hpp"

namespace m688::rilievo {

inline const Materiale CREMA{rgb(206, 196, 166), 0.17f, 0.045f}, AVORIO{rgb(222, 213, 186), 0.19f, 0.04f}, VERDINO{rgb(150, 164, 128), 0.16f, 0.05f};
inline const Materiale VERDINO_CHIARO{rgb(172, 184, 148), 0.18f, 0.045f}, LACCA_ROSSA{rgb(150, 24, 22), 0.42f, 0.02f}, GOMMA{rgb(19, 19, 20), 0.27f, 0.05f}, CORNICE_NERA{rgb(17, 17, 18), 0.27f, 0.04f};
inline const Materiale ARGENTO{rgb(188, 184, 172), 0.85f, 0.03f};
inline const C3 VERDE = rgb(98, 236, 128), AMBRA = rgb(255, 176, 54), ROSSA = rgb(255, 52, 36);

inline void targhetta(Scena& s, Rettangolo r) {
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1.5f, 1.5f, 1.2f, LACCA_ROSSA);
    for (const int x : {r.x + 4, r.x + r.w - 5}) disco(s, f(x) + 0.5f, f(r.y) + f(r.h) / 2, 1.5f, 0.8f, 1.2f, ACCIAIO, true);
}

// Una fila di lampade a cifre, larga ognuna `passo`: il palloncino e' un cilindro di vetro con la cupola
inline void lampade_a_cifre(Scena& s, Rettangolo r, int passo, std::vector<Lampada>& luci) {
    pezzo(s, f(r.x - 4), f(r.y - 2), f(r.w + 8), f(r.h + 4), 4, 1.6f, 1.6f, CORNICE_NERA);
    pezzo(s, f(r.x - 1), f(r.y), f(r.w + 2), f(r.h), 3, -4.0f, 1.8f, {rgb(18, 9, 6), 0.4f, 0});
    for (int c = 0; c < r.w / passo; ++c)
        for (int y = r.y + 1; y < r.y + r.h - 1; ++y)
            for (int x = 0; x < passo - 1; ++x) {
                const float u = (f(x) + 0.5f) / f(passo - 1) * 2 - 1, v = f(y - r.y - 1);
                if (v < 4 && u * u + (1 - v / 4) * (1 - v / 4) > 1.15f) continue;
                Punto& q = s.at(r.x + c * passo + x, y);
                q.col = rgb(34, 17, 10); q.lucido = 0.75f; q.a_mano = true; q.nx = u * 0.8f; q.ny = v < 4 ? -0.5f : 0.05f; q.nz = std::sqrt(std::max(0.1f, 1 - u * u * 0.64f)); q.grana = 0;
            }
    luci.push_back({f(r.x) + f(r.w) / 2, f(r.y) + 11, 8, rgb(255, 118, 36), 0.34f, 16.0f + f(r.w) * 0.15f});
}
// Un tasto: la cornice d'alluminio, il cappuccio di plexiglas piatto. `luce`: 0 spento, 1 acceso, 2 ambra
enum class Plexi { bianco, nero, rosso };
inline void tasto_plexi(Scena& s, Rettangolo r, Plexi quale, int luce, bool premuto, std::vector<Lampada>& luci) {
    const float x = f(r.x), y = f(r.y), w = f(r.w), h = f(r.h);
    const bool rosso = quale == Plexi::rosso, nero = quale == Plexi::nero;
    const C3 tinta = luce == 0 ? C3{} : rosso ? ROSSA : luce == 2 || nero ? AMBRA : VERDE;
    const C3 base = rosso ? rgb(158, 34, 28) : nero ? rgb(38, 38, 40) : rgb(224, 220, 200);
    pezzo(s, x - 3, y - 3, w + 6, h + 6, 2.5f, 1.8f, 1.2f, {rgb(158, 160, 156), 0.6f, 0.03f});
    pezzo(s, x - 1, y - 1, w + 2, h + 2, 1.5f, -5.0f, 1.2f, NERO_OPACO);
    pezzo(s, x, y, w, h, 1.5f, premuto ? 5.5f : 9.0f, 2.4f, {luce ? mix(base, tinta, 0.55f) : base, nero ? 0.08f : 0.28f, 0.012f});
    if (!luce) return;
    for (int j = r.y; j < r.y + r.h; ++j)
        for (int i = r.x; i < r.x + r.w; ++i) {
            const float u = (f(i - r.x) + 0.5f) / w * 2 - 1, v = (f(j - r.y) + 0.5f) / h * 2 - 1;
            s.at(i, j).emette = tinta * (0.05f + 0.40f * (1 - u * u) * (1 - v * v * 0.8f));
        }
    luci.push_back({x + w / 2, y + h / 2, 10, tinta, 0.5f, 24});
}
inline void striscia(Scena& s) {
    pezzo(s, 8, 512, 944, 24, 3, 3.0f, 2.4f, CORNICE_NERA, true);
    pezzo(s, 12, 515, 936, 18, 2, -4.0f, 1.5f, {rgb(5, 13, 13), 0.3f, 0});
    for (int y = 517; y < 531; ++y)
        for (int x = 14; x < 946; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = f(x - 480) / 700.0f; q.ny = 0.25f - f(y - 517) * 0.02f;
        }
}

inline const Sala LUCE{{1.02f, 0.97f, 0.84f}, {0.062f, 0.064f, 0.066f}, {0.06f, 0.040f, 0.030f}, 0.92f, {0.26f, 0.22f, 0.15f}, 0.0f, {0.85f, 0.72f, 0.36f}};

}  // namespace m688::rilievo
