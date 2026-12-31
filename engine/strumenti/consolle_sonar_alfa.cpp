// Lo sfondo del pulto «Okean» dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.5): smalto crema sul frontale, verde
// giallino sul banco come il pulto del sonar di B-396, targhette rosse, quadranti a fondo bianco, bachelite nera, il tubo
// tondo di Enisej in fondo alla cappa. Come quello del 688: senza scritte (le mette il gioco), coi pezzi che cambiano in
// tutti i loro stati, su una palette sola (dal 118 al 255). Due file: gli schermi moderni e quelli del 1989.
// La disposizione e' nostra (STIMA): del pulto vero si conoscono la cappa nera, lo smalto e la composizione della stazione.
// Uso: consolle_sonar_alfa [--prova] <cartella di uscita>      (scrive sonar_alfa_moderno.con e sonar_alfa_1989.con)
#include <cstdio>
#include <cstring>
#include <functional>
#include <thread>

#include "consolle_scrivi.hpp"
#include "pezzi_alfa.hpp"
#include "sonar_alfa_posti.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_okean;

namespace {


struct Stato {
    int tasti = 0;                                  // 0 spenti, 1 accesi, 2 ambra
    bool premuti = false, spie = false, allarme = false, lampade = false, fosforo = false;
    int scatto = 14, giro = 0;
};
struct Luci {
    std::vector<Lampada> comuni;
    std::vector<std::vector<Lampada>> tasti, spie, lampade;
    std::vector<Lampada> allarme;
};

void banco(Scena& s) {
    for (auto& q : s.p) { q.col = CREMA.col; q.lucido = CREMA.lucido; q.grana = CREMA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, AVORIO);
    pezzo(s, 336, 36, 148, 320, 4, 2.0f, 2.0f, AVORIO);                      // la colonna degli strumenti
    for (int y = 362; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            Punto& q = s.at(x, y);
            q.inclina = 0.42f; q.col = VERDINO.col; q.lucido = VERDINO.lucido; q.grana = VERDINO.grana; q.z = 0;
            if (y < 366) q.z = -f(4 - (y - 362));
        }
    pezzo(s, -8, 359, W + 16, 5, 2, 3.0f, 1.8f, {rgb(168, 170, 166), 0.7f, 0.03f});   // il profilo d'alluminio sullo spigolo
}

void architrave(Scena& s, const Stato& st, Luci& l) {
    targhetta(s, po::TARGA_SISTEMA);
    l.spie.resize(po::SPIE);
    for (int k = 0; k < po::SPIE; ++k) {
        const Rettangolo r = po::spia(k);
        gemma(s, f(r.x + 9), f(r.y) + f(r.h) / 2, po::SPIA_R, k == po::SPIE - 1 ? ROSSA : VERDE, st.spie, l.spie[static_cast<std::size_t>(k)]);
    }
    for (int k = 0; k < static_cast<int>(po::CIFRE.size()); ++k) {
        const Rettangolo r = po::cifre(k);
        lampade_a_cifre(s, r, po::CIFRA_L, l.comuni);
    }
    gemma(s, po::GEMMA_ALLARME_X, po::GEMME_Y, 5.5f, ROSSA, st.allarme, l.allarme);
    gemma(s, po::GEMMA_LUCH_X, po::GEMME_Y, 4, AMBRA, false, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 7, static_cast<int>(x) + 3, 2.4f); vite(s, x, 26, static_cast<int>(x) + 9, 2.4f); }
}

