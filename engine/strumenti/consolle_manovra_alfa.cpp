// Lo sfondo della Manovra dell'Alfa a 960x540 (roadmap 40): il pulto di «Boksit» coi due canali della rotta e della
// profondita' (quadranti bianchi, contatori a rulli, i tre modi), la leva unica nel suo soffietto, i pendoli, il telegrafo a
// tasti, il quadro ПОКС coi tasti luminosi e il soffiaggio sotto il coperchio rosso. Senza scritte, coi pezzi che cambiano.
// Un file solo: il posto centrale dell'Alfa tiene la luce bianca anche di notte. La disposizione e' nostra (STIMA).
// Uso: consolle_manovra_alfa [--prova] <cartella di uscita>      (scrive manovra_alfa.con)
#include <cstdio>
#include <cstring>

#include "consolle_scrivi.hpp"
#include "manovra_alfa_posti.hpp"
#include "pezzi_alfa.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_boksit;

namespace {

const Materiale SMALTO_BIANCO{rgb(234, 230, 212), 0.35f, 0.012f}, SOFFIETTO{rgb(34, 33, 34), 0.20f, 0.03f};
const C3 BACHELITE_BRUNA = rgb(92, 44, 24), ROSSO_SCALA = rgb(186, 36, 30), AZZURRO_ARIA = rgb(70, 128, 186), VERDE_MARE = rgb(58, 132, 96);

struct Stato {
    int tasti = 0, campane = 0, modi = 0;      // 0 spento, 1 acceso, 2 ambra
    bool premuti = false, spie = false, aperte = false, coperchio = false, soffio = false;
    int giro = 0, leva_x = po::LEVE_X / 2, leva_y = po::LEVE_Y / 2;
};
struct Luci {
    std::vector<Lampada> comuni, soffio;
    std::vector<std::vector<Lampada>> tasti, campane, modi, spie, tappe, aperture, avvisi;
};
std::size_t z(int k) { return static_cast<std::size_t>(k); }

void banco(Scena& s) {
    for (auto& q : s.p) { q.col = CREMA.col; q.lucido = CREMA.lucido; q.grana = CREMA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, AVORIO);
}
void pannello(Scena& s, Rettangolo r, int seme, const Materiale& m = VERDINO_CHIARO) {
    ombra(s, f(r.x), f(r.y), f(r.w), f(r.h), 4, 1, 2, 2.5f, 0.3f);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 4, 2.5f, 2.2f, m);
    viti(s, r, 5, seme, 1.6f);
}
void architrave(Scena& s, const Stato& st, Luci& l) {
    targhetta(s, po::TARGA_SISTEMA);
    l.spie.resize(po::SPIE);
    const C3 colori[] = {VERDE, rgb(255, 240, 206), AMBRA};
    for (int k = 0; k < po::SPIE; ++k) gemma(s, f(po::spia(k).x + 9), f(po::spia(k).y) + f(po::spia(k).h) / 2, po::SPIA_R, colori[k], st.spie, l.spie[z(k)]);
    for (int k = 0; k < po::MOSTRE; ++k) lampade_a_cifre(s, po::cifre(k), po::CIFRA_L, l.comuni);
    gemma(s, po::GEMMA_ACCESO_X, po::GEMME_Y, 4, VERDE, true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 7, static_cast<int>(x) + 3, 2.4f); vite(s, x, 26, static_cast<int>(x) + 9, 2.4f); }
}
// un quadrante bianco nella ghiera di bachelite nera
void bianco(Scena& s, int cx, int cy, int r, float ghiera = 6.0f) { quadrante(s, f(cx), f(cy), f(r), SMALTO_BIANCO, ghiera, CORNICE_NERA); }

