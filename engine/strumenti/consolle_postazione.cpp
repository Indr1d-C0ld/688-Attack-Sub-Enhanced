// Il pannello dell'app per tablet (docs/33, android/): lo schermo a fosforo, i due visori ambra, la tastiera a dodici tasti
// grandi per il dito, la lunga barra COLLEGA. Come le consolle del gioco: rilievo, luce della sala, 224 colori, senza scritte
// (le incide l'app). Le misure stanno anche in android/.../Pagina.kt: si cambiano insieme.
// Uso: consolle_postazione <file.con>
#include <cstdio>

#include "consolle_scrivi.hpp"
#include "pezzi_consolle.hpp"
#include "rilievo.hpp"

using namespace m688;
using namespace m688::rilievo;

namespace {
constexpr int PRIMO = 32, TASTI = 13;
constexpr Rettangolo MOBILE{12, 42, 562, 458}, SCHERMO{34, 62, 518, 412}, VISORI{588, 42, 360, 136}, VASCA{588, 188, 360, 312};
Rettangolo tasto_di(int k) { return k == 12 ? Rettangolo{602, 442, 332, 46} : Rettangolo{602 + k % 3 * 114, 200 + k / 3 * 60, 104, 50}; }

struct Disegno { Scena s; std::vector<Lampada> comuni; Gruppo tasti, gemme; };
Disegno costruisci(const Caratteri& c, int luce, bool premuti, bool gemme) {
    Disegno d;
    Scena& s = d.s;
    for (auto& q : s.p) { q.col = LAMIERA.col; q.lucido = LAMIERA.lucido; q.grana = LAMIERA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, LAMIERA_CHIARA);
    targa(s, *scritte, 16, 8, 190, "", 17);
    d.gemme.resize(2);
    for (int k = 0; k < 2; ++k) gemma(s, f(690 + k * 130), 16, 5, k ? rgb(80, 240, 130) : rgb(255, 172, 48), gemme, d.gemme[static_cast<std::size_t>(k)]);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 8, static_cast<int>(x) + 3, 2.6f); vite(s, x, 25, static_cast<int>(x) + 9, 2.6f); }
    ombra(s, f(MOBILE.x), f(MOBILE.y), f(MOBILE.w), f(MOBILE.h), 6, 3, 5, 5, 0.5f);
    monitor(s, MOBILE, SCHERMO, d.comuni, 44);
    piastra(s, VISORI, 50);
    for (const int y : {64, 128}) {   // i visori ambra, spenti: le cifre le accende l'app
        std::vector<Lampada> via;
        display(s, {604, y, 328, 34}, via);
    }
    piastra(s, VASCA, 60);
    pezzo(s, f(VASCA.x + 6), f(VASCA.y + 5), f(VASCA.w - 12), f(VASCA.h - 10), 5, -2.4f, 2.2f, {rgb(60, 66, 74), 0.16f, 0.05f});
    d.tasti.resize(TASTI);
    for (int k = 0; k < TASTI; ++k) {
        const Rettangolo r = tasto_di(k);
        tasto(s, c, r.x, r.y, r.w, r.h, {"", "", "", luce}, d.tasti[static_cast<std::size_t>(k)], premuti ? 4.0f : 8.0f);
    }
    pezzo(s, 8, 509, 944, 25, 3, 3.0f, 2.4f, CORNICE, true);
    pezzo(s, 12, 512, 936, 19, 2, -4.0f, 1.5f, {rgb(5, 13, 10), 0.3f, 0});
    for (int y = 514; y < 529; ++y)
        for (int x = 14; x < 946; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = f(x - 480) / 700.0f; q.ny = 0.25f - f(y - 514) * 0.02f;
        }
    usura(s, 0, 0, W, 34, 0.55f, 31, VASCA);
    usura(s, 576, 36, W, 506, 0.35f, 12, VASCA);
    return d;
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/";
    const Caratteri c{Font::carica(FO + "fosforo688_5x7.fnt"), Font::carica(FO + "fosforo688_7x9.fnt"), Font::carica(FO + "incisione960_5.fnt"),
                      Font::carica(FO + "incisione688_7.fnt"), Font::carica(FO + "cifre_5x9.fnt"), Font::carica(FO + "cifre_6x11.fnt")};
    scritte = &c.i7;
    piccole = &c.i5;
    std::vector<Ritaglio> v;
    const Sala luce = sala(false);
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) {
        v.push_back({nome, r, illumina(d.s, d.comuni, r, sue, luce), {}});
    };
    aggiungi("sfondo", costruisci(c, 0, false, false), {0, 0, W, H});
    const Disegno su = costruisci(c, 0, false, true), premuti = costruisci(c, 0, true, false), accesi = costruisci(c, 1, false, false);
    for (int k = 0; k < 2; ++k) aggiungi("gemma" + std::to_string(k), su, {683 + k * 130, 9, 15, 15}, {&su.gemme[static_cast<std::size_t>(k)]});
    for (int k = 0; k < TASTI; ++k) aggiungi("premuto" + std::to_string(k), premuti, largo_di(tasto_di(k), 3));
    aggiungi("acceso12", accesi, largo_di(tasto_di(12), 3), {&accesi.tasti[12]});
    scrivi(argv[1], v, PRIMO);
    std::printf("%s: %zu ritagli\n", argv[1], v.size());
    return 0;
}