// Il tubo tondo in fondo alla cappa: la flangia imbullonata, la gomma nera a soffietto, il vetro
void enisej(Scena& s) {
    constexpr float CX = po::ENISEJ_X + 0.5f, CY = po::ENISEJ_Y + 0.5f, R = po::ENISEJ_R, C = po::CAPPA_R;
    ombra(s, CX - C, CY - C, 2 * C, 2 * C, C, 5, 7, 6, 0.55f);
    disco(s, CX, CY, C, 9.0f, 4.0f, GOMMA, true);
    for (int y = static_cast<int>(CY - C); y <= static_cast<int>(CY + C); ++y)
        for (int x = static_cast<int>(CX - C); x <= static_cast<int>(CX + C); ++x) {
            if (!Scena::dentro(x, y)) continue;
            const float dx = f(x) + 0.5f - CX, dy = f(y) + 0.5f - CY, d = std::hypot(dx, dy);
            if (d > C || d < R - 1) continue;
            Punto& q = s.at(x, y);
            if (d < C - 5) {   // il soffietto: scende verso il vetro, a pieghe
                const float t = (C - 5 - d) / (C - 5 - R);
                q.z = 9 - 9 * t + 1.1f * std::sin(t * 3.14159f * 5.0f);
                q.col = mix(GOMMA.col, rgb(6, 6, 7), t); q.lucido = 0.25f;
            }
            if (d < R + 1.5f) q.col = rgb(5, 5, 6), q.lucido = 0.2f;
        }
    for (int y = static_cast<int>(CY - R); y <= static_cast<int>(CY + R); ++y)
        for (int x = static_cast<int>(CX - R); x <= static_cast<int>(CX + R); ++x) {
            const float u = (f(x) + 0.5f - CX) / R, v = (f(y) + 0.5f - CY) / R;
            if (u * u + v * v > 1) continue;
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = u * 0.88f; q.ny = v * 0.88f;
        }
    for (int k = 0; k < 12; ++k) {   // i bulloni della flangia, sul bordo della cappa
        const float a = rad(f(k) * 30 + 15);
        vite(s, CX + std::sin(a) * (C - 3.8f), CY - std::cos(a) * (C - 3.8f), 200 + k, 2.0f);
    }
    for (const auto& [x, y] : {std::pair{16.0f, 46.0f}, {331.0f, 46.0f}, {16.0f, 348.0f}, {331.0f, 348.0f}}) vite(s, x, y, static_cast<int>(x + y), 3.0f);
}

void colonna(Scena& s, const Stato& st, Luci& l) {
    constexpr float X = po::STRUMENTO_X + 0.5f;
    const float R = po::STRUMENTO_R;
    {   // il rilevamento: la rosa a decine di gradi, il nord in alto
        const float y = po::PELENG_Y + 0.5f;
        quadrante(s, X, y, R, LATTE, 5, BACHELITE);
        for (int g = 0; g < 360; g += 5) tacca(s, X, y, f(g), g % 30 == 0 ? R - 8 : g % 10 == 0 ? R - 6 : R - 4, R - 2, INCHIOSTRO, g % 10 ? 0.6f : 1.0f);
        for (int g = 0; g < 360; g += 30) numero(s, X, y, f(g), R - 8, std::to_string(g / 10), INCHIOSTRO, 1.0f);
        velo(s, X, y, R);
    }
    {   // il livello del segnale: da -10 a +30 dB, l'ultimo tratto in rosso
        const float y = po::LIVELLO_Y + 0.5f;
        quadrante(s, X, y, R, LATTE, 5, BACHELITE);
        for (int k = 0; k <= 40; ++k) {
            const float g = -110 + f(k) * 5.5f;
            tacca(s, X, y, g, k % 10 == 0 ? R - 9 : k % 5 == 0 ? R - 7 : R - 5, R - 3, k > 30 ? rgb(176, 26, 20) : INCHIOSTRO, k % 5 ? 0.45f : 1.0f);
            if (k % 10 == 0) numero(s, X, y, g, R - 9, std::to_string(k - 10), k > 30 ? rgb(176, 26, 20) : INCHIOSTRO, 1.0f);
        }
        stampa_c(s, *scritte, po::STRUMENTO_X, po::LIVELLO_Y + 18, "dB", INCHIOSTRO, 0.9f);
        velo(s, X, y, R);
    }
    l.lampade.resize(3);
    const C3 colori[] = {VERDE, AMBRA, ROSSA};
    for (std::size_t k = 0; k < 3; ++k) gemma(s, f(po::LAMPADA_X[k]) + 0.5f, po::LAMPADA_Y + 0.5f, po::LAMPADA_R, colori[k], st.lampade, l.lampade[k]);
    const Rettangolo v = po::VALORI;   // il tabellone dei valori: vetro fumé, le cifre verdi azzurre
    pezzo(s, f(v.x - 5), f(v.y - 5), f(v.w + 10), f(v.h + 10), 3, 3.0f, 2.0f, CORNICE_NERA);
    pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h), 2, -4.0f, 2.0f, {rgb(5, 15, 15), 0.6f, 0});
    for (int y = v.y; y < v.y + v.h; ++y)
        for (int x = v.x; x < v.x + v.w; ++x) { Punto& q = s.at(x, y); q.vetro = true; q.nx = f(x - v.x - v.w / 2) / 72.0f; q.ny = 0.1f + f(y - v.y - v.h / 2) / 60.0f; }
    for (const auto& [x, y] : {std::pair{341.5f, 41.5f}, {478.5f, 41.5f}, {341.5f, 351.0f}, {478.5f, 351.0f}}) vite(s, x, y, static_cast<int>(x + y), 2.0f);
}

