// Lo sfondo della postazione Sonar del 688 a 960x540 (roadmap 40): la consolle della schermata di prova approvata il
// 23/12/2026, senza scritte (le mette il gioco, nella sua lingua) e coi pezzi che cambiano in tutti i loro stati: i tasti
// spenti, accesi e premuti, le spie, la gemma dell'allarme, le manopole a ogni scatto, la sfera che gira. Tutto su una
// palette sola, quella della consolle (dal 118 al 255). Due file: gli schermi moderni e quelli a fosforo verde del 1989,
// che danno alla lamiera un'altra luce.
// Uso: consolle_sonar_688 <cartella di uscita>      (scrive sonar_688_moderno.con e sonar_688_1989.con)
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <stdexcept>
#include <thread>

#include "consolle_scrivi.hpp"
#include "rilievo.hpp"
#include "sonar_largo_posti.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_sonar;

namespace {

// Gli stati di un disegno intero: ognuno serve ai suoi ritagli
struct Stato {
    int tasti = 0;             // la luce di tutti i tasti (0, 1 ciano, 2 ambra); il 2 ha il cappuccio rosso
    bool premuti = false, spie = false, allarme = false;
    int scatto = 14, giro = 0;
    bool fosforo = false;      // gli schermi del 1989
};
struct Luci {
    std::vector<Lampada> comuni;                    // schermi, display, spie sempre accese
    std::vector<std::vector<Lampada>> tasti, spie;  // di ogni pezzo la sua: un ritaglio vede solo quella del suo pezzo
    std::vector<Lampada> allarme;
};

const Font* scritte = nullptr;   // rilievo.hpp lo chiede anche dove il testo e' vuoto

void banco(Scena& s) {
    for (auto& q : s.p) { q.col = LAMIERA.col; q.lucido = LAMIERA.lucido; q.grana = LAMIERA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, LAMIERA_CHIARA);            // l'architrave coi display
    pezzo(s, -8, 35, W + 16, 325, 2, 1.0f, 2.0f, LAMIERA);                  // il frontale
    for (int y = 360; y < H; ++y)                                            // il banco, inclinato verso il neon
        for (int x = 0; x < W; ++x) {
            Punto& q = s.at(x, y);
            q.inclina = 0.42f; q.col = BANCO.col; q.lucido = BANCO.lucido; q.grana = BANCO.grana; q.z = 0;
            if (y < 364) q.z = -static_cast<float>(4 - (y - 360));
        }
}

void architrave(Scena& s, const Stato& st, Luci& l) {
    targa(s, *scritte, po::TARGA_SISTEMA.x, po::TARGA_SISTEMA.y, po::TARGA_SISTEMA.w, "", po::TARGA_SISTEMA.h);
    l.spie.resize(po::SPIE);
    for (int k = 0; k < po::SPIE; ++k) {
        const Rettangolo r = po::spia(k);
        const auto x = static_cast<float>(r.x);
        pezzo(s, x, 7, 52, 19, 2.5f, -2.0f, 1.2f, NERO_OPACO);
        // la quarta e' l'impulso attivo: rossa
        const C3 c = k == 3 ? rgb(255, 84, 56) : rgb(96, 232, 150), spenta = k == 3 ? rgb(70, 42, 40) : rgb(44, 62, 54);
        pezzo(s, x + 2, 9, 48, 15, 1.5f, 3.0f, 1.5f, {st.spie ? c * 0.6f : spenta, 0.5f, 0.02f});
        if (!st.spie) continue;
        for (int y = 10; y < 23; ++y) for (int i = r.x + 3; i < r.x + 49; ++i) s.at(i, y).emette = c * (0.55f - 0.02f * std::fabs(static_cast<float>(y) - 16.0f));
        l.spie[static_cast<std::size_t>(k)].push_back({x + 26, 16, 8, c, 0.6f, 24});
    }
    for (const auto& r : po::DISPLAY) {
        pezzo(s, static_cast<float>(r.x), 7, static_cast<float>(r.w), 19, 2, -3.0f, 1.8f, {rgb(20, 6, 8), 0.7f, 0});
        l.comuni.push_back({static_cast<float>(r.x) + static_cast<float>(r.w) / 2, 16, 8, rgb(255, 50, 36), 0.35f, 20});
    }
    targa(s, *scritte, po::TARGA_ALLARME.x, po::TARGA_ALLARME.y, po::TARGA_ALLARME.w, "", po::TARGA_ALLARME.h);
    gemma(s, po::GEMMA_ALLARME_X, po::GEMME_Y, 5, rgb(255, 40, 30), st.allarme, l.allarme);
    gemma(s, po::GEMMA_ACCESO_X, po::GEMME_Y, 5, rgb(80, 240, 130), true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 8, static_cast<int>(x) + 3, 2.6f); vite(s, x, 25, static_cast<int>(x) + 9, 2.6f); }
}