// ------------------------------------------------------------------------------------------------- a sinistra
void velocita(Scena& s) {
    pannello(s, po::PIASTRA_VELOCITA, 80);
    constexpr int CX = po::VELOCITA_X, CY = po::VELOCITA_Y, R = po::VELOCITA_R;
    bianco(s, CX, CY, R);
    for (int v = -10; v <= 45; ++v) {
        const float g = static_cast<float>(po::angolo_velocita(v));
        tacca(s, CX, CY, g, f(R) - (v % 10 == 0 ? 11.0f : v % 5 == 0 ? 8.0f : 5.0f), f(R) - 2.0f, v < 0 ? ROSSO_SCALA : INCHIOSTRO, v % 5 ? 0.5f : 1.0f);
        if (v % 10 == 0) numero(s, CX, CY, g, f(R) - 12.0f, std::to_string(std::abs(v)), v < 0 ? ROSSO_SCALA : INCHIOSTRO, 1.0f, scritte);
    }
    velo(s, CX, CY, R);
}
void telegrafo(Scena& s, Luci& l) {
    pannello(s, po::PIASTRA_TELEGRAFO, 90);
    targhetta(s, po::TARGA_TELEGRAFO);
    const Rettangolo a = po::campana(po::CAMPANE - 1), b = po::campana(0);
    pezzo(s, f(a.x - 6), f(a.y - 6), f(a.w + 12), f(b.y + b.h - a.y + 12), 4, -1.5f, 1.5f, VERDINO);
    // la scala dei giri veri: un nastro bianco di taglio, una tacca per campana, il verde avanti e il rosso indietro
    const Rettangolo& r = po::RISPOSTA;
    pezzo(s, f(r.x - 4), f(r.y - 4), f(r.w + 8), f(r.h + 8), 4, 3.0f, 2.0f, CORNICE_NERA, true);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1, -4.0f, 1.8f, SMALTO_BIANCO);
    const int zero = static_cast<int>(po::y_risposta(po::STOP));
    for (int y = r.y + 3; y < r.y + r.h - 3; ++y) for (int x = r.x + r.w - 4; x < r.x + r.w - 1; ++x) s.at(x, y).col = y < zero ? rgb(70, 150, 84) : ROSSO_SCALA;
    for (int c = 0; c < po::CAMPANE; ++c)
        for (int q = 0; q < (c < po::CAMPANE - 1 ? 5 : 1); ++q) {
            const int y = static_cast<int>(po::y_risposta(c)) - q * po::CAMPANA_PASSO / 5;
            for (int x = r.x + r.w - (q ? 8 : 13); x < r.x + r.w - 1; ++x) s.at(x, y).col = mix(s.at(x, y).col, INCHIOSTRO, q ? 0.6f : 1.0f);
        }
    for (const Rettangolo& d : po::CIFRE_MACCHINA) lampade_a_cifre(s, d, po::CIFRA_L, l.comuni);
}