void tubo_b(Scena& s, Luci& l) {
    const Rettangolo t = po::TUBO_B;
    ombra(s, f(t.x), f(t.y), f(t.w), f(t.h), 8, 4, 6, 6, 0.5f);
    tubo(s, t.x, t.y, t.w, t.h, 31);
    pezzo(s, f(t.x - 2), f(t.y - 4), f(t.w + 4), 13, 4, 9.0f, 4.0f, GOMMA, true);   // la visiera
    gemma(s, 926.0f, 346.0f, 2.2f, VERDE, true, l.comuni);
}

// Un tasto: la cornice d'alluminio, il cappuccio di plexiglas piatto; bianchi i primi otto, rosso l'impulso, neri gli ultimi quattro
void tasti(Scena& s, const Stato& st, Luci& l) {
    pezzo(s, 8, 371, 366, 91, 4, 2.0f, 2.0f, VERDINO_CHIARO);
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) {
        const Rettangolo r = po::tasto(k);
        tasto_plexi(s, r, k == 1 ? Plexi::rosso : k >= 8 ? Plexi::nero : Plexi::bianco, st.tasti, st.premuti, l.tasti[static_cast<std::size_t>(k)]);
    }
}

void manopole(Scena& s, const Stato& st) {
    pezzo(s, 8, 465, 366, 43, 4, 2.0f, 2.0f, VERDINO_CHIARO);
    for (const int x : po::MANOPOLA_X) manopola(s, *scritte, f(x), po::MANOPOLA_Y, po::MANOPOLA_R, -140.0f + 10.0f * f(st.scatto), "");
    viti(s, {8, 465, 366, 43}, 5, 70, 1.8f);
}

void tabellone(Scena& s) {
    const Rettangolo t = po::TABELLONE;
    pezzo(s, f(t.x - 10), f(t.y - 11), f(t.w + 20), 138, 4, 4.5f, 3.0f, CORNICE_NERA, true);
    pezzo(s, f(t.x - 3), f(t.y - 3), f(t.w + 6), f(t.h + 6), 3, -6.0f, 4.0f, {rgb(8, 16, 16), 0.4f, 0});
    for (int y = t.y; y < t.y + t.h; ++y)
        for (int x = t.x; x < t.x + t.w; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = f(x - t.x - t.w / 2) / 190.0f; q.ny = 0.2f + f(y - t.y - t.h / 2) / 90.0f;
        }
    viti(s, {t.x - 10, t.y - 11, t.w + 20, 138}, 6, 90, 2.2f);
}