void tubi(Scena& s, Luci& l) {
    tubo(s, po::TUBO_A.x, po::TUBO_A.y, po::TUBO_A.w, po::TUBO_A.h, 11);
    tubo(s, po::TUBO_B.x, po::TUBO_B.y, po::TUBO_B.w, po::TUBO_B.h, 31);
    for (const float x : {446.0f, 926.0f}) gemma(s, x, 346.0f, 2.2f, rgb(96, 240, 140), true, l.comuni);
    for (int y = 60; y < 340; y += 9) pezzo(s, 475, static_cast<float>(y), 10, 4, 2, -3.0f, 1.3f, NERO_OPACO);   // le feritoie fra i tubi
}

void tastiera(Scena& s, const Caratteri& c, const Stato& st, Luci& l) {
    pezzo(s, 8, 371, 280, 134, 4, -2.0f, 2.0f, {rgb(60, 66, 74), 0.16f, 0.05f});
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) {
        const Rettangolo r = po::tasto(k);
        const int luce = k == 1 ? (st.tasti ? -2 : -1) : st.tasti;
        tasto(s, c, r.x, r.y, r.w, r.h, {"", "", "", luce}, l.tasti[static_cast<std::size_t>(k)], st.premuti ? 4.5f : 8.0f);
    }
}

void plasma(Scena& s) {
    pezzo(s, 296, 369, 368, 138, 5, 5.0f, 3.5f, CORNICE, true);
    pezzo(s, 305, 378, 350, 110, 3, -6.0f, 4.0f, {rgb(22, 18, 20), 0.35f, 0});
    for (int y = 381; y < 485; ++y)
        for (int x = 308; x < 652; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = static_cast<float>(x - 480) / 172.0f; q.ny = 0.2f + static_cast<float>(y - 433) / 90.0f;
        }
    for (int k = 0; k < 4; ++k) vite(s, k % 2 ? 658.5f : 301.5f, k / 2 ? 500.5f : 375.5f, 60 + k, 2.4f);
}

void sfera(Scena& s, const Stato& st) {
    constexpr float CX = po::SFERA_X, CY = po::SFERA_Y, R = po::SFERA_R;
    pezzo(s, 672, 371, 120, 134, 6, 2.5f, 2.5f, LAMIERA_CHIARA);
    disco(s, CX, CY, 43, 2.5f, 2.0f, CORNICE);
    disco(s, CX, CY, 36, -5.0f, 3.0f, NERO_OPACO);
    for (int k = 0; k < 6; ++k) vite(s, CX + 39.5f * std::cos(static_cast<float>(k) * 1.0472f + 0.5f), CY + 39.5f * std::sin(static_cast<float>(k) * 1.0472f + 0.5f), 80 + k, 1.8f);
    const float giro = static_cast<float>(st.giro) / po::GIRI_SFERA * 6.2832f;
    for (int y = po::SFERA_Y - 34; y <= po::SFERA_Y + 34; ++y)
        for (int x = po::SFERA_X - 34; x <= po::SFERA_X + 34; ++x) {
            const float u = (static_cast<float>(x) + 0.5f - CX) / R, v = (static_cast<float>(y) + 0.5f - CY) / R, q = u * u + v * v;
            if (q > 1) { if (q < 1.25f) s.at(x, y).ombra *= 0.55f; continue; }
            Punto& p = s.at(x, y);
            p.a_mano = true; p.nx = u; p.ny = v; p.nz = std::sqrt(1 - q); p.inclina = 0; p.z = 9 + 16 * p.nz;
            // la marezzatura della resina, sulla sfera vera: girando scorre da un lato all'altro
            const float a = std::atan2(u, p.nz) + giro, m = rumore(std::sin(a) * 4.0f + 9, std::cos(a) * 4.0f + 31 + v * 5.0f, 4);
            p.col = mix(rgb(94, 20, 26), rgb(132, 30, 34), 0.5f + 0.9f * (m - 0.5f)); p.lucido = 0.95f; p.grana = 0.03f;
        }
    for (std::size_t k = 0; k < po::MANOPOLA_X.size(); ++k)
        manopola(s, *scritte, static_cast<float>(po::MANOPOLA_X[k]), po::MANOPOLA_Y, po::MANOPOLA_R, -140.0f + 10.0f * static_cast<float>(st.scatto), "");
}

