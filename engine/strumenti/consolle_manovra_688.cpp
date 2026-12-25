// Lo sfondo della postazione Manovra del 688 a 960x540 (roadmap 40): il quadro delle casse, il pannello di governo coi suoi
// quadranti, le due colonne a cloche, il telegrafo e i tasti, senza scritte (le mette il gioco, nella sua lingua) e coi
// pezzi che cambiano: le cloche che girano e si spingono, le leve del soffiaggio, le aperture dello scafo, gli avvisi, la
// leva del telegrafo, le manopole, i tasti. Due file: la luce bianca di giorno e quella rossa di notte.
// Uso: consolle_manovra_688 <cartella di uscita>    (scrive manovra_688_giorno.con e manovra_688_notte.con)
//      consolle_manovra_688 --prova <cartella>      (solo gli sfondi a colori pieni, in PPM, per guardarli in fretta)
#include <cstdio>
#include <fstream>
#include <functional>
#include <thread>
#include <tuple>

#include "consolle_scrivi.hpp"
#include "manovra_larga_posti.hpp"
#include "pezzi_consolle.hpp"
#include "rilievo.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_manovra;

namespace {

struct Stato {
    int tasti = 0;                 // la luce di tutti i tasti (0, 1 ciano, 2 ambra)
    bool premuti = false, spie = false, soffio = false, aperto = false;   // spie: tutte le luci accese; aperto: tutte le aperture
    int timone = po::GIRI_TIMONE / 2, spinta = po::SPINTE / 2, campana = po::STOP, luce = -1, giro = 0;   // campana: dove sta la leva; luce: la campana accesa
};
struct Luci {
    std::vector<Lampada> comuni, scafo;
    std::vector<std::vector<Lampada>> tasti, spie, aperture, avvisi, campane, sfoghi;
};
// ------------------------------------------------------------------------------------------------- il banco
void banco(Scena& s) {
    for (auto& q : s.p) { q.col = LAMIERA.col; q.lucido = LAMIERA.lucido; q.grana = LAMIERA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, LAMIERA_CHIARA);   // l'architrave coi display
}
void architrave(Scena& s, const Stato& st, Luci& l) {
    targa(s, *scritte, po::TARGA_SISTEMA.x, po::TARGA_SISTEMA.y, po::TARGA_SISTEMA.w, "", po::TARGA_SISTEMA.h);
    l.spie.resize(po::SPIE);
    static const C3 ACCESE[po::SPIE] = {rgb(96, 232, 150), rgb(96, 232, 150), rgb(255, 168, 52)}, SPENTE[po::SPIE] = {rgb(44, 62, 54), rgb(44, 62, 54), rgb(70, 58, 42)};
    for (int k = 0; k < po::SPIE; ++k) {
        const Rettangolo r = po::spia(k);
        const auto x = f(r.x);
        pezzo(s, x, 7, 52, 19, 2.5f, -2.0f, 1.2f, NERO_OPACO);
        const C3 c = ACCESE[k];
        pezzo(s, x + 2, 9, 48, 15, 1.5f, 3.0f, 1.5f, {st.spie ? c * 0.6f : SPENTE[k], 0.5f, 0.02f});
        if (!st.spie) continue;
        for (int y = 10; y < 23; ++y) for (int i = r.x + 3; i < r.x + 49; ++i) s.at(i, y).emette = c * (0.55f - 0.02f * std::fabs(f(y) - 16.0f));
        l.spie[static_cast<std::size_t>(k)].push_back({x + 26, 16, 8, c, 0.6f, 24});
    }
    for (const auto& r : po::DISPLAY) {
        pezzo(s, f(r.x), 7, f(r.w), 19, 2, -3.0f, 1.8f, CIFRE);
        l.comuni.push_back({f(r.x) + f(r.w) / 2, 16, 8, rgb(255, 50, 36), 0.35f, 20});
    }
    gemma(s, po::GEMMA_ACCESO_X, po::GEMME_Y, 5, rgb(80, 240, 130), true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 8, static_cast<int>(x) + 3, 2.6f); vite(s, x, 25, static_cast<int>(x) + 9, 2.6f); }
}