// Il volantino del cursore: la corona di bachelite, tre razze d'acciaio, il mozzo e il pomello che gira
void volantino(Scena& s, const Stato& st) {
    constexpr float CX = po::VOLANTE_X + 0.5f, CY = po::VOLANTE_Y + 0.5f, R = po::VOLANTE_R, SPESSA = 5.5f;
    pezzo(s, 746, 371, 120, 137, 5, 2.0f, 2.0f, VERDINO_CHIARO);
    viti(s, {746, 371, 120, 137}, 6, 110, 2.0f);
    for (int k = 0; k < 72; ++k) tacca(s, CX, CY, f(k) * 5, R + 3.5f, k % 6 ? R + 5.5f : R + 8, rgb(24, 28, 22), k % 6 ? 0.6f : 1.0f);
    const float giro = f(st.giro) / po::GIRI_VOLANTE * 6.283185f, asse = R - SPESSA;
    const auto dentro_corona = [&](float x, float y) { return std::fabs(std::hypot(x - CX, y - CY) - asse) < SPESSA; };
    const auto razza = [&](float x, float y) {   // la distanza dalla razza piu' vicina
        const float dx = x - CX, dy = y - CY;
        float m = 99;
        for (int k = 0; k < 3; ++k) {
            const float a = giro + f(k) * 2.0944f, lungo = dx * std::sin(a) - dy * std::cos(a), lato = std::fabs(dx * std::cos(a) + dy * std::sin(a));
            if (lungo > 4 && lungo < asse) m = std::min(m, lato);
        }
        return m;
    };
    for (int y = po::VOLANTE_Y - 58; y <= po::VOLANTE_Y + 60; ++y)   // l'ombra sul banco
        for (int x = po::VOLANTE_X - 58; x <= po::VOLANTE_X + 60; ++x) {
            const float px = f(x) + 0.5f - 5, py = f(y) + 0.5f - 7;
            if (dentro_corona(px, py) || razza(px, py) < 3.5f) s.at(x, y).ombra *= 0.42f;
            else if (std::fabs(std::hypot(px - CX, py - CY) - asse) < SPESSA + 1.5f) s.at(x, y).ombra *= 0.7f;
        }
    for (int y = po::VOLANTE_Y - 50; y <= po::VOLANTE_Y + 50; ++y)
        for (int x = po::VOLANTE_X - 50; x <= po::VOLANTE_X + 50; ++x) {
            const float px = f(x) + 0.5f, py = f(y) + 0.5f;
            Punto& q = s.at(x, y);
            if (const float d = razza(px, py); d < 3.6f) {
                q = {}; q.z = 12 + 2.5f * std::sqrt(1 - d * d / 13.0f); q.col = ACCIAIO.col; q.lucido = 0.7f; q.grana = 0.03f;
            }
            if (dentro_corona(px, py)) {
                const float dx = px - CX, dy = py - CY, rho = std::hypot(dx, dy), k = (rho - asse) / SPESSA;
                q = {}; q.a_mano = true; q.z = 14 + 5 * std::sqrt(1 - k * k); q.col = rgb(26, 25, 27); q.lucido = 0.75f; q.grana = 0.02f;
                q.nx = dx / rho * k; q.ny = dy / rho * k; q.nz = std::sqrt(std::max(0.03f, 1 - k * k));
            }
        }
    disco(s, CX, CY, 10, 15.0f, 3.0f, ACCIAIO, true);
    disco(s, CX, CY, 4.5f, 1.5f, 1.5f, OTTONE, true);
    const float px = CX + std::sin(giro) * asse, py = CY - std::cos(giro) * asse;   // il pomello, con la sua ombra
    for (int y = static_cast<int>(py) - 10; y <= static_cast<int>(py) + 16; ++y)
        for (int x = static_cast<int>(px) - 10; x <= static_cast<int>(px) + 14; ++x) {
            if (!Scena::dentro(x, y)) continue;
            const float u = (f(x) + 0.5f - px) / 7.5f, v = (f(y) + 0.5f - py) / 7.5f, q2 = u * u + v * v;
            Punto& q = s.at(x, y);
            if (q2 > 1) { if (std::hypot(u - 0.45f, v - 0.65f) < 1.0f) q.ombra *= 0.5f; continue; }
            q = {}; q.a_mano = true; q.nx = u * 0.95f; q.ny = v * 0.95f; q.nz = std::sqrt(1.02f - q2); q.z = 24 + 6 * q.nz; q.col = rgb(120, 22, 20); q.lucido = 0.9f; q.grana = 0.02f;
        }
}