void blocco_e_matita(Scena& s) {
    pezzo(s, 803, 434, 78, 74, 1.5f, 2.4f, 1.0f, CARTA);
    for (int y = 446; y < 508; y += 8) for (int x = 804; x < 880; ++x) s.at(x, y).col = mix(s.at(x, y).col, rgb(120, 160, 190), 0.55f);
    for (int y = 436; y < 507; ++y) s.at(814, y).col = mix(s.at(814, y).col, rgb(200, 80, 70), 0.6f);
    for (int k = 0; k < 9; ++k) disco(s, 809.0f + static_cast<float>(k) * 8.2f, 435, 1.9f, 1.8f, 1.8f, ACCIAIO, true);
    for (int y = 486; y < 512; ++y)   // l'ombra della matita, a destra e sotto
        for (int x = 812; x < 884; ++x) {
            const float asse = 503.0f - static_cast<float>(x - 814) * 0.215f, sotto = static_cast<float>(y) - asse;
            if (sotto > 1.5f && sotto < 5.5f) s.at(x, y).ombra *= sotto > 4.5f ? 0.8f : 0.55f;
        }
    for (int k = 0; k < 74; ++k) {   // la matita, di traverso
        const float x = 812.0f + static_cast<float>(k) * 0.93f, y = 503.0f - static_cast<float>(k) * 0.20f;
        for (int j = -3; j <= 3; ++j) {
            const int px = static_cast<int>(x), py = static_cast<int>(y) + j;
            const float r = k < 8 ? static_cast<float>(k) * 0.36f : 2.6f;
            if (!Scena::dentro(px, py) || std::fabs(static_cast<float>(j)) > r) continue;
            Punto& p = s.at(px, py);
            p.col = k < 3 ? rgb(30, 30, 34) : k < 9 ? rgb(222, 182, 130) : k > 69 ? rgb(196, 92, 84) : k > 64 ? rgb(180, 178, 160) : j == 0 ? rgb(232, 176, 40) : j < 0 ? rgb(244, 200, 72) : rgb(178, 118, 24);
            p.a_mano = true; p.ny = static_cast<float>(j) * 0.34f; p.nz = 1; p.lucido = 0.3f; p.grana = 0;
        }
    }
}