// ------------------------------------------------------------------------------------------------- il quadro delle casse
void leva(Scena& s, int quale, bool giu) {   // la leva del soffiaggio: su, col fermo; giu', l'aria va alle casse
    const Rettangolo& r = po::LEVA[static_cast<std::size_t>(quale)];
    for (int y = r.y; y < r.y + r.h; ++y)   // le strisce gialle e nere di MIL-M-18012: comando d'emergenza
        for (int x = r.x; x < r.x + r.w; ++x) {
            if (sd(f(x) + 0.5f, f(y) + 0.5f, f(r.x), f(r.y), f(r.w), f(r.h), 3) > 0) continue;
            Punto& q = s.at(x, y);
            q.col = ((x + y) / 7) % 2 ? rgb(226, 170, 28) : rgb(22, 22, 24); q.lucido = 0.22f; q.grana = 0.04f;
        }
    const float cx = f(r.x) + f(r.w) / 2, y0 = f(r.y) + 6, h = f(r.h) - 12;
    pezzo(s, f(r.x + 7), y0, f(r.w - 14), h, 4, 1.6f, 1.6f, LAMIERA_CHIARA);
    pezzo(s, cx - 4, y0 + 8, 8, h - 16, 4, -4.0f, 1.6f, NERO_OPACO);   // la feritoia
    const float yp = y0 + h / 2, verso = giu ? 1.0f : -1.0f, yk = yp + verso * (h / 2 - 14);
    disco(s, cx, yp, 7.5f, 2.6f, 1.8f, ACCIAIO, true);
    for (float q = 0; q <= 1; q += 0.02f) {   // l'asta, che sale verso chi guarda
        const float y = yp + (yk - yp) * q;
        for (int x = static_cast<int>(cx - 3); x <= static_cast<int>(cx + 2); ++x) {
            Punto& p = s.at(x, static_cast<int>(y));
            const float u = (f(x) + 0.5f - cx) / 3.2f;
            p.a_mano = true; p.nx = u * 0.85f; p.ny = 0; p.nz = std::sqrt(std::max(0.05f, 1 - u * u)); p.z = 7 + 5 * q; p.col = ACCIAIO.col; p.lucido = 0.8f;
        }
    }
    ombra(s, cx - 15, yk - 7, 30, 14, 7, 4, 6, 4, 0.55f);
    // l'impugnatura di traverso, rossa, zigrinata
    for (int y = static_cast<int>(yk - 7); y <= static_cast<int>(yk + 7); ++y)
        for (int x = static_cast<int>(cx - 15); x <= static_cast<int>(cx + 15); ++x) {
            const float dx = std::max(std::fabs(f(x) + 0.5f - cx) - 8.5f, 0.0f), dy = f(y) + 0.5f - yk, d = std::hypot(dx, dy);
            if (d > 6.4f) continue;
            Punto& p = s.at(x, y);
            p = {};
            p.a_mano = true; p.nx = (f(x) + 0.5f > cx ? dx : -dx) / 6.6f; p.ny = dy / 6.6f; p.nz = std::sqrt(std::max(0.05f, 1 - (d / 6.6f) * (d / 6.6f)));
            p.z = 12 + 5 * p.nz; p.col = rgb(178, 28, 24); p.lucido = 0.5f; p.grana = 0.03f;
            if (dx <= 0 && static_cast<int>(std::fabs(f(x) - cx)) % 3 == 0) p.col = p.col * 0.62f;
        }
    if (!giu) {   // la spina di sicurezza con l'anello d'ottone
        disco(s, cx + 9, yp + 2, 3.8f, 1.2f, 1.2f, OTTONE, true);
        disco(s, cx + 9, yp + 2, 1.8f, -1.6f, 0.8f, NERO_OPACO);
        riga(s, cx + 8, yp - 1, cx - 7, yp - 5, rgb(206, 176, 104), 1.0f);
    }
}
void soffiaggio(Scena& s, const Stato& st) {
    piastra(s, po::PIASTRA_SOFFIO, 40);
    targa(s, *scritte, po::TARGA_SOFFIO.x, po::TARGA_SOFFIO.y, po::TARGA_SOFFIO.w, "", po::TARGA_SOFFIO.h);
    constexpr float CX = po::MANOMETRO_X, CY = po::MANOMETRO_Y, R = po::MANOMETRO_R;
    // i tubi dell'aria, dal manometro alle due valvole
    for (const float v : {-1.0f, 1.0f})
        for (int x = 0; x < 42; ++x)
            for (int j = -3; j <= 3; ++j) {
                Punto& q = s.at(static_cast<int>(CX + v * (R + 2 + f(x))), static_cast<int>(CY) + j);
                q.a_mano = true; q.nx = 0; q.ny = f(j) / 3.6f; q.nz = std::sqrt(1 - q.ny * q.ny); q.z = 4 + 2 * q.nz; q.col = rgb(196, 168, 96); q.lucido = 0.6f; q.grana = 0.03f;
                if (x > 14 && x < 21) { q.col = ACCIAIO.col; q.z += 1.5f; }   // il raccordo
            }
    quadrante(s, CX, CY, R, LATTE, 4.0f, ACCIAIO);
    const auto ang = [](float bar) { return -135.0f + bar / static_cast<float>(po::MANOMETRO_BAR) * 270.0f; };
    for (float b = 0; b <= 350; b += 2)   // la zona rossa: meno d'un terzo d'aria; la verde: piene
        if (b < 100 || (b >= 270 && b <= 320)) tacca(s, CX, CY, ang(b), R - 4, R - 2, b < 100 ? rgb(196, 36, 28) : rgb(38, 132, 66), 0.9f);
    for (int b = 0; b <= 350; b += 25) tacca(s, CX, CY, ang(f(b)), R - (b % 100 == 0 ? 8.0f : b % 50 == 0 ? 6.0f : 4.0f), R - 1.5f, INCHIOSTRO, b % 50 ? 0.6f : 1.0f);
    for (int b = 0; b <= 300; b += 100) numero(s, CX, CY, ang(f(b)), R - 8, std::to_string(b), INCHIOSTRO, 1.0f);
    velo(s, CX, CY, R);
    leva(s, 0, st.soffio);
    leva(s, 1, st.soffio);
}
// il mezzo diametro del battello a una x del pannello, frazione di SCAFO_MEZZO
float sagoma(float x) {
    const float u = (x - po::SCAFO_X) / po::SCAFO_L;   // 0 a prua
    if (u <= 0 || u >= 1) return 0;
    if (u < 0.10f) return std::sqrt(std::max(0.0f, 1 - std::pow(1 - u / 0.10f, 2.0f)));
    return u < 0.68f ? 1.0f : std::max(0.06f, 1 - std::pow((u - 0.68f) / 0.32f, 1.7f));
}
void sinottico(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& r = po::PIASTRA_SINOTTICO;
    piastra(s, r, 44);
    const C3 nero = rgb(26, 28, 32), scafo = rgb(172, 180, 178);
    const auto dentro_scafo = [&](float x, float y) { return std::fabs(y - po::SCAFO_Y) <= sagoma(x) * po::SCAFO_MEZZO; };
    const auto vela = [](float x, float y) { return x >= 74 + (po::SCAFO_Y - po::SCAFO_MEZZO - y) * 0.12f && x <= 92 && y < po::SCAFO_Y - 11 && y >= po::SCAFO_Y - 26; };
    const auto coda = [](float x, float y) { const float dy = std::fabs(y - po::SCAFO_Y); return x >= 236 + (dy - 6) * 0.30f && x <= 246 && dy <= 19; };
    const auto pieno = [&](float x, float y) { return dentro_scafo(x, y) || vela(x, y) || coda(x, y); };
    for (int y = po::SCAFO_Y - 28; y <= po::SCAFO_Y + 21; ++y)   // la sagoma chiara, serigrafata, col suo contorno
        for (int x = po::SCAFO_X - 2; x <= po::SCAFO_X + po::SCAFO_L + 4; ++x) {
            const float px = f(x) + 0.5f, py = f(y) + 0.5f;
            Punto& q = s.at(x, y);
            if (pieno(px, py)) {
                const bool orlo = !pieno(px - 1, py) || !pieno(px + 1, py) || !pieno(px, py - 1) || !pieno(px, py + 1);
                q.col = orlo ? nero : scafo * (1.06f - 0.016f * (py - f(po::SCAFO_Y))); q.lucido = 0.1f; q.grana = 0.02f;
            }
        }
    for (int k = -6; k <= 6; ++k) if (std::abs(k) > 1) punto_col(s, 253.5f, f(po::SCAFO_Y) + 0.5f + f(k), nero, 1.0f);   // l'elica
    riga(s, 250, f(po::SCAFO_Y) + 0.5f, 253, f(po::SCAFO_Y) + 0.5f, nero);
    riga(s, 64, f(po::SCAFO_Y - 21), 78, f(po::SCAFO_Y - 21), nero), riga(s, 64, f(po::SCAFO_Y - 20), 78, f(po::SCAFO_Y - 20), nero, 0.6f);   // i piani della vela
    // le paratie: la zavorra di prua, i siluri e la centrale, il reattore, le macchine, la zavorra di poppa
    for (const double x : {41.15, -2.85, -12.85, -39.85}) { const float px = f(po::x_scafo(x)) + 0.5f; riga(s, px, f(po::SCAFO_Y) - sagoma(px) * po::SCAFO_MEZZO, px, f(po::SCAFO_Y) + sagoma(px) * po::SCAFO_MEZZO, nero, 1.2f); }
    for (const auto& w : po::FINESTRA_ZAVORRA) vetrino(s, w);
    for (const auto& w : po::FINESTRA_SENTINA) vetrino(s, w);
    // le linee: l'aria (in alto), l'acqua d'assetto (in basso), coi simboli delle valvole e della pompa
    const float ya = 138.5f, yb = 205.5f;
    riga(s, 34, ya, 230, ya, nero, 1.0f), riga(s, 34, ya + 1, 230, ya + 1, nero, 0.35f);
    for (const float x : {34.0f, 230.0f}) riga(s, x, ya, x, 145, nero, 1.0f);
    riga(s, 48, yb, 214, yb, nero, 1.0f), riga(s, 48, yb + 1, 214, yb + 1, nero, 0.35f);
    for (const float x : {48.0f, 214.0f}) riga(s, x, yb, x, 188, nero, 1.0f);
    const auto valvola = [&](float x, float y) {
        for (int i = -5; i <= 5; ++i) for (float q = -std::fabs(f(i)) * 0.75f; q <= std::fabs(f(i)) * 0.75f; q += 0.5f) punto_col(s, x + f(i), y + q, nero, 1.0f);
        riga(s, x, y, x, y - 6, nero), riga(s, x - 3, y - 6, x + 3, y - 6, nero);
    };
    valvola(100, ya + 0.5f), valvola(168, ya + 0.5f), valvola(84, yb + 0.5f), valvola(186, yb + 0.5f);
    disco(s, 135, yb, 8, 1.0f, 1.0f, {rgb(206, 210, 204), 0.2f, 0.02f});   // la pompa d'assetto
    for (int g = 0; g < 360; g += 4) punto_col(s, 135 + std::sin(rad(f(g))) * 8, yb - std::cos(rad(f(g))) * 8, nero, 1.0f);
    for (int k = 0; k < 9; ++k) riga(s, 131 + f(k), yb - 4.5f + f(k) * 0.5f, 131 + f(k), yb + 4.5f - f(k) * 0.5f, nero, 0.9f);
    // gli sfoghi: due gemme sulle casse, verdi chiuse e rosse aperte
    l.sfoghi.resize(2);
    for (std::size_t k = 0; k < 2; ++k) {
        const Rettangolo& w = po::SFOGO[k];
        const bool ap = st.aperto;
        gemma(s, f(w.x) + 6, f(w.y) + 6, 3.6f, ap ? rgb(255, 60, 40) : rgb(60, 220, 110), true, l.sfoghi[k]);
        l.sfoghi[k].back().raggio = 9, l.sfoghi[k].back().forza = 0.35f;
    }
    display(s, po::DISPLAY_ASSETTO, l.comuni);
    display(s, po::DISPLAY_IMBARCATA, l.comuni);
    // la scala dell'assetto: lo zero in mezzo, leggero a sinistra e pesante a destra
    const Rettangolo& a = po::SCALA_ASSETTO;
    pezzo(s, f(a.x - 3), f(a.y - 2), f(a.w + 6), f(a.h + 4), 3, 2.0f, 1.6f, CORNICE, true);
    pezzo(s, f(a.x), f(a.y), f(a.w), f(a.h), 1, -4.0f, 1.8f, LATTE);
    for (int t = -15; t <= 15; ++t) {
        const float x = f(a.x) + f(a.w) / 2 + f(t) * (f(a.w) / 2 - 10) / 15;
        const int alta = t % 5 == 0 ? 7 : 4;
        for (int j = 0; j < alta; ++j) punto_col(s, x, f(a.y + 2 + j) + 0.5f, INCHIOSTRO, t % 5 ? 0.8f : 1.2f);
        if (t % 5 == 0) stampa(s, *piccole, static_cast<int>(x) - largo(*piccole, std::to_string(std::abs(t))) / 2, a.y + 12, std::to_string(std::abs(t)), INCHIOSTRO, 1.0f);
    }
    for (int j = 0; j < 3; ++j) for (int x = a.x + 2; x < a.x + a.w - 2; ++x) if (std::fabs(f(x) - f(a.x) - f(a.w) / 2) < 14) s.at(x, a.y + 1 + j / 2).col = rgb(52, 140, 74);
}
void aperture(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_APERTURE, 50);
    l.aperture.resize(po::APERTURE);
    for (int k = 0; k < po::APERTURE; ++k) {
        const Rettangolo r = po::apertura(k);
        pezzo(s, f(r.x - 1), f(r.y - 1), f(r.w + 2), f(r.h + 2), 2, -1.2f, 1.0f, NERO_OPACO);
        pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 2, 2.6f, 1.6f, {rgb(18, 22, 20), 0.6f, 0.0f});
        const C3 c = st.aperto ? rgb(255, 58, 40) : rgb(74, 236, 122);
        const float cx = f(r.x) + f(r.w) / 2, cy = f(r.y) + f(r.h) / 2;
        for (int y = r.y; y < r.y + r.h; ++y)
            for (int x = r.x; x < r.x + r.w; ++x) {   // chiuso: una barra; aperto: un cerchio, che si legge anche senza i colori
                const float dx = f(x) + 0.5f - cx, dy = f(y) + 0.5f - cy;
                const float d = st.aperto ? std::fabs(std::hypot(dx, dy) - 3.9f) - 1.1f : std::max(std::fabs(dx) - 6.0f, std::fabs(dy) - 1.5f);
                s.at(x, y).emette = c * (std::clamp(0.6f - d, 0.0f, 1.0f) * 0.95f + 0.05f * std::exp(-std::max(d, 0.0f) * 0.5f));
            }
        l.aperture[static_cast<std::size_t>(k)].push_back({cx, cy, 5, c, 0.16f, 10});
    }
    // la luce grande: lo scafo tutto chiuso
    const Rettangolo& r = po::LUCE_SCAFO;
    pezzo(s, f(r.x - 2), f(r.y - 2), f(r.w + 4), f(r.h + 4), 2, -1.6f, 1.2f, NERO_OPACO);
    const C3 c = st.aperto ? rgb(255, 62, 42) : rgb(80, 226, 126);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1.5f, 3.0f, 1.5f, {c * 0.6f, 0.5f, 0.02f});
    for (int y = r.y + 1; y < r.y + r.h - 1; ++y) for (int x = r.x + 1; x < r.x + r.w - 1; ++x) s.at(x, y).emette = c * (0.50f - 0.02f * std::fabs(f(y) - f(r.y) - 6.0f));
    for (int k = 0; k < 3; ++k) l.scafo.push_back({f(r.x) + f(r.w) * (f(k) + 0.5f) / 3, f(r.y) + 6, 7, c, 0.32f, 16});
}
void avvisi(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_AVVISI, 56);
    l.avvisi.resize(po::AVVISI);
    pezzo(s, f(po::avviso(0).x - 3), f(po::avviso(0).y - 3), f(po::avviso(3).x + 59 - po::avviso(0).x + 6), 43, 2, -1.5f, 1.2f, NERO_OPACO);
    for (int k = 0; k < po::AVVISI; ++k) {
        const Rettangolo r = po::avviso(k);
        const C3 c = k < 2 ? rgb(255, 58, 40) : rgb(255, 172, 48);   // l'acqua e il fuoco in rosso, il resto in ambra
        pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1.5f, 3.0f, 1.5f, {st.spie ? c * 0.6f : k < 2 ? rgb(74, 48, 46) : rgb(72, 64, 50), 0.45f, 0.02f});
        if (!st.spie) continue;
        for (int y = r.y + 1; y < r.y + r.h - 1; ++y) for (int x = r.x + 1; x < r.x + r.w - 1; ++x) s.at(x, y).emette = c * (0.52f - 0.02f * std::fabs(f(y) - f(r.y) - 8.0f));
        l.avvisi[static_cast<std::size_t>(k)].push_back({f(r.x) + f(r.w) / 2, f(r.y) + 8, 7, c, 0.5f, 22});
    }
}