void giornale(Scena& s) {   // la carta a quadretti, il margine rosso, la matita rossa
    const Rettangolo g = po::GIORNALE;
    ombra(s, f(g.x), f(g.y), f(g.w), f(g.h), 1, 2, 3, 2, 0.4f);
    pezzo(s, f(g.x), f(g.y), f(g.w), f(g.h), 1.0f, 2.4f, 1.0f, {rgb(214, 206, 180), 0.04f, 0.04f});
    for (int y = g.y + 1; y < g.y + g.h - 1; ++y)
        for (int x = g.x + 1; x < g.x + g.w - 1; ++x)
            if ((x - g.x) % 5 == 0 || (y - g.y) % 5 == 0) s.at(x, y).col = mix(s.at(x, y).col, rgb(126, 150, 186), 0.38f);
    for (int y = g.y + 1; y < g.y + g.h - 1; ++y) s.at(g.x + 10, y).col = mix(s.at(g.x + 10, y).col, rgb(196, 60, 52), 0.7f);
    for (int k = 0; k < 74; ++k) {
        const float x = f(g.x) + 6 + f(k) * 0.9f, y = f(g.y + g.h) - 5 - f(k) * 0.16f;
        for (int j = -3; j <= 6; ++j) {
            const int px = static_cast<int>(x), py = static_cast<int>(y) + j;
            const float r = k < 8 ? f(k) * 0.36f : 2.6f;
            if (!Scena::dentro(px, py)) continue;
            Punto& p = s.at(px, py);
            if (std::fabs(f(j)) > r) { if (j > 0 && f(j) < r + 3) p.ombra *= 0.62f; continue; }
            p.col = k < 3 ? rgb(150, 20, 24) : k < 9 ? rgb(222, 182, 130) : k > 70 ? rgb(150, 20, 24) : k > 58 && k < 61 ? rgb(212, 176, 90) : j < 0 ? rgb(206, 44, 40) : j == 0 ? rgb(178, 28, 28) : rgb(112, 14, 18);
            p.a_mano = true; p.nx = 0; p.ny = f(j) * 0.34f; p.nz = 1; p.lucido = 0.35f; p.grana = 0; p.ombra = 1;
        }
    }
}