// ------------------------------------------------------------------------------------------------- i due canali
void contatore(Scena& s, int k, const Stato& st) {   // i rulli dietro la loro finestra, la manopola accanto
    const po::Contatore& c = po::CONTATORE[z(k)];
    const Rettangolo a = po::rullo(k, 0), b = po::rullo(k, c.rulli - 1);
    pezzo(s, f(a.x - 5), f(a.y - 4), f(b.x + b.w - a.x + 10), f(a.h + 8), 3, 2.5f, 2.0f, CORNICE_NERA, true);
    pezzo(s, f(a.x - 2), f(a.y - 1), f(b.x + b.w - a.x + 4), f(a.h + 2), 1.5f, -4.0f, 1.5f, {rgb(8, 8, 8), 0.2f, 0});
    for (int j = 0; j < c.rulli; ++j) {
        const Rettangolo t = po::rullo(k, j);
        for (int y = t.y; y < t.y + t.h; ++y)
            for (int x = t.x; x < t.x + t.w; ++x) {
                const float v = (f(y - t.y) + 0.5f) / f(t.h) * 2 - 1;
                Punto& q = s.at(x, y);
                q = {}; q.a_mano = true; q.nx = x == t.x ? -0.4f : x == t.x + t.w - 1 ? 0.4f : 0; q.ny = v * 0.85f; q.nz = std::sqrt(1 - v * v * 0.72f);
                q.col = rgb(30, 30, 32); q.lucido = 0.12f; q.grana = 0.02f; q.z = 0;
            }
    }
    const float cx = f(c.manopola), cy = f(po::MANOPOLE_Y);
    disco(s, cx, cy, po::MANOPOLA_R + 3.5f, 1.0f, 1.0f, SMALTO_BIANCO);
    for (int g = 0; g < 360; g += 30) tacca(s, cx, cy, f(g), po::MANOPOLA_R + 0.5f, po::MANOPOLA_R + 3.0f, INCHIOSTRO, g % 90 ? 0.5f : 1.0f);
    manopola_continua(s, cx, cy, po::MANOPOLA_R - 1.0f, f(st.giro) / f(po::GIRI_MANOPOLA));
}
void canali(Scena& s, const Stato& st, Luci& l) {
    for (int k = 0; k < 2; ++k) {
        pannello(s, po::CANALE[z(k)], 100 + k * 10);
        const Rettangolo a = po::modo(k, 0), b = po::modo(k, po::MODI - 1);
        pezzo(s, f(a.x - 6), f(a.y - 6), f(b.x + b.w - a.x + 12), f(a.h + 12), 4, -1.5f, 1.5f, VERDINO);
    }
    // la rotta: la rosa la disegna il gioco, che gira sotto la linea di fede
    bianco(s, po::ROTTA_X, po::QUADRANTI_Y, po::QUADRANTE_R);
    velo(s, po::ROTTA_X, po::QUADRANTI_Y, po::QUADRANTE_R);
    for (int j = 0; j < 8; ++j)
        for (int i = -7 + j; i <= 7 - j; ++i) { Punto& q = s.at(po::ROTTA_X + i, po::QUADRANTI_Y - po::QUADRANTE_R - 5 + j); q.col = LACCA_ROSSA.col; q.lucido = 0.6f; q.z += 1.5f; }
    l.tappe.resize(po::TAPPE);
    pezzo(s, f(po::tappa(0).x), f(po::tappa(0).y - 3), f(po::tappa(0).w), f(po::TAPPE * 16 + 3), 3, -1.5f, 1.5f, VERDINO);
    for (int k = 0; k < po::TAPPE; ++k) { const Rettangolo r = po::tappa(k); spia_tonda(s, f(r.x + 9), f(r.y) + f(r.h) / 2, 4.0f, VERDE, st.spie, l.tappe[z(k)]); }
    // la profondita': in metri, rossa oltre la quota di collaudo
    const float CX = po::QUOTA_X, CY = po::QUADRANTI_Y, R = po::QUADRANTE_R;
    bianco(s, po::QUOTA_X, po::QUADRANTI_Y, po::QUADRANTE_R);
    for (int m = 0; m <= 600; m += 10) {
        const float g = static_cast<float>(po::angolo_quota(m));
        tacca(s, CX, CY, g, R - (m % 100 == 0 ? 12.0f : m % 50 == 0 ? 9.0f : 5.5f), R - 2.0f, m >= 400 ? ROSSO_SCALA : INCHIOSTRO, m % 50 ? 0.5f : 1.0f);
        if (m % 100 == 0) numero(s, CX, CY, g, R - 13.0f, std::to_string(m), m >= 400 ? ROSSO_SCALA : INCHIOSTRO, 1.0f, scritte);
    }
    velo(s, CX, CY, R);
    // il rateo: uno strumento di taglio
    const Rettangolo& r = po::RATEO;
    pezzo(s, f(r.x - 5), f(r.y - 5), f(r.w + 10), f(r.h + 10), 5, 3.0f, 2.0f, CORNICE_NERA, true);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1, -4.0f, 1.8f, SMALTO_BIANCO);
    for (int v = -120; v <= 120; v += 10) {
        const int y = r.y + r.h / 2 + static_cast<int>(std::lround(f(v) / 120.0f * (f(r.h) / 2 - 7)));
        for (int i = 0; i < (v % 60 == 0 ? 8 : v % 30 == 0 ? 6 : 3); ++i) s.at(r.x + r.w - 2 - i, y).col = INCHIOSTRO;
        if (v % 60 == 0) stampa(s, *piccole, r.x + 2, y + (v == 0 ? -2 : v < 0 ? 3 : -8), std::to_string(std::abs(v)), INCHIOSTRO, 1.0f);
    }
    lampade_a_cifre(s, po::CIFRE_VIRATA, po::CIFRA_L, l.comuni);
}