void tazza(Scena& s, const Caratteri& c) {
    const float cx = 917, cy = 452, rx = 25, ry = 11, alto = 40;
    for (int y = 436; y < 512; ++y)   // l'ombra sul banco
        for (int x = 870; x < 960; ++x) {
            const float u = (static_cast<float>(x) - cx - 12) / 38, v = (static_cast<float>(y) - cy - alto + 1) / 15;
            if (const float q = u * u + v * v; q < 1) s.at(x, y).ombra *= 0.35f + 0.65f * q;
        }
    const Materiale CERAMICA{rgb(206, 204, 192), 0.55f, 0.02f};
    for (int y = 452; y < 486; ++y)   // il manico
        for (int x = 936; x < 958; ++x) {
            const float u = (static_cast<float>(x) + 0.5f - 940) / 14, v = (static_cast<float>(y) + 0.5f - 468) / 13, q = std::sqrt(u * u + v * v);
            if (q > 1 || q < 0.62f) continue;
            Punto& p = s.at(x, y);
            const float k = (q - 0.81f) / 0.19f;
            p = {}; p.z = 24; p.col = CERAMICA.col; p.lucido = 0.5f; p.a_mano = true;
            p.nx = u / q * k * 0.8f; p.ny = v / q * k * 0.8f; p.nz = std::sqrt(std::max(0.05f, 1 - k * k * 0.64f));
        }
    for (int y = 438; y < 508; ++y)
        for (int x = static_cast<int>(cx - rx); x <= static_cast<int>(cx + rx); ++x) {
            const float u = (static_cast<float>(x) + 0.5f - cx) / rx;
            if (std::fabs(u) > 1) continue;
            const float orlo = ry * std::sqrt(1 - u * u), fy = static_cast<float>(y) + 0.5f;
            if (fy < cy - orlo || fy > cy + alto + orlo * 0.9f) continue;
            Punto& p = s.at(x, y);
            const float v = (fy - cy) / ry, q = u * u + v * v;
            p = {}; p.a_mano = true; p.grana = 0.02f;
            if (q < 0.70f) {   // il caffe', con la schiuma al bordo
                p.col = q > 0.60f ? rgb(122, 78, 44) : rgb(52, 28, 16); p.lucido = q > 0.5f || (u + v < -0.62f) ? 0.5f : 0.05f; p.z = 26; p.nx = u * 0.10f; p.ny = -0.42f + v * 0.1f; p.nz = 1;
            } else if (q < 0.86f) {   // la parete interna
                p.col = CERAMICA.col * (v < 0 ? 0.55f : 0.9f); p.lucido = 0.3f; p.z = 28; p.nx = -u; p.ny = -v; p.nz = 0.6f;
            } else if (q <= 1.0f) {   // l'orlo
                p.col = rgb(232, 230, 220); p.lucido = 0.8f; p.z = 32; p.nx = u * 0.3f; p.ny = -0.55f; p.nz = 1;
            } else {   // il corpo, con la fascia blu e lo stemma
                p.col = CERAMICA.col; p.lucido = 0.5f; p.z = 30; p.nx = u; p.ny = 0.10f; p.nz = std::sqrt(std::max(0.02f, 1 - u * u));
                const float giu = fy - cy - orlo;
                if (giu > 5 && giu < 8) p.col = rgb(28, 54, 112);
            }
        }
    maschera(c.i7, static_cast<int>(cx) - largo(c.i7, "688") / 2, 474, "688", [&](int px, int py, float v) { s.at(px, py).col = mix(s.at(px, py).col, rgb(28, 54, 112), v); });
    maschera(c.i5, static_cast<int>(cx) - largo(c.i5, "SONAR") / 2, 484, "SONAR", [&](int px, int py, float v) { s.at(px, py).col = mix(s.at(px, py).col, rgb(28, 54, 112), v); });
}

void striscia(Scena& s) {
    pezzo(s, 8, 512, 944, 24, 3, 3.0f, 2.4f, CORNICE, true);
    pezzo(s, 12, 515, 936, 18, 2, -4.0f, 1.5f, {rgb(5, 13, 10), 0.3f, 0});
    for (int y = 517; y < 531; ++y)
        for (int x = 14; x < 946; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = static_cast<float>(x - 480) / 700.0f; q.ny = 0.25f - static_cast<float>(y - 517) * 0.02f;
        }
}

// Il bagliore degli schermi, riga per riga: le medie degli schermi della schermata di prova, coi dati di una partita vera
void schermi(const Stato& st, Luci& l) {
    static constexpr float RA[9][3] = {{0.029f, 0.061f, 0.048f}, {0.021f, 0.090f, 0.073f}, {0.031f, 0.112f, 0.075f}, {0.018f, 0.106f, 0.082f}, {0.013f, 0.097f, 0.082f},
                                       {0.013f, 0.098f, 0.084f}, {0.014f, 0.095f, 0.083f}, {0.012f, 0.085f, 0.083f}, {0.012f, 0.053f, 0.051f}};
    static constexpr float RB[9][3] = {{0.015f, 0.039f, 0.029f}, {0.008f, 0.020f, 0.018f}, {0.038f, 0.091f, 0.080f}, {0.012f, 0.026f, 0.030f}, {0.010f, 0.016f, 0.022f},
                                       {0.010f, 0.018f, 0.024f}, {0.030f, 0.055f, 0.040f}, {0.018f, 0.018f, 0.020f}, {0.008f, 0.018f, 0.018f}};
    static constexpr float RP[3][3] = {{0.082f, 0.018f, 0.001f}, {0.097f, 0.028f, 0.004f}, {0.051f, 0.017f, 0.004f}};
    const auto riquadri = [&](Rettangolo r, int nx, int ny, const float (*c)[3], float forza, float raggio, bool verde) {
        for (int j = 0; j < ny; ++j)
            for (int i = 0; i < nx; ++i) {
                C3 m{c[j][0], c[j][1], c[j][2]};
                if (verde) { const float y = 0.2f * m.r + 0.7f * m.g + 0.1f * m.b; m = {y * 0.22f, y * 1.25f, y * 0.26f}; }
                l.comuni.push_back({static_cast<float>(r.x) + (static_cast<float>(i) + 0.5f) * static_cast<float>(r.w) / static_cast<float>(nx),
                                    static_cast<float>(r.y) + (static_cast<float>(j) + 0.5f) * static_cast<float>(r.h) / static_cast<float>(ny), 34.0f,
                                    m + C3{0.004f, 0.012f, verde ? 0.005f : 0.014f}, forza, raggio});
            }
    };
    riquadri(po::A, 14, 9, RA, 2.5f, 30, st.fosforo);
    riquadri(po::B, 14, 9, RB, 2.5f, 30, st.fosforo);
    riquadri(po::PLASMA, 10, 3, RP, 2.6f, 20, false);
}