// Il bicchiere del te' nel podstakannik d'argento, col cucchiaino
void te(Scena& s) {
    constexpr float CX = 908, CIMA = 378, RX = 18, RY = 6.5f, ORLO = 398, FONDO = 424;
    for (int y = 384; y < 437; ++y)
        for (int x = 890; x < 958; ++x) {
            const float u = (f(x) - CX - 14) / 30, v = (f(y) - FONDO - 2) / 11;
            if (const float q = u * u + v * v; q < 1) s.at(x, y).ombra *= 0.35f + 0.65f * q;
        }
    for (int y = 398; y < 426; ++y)   // il manico
        for (int x = 924; x < 946; ++x) {
            const float u = (f(x) + 0.5f - 928) / 13, v = (f(y) + 0.5f - 411) / 11, q = std::sqrt(u * u + v * v);
            if (q > 1 || q < 0.62f || u < -0.2f) continue;
            const float k = (q - 0.81f) / 0.19f;
            Punto& p = s.at(x, y);
            p = {}; p.a_mano = true; p.z = 20; p.col = ARGENTO.col; p.lucido = 0.8f; p.nx = u / q * k * 0.8f; p.ny = v / q * k * 0.8f; p.nz = std::sqrt(std::max(0.05f, 1 - k * k * 0.64f));
        }
    for (int y = static_cast<int>(CIMA - RY) - 1; y < static_cast<int>(FONDO + RY) + 1; ++y)
        for (int x = static_cast<int>(CX - RX) - 1; x <= static_cast<int>(CX + RX) + 1; ++x) {
            const float fx = f(x) + 0.5f, fy = f(y) + 0.5f, u = (fx - CX) / RX;
            if (std::fabs(u) > 1) continue;
            const float arco = std::sqrt(1 - u * u), orlo = RY * arco;
            if (fy < CIMA - orlo || fy > FONDO + orlo * 0.9f) continue;
            Punto& p = s.at(x, y);
            const float v = (fy - CIMA) / RY, q = u * u + v * v;
            p = {}; p.a_mano = true; p.z = 26; p.nx = u; p.ny = 0.10f; p.nz = std::sqrt(std::max(0.03f, 1 - u * u)); p.grana = 0;
            if (q > 0.84f && q <= 1.0f) { p.col = rgb(206, 214, 210); p.lucido = 0.9f; p.nx = u * 0.3f; p.ny = -0.5f; }             // l'orlo del vetro
            else if (q <= 0.84f) { p.col = v < 0.1f ? rgb(120, 66, 26) : rgb(168, 74, 18); p.lucido = 0.5f; p.nx = u * 0.1f; p.ny = -0.4f; }   // il te' visto da sopra
            else if (fy < ORLO + orlo * 0.8f) {   // il vetro: la luce lo attraversa e lo accende al centro
                p.col = mix(rgb(196, 86, 18), rgb(92, 30, 8), u * u); p.lucido = 0.95f; p.emette = rgb(150, 56, 8) * (0.25f * (1 - std::fabs(u + 0.2f)) + 0.02f);
            } else {   // l'argento traforato: due fili, le losanghe
                p.col = ARGENTO.col; p.lucido = 0.8f;
                const float giu = fy - ORLO - orlo * 0.8f, a = std::asin(std::clamp(u, -1.0f, 1.0f)) * 9.0f;
                if (giu < 2 || (giu > 18 && giu < 20)) p.col = rgb(232, 228, 214);
                else if (giu > 4 && giu < 17) {
                    const float l = std::fabs(std::fmod(a + 90.0f, 3.0f) - 1.5f) / 1.5f + std::fabs(giu - 10.5f) / 6.5f;
                    if (l < 0.55f) { p.col = rgb(112, 48, 16); p.lucido = 0.3f; }
                    else if (l < 0.85f) p.ny = -0.5f;
                }
            }
        }
    riga(s, CX + 3, CIMA + 1, CX + 14, CIMA - 9, rgb(226, 226, 220), 1.4f);   // il cucchiaino
    riga(s, CX + 4, CIMA + 2, CX + 15, CIMA - 8, rgb(96, 98, 100), 0.9f);
}