// ------------------------------------------------------------------------------------------------- il pannello di governo
void governo(Scena& s, Luci& l) {
    const Rettangolo& p = po::PIASTRA_GOVERNO;
    pezzo(s, f(p.x), f(p.y), f(p.w), f(p.h), 6, 4.0f, 3.0f, {rgb(84, 92, 98), 0.18f, 0.05f}, true);
    viti(s, p, 7, 70, 2.4f);
    constexpr float R = po::QUADRANTE_R, CY = po::QUADRANTI_Y;
    for (const int x : {po::VELOCITA_X, po::ROTTA_X, po::QUOTA_X}) {
        quadrante(s, f(x), CY, R, QUADRO);
        l.comuni.push_back({f(x), CY + 6, 26, C3{0.050f, 0.046f, 0.036f}, 1.4f, 34});
    }
    // la velocita': da 10 indietro a 35 nodi, lo zero segnato
    for (int k = -10; k <= 35; ++k) {
        const auto g = static_cast<float>(po::angolo_velocita(k));
        tacca(s, po::VELOCITA_X, CY, g, R - (k % 5 == 0 ? 9.0f : 5.0f), R - 2, BIANCO_INCISO, k % 5 ? 0.6f : 1.1f);
        if (k % 5 == 0) numero(s, po::VELOCITA_X, CY, g, R - 10, std::to_string(std::abs(k)), k < 0 ? rgb(236, 120, 96) : BIANCO_INCISO, 1.0f, scritte);
    }
    // la quota: 500 metri in un giro; dentro, in piccolo, i piedi
    for (int k = 0; k <= 500; k += 10) {
        const auto g = static_cast<float>(po::angolo_quota(k));
        tacca(s, po::QUOTA_X, CY, g, R - (k % 50 == 0 ? 9.0f : 5.0f), R - 2, BIANCO_INCISO, k % 50 ? 0.6f : 1.1f);
        if (k % 100 == 0) numero(s, po::QUOTA_X, CY, g, R - 10, std::to_string(k), BIANCO_INCISO, 1.0f, scritte);
    }
    for (int k = 0; k <= 1600; k += 100) {
        const auto g = static_cast<float>(po::angolo_quota(k * 0.3048));
        tacca(s, po::QUOTA_X, CY, g, R - 29, R - (k % 400 == 0 ? 24.0f : 26.0f), rgb(214, 170, 92), k % 400 ? 0.6f : 1.0f);
        if (k % 400 == 0 && k) numero(s, po::QUOTA_X, CY, g, R - 30, std::to_string(k), rgb(214, 170, 92), 0.95f);
    }
    // la girobussola: la rosa la disegna il gioco; qui la linea di fede e le punte ai quarti sulla ghiera
    for (int k = 0; k < 8; ++k)
        for (int i = -5 + k; i <= 5 - k; ++i) {
            Punto& q = s.at(po::ROTTA_X + i, po::QUADRANTI_Y - po::QUADRANTE_R - 5 + k);
            q.col = rgb(255, 120, 40); q.lucido = 0.3f; q.z += 2.0f - 0.2f * f(std::abs(i)); q.grana = 0;
        }
    for (const float g : {90.0f, 180.0f, 270.0f, 45.0f, 135.0f, 225.0f, 315.0f}) tacca(s, po::ROTTA_X, CY, g, R + 1, R + 4, BIANCO_INCISO, 1.0f);
    for (const int x : {po::VELOCITA_X, po::QUOTA_X}) velo(s, f(x), CY, R);

    // gli indicatori d'angolo, a sincro: l'anello coi gradi ogni cinque
    for (std::size_t k = 0; k < 3; ++k) {
        const auto cx = f(po::INDICATORE_X[k]), r = f(po::INDICATORE_R[k]);
        const int fondo = po::INDICATORE_GRADI[k];
        quadrante(s, cx, po::INDICATORI_Y, r, QUADRO, 4.5f);
        for (int g = -fondo; g <= fondo; g += k == 1 ? 1 : 1) {
            const float a = f(g) * 120.0f / f(fondo) + (k == 1 ? 0.0f : 90.0f);   // il timone verso l'alto, i piani di lato
            tacca(s, cx, po::INDICATORI_Y, a, r - (g % 5 == 0 ? 6.0f : 3.0f), r - 1.5f, BIANCO_INCISO, g % 5 ? 0.45f : 1.0f);
            if (g % 10 == 0) numero(s, cx, po::INDICATORI_Y, a, r - 6.0f, std::to_string(std::abs(g)), BIANCO_INCISO, 1.0f);
        }
        // il verso: rosso a sinistra e verde a dritta per il timone; per i piani le punte su e giu'
        for (int g = 6; g <= 120; g += 2) {
            const float a = k == 1 ? 0.0f : 90.0f;
            tacca(s, cx, po::INDICATORI_Y, a - f(g), r + 1.0f, r + 2.2f, k == 1 ? rgb(196, 44, 36) : rgb(120, 150, 168), 0.9f);
            tacca(s, cx, po::INDICATORI_Y, a + f(g), r + 1.0f, r + 2.2f, k == 1 ? rgb(46, 150, 78) : rgb(206, 160, 70), 0.9f);
        }
        velo(s, cx, po::INDICATORI_Y, r);
        l.comuni.push_back({cx, po::INDICATORI_Y, 18, C3{0.046f, 0.042f, 0.032f}, 1.2f, 20});
    }
    // la fiala dell'assetto: un tubo di vetro curvo nella sua sella, i gradi accanto
    for (int y = po::FIALA_Y - 62; y <= po::FIALA_Y + 62; ++y)
        for (int x = po::FIALA_X - po::FIALA_R - 16; x < po::FIALA_X - 60; ++x) {
            const float dx = f(x) + 0.5f - po::FIALA_X, dy = f(y) + 0.5f - po::FIALA_Y, d = std::hypot(dx, dy) - po::FIALA_R;
            const float a = std::fabs(std::atan2(dy, -dx)) * 57.29578f, oltre = std::max(0.0f, a - 31.0f) * 0.0174533f * po::FIALA_R;
            const float q = std::hypot(d, oltre);
            Punto& t = s.at(x, y);
            if (q < 10.5f) {   // la sella
                t.z += 3.0f * std::sqrt(std::max(0.0f, 1 - std::pow(std::max(0.0f, q - 7.0f) / 3.5f, 2.0f))); t.col = CORNICE.col; t.lucido = 0.3f; t.grana = 0.03f;
            }
            if (q < 5.6f) {    // il tubo, pieno di liquido giallo verde
                t.a_mano = true; t.nz = std::sqrt(std::max(0.06f, 1 - (q / 5.8f) * (q / 5.8f)));
                const float nd = std::hypot(dx, dy);
                t.nx = dx / nd * d / 5.8f; t.ny = dy / nd * d / 5.8f; t.z = 6 + 3 * t.nz; t.col = rgb(156, 196, 84); t.lucido = 0.9f; t.grana = 0;
            }
        }
    for (int g = -30; g <= 30; g += 5) {
        const float a = -90.0f + f(g);
        tacca(s, po::FIALA_X, po::FIALA_Y, a, po::FIALA_R - (g % 10 == 0 ? 19.0f : 16.0f), po::FIALA_R - 12.0f, BIANCO_INCISO, g % 10 ? 0.7f : 1.1f);
        if (g % 10 == 0) numero(s, po::FIALA_X, po::FIALA_Y, a, po::FIALA_R - 19, std::to_string(std::abs(g)), BIANCO_INCISO, 1.0f);
    }
    // il rateo della quota: un nastro verticale, su e giu' dallo zero
    const Rettangolo& r = po::RATEO;
    pezzo(s, f(r.x - 4), f(r.y - 4), f(r.w + 8), f(r.h + 8), 3, 3.0f, 2.4f, CORNICE, true);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1, -5.0f, 1.8f, LATTE);
    for (int v = -120; v <= 120; v += 10) {
        const float y = f(r.y) + f(r.h) / 2 + f(v) / 120.0f * (f(r.h) / 2 - 6);
        for (int i = 0; i < (v % 60 == 0 ? 8 : v % 30 == 0 ? 6 : 4); ++i) punto_col(s, f(r.x + r.w - 2 - i) + 0.5f, y, INCHIOSTRO, v % 30 ? 0.8f : 1.3f);
        if (v % 60 == 0) stampa(s, *piccole, r.x - 6 - largo(*piccole, std::to_string(std::abs(v))), static_cast<int>(y) - 2, std::to_string(std::abs(v)), BIANCO_INCISO, 1.0f);
    }
}