struct Disegno {
    Scena s;
    Luci l;
};
Disegno costruisci(const Caratteri& c, const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    tubi(d.s, d.l);
    tastiera(d.s, c, st, d.l);
    plasma(d.s);
    sfera(d.s, st);
    blocco_e_matita(d.s);
    tazza(d.s, c);
    striscia(d.s);
    usura(d.s, 0, 0, W, 354, 0.55f, 21);
    usura(d.s, 0, 368, W, H, 1.0f, 22);
    // il nastro a rilievo, un po' storto, sopra tutto
    for (int i = 0; i < po::NASTRO.w; ++i)
        for (int j = 0; j < 12; ++j) {
            Punto& q = d.s.at(po::NASTRO.x + i, po::NASTRO.y + j + i / (po::NASTRO.w - 1));
            q.z += 0.7f; q.col = rgb(150, 26, 30); q.lucido = 0.45f; q.grana = 0.02f;
        }
    schermi(st, d.l);
    return d;
}

void consolle(const Caratteri& c, bool fosforo, const std::string& file) {
    std::vector<Ritaglio> v;
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) { v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue)}); };
    Stato st;
    st.fosforo = fosforo;
    aggiungi("sfondo", costruisci(c, st), {0, 0, W, H});
    for (const auto& [nome, luce, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
        Stato x = st;
        x.tasti = luce;
        x.premuti = premuti;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::TASTI; ++k)
            aggiungi("tasto" + std::to_string(k) + "_" + nome, d, largo_di(po::tasto(k), po::MARGINE_TASTO), {&d.l.tasti[static_cast<std::size_t>(k)]});
    }
    {
        Stato x = st;
        x.spie = x.allarme = true;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::SPIE; ++k) aggiungi("spia" + std::to_string(k), d, largo_di(po::spia(k), 3), {&d.l.spie[static_cast<std::size_t>(k)]});
        aggiungi("allarme", d, {892, 5, 20, 24}, {&d.l.allarme});
    }
    for (int k = 0; k < po::SCATTI; ++k) {
        Stato x = st;
        x.scatto = k;
        x.giro = k % po::GIRI_SFERA;
        const Disegno d = costruisci(c, x);
        for (int m = 0; m < 3; ++m) aggiungi("manopola" + std::to_string(m) + "_" + std::to_string(k), d, po::manopola(m));
        if (k < po::GIRI_SFERA) aggiungi("sfera" + std::to_string(k), d, po::SFERA);
    }
    scrivi(file, v, po::I_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", D = argv[1];
    const Caratteri c{Font::carica(FO + "fosforo688_5x7.fnt"), Font::carica(FO + "fosforo688_7x9.fnt"), Font::carica(FO + "incisione960_5.fnt"),
                      Font::carica(FO + "incisione688_7.fnt"), Font::carica(FO + "cifre_5x9.fnt"), Font::carica(FO + "cifre_6x11.fnt")};
    scritte = &c.i7;
    std::thread a([&] { consolle(c, false, D + "/sonar_688_moderno.con"); });
    consolle(c, true, D + "/sonar_688_1989.con");
    a.join();
    return 0;
}