// ------------------------------------------------------------------------------------------------- la leva, i timoni, i pendoli
void indicatore(Scena& s, int k) {
    const int cx = po::INDICATORE_X[z(k)], cy = po::INDICATORE_Y[z(k)], r = po::INDICATORE_R[z(k)], fondo = po::INDICATORE_GRADI[z(k)];
    bianco(s, cx, cy, r, 5.0f);
    const bool timone = k == 1;
    for (int v = -fondo; v <= fondo; v += 5) {
        const float g = f(v) * 120.0f / f(fondo) + (timone ? 0.0f : 90.0f);
        tacca(s, f(cx), f(cy), g, f(r) - (v % 10 == 0 || !timone ? 6.0f : 4.0f), f(r) - 1.5f, timone && v < 0 ? ROSSO_SCALA : timone && v > 0 ? VERDE_MARE : INCHIOSTRO, v % 10 ? 0.7f : 1.0f);
        if (v % 10 == 0 && (timone || v % 20 == 0)) numero(s, f(cx), f(cy), g, f(r) - 6.5f, std::to_string(std::abs(v)), INCHIOSTRO, 1.0f);
    }
    velo(s, f(cx), f(cy), f(r));
}
void pendolo(Scena& s, int k) {   // un settore bianco appeso al perno, la scala in basso
    const float cx = f(po::PENDOLO[z(k)].x), cy = f(po::PENDOLO[z(k)].y), R = po::PENDOLO_R;
    pezzo(s, cx - 45, cy - 9, 90, 51, 6, 3.5f, 2.5f, CORNICE_NERA, true);
    pezzo(s, cx - 41, cy - 5, 82, 43, 4, -4.0f, 1.8f, SMALTO_BIANCO);
    for (int v = -30; v <= 30; v += 5) {
        const float g = 180.0f - f(v) * static_cast<float>(po::PENDOLO_APRE / po::PENDOLO_GRADI);
        tacca(s, cx, cy, g, R - (v % 10 ? 5.0f : 8.0f), R - 2.0f, std::abs(v) > 15 ? ROSSO_SCALA : INCHIOSTRO, v % 10 ? 0.6f : 1.0f);
        if (v % 15 == 0) numero(s, cx, cy, g, R - 8.5f, std::to_string(std::abs(v)), std::abs(v) > 15 ? ROSSO_SCALA : INCHIOSTRO, 1.0f);
    }
}
void leva(Scena& s, const Stato& st) {
    constexpr float CX = po::LEVA_X, CY = po::LEVA_Y;
    const float dx = f(st.leva_x - po::LEVE_X / 2) / f(po::LEVE_X / 2), dy = f(st.leva_y - po::LEVE_Y / 2) / f(po::LEVE_Y / 2);
    ombra(s, CX - 78, CY - 70, 156, 138, 12, 2, 3, 4, 0.35f);
    pezzo(s, CX - 78, CY - 70, 156, 138, 12, 4.0f, 3.0f, CORNICE_NERA, true);
    pezzo(s, CX - 72, CY - 64, 144, 126, 8, -2.0f, 2.0f, {rgb(44, 46, 46), 0.22f, 0.05f});
    viti(s, {po::LEVA_X - 78, po::LEVA_Y - 70, 156, 138}, 9, 170, 2.2f);
    disco(s, CX, CY, 56, 2.0f, 1.5f, SMALTO_BIANCO);                       // l'anello smaltato con le tacche
    for (int g = 0; g < 360; g += 15) tacca(s, CX, CY, f(g), g % 90 ? 50.5f : 48.5f, 54.0f, g % 90 ? INCHIOSTRO : ROSSO_SCALA, g % 45 ? 0.5f : 1.0f);
    disco(s, CX, CY, 47, -2.0f, 2.0f, NERO_OPACO);
    // il soffietto di gomma: anelli che si stringono verso il manico, tirati dalla sua parte
    const float mx = dx * 27.0f, my = dy * 24.0f;
    constexpr int ANELLI = 7;
    for (int k = 0; k < ANELLI; ++k) {
        const float u = f(k) / f(ANELLI - 1), r = 45.0f - 29.0f * u, a = u * u * 0.62f;
        disco(s, CX + mx * a, CY + my * a, r, 4.0f, 3.2f, SOFFIETTO, true);
        disco(s, CX + mx * a, CY + my * a, r - 3.6f, -1.6f, 1.2f, {SOFFIETTO.col * 0.55f, 0.1f, 0.02f});
    }
    // il gambo d'acciaio, poi il manico di bachelite bruna visto dall'alto col pulsante rosso
    const float bx = CX + mx * 0.62f, by = CY + my * 0.62f, tx = CX + mx, ty = CY + my;
    for (float q = 0; q <= 1; q += 0.05f) disco(s, bx + (tx - bx) * q, by + (ty - by) * q, 6.0f, 0.55f, 2.5f, ACCIAIO, true);
    ombra(s, tx - 18, ty - 18, 36, 36, 18, 4 + dx * 3, 6 + dy * 3, 5, 0.55f);
    for (int y = static_cast<int>(ty) - 20; y <= static_cast<int>(ty) + 20; ++y)
        for (int x = static_cast<int>(tx) - 20; x <= static_cast<int>(tx) + 20; ++x) {
            const float px = f(x) + 0.5f - tx, py = f(y) + 0.5f - ty, d = std::hypot(px, py), ang = std::atan2(py, px);
            const float R = 17.0f + 0.9f * std::cos(ang * 8.0f);          // otto scanalature per le dita
            if (d > R || !Scena::dentro(x, y)) continue;
            const float u = d / R;
            Punto& q = s.at(x, y);
            q = {}; q.a_mano = true; q.nx = px / R * 0.85f; q.ny = py / R * 0.85f; q.nz = std::sqrt(std::max(0.05f, 1 - u * u * 0.75f)); q.z = 34.0f + 8.0f * std::sqrt(1 - u * u * 0.9f);
            q.col = BACHELITE_BRUNA * (u > 0.72f && std::cos(ang * 8.0f) < -0.5f ? 0.7f : 1.25f); q.lucido = 0.65f; q.grana = 0.03f;
        }
    disco(s, tx, ty, 7.0f, -1.5f, 1.0f, NERO_OPACO);
    for (int y = static_cast<int>(ty) - 7; y <= static_cast<int>(ty) + 7; ++y)
        for (int x = static_cast<int>(tx) - 7; x <= static_cast<int>(tx) + 7; ++x) {
            const float px = f(x) + 0.5f - tx, py = f(y) + 0.5f - ty, d = std::hypot(px, py) / 5.6f;
            if (d > 1) continue;
            Punto& q = s.at(x, y);
            q.a_mano = true; q.nx = px / 5.6f * 0.6f; q.ny = py / 5.6f * 0.6f; q.nz = 0.8f; q.col = LACCA_ROSSA.col * 1.3f; q.lucido = 0.6f; q.z += 3;
        }
}
void governo(Scena& s) {
    pannello(s, po::PIASTRA_LEVA, 140);
    for (int k = 0; k < 3; ++k) indicatore(s, k);
    for (int k = 0; k < 2; ++k) pendolo(s, k);
}