// ------------------------------------------------------------------------------------------------- le cloche e il piedistallo
void colonna(Scena& s, float cx) {   // il soffietto di gomma sul pavimento del banco e la colonna d'acciaio
    ombra(s, cx - 40, 476, 80, 30, 12, 5, 6, 7, 0.45f);
    pezzo(s, cx - 38, 478, 76, 28, 8, 4.0f, 3.0f, CORNICE, true);
    for (int y = 440; y < 504; ++y) {
        const float v = (f(y) - 440) / 64.0f, onda = std::cos(f(y) * 1.05f), r = 13.0f + 17.0f * v * v + 1.8f * onda;
        for (int x = static_cast<int>(cx - r) - 1; x <= static_cast<int>(cx + r) + 1; ++x) {
            const float u = (f(x) + 0.5f - cx) / r;
            if (std::fabs(u) > 1) continue;
            Punto& q = s.at(x, y);
            q = {};
            q.a_mano = true; q.nx = u * 0.92f; q.ny = -std::sin(f(y) * 1.05f) * 0.75f; q.nz = std::sqrt(std::max(0.05f, 1 - u * u * 0.85f));
            q.z = 6 + 9 * std::sqrt(1 - u * u); q.col = rgb(44, 45, 49) * (0.8f + 0.35f * onda); q.lucido = 0.14f; q.grana = 0.04f;
        }
    }
    for (int y = po::CLOCHE_Y; y < 446; ++y)
        for (int x = static_cast<int>(cx - 10); x <= static_cast<int>(cx + 10); ++x) {
            const float u = (f(x) + 0.5f - cx) / 10.0f;
            if (std::fabs(u) > 1) continue;
            Punto& q = s.at(x, y);
            q = {};
            q.a_mano = true; q.nx = u * 0.95f; q.nz = std::sqrt(std::max(0.05f, 1 - u * u * 0.9f)); q.z = 8 + 8 * std::sqrt(1 - u * u);
            q.col = rgb(150, 156, 160); q.lucido = 0.7f; q.grana = 0.03f;
            if (y > 432 && y < 440) q.col = CORNICE.col, q.lucido = 0.4f;   // il collare
        }
}
// Il volante: due impugnature ad arco, le razze, il mozzo con lo stemma. `gradi` di rotazione, `scala` di quanto e' vicino
void volante(Scena& s, float cx, float cy, float gradi, float scala) {
    const float ca = std::cos(rad(gradi)), sa = std::sin(rad(gradi));
    constexpr float R = po::CLOCHE_R, TUBO = 7.2f, DA = 24.0f, A = 118.0f;   // l'arco dell'impugnatura, dall'alto
    struct Tocco { float d, nx, ny; int che; float lungo; };                  // distanza dal bordo (negativa dentro), normale, la parte
    const auto forma = [&](float x, float y) -> Tocco {   // x, y nelle coordinate del volante
        Tocco m{1e9f, 0, 0, 0, 0};
        const float segno = x < 0 ? -1.0f : 1.0f, ax = std::fabs(x);
        const float a = std::atan2(ax, -y) * 57.29578f;
        {   // l'impugnatura: un arco di corona, coi capi tondi
            const float g = rad(std::clamp(a, DA, A)), px = std::sin(g) * R, py = -std::cos(g) * R;
            const float dx = ax - px, dy = y - py, d = std::hypot(dx, dy);
            if (d - TUBO < m.d) m = {d - TUBO, segno * dx / TUBO, dy / TUBO, 1, a};
        }
        {   // la razza: dal mozzo all'impugnatura, si stringe
            const float u = std::clamp((ax - 12.0f) / 36.0f, 0.0f, 1.0f), cyr = 4.0f * u, r = 7.5f - 2.0f * u;
            const float dx = ax - std::clamp(ax, 12.0f, 48.0f), dy = y - cyr, d = std::hypot(dx, dy);
            if (d - r < m.d) m = {d - r, segno * dx / r, dy / r, 2, u};
        }
        {   // il mozzo
            const float d = sd(x, y, -21, -16, 42, 32, 9);
            if (d < 0 || d < m.d) {
                const float t = std::clamp(-d / 5.0f, 0.0f, 1.0f), orlo = 1 - t;
                const float l = std::max(1.0f, std::hypot(x / 21, y / 16) * 21);
                m = {d, x / l * orlo, y / l * orlo, 3, std::hypot(x, y)};
            }
        }
        return m;
    };
    const auto locale = [&](float px, float py) { const float dx = (px - cx) / scala, dy = (py - cy) / scala; return std::pair{dx * ca + dy * sa, -dx * sa + dy * ca}; };
    const int m = static_cast<int>(76 * scala) + 14;
    for (int y = static_cast<int>(cy) - m; y <= static_cast<int>(cy) + m; ++y)   // prima l'ombra, su quello che sta sotto
        for (int x = static_cast<int>(cx) - m; x <= static_cast<int>(cx) + m; ++x) {
            if (!Scena::dentro(x, y)) continue;
            const auto [u, v] = locale(f(x) + 0.5f - 6.0f * scala, f(y) + 0.5f - 10.0f * scala);
            s.at(x, y).ombra *= 1.0f - 0.58f * liscio((5.0f - forma(u, v).d) / 9.0f);
        }
    for (int y = static_cast<int>(cy) - m; y <= static_cast<int>(cy) + m; ++y)
        for (int x = static_cast<int>(cx) - m; x <= static_cast<int>(cx) + m; ++x) {
            if (!Scena::dentro(x, y)) continue;
            const auto [u, v] = locale(f(x) + 0.5f, f(y) + 0.5f);
            const Tocco t = forma(u, v);
            if (t.d > 0) continue;
            Punto& q = s.at(x, y);
            q = {};
            q.a_mano = true;
            q.nx = t.nx * ca - t.ny * sa, q.ny = t.nx * sa + t.ny * ca;
            q.nz = std::sqrt(std::max(0.08f, 1 - t.nx * t.nx - t.ny * t.ny));
            q.z = 22 + 6 * q.nz; q.col = PLASTICA.col; q.lucido = PLASTICA.lucido; q.grana = PLASTICA.grana;
            if (t.che == 1) {   // la gomma con le conche per le dita, e la cucitura all'interno
                const float onda = std::cos((t.lungo - 71.0f) * 0.30f);
                if (t.lungo > 34 && t.lungo < 108) {
                    q.col = rgb(26, 27, 30) * (1.0f + 0.30f * onda); q.lucido = 0.16f; q.nx *= 1.0f + 0.15f * onda, q.ny *= 1.0f + 0.15f * onda;
                    if (std::fabs(std::hypot(u, v) - (R - 5.4f)) < 0.8f && static_cast<int>(t.lungo * 0.55f) % 2) q.col = rgb(120, 120, 116);
                } else if (std::fabs(t.lungo - 33) < 1.2f || std::fabs(t.lungo - 109) < 1.2f) q.col = rgb(10, 10, 12);
            } else if (t.che == 2) {
                q.col = rgb(118, 124, 128); q.lucido = 0.6f;   // le razze d'alluminio spazzolato
            } else if (t.che == 3) {
                q.col = rgb(40, 42, 46);
                const float d = t.lungo;
                if (d < 11.5f) {   // lo stemma: un disco d'ottone col battello
                    q.col = d > 10.0f ? rgb(120, 96, 50) : OTTONE.col; q.lucido = 0.7f; q.z += 1.2f; q.nx = q.ny = 0; q.nz = 1;
                    const bool scafo = std::fabs(v - 1.5f) < 2.0f * std::sqrt(std::max(0.0f, 1 - std::pow(u / 8.0f, 2.0f))), torretta = v < 0 && v > -3.6f && u > -2.8f && u < 1.0f;
                    const bool onda = std::fabs(v - 5.6f - 0.6f * std::sin(u * 1.2f)) < 0.55f && std::fabs(u) < 6.5f;
                    if (scafo || torretta || onda) q.col = rgb(44, 36, 26), q.lucido = 0.3f;
                }
                for (const float vx : {-16.0f, 16.0f}) if (std::hypot(u - vx, v) < 1.9f) q.col = ACCIAIO.col, q.lucido = 0.8f;
            }
        }
    // il pulsante rosso dell'interfono sul capo dell'impugnatura sinistra
    const float g = rad(DA + 1.5f), bx = -std::sin(g) * R, by = -std::cos(g) * R, wx = cx + (bx * ca - by * sa) * scala, wy = cy + (bx * sa + by * ca) * scala;
    for (int y = static_cast<int>(wy) - 5; y <= static_cast<int>(wy) + 5; ++y)
        for (int x = static_cast<int>(wx) - 5; x <= static_cast<int>(wx) + 5; ++x) {
            const float dx = f(x) + 0.5f - wx, dy = f(y) + 0.5f - wy, d = std::hypot(dx, dy) / (3.7f * scala);
            if (d > 1 || !Scena::dentro(x, y)) continue;
            Punto& q = s.at(x, y);
            q.nx = dx / (3.9f * scala), q.ny = dy / (3.9f * scala), q.nz = std::sqrt(std::max(0.05f, 1 - d * d)); q.col = rgb(186, 32, 26); q.lucido = 0.6f; q.z += 2;
        }
}
void cloche(Scena& s, const Stato& st) {
    const Rettangolo& p = po::PIASTRA_CLOCHE;
    pezzo(s, f(p.x), f(p.y), f(p.w), f(p.h), 5, -1.8f, 2.0f, {rgb(74, 82, 88), 0.14f, 0.05f});
    for (int k = 0; k < 2; ++k) {   // la nicchia di ogni operatore, col bordo tondo
        const float cx = f(po::CLOCHE_X[static_cast<std::size_t>(k)]);
        pezzo(s, cx - 74, 324, 148, 178, 14, -2.6f, 4.0f, {rgb(58, 65, 71), 0.12f, 0.05f}, true);
        viti(s, {static_cast<int>(cx) - 74, 324, 148, 178}, 7, 120 + k * 4, 1.8f);
        colonna(s, cx);
    }
    const float spinta = f(st.spinta - po::SPINTE / 2) / f(po::SPINTE / 2);   // + a scendere: avanti, lontano da chi guarda
    volante(s, f(po::CLOCHE_X[0]), f(po::CLOCHE_Y) - 9.0f * spinta, 0.0f, 1.0f - 0.10f * spinta);
    volante(s, f(po::CLOCHE_X[1]), f(po::CLOCHE_Y), f(st.timone - po::GIRI_TIMONE / 2) * 2.5f * static_cast<float>(po::VOLANTE_PER_GRADO), 1.0f);
}
void piedistallo(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& p = po::PIEDISTALLO;
    ombra(s, f(p.x), f(p.y), f(p.w), f(p.h), 5, 5, 6, 6, 0.5f);
    pezzo(s, f(p.x), f(p.y), f(p.w), f(p.h), 5, 7.0f, 4.0f, LAMIERA_CHIARA, true);
    viti(s, p, 5, 90, 1.8f);
    // la livella dello sbandamento: la sfera nera in un tubo appena curvo
    const Rettangolo& v = po::LIVELLA;
    pezzo(s, f(v.x - 3), f(v.y - 3), f(v.w + 6), f(v.h + 6), 5, 1.8f, 1.8f, CORNICE, true);
    for (int x = v.x; x < v.x + v.w; ++x)
        for (int y = v.y; y < v.y + v.h; ++y) {
            const float u = (f(x) + 0.5f - f(v.x)) / f(v.w) * 2 - 1, asse = f(v.y) + 5.0f + 3.0f * (1 - u * u), q = (f(y) + 0.5f - asse) / 5.0f;
            if (std::fabs(q) > 1 || std::fabs(u) > 0.98f) continue;
            Punto& t = s.at(x, y);
            t.a_mano = true; t.nx = 0; t.ny = q * 0.9f; t.nz = std::sqrt(1 - q * q * 0.8f); t.col = rgb(196, 206, 176); t.lucido = 0.9f; t.grana = 0;
        }
    for (int k = 0; k < po::ORDINI; ++k) {
        display(s, po::display_ordine(k), l.comuni);
        const auto cx = f(po::MANOPOLA_X), cy = f(po::manopola_y(k)), r = f(po::MANOPOLA_R);
        manopola_continua(s, cx, cy, r, f(st.giro) / f(po::GIRI_MANOPOLA));
    }
}