void schermi(const Stato& st, Luci& l) {   // il bagliore: fosforo verde giallino, i tabelloni verde azzurro
    const C3 fosf = st.fosforo ? C3{0.050f, 0.078f, 0.012f} : C3{0.040f, 0.074f, 0.022f};
    for (int j = 0; j < 7; ++j)
        for (int i = 0; i < 7; ++i) {
            const float u = (f(i) - 3) / 3.4f, v = (f(j) - 3) / 3.4f;
            if (u * u + v * v < 1) l.comuni.push_back({po::ENISEJ_X + u * po::ENISEJ_R, po::ENISEJ_Y + v * po::ENISEJ_R, 30, fosf, 2.4f, 28});
        }
    const auto riquadri = [&](Rettangolo r, int nx, int ny, C3 c, float forza, float raggio) {
        for (int j = 0; j < ny; ++j)
            for (int i = 0; i < nx; ++i) l.comuni.push_back({f(r.x) + (f(i) + 0.5f) * f(r.w) / f(nx), f(r.y) + (f(j) + 0.5f) * f(r.h) / f(ny), 32, c, forza, raggio});
    };
    riquadri(po::B, 12, 7, fosf * 0.7f, 2.4f, 30);
    riquadri(po::TABELLONE, 8, 3, {0.012f, 0.070f, 0.058f}, 2.2f, 20);
    riquadri(po::VALORI, 4, 2, {0.012f, 0.070f, 0.058f}, 1.2f, 12);
}

struct Disegno { Scena s; Luci l; };
Disegno costruisci(const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    enisej(d.s);
    colonna(d.s, st, d.l);
    tubo_b(d.s, d.l);
    tasti(d.s, st, d.l);
    manopole(d.s, st);
    tabellone(d.s);
    volantino(d.s, st);
    giornale(d.s);
    te(d.s);
    striscia(d.s);
    usura(d.s, 0, 0, W, 356, 0.45f, 21, {0, 0, 0, 0});
    usura(d.s, 0, 366, W, 510, 0.8f, 22, {12, 374, 358, 86});
    schermi(st, d.l);
    return d;
}

void consolle(bool fosforo, const std::string& file, bool prova) {
    std::vector<Ritaglio> v;
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) { v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, LUCE), {}}); };
    Stato st;
    st.fosforo = fosforo;
    aggiungi("sfondo", costruisci(st), {0, 0, W, H});
    if (!prova) {
        for (const auto& [nome, luce, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
            Stato x = st;
            x.tasti = luce;
            x.premuti = premuti;
            const Disegno d = costruisci(x);
            for (int k = 0; k < po::TASTI; ++k)
                aggiungi("tasto" + std::to_string(k) + "_" + nome, d, largo_di(po::tasto(k), po::MARGINE_TASTO), {&d.l.tasti[static_cast<std::size_t>(k)]});
        }
        Stato x = st;
        x.spie = x.allarme = x.lampade = true;
        const Disegno d = costruisci(x);
        for (int k = 0; k < po::SPIE; ++k) { const auto r = po::spia(k); aggiungi("spia" + std::to_string(k), d, {r.x + 1, r.y + 2, 16, 16}); }
        aggiungi("allarme", d, {885, 8, 17, 17});
        for (std::size_t k = 0; k < 3; ++k) aggiungi("lampada" + std::to_string(k), d, {po::LAMPADA_X[k] - 9, po::LAMPADA_Y - 9, 19, 19});
        for (int k = 0; k < po::SCATTI; ++k) {
            Stato y = st;
            y.scatto = k;
            y.giro = k % po::GIRI_VOLANTE;
            const Disegno q = costruisci(y);
            for (int m = 0; m < 3; ++m) aggiungi("manopola" + std::to_string(m) + "_" + std::to_string(k), q, po::manopola(m));
            if (k < po::GIRI_VOLANTE) aggiungi("volante" + std::to_string(k), q, po::VOLANTE);
        }
    }
    scrivi(file, v, po::I_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

}  // namespace

int main(int argc, char** argv) {
    const bool prova = argc > 2 && !std::strcmp(argv[1], "--prova");
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", D = argv[argc - 1];
    const Font sette = Font::carica(FO + "incisione688_7.fnt"), cinque = Font::carica(FO + "incisione960_5.fnt");
    scritte = &sette;
    piccole = &cinque;
    std::thread a([&] { consolle(false, D + "/sonar_alfa_moderno.con", prova); });
    if (!prova) consolle(true, D + "/sonar_alfa_1989.con", prova);
    a.join();
    return 0;
}