// ------------------------------------------------------------------------------------------------- a destra
void schermo(Scena& s, Luci& l) {
    const Rettangolo &m = po::MOBILE, &q = po::SCHERMO;
    ombra(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 2, 3, 3, 0.35f);
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 5.0f, 3.5f, CORNICE_NERA, true);
    pezzo(s, f(q.x - 4), f(q.y - 4), f(q.w + 8), f(q.h + 8), 7, -6.0f, 4.0f, {rgb(10, 12, 12), 0.4f, 0});
    for (int y = q.y; y < q.y + q.h; ++y)
        for (int x = q.x; x < q.x + q.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = (f(x) + 0.5f - f(q.x)) / f(q.w) * 2 - 1; p.ny = (f(y) + 0.5f - f(q.y)) / f(q.h) * 2 - 1;
        }
    viti(s, m, 5, 60, 1.9f);
    gemma(s, f(m.x + m.w - 20), f(m.y + m.h) - 9.5f, 2.2f, VERDE, true, l.comuni);
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 4, 34, C3{0.012f, 0.070f, 0.058f}, 2.4f, 24});
}
// L'Alfa di fianco, la prua a sinistra: la goccia, la vela bassa raccordata, la croce dei timoni, l'elica
float mezzo_scafo(float u) {   // u da 0 a prua a 1 a poppa
    if (u < 0.16f) return std::sqrt(std::max(0.0f, 1 - std::pow(1 - u / 0.16f, 2.0f)));
    return u < 0.58f ? 1.0f : std::max(0.10f, 1 - std::pow((u - 0.58f) / 0.42f, 1.7f));
}
void sinottico(Scena& s) {
    constexpr float M = po::SCAFO_MEZZO, CY = po::SCAFO_Y;
    const C3 titanio = rgb(166, 172, 168);
    const auto dipingi = [&](int x, int y, C3 c, float su) { if (!Scena::dentro(x, y)) return; Punto& q = s.at(x, y); q.col = c; q.lucido = 0.45f; q.grana = 0.02f; q.z += su; };
    for (int i = 0; i < po::SCAFO_L; ++i) {
        const float u = (f(i) + 0.5f) / f(po::SCAFO_L), h = mezzo_scafo(u) * M;
        for (int y = static_cast<int>(-M) - 1; y <= static_cast<int>(M) + 1; ++y)
            if (std::fabs(f(y) + 0.5f) < h) dipingi(po::SCAFO_X + i, po::SCAFO_Y + y, titanio * (1.05f - 0.25f * f(y) / M), 2.2f * std::sqrt(1 - std::pow((f(y) + 0.5f) / h, 2.0f)));
        const float v = (u - 0.30f) / 0.30f;                                 // la vela lunga, raccordata da tutte e due le parti
        const float vela = v > 0 && v < 1 ? 7.0f * std::pow(std::sin(v * 3.14159f), 0.55f) : 0;
        for (int y = 0; y < static_cast<int>(vela); ++y) dipingi(po::SCAFO_X + i, static_cast<int>(CY - M) - y, titanio * 0.9f, 1.2f);
        if (u > 0.86f && u < 0.93f) for (int y = 3; y < 13; ++y) for (const int d : {-1, 1}) dipingi(po::SCAFO_X + i, po::SCAFO_Y + d * y, titanio * 0.75f, 1.0f);
    }
    for (int y = -7; y <= 7; ++y) dipingi(po::SCAFO_X + po::SCAFO_L, po::SCAFO_Y + y, OTTONE.col, 1.0f), dipingi(po::SCAFO_X + po::SCAFO_L + 1, po::SCAFO_Y + y, OTTONE.col * 0.7f, 1.0f);
    const auto finestra = [&](const Rettangolo& r) { pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1.0f, -3.0f, 1.2f, {rgb(12, 15, 19), 0.5f, 0.0f}); };
    for (const auto& r : po::FINESTRA_ZAVORRA) finestra(r);
    for (int k = 0; k < po::LOCALI; ++k) finestra(po::locale(k));
    // le tubazioni dipinte: l'aria azzurra sopra, l'acqua d'assetto verde sotto
    for (int x = po::SCAFO_X + 12; x < po::SCAFO_X + 220; ++x) for (int j = 0; j < 2; ++j) s.at(x, 316 + j).col = VERDE_MARE;
    for (int x = po::SCAFO_X + 12; x < po::SCAFO_X + 220; ++x) if (x < po::SCAFO_X + 68 || x > po::SCAFO_X + 146) for (int j = 0; j < 2; ++j) s.at(x, 279 + j).col = AZZURRO_ARIA;
    for (const int x : {po::SCAFO_X + 12, po::SCAFO_X + 219}) { for (int y = 279; y < 290; ++y) s.at(x, y).col = AZZURRO_ARIA; for (int y = 308; y < 318; ++y) s.at(x, y).col = VERDE_MARE; }
}
void soffio(Scena& s, const Stato& st, Luci& l) {   // il tasto rosso; il coperchio di lamiera laccata, chiuso o alzato
    const Rettangolo& r = po::SOFFIO;
    pezzo(s, f(r.x - 3), f(r.y - 3), f(r.w + 6), f(r.h + 6), 4, 2.0f, 1.6f, CORNICE_NERA);
    for (int y = r.y; y < r.y + r.h; ++y) for (int x = r.x; x < r.x + r.w; ++x) if (sd(f(x) + 0.5f, f(y) + 0.5f, f(r.x), f(r.y), f(r.w), f(r.h), 3) < 0) s.at(x, y).col = (x + y) / 5 % 2 ? rgb(226, 178, 40) : rgb(26, 26, 26);
    const float cx = f(r.x) + f(r.w) / 2, cy = f(r.y) + f(r.h) / 2;
    if (st.coperchio || st.soffio) {
        pezzo(s, f(r.x + 3), f(r.y - 1), f(r.w - 6), 6, 1.5f, 9.0f, 1.5f, LACCA_ROSSA);     // il coperchio, alzato, di taglio
        disco(s, cx, cy + 3, 14.5f, -2.0f, 1.4f, NERO_OPACO);
        disco(s, cx, cy + 3, 12.5f, 6.0f, 4.0f, {st.soffio ? ROSSA * 0.7f : rgb(170, 26, 20), 0.5f, 0.01f}, true);
        if (st.soffio) {
            for (int y = -13; y <= 13; ++y) for (int x = -13; x <= 13; ++x) if (const float d = std::hypot(f(x), f(y)) / 12.5f; d < 1) s.at(static_cast<int>(cx) + x, static_cast<int>(cy) + 3 + y).emette = ROSSA * (0.7f - 0.35f * d);
            l.soffio.push_back({cx, cy + 3, 9, ROSSA, 0.6f, 26});
        }
        return;
    }
    pezzo(s, f(r.x + 3), f(r.y + 2), f(r.w - 6), f(r.h - 5), 4, 9.0f, 4.0f, LACCA_ROSSA, true);
    pezzo(s, f(r.x + 9), f(r.y + 27), f(r.w - 18), 5, 2, 2.5f, 1.5f, {LACCA_ROSSA.col * 0.7f, 0.4f, 0.02f});   // il labbro da alzare col dito
    for (const float x : {f(r.x) + 6.0f, f(r.x + r.w) - 6.0f}) disco(s, x, f(r.y) + 3.5f, 2.2f, 2.0f, 1.2f, ACCIAIO, true);
}
void poks(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_POKS, 150);
    targhetta(s, po::TARGA_POKS);
    lampade_a_cifre(s, po::CIFRE_IMBARCATA, po::CIFRA_L, l.comuni);
    lampade_a_cifre(s, po::CIFRE_ASSETTO, po::CIFRA_L, l.comuni);
    const Rettangolo& a = po::SCALA_ASSETTO;
    pezzo(s, f(a.x - 3), f(a.y - 3), f(a.w + 6), f(a.h + 6), 3, 2.5f, 1.8f, CORNICE_NERA, true);
    pezzo(s, f(a.x), f(a.y), f(a.w), f(a.h), 1, -3.5f, 1.5f, SMALTO_BIANCO);
    for (int v = -15; v <= 15; ++v) {
        const int x = static_cast<int>(std::floor(f(a.x) + f(a.w) / 2 + f(v) * (f(a.w) / 2 - 7.0f) / 15.0f));
        for (int y = 0; y < (v % 5 == 0 ? 6 : 3); ++y) s.at(x, a.y + a.h - 2 - y).col = v ? INCHIOSTRO : ROSSO_SCALA;
        if (v % 5 == 0 && v % 10) stampa_c(s, *piccole, x + 1, a.y + 6, std::to_string(std::abs(v)), INCHIOSTRO, 1.0f);
    }
    constexpr float MX = po::MANOMETRO_X, MY = po::MANOMETRO_Y, MR = po::MANOMETRO_R;
    bianco(s, po::MANOMETRO_X, po::MANOMETRO_Y, po::MANOMETRO_R, 4.0f);
    for (int b = 0; b <= 350; b += 50) tacca(s, MX, MY, -135.0f + f(b) / 350.0f * 270.0f, MR - (b % 100 ? 4.0f : 6.0f), MR - 1.5f, b < 100 ? ROSSO_SCALA : INCHIOSTRO, 1.0f);
    soffio(s, st, l);
    sinottico(s);
    l.aperture.resize(po::APERTURE), l.avvisi.resize(po::AVVISI);
    for (int k = 0; k < po::APERTURE; ++k) { const Rettangolo r = po::apertura(k); spia_tonda(s, f(r.x + 6), f(r.y) + f(r.h) / 2, 3.6f, st.aperte ? ROSSA : VERDE, true, l.aperture[z(k)]); }
    for (int k = 0; k < po::AVVISI; ++k) targa_luce(s, po::avviso(k), ROSSA, st.aperte, l.avvisi[z(k)], 0.40f);
}
void tastiera(Scena& s, const Stato& st, Luci& l) {
    l.campane.resize(po::CAMPANE), l.modi.resize(2 * po::MODI);
    for (int c = 0; c < po::CAMPANE; ++c) tasto_plexi(s, po::campana(c), c < po::STOP ? Plexi::rosso : c == po::STOP ? Plexi::nero : Plexi::bianco, st.campane, st.premuti, l.campane[z(c)]);
    for (int a = 0; a < 2; ++a) for (int m = 0; m < po::MODI; ++m) tasto_plexi(s, po::modo(a, m), Plexi::bianco, st.modi, st.premuti, l.modi[z(a * po::MODI + m)]);
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) tasto_plexi(s, po::tasto(k), k == 18 ? Plexi::rosso : k >= 3 && k <= 7 ? Plexi::nero : k == 15 || k == 19 ? Plexi::nero : Plexi::bianco, st.tasti, st.premuti, l.tasti[z(k)]);
}