// ------------------------------------------------------------------------------------------------- a destra
void schermo(Scena& s, Luci& l) { monitor(s, po::MOBILE, po::SCHERMO, l.comuni, 60); }
void telegrafo(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_TELEGRAFO, 100);
    targa(s, *scritte, po::TARGA_TELEGRAFO.x, po::TARGA_TELEGRAFO.y, po::TARGA_TELEGRAFO.w, "", po::TARGA_TELEGRAFO.h);
    constexpr float CX = po::TELEGRAFO_X, CY = po::TELEGRAFO_Y, R = po::TELEGRAFO_R;
    ombra(s, CX - R - 5, CY - R - 5, 2 * R + 10, 2 * R + 10, R + 5, 4, 5, 5, 0.45f);
    disco(s, CX, CY, R + 4, 6.0f, 3.2f, OTTONE, true);                     // la ghiera d'ottone
    disco(s, CX, CY, R - 3, -4.5f, 2.0f, QUADRO);
    for (int k = 0; k <= po::CAMPANE; ++k) tacca(s, CX, CY, static_cast<float>(po::angolo_campana(k - 0.5)), po::LEVA_TELEGRAFO_R + 2, R - 15, BIANCO_INCISO, 0.9f);
    for (float g = static_cast<float>(po::angolo_campana(-0.5)); g <= static_cast<float>(po::angolo_campana(8.5)); g += 0.6f) punto_col(s, CX + std::sin(rad(g)) * (R - 15), CY - std::cos(rad(g)) * (R - 15), BIANCO_INCISO, 0.7f);
    for (float g = static_cast<float>(po::angolo_campana(-0.5)); g <= static_cast<float>(po::angolo_campana(2.5)); g += 0.5f)   // indietro: il fondo appena rosso
        for (float q = po::LEVA_TELEGRAFO_R + 3; q < R - 16; q += 0.5f) punto_col(s, CX + std::sin(rad(g)) * q, CY - std::cos(rad(g)) * q, rgb(74, 20, 18), 0.35f);
    // il settore vuoto in basso a sinistra: la targhetta tonda del costruttore
    const float gt = rad(static_cast<float>(po::angolo_campana(8.5)) + 36.0f), tx = CX + std::sin(gt) * 52, ty = CY - std::cos(gt) * 52;
    disco(s, tx, ty, 11, 1.0f, 1.2f, OTTONE, true);
    stampa_c(s, *piccole, static_cast<int>(tx) + 1, static_cast<int>(ty) - 5, "MK", rgb(56, 42, 20), 1.0f, 0.4f);
    stampa_c(s, *piccole, static_cast<int>(tx) + 1, static_cast<int>(ty) + 1, "7", rgb(56, 42, 20), 1.0f, 0.4f);
    l.campane.resize(po::CAMPANE);
    for (int k = 0; k < po::CAMPANE; ++k) {   // una luce per campana, sul bordo
        const float a = rad(static_cast<float>(po::angolo_campana(k))), x = CX + std::sin(a) * (R - 9), y = CY - std::cos(a) * (R - 9);
        const C3 c = k < po::STOP ? rgb(255, 70, 44) : k == po::STOP ? rgb(255, 236, 200) : rgb(255, 176, 52);
        const bool su = st.spie || k == st.luce;
        disco(s, x, y, 4.6f, -1.2f, 1.0f, NERO_OPACO);
        disco(s, x, y, 3.4f, 2.0f, 2.0f, {su ? c * 0.7f : c * 0.16f, 0.6f, 0}, true);
        if (!su) continue;
        for (int j = -4; j <= 4; ++j) for (int i = -4; i <= 4; ++i) if (const float d = std::hypot(std::floor(x) + f(i) + 0.5f - x, std::floor(y) + f(j) + 0.5f - y) / 3.4f; d < 1) s.at(static_cast<int>(x) + i, static_cast<int>(y) + j).emette = c * (1.2f - 0.7f * d);
        l.campane[static_cast<std::size_t>(k)].push_back({x, y, 5, c, 0.5f, 12});
    }
    // il mozzo con la leva
    const float a = rad(static_cast<float>(po::angolo_campana(st.campana)));
    disco(s, CX, CY, 24, 3.0f, 2.4f, OTTONE, true);
    disco(s, CX, CY, 17, 2.0f, 2.0f, {rgb(150, 118, 62), 0.6f, 0.03f}, true);
    for (int y = po::TELEGRAFO_Y - 36; y <= po::TELEGRAFO_Y + 36; ++y)   // l'ombra della leva
        for (int x = po::TELEGRAFO_X - 36; x <= po::TELEGRAFO_X + 36; ++x) {
            const float dx = f(x) + 0.5f - CX - 3, dy = f(y) + 0.5f - CY - 4, u = dx * std::sin(a) - dy * std::cos(a), v = std::fabs(dx * std::cos(a) + dy * std::sin(a));
            if (u > -16 && u < 34) s.at(x, y).ombra *= 1.0f - 0.55f * liscio((8.0f - v) / 5.0f);
        }
    for (int y = po::TELEGRAFO_Y - 36; y <= po::TELEGRAFO_Y + 36; ++y)
        for (int x = po::TELEGRAFO_X - 36; x <= po::TELEGRAFO_X + 36; ++x) {
            const float dx = f(x) + 0.5f - CX, dy = f(y) + 0.5f - CY, u = dx * std::sin(a) - dy * std::cos(a), v = dx * std::cos(a) + dy * std::sin(a);
            const float mezza = u < -15 ? 0 : u < 14 ? 5.5f - 0.05f * std::fabs(u) : u < 24 ? 4.6f : u < 34 ? 6.8f * std::sqrt(std::max(0.0f, 1 - std::pow((u - 24) / 10.0f, 2.0f))) : 0;
            if (std::fabs(v) > mezza || mezza <= 0) continue;
            Punto& q = s.at(x, y);
            q = {};
            const float n = v / (mezza + 0.4f);
            q.a_mano = true; q.nx = n * std::cos(a); q.ny = n * std::sin(a); q.nz = std::sqrt(std::max(0.05f, 1 - n * n)); q.z = 14 + 4 * q.nz;
            const bool pomo = u >= 16;
            q.col = pomo ? rgb(34, 34, 38) : rgb(216, 180, 104); q.lucido = pomo ? 0.5f : 0.75f; q.grana = 0.02f;
            if (pomo && std::fabs(v) < 0.8f) q.col = rgb(240, 240, 232), q.lucido = 0.1f;
        }
    disco(s, CX, CY, 5, 2.4f, 2.0f, ACCIAIO, true);
    for (const Rettangolo& r : po::DISPLAY_MACCHINA) display(s, r, l.comuni);
}
void tastiera(Scena& s, const Caratteri& c, const Stato& st, Luci& l) {
    for (const Rettangolo& v : {po::VASCA_TASTI, po::VASCA_CASSE}) pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h), 4, -2.0f, 2.0f, {rgb(60, 66, 74), 0.16f, 0.05f});
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) {
        const Rettangolo r = po::tasto(k);
        tasto(s, c, r.x, r.y, r.w, r.h, {"", "", "", st.tasti}, l.tasti[static_cast<std::size_t>(k)], st.premuti ? 4.5f : 8.0f);
    }
}
void striscia(Scena& s) {
    pezzo(s, 8, 512, 944, 24, 3, 3.0f, 2.4f, CORNICE, true);
    pezzo(s, 12, 515, 936, 18, 2, -4.0f, 1.5f, {rgb(5, 13, 10), 0.3f, 0});
    for (int y = 517; y < 531; ++y)
        for (int x = 14; x < 946; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = f(x - 480) / 700.0f; q.ny = 0.25f - f(y - 517) * 0.02f;
        }
}