struct Disegno { Scena s; Luci l; };
Disegno costruisci(const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    velocita(d.s);
    telegrafo(d.s, d.l);
    canali(d.s, st, d.l);
    schermo(d.s, d.l);
    poks(d.s, st, d.l);
    governo(d.s);
    usura(d.s, 0, 0, W, 34, 0.4f, 21);
    usura(d.s, 0, 34, W, 511, 0.45f, 22, {0, 0, 0, 0});
    leva(d.s, st);   // la gomma, i cappucci e i rulli non si graffiano
    tastiera(d.s, st, d.l);
    for (int k = 0; k < po::ORDINI; ++k) contatore(d.s, k, st);
    striscia(d.s);
    return d;
}

}  // namespace

int main(int argc, char** argv) {
    const bool prova = argc > 2 && !std::strcmp(argv[1], "--prova");
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", file = std::string(argv[argc - 1]) + "/manovra_alfa.con";
    const Font sette = Font::carica(FO + "incisione688_7.fnt"), cinque = Font::carica(FO + "incisione960_5.fnt");
    scritte = &sette;
    piccole = &cinque;
    std::vector<Ritaglio> v;
    const auto n = [](int k) { return std::to_string(k); };
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue) { v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, LUCE), {}}); };
    // le lampade verdi delle aperture sono accese quando tutto e' chiuso: stanno nello sfondo
    const auto verdi = [](const Disegno& d) { std::vector<const std::vector<Lampada>*> q; for (const auto& x : d.l.aperture) q.push_back(&x); return q; };
    {
        const Disegno d = costruisci({});
        aggiungi("sfondo", d, {0, 0, W, H}, verdi(d));
    }
    if (!prova) {
        for (const auto& [nome, luce, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
            Stato x;
            x.tasti = x.campane = x.modi = luce, x.premuti = premuti;
            const Disegno d = costruisci(x);
            for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + "_" + nome, d, largo_di(po::tasto(k), po::MARGINE_TASTO), {&d.l.tasti[z(k)]});
            if (luce == 1) for (int c = 0; c < po::CAMPANE; ++c) aggiungi("campana" + n(c), d, largo_di(po::campana(c), po::MARGINE_TASTO), {&d.l.campane[z(c)]});
            if (luce == 1) for (int a = 0; a < 2; ++a) for (int m = 0; m < po::MODI; ++m) aggiungi("modo" + n(a) + "_" + n(m), d, largo_di(po::modo(a, m), po::MARGINE_TASTO), {&d.l.modi[z(a * po::MODI + m)]});
        }
        {
            Stato x;
            x.spie = x.aperte = x.coperchio = true;
            const Disegno d = costruisci(x);
            for (int k = 0; k < po::SPIE; ++k) {   // tonde: il chiarore finisce con la ghiera, non in un quadrato
                aggiungi("spia" + n(k), d, {po::spia(k).x + 1, po::spia(k).y + 2, 16, 16}, {&d.l.spie[z(k)]});
                for (int q = 0; q < 256; ++q) v.back().pieno.push_back(std::hypot(f(q % 16) - 7.5f, f(q / 16) - 7.5f) < 7.4f);
            }
            for (int k = 0; k < po::TAPPE; ++k) aggiungi("tappa" + n(k), d, {po::tappa(k).x + 3, po::tappa(k).y, 13, 13}, {&d.l.tappe[z(k)]});
            for (int k = 0; k < po::APERTURE; ++k) aggiungi("aperta" + n(k), d, {po::apertura(k).x, po::apertura(k).y, 12, 12}, {&d.l.aperture[z(k)]});
            for (int k = 0; k < po::AVVISI; ++k) aggiungi("avviso" + n(k), d, largo_di(po::avviso(k), 2), {&d.l.avvisi[z(k)]});
            aggiungi("coperchio", d, largo_di(po::SOFFIO, 4), {});
            x.soffio = true;
            const Disegno e = costruisci(x);
            aggiungi("soffio", e, largo_di(po::SOFFIO, 4), {&e.l.soffio});
        }
        for (int g = 0; g < po::GIRI_MANOPOLA; ++g) {
            Stato x;
            x.giro = g;
            const Disegno d = costruisci(x);
            for (int k = 0; k < po::ORDINI; ++k) aggiungi("manopola" + n(k) + "_" + n(g), d, po::manopola(k), {});
        }
        for (int j = 0; j < po::LEVE_Y; ++j)
            for (int i = 0; i < po::LEVE_X; ++i) {
                Stato x;
                x.leva_x = i, x.leva_y = j;
                aggiungi("leva_" + n(i) + "_" + n(j), costruisci(x), po::LEVA, {});
            }
    }
    scrivi(file, v, 256 - po::N_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
    return 0;
}