struct Disegno {
    Scena s;
    Luci l;
};
Disegno costruisci(const Caratteri& c, const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    for (const Rettangolo& r : {Rettangolo{0, 34, 267, 477}, Rettangolo{693, 34, 267, 477}}) usura(d.s, r.x, r.y, r.x + r.w, r.y + r.h, 0.5f, r.x + 21, {0, 0, 0, 0});
    soffiaggio(d.s, st);
    sinottico(d.s, st, d.l);
    aperture(d.s, st, d.l);
    avvisi(d.s, st, d.l);
    schermo(d.s, d.l);
    telegrafo(d.s, st, d.l);
    tastiera(d.s, c, st, d.l);
    striscia(d.s);
    governo(d.s, d.l);
    usura(d.s, 0, 0, W, 34, 0.55f, 31);
    usura(d.s, 270, 38, 690, 312, 0.35f, 33, {0, 0, 0, 0});
    cloche(d.s, st);
    piedistallo(d.s, st, d.l);
    return d;
}

void consolle(const Caratteri& c, bool notte, const std::string& file) {
    std::vector<Ritaglio> v;
    const Sala luce = sala(notte);
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) {
        v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, luce), {}});
    };
    const auto n = [](int k) { return std::to_string(k); };
    const auto i = [](int k) { return static_cast<std::size_t>(k); };
    const Disegno fermo = costruisci(c, {});
    {   // lo sfondo: tutto chiuso, i verdi accesi; le macchine ferme
        auto sue = tutte({&fermo.l.aperture, &fermo.l.sfoghi});
        sue.push_back(&fermo.l.scafo);
        aggiungi("sfondo", fermo, {0, 0, W, H}, sue);
    }
    {   // le aperture aperte, coi verdi dei vicini
        Stato x;
        x.aperto = x.soffio = true;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::APERTURE; ++k) {
            auto sue = tutte({&fermo.l.aperture}, &fermo.l.aperture[i(k)]);
            sue.push_back(&d.l.aperture[i(k)]);
            aggiungi("aperta" + n(k), d, largo_di(po::apertura(k), 1), sue);
        }
        for (int k = 0; k < 2; ++k) aggiungi("sfogo" + n(k), d, largo_di(po::SFOGO[i(k)], 1), {&d.l.sfoghi[i(k)]});
        aggiungi("scafo_aperto", d, largo_di(po::LUCE_SCAFO, 3), {&d.l.scafo});
        for (int k = 0; k < 2; ++k) aggiungi("soffio" + n(k), d, largo_di(po::LEVA[i(k)], 4));
    }
    {   // le luci accese
        Stato x;
        x.spie = true;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::SPIE; ++k) aggiungi("spia" + n(k), d, largo_di(po::spia(k), 3), {&d.l.spie[i(k)]});
        for (int k = 0; k < po::AVVISI; ++k) aggiungi("avviso" + n(k), d, largo_di(po::avviso(k), 1), {&d.l.avvisi[i(k)]});
        for (int k = 0; k < po::CAMPANE; ++k) {
            const double a = po::angolo_campana(k) * 0.0174533;
            const Rettangolo r{po::TELEGRAFO_X + static_cast<int>(std::floor(std::sin(a) * (po::TELEGRAFO_R - 9))) - 7, po::TELEGRAFO_Y + static_cast<int>(std::floor(-std::cos(a) * (po::TELEGRAFO_R - 9))) - 7, 15, 15};
            Stato y;
            y.campana = y.luce = k;
            const Disegno e = costruisci(c, y);
            aggiungi("campana" + n(k), e, r, {&e.l.campane[i(k)]});
            aggiungi("leva" + n(k), e, {po::TELEGRAFO_X - 38, po::TELEGRAFO_Y - 38, 76, 76});
        }
    }
    for (const auto& [nome, quale, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
        Stato x;
        x.tasti = quale;
        x.premuti = premuti;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + "_" + nome, d, largo_di(po::tasto(k), po::MARGINE_TASTO), {&d.l.tasti[i(k)]});
    }
    for (int k = 0; k < po::GIRI_TIMONE; ++k) {
        Stato x;
        x.timone = k;
        x.spinta = std::min(k, po::SPINTE - 1);
        x.giro = k % po::GIRI_MANOPOLA;
        const Disegno d = costruisci(c, x);
        aggiungi("timone_" + n(k), d, po::cloche(1));
        if (k < po::SPINTE) aggiungi("cloche_" + n(k), d, po::cloche(0));
        if (k < po::GIRI_MANOPOLA) for (int m = 0; m < po::ORDINI; ++m) aggiungi("manopola" + n(m) + "_" + n(k), d, po::manopola(m));
    }
    scrivi(file, v, po::I_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

void prova(const Caratteri& c, const std::string& cartella) {   // gli sfondi a colori pieni, senza passare dalla palette
    std::vector<std::thread> t;
    for (const bool notte : {false, true})
        for (const bool acceso : {false, true})
            t.emplace_back([&c, &cartella, notte, acceso] {
                Stato st;
                if (acceso) { st.spie = st.soffio = st.aperto = true; st.tasti = 1; st.timone = 22; st.spinta = 7; st.campana = 6; st.giro = 4; }
                const Disegno d = costruisci(c, st);
                auto sue = tutte({&d.l.aperture, &d.l.sfoghi, &d.l.tasti, &d.l.spie, &d.l.avvisi, &d.l.campane});
                sue.push_back(&d.l.scafo);
                const auto px = illumina(d.s, d.l.comuni, {0, 0, W, H}, sue, sala(notte));
                std::ofstream o(cartella + "/" + (notte ? "notte" : "giorno") + (acceso ? "_acceso" : "") + ".ppm", std::ios::binary);
                o << "P6\n" << W << " " << H << "\n255\n";
                for (const C3& p : px)
                    for (const float y : {p.r, p.g, p.b}) o.put(static_cast<char>(static_cast<unsigned char>(std::lround(std::pow(std::clamp(y, 0.0f, 1.0f), 1 / 2.2f) * 255.0f))));
            });
    for (auto& x : t) x.join();
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", D = argv[1];
    const Caratteri c{Font::carica(FO + "fosforo688_5x7.fnt"), Font::carica(FO + "fosforo688_7x9.fnt"), Font::carica(FO + "incisione960_5.fnt"),
                      Font::carica(FO + "incisione688_7.fnt"), Font::carica(FO + "cifre_5x9.fnt"), Font::carica(FO + "cifre_6x11.fnt")};
    scritte = &c.i7;
    piccole = &c.i5;
    if (D == "--prova") { prova(c, argc > 2 ? argv[2] : "."); return 0; }
    std::thread a([&] { consolle(c, false, D + "/manovra_688_giorno.con"); });
    consolle(c, true, D + "/manovra_688_notte.con");
    a.join();
    return 0;
}
