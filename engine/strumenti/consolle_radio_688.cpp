// Lo sfondo della postazione Radio del 688 a 960x540 (roadmap 40): il ricevitore ESM coi suoi due tubi, il sinottico delle
// antenne, gli strumenti dei ricevitori; la telescrivente con la carta e i tasti; lo schermo, l'orologio coi settori di
// silenzio, le regole d'ingaggio, il trasmettitore e le boe SLOT. Senza scritte (le mette il gioco, nella sua lingua) e coi
// pezzi che cambiano: le luci, le manopole, le leve, la guardia del pulsante, le boe, la testina, i tasti. Due file: la luce
// bianca di giorno e quella rossa di notte.
// Uso: consolle_radio_688 <cartella di uscita>    (scrive radio_688_giorno.con e radio_688_notte.con)
//      consolle_radio_688 --prova <cartella>      (solo gli sfondi a colori pieni, in PPM, per guardarli in fretta)
#include <cstdio>
#include <fstream>
#include <thread>
#include <tuple>

#include "consolle_scrivi.hpp"
#include "pezzi_consolle.hpp"
#include "radio_larga_posti.hpp"
#include "rilievo.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_radio;

namespace {

struct Stato {
    int tasti = 0;                 // la luce di tutti i tasti (0, 1 ciano, 2 ambra)
    bool premuti = false, luci = false, leve = false, boe = true, testina = true;   // leve: tutte in su; boe: tutte nella rastrelliera
    bool notte = false;            // la carta sotto la luce rossa: bassa, per non rovinare gli occhi abituati al buio
    int giro = 0, tipo = 0, guardia = 0;   // le manopole; il selettore; la guardia 0 chiusa, 1 aperta, 2 il pulsante a fondo
};
struct Luci {
    std::vector<Lampada> comuni;
    Gruppo tasti, spie, minaccia, bande, filo, tondi, telex, roe, tipi, onda, copertura;
};

const C3 VERDE = rgb(74, 236, 122), AMBRA = rgb(255, 172, 48), ROSSA = rgb(255, 58, 40), CIANA = rgb(84, 222, 236), BIANCA = rgb(236, 236, 214);

// lo strumento da pannello: la cassa nera, il quadrante color latte con l'arco della scala, il perno nascosto sotto il bordo
void strumento(Scena& s, const po::Strumento& m, std::vector<Lampada>& luci, bool db) {
    const Rettangolo& r = m.r;
    ombra(s, f(r.x), f(r.y), f(r.w), f(r.h), 3, 3, 4, 4, 0.4f);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 3, 5.0f, 2.4f, BACHELITE, true);
    pezzo(s, f(r.x + 4), f(r.y + 4), f(r.w - 8), f(r.h - 12), 2, -3.4f, 1.6f, {rgb(236, 232, 210), 0.30f, 0.01f});
    const float cx = f(r.x) + f(r.w) / 2, cy = f(r.y + r.h + m.perno), g = static_cast<float>(m.gradi), R = f(m.raggio);
    for (float a = -g; a <= g; a += 0.4f) punto_col(s, cx + std::sin(rad(a)) * R, cy - std::cos(rad(a)) * R, INCHIOSTRO, 0.8f);
    const int n = db ? 10 : 8;
    for (int k = 0; k <= n; ++k) tacca(s, cx, cy, -g + 2 * g * f(k) / f(n), R, R + (k % (n / 2) == 0 ? 6.0f : 3.5f), INCHIOSTRO, k % (n / 2) ? 0.8f : 1.2f);
    for (float a = g * 0.60f; a <= g; a += 0.4f) for (float q = 1.5f; q < 3.2f; q += 0.5f) punto_col(s, cx + std::sin(rad(a)) * (R - q), cy - std::cos(rad(a)) * (R - q), db ? rgb(196, 36, 28) : rgb(38, 132, 66), 0.9f);
    pezzo(s, f(r.x + 4), f(r.y + r.h - 8), f(r.w - 8), 5, 1, 0.8f, 0.8f, BACHELITE);   // il cofanetto del perno
    vite(s, cx, f(r.y + r.h) - 5.0f, r.x, 1.5f);
    luci.push_back({cx, f(r.y) + 14, 16, C3{0.07f, 0.062f, 0.044f}, 1.2f, 24});
}
// un display a barre: il vetro lo accende il gioco
void barre(Scena& s, Rettangolo r, bool verticale, int passo) {
    vetrino(s, r);
    const C3 tratto = rgb(24, 30, 34);
    if (verticale) { for (int y = r.y + passo; y < r.y + r.h; y += passo) for (int x = r.x; x < r.x + r.w; ++x) s.at(x, y).col = tratto; }
    else for (int x = r.x + passo; x < r.x + r.w; x += passo) for (int y = r.y; y < r.y + r.h; ++y) s.at(x, y).col = tratto;
}

// ------------------------------------------------------------------------------------------------- il banco e l'architrave
void banco(Scena& s) {
    for (auto& q : s.p) { q.col = LAMIERA.col; q.lucido = LAMIERA.lucido; q.grana = LAMIERA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, LAMIERA_CHIARA);
}
void architrave(Scena& s, const Stato& st, Luci& l) {
    targa(s, *scritte, po::TARGA_SISTEMA.x, po::TARGA_SISTEMA.y, po::TARGA_SISTEMA.w, "", po::TARGA_SISTEMA.h);
    l.spie.resize(po::SPIE);
    const C3 colori[po::SPIE] = {rgb(96, 232, 150), ROSSA, rgb(255, 168, 52)};
    for (int k = 0; k < po::SPIE; ++k) targa_luce(s, {po::spia(k).x + 2, po::spia(k).y + 2, po::spia(k).w - 4, po::spia(k).h - 4}, colori[k], st.luci, l.spie[static_cast<std::size_t>(k)], 0.6f);
    for (const auto& r : po::DISPLAY) {
        pezzo(s, f(r.x), 7, f(r.w), 19, 2, -3.0f, 1.8f, CIFRE);
        l.comuni.push_back({f(r.x) + f(r.w) / 2, 16, 8, rgb(255, 50, 36), 0.35f, 20});
    }
    gemma(s, po::GEMMA_ACCESO_X, po::GEMME_Y, 5, rgb(80, 240, 130), true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 8, static_cast<int>(x) + 3, 2.6f); vite(s, x, 25, static_cast<int>(x) + 9, 2.6f); }
}

// ------------------------------------------------------------------------------------------------- a sinistra: l'ESM
void esm(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_ESM, 40);
    targa(s, *scritte, po::TARGA_ESM.x, po::TARGA_ESM.y, po::TARGA_ESM.w, "", po::TARGA_ESM.h);
    monitor(s, po::MOBILE_ESM, po::SCHERMO_ESM, l.comuni, 44);
    // il tubo tondo dei rilevamenti: la ghiera graduata, il vetro bombato
    constexpr float CX = po::DF_X, CY = po::DF_Y, R = po::DF_R;
    quadrante(s, CX, CY, R, {rgb(7, 9, 12), 0.95f, 0.0f}, 8.0f);
    for (int y = po::DF_Y - po::DF_R; y <= po::DF_Y + po::DF_R; ++y)
        for (int x = po::DF_X - po::DF_R; x <= po::DF_X + po::DF_R; ++x) {
            const float u = (f(x) + 0.5f - CX) / R, v = (f(y) + 0.5f - CY) / R;
            if (std::hypot(u, v) >= 0.985f) continue;
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = u * 0.8f; q.ny = v * 0.8f;
        }
    for (int g = 0; g < 360; g += 10) tacca(s, CX, CY, f(g), R + (g % 90 ? 2.6f : 2.0f), R + (g % 30 ? 4.4f : 6.2f), BIANCO_INCISO, g % 30 ? 0.55f : 1.0f);
    l.comuni.push_back({CX, CY, 22, C3{0.012f, 0.070f, 0.060f}, 5.0f, 26});
    l.minaccia.resize(1);
    targa_luce(s, po::LUCE_MINACCIA, ROSSA, st.luci, l.minaccia[0], 0.6f);
    // le nove bande: tastini luminosi in una vasca sola
    pezzo(s, f(po::banda(0).x - 3), f(po::banda(0).y - 3), f(po::banda(po::BANDE - 1).x + 19 - po::banda(0).x + 6), 22, 2, -1.2f, 1.0f, {rgb(70, 76, 80), 0.14f, 0.04f});
    l.bande.resize(po::BANDE);
    for (int k = 0; k < po::BANDE; ++k) targa_luce(s, po::banda(k), CIANA, st.luci, l.bande[static_cast<std::size_t>(k)], 0.3f);
    for (const int x : po::MANOPOLA_ESM_X) {
        for (int g = 0; g < 360; g += 30) tacca(s, f(x), po::MANOPOLA_ESM_Y, f(g), po::MANOPOLA_ESM_R + 4.0f, po::MANOPOLA_ESM_R + 6.0f, INCHIOSTRO, 0.7f);
        manopola_continua(s, f(x), po::MANOPOLA_ESM_Y, po::MANOPOLA_ESM_R, f(st.giro) / f(po::GIRI_MANOPOLA));
    }
    const Rettangolo& r = po::VETRO_LISTA;   // il registro: un pannello al plasma, piatto
    vetrino(s, r);
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = (f(x) + 0.5f - f(r.x)) / f(r.w) * 2 - 1; q.ny = (f(y) + 0.5f - f(r.y)) / f(r.h) * 1.2f - 0.2f;
        }
}
// il mezzo diametro del battello, frazione di SCAFO_MEZZO: prua a sinistra
float sagoma(float x) {
    const float u = (x - po::SCAFO_X) / po::SCAFO_L;
    if (u <= 0 || u >= 1) return 0;
    if (u < 0.10f) return std::sqrt(std::max(0.0f, 1 - std::pow(1 - u / 0.10f, 2.0f)));
    return u < 0.68f ? 1.0f : std::max(0.06f, 1 - std::pow((u - 0.68f) / 0.32f, 1.7f));
}
void leva(Scena& s, Rettangolo r, bool su) {   // un interruttore a levetta nella sua piastrina, col collare e la guardia laterale
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 3, 1.6f, 1.4f, {rgb(28, 29, 32), 0.2f, 0.03f});
    const float cx = f(r.x) + f(r.w) / 2, cy = f(r.y) + f(r.h) / 2, y1 = cy + (su ? -10.0f : 10.0f);
    for (const float x : {f(r.x) + 4.5f, f(r.x + r.w) - 4.5f}) pezzo(s, x - 2, f(r.y) + 4, 4, f(r.h) - 8, 2, 5.0f, 1.6f, ACCIAIO, true);
    disco(s, cx, cy, 7.0f, 2.2f, 1.4f, ACCIAIO, true);
    disco(s, cx, cy, 4.2f, -1.4f, 1.0f, NERO_OPACO);
    ombra(s, cx - 4, std::min(cy, y1) - 3, 8, std::fabs(y1 - cy) + 6, 4, 4, 5, 4, 0.5f);
    for (float q = 0; q <= 1; q += 0.02f) {   // la levetta si allarga verso la punta
        const float y = cy + (y1 - cy) * q, m = 2.0f + 2.6f * q;
        for (int x = static_cast<int>(cx - m); x <= static_cast<int>(cx + m); ++x) {
            const float u = (f(x) + 0.5f - cx) / (m + 0.4f);
            if (std::fabs(u) > 1) continue;
            Punto& p = s.at(x, static_cast<int>(y));
            p.a_mano = true; p.nx = u * 0.85f; p.ny = 0; p.nz = std::sqrt(std::max(0.05f, 1 - u * u)); p.z = 6 + 7 * q; p.col = q > 0.72f ? rgb(236, 232, 220) : ACCIAIO.col; p.lucido = 0.8f; p.grana = 0;
        }
    }
    for (int j = -4; j <= 4; ++j) for (int i = -5; i <= 5; ++i) {   // il pomolo bianco
        const float dx = std::floor(cx) + f(i) + 0.5f - cx, dy = std::floor(y1) + f(j) + 0.5f - y1, d = std::hypot(dx, dy) / 4.6f;
        if (d > 1) continue;
        Punto& p = s.at(static_cast<int>(cx) + i, static_cast<int>(y1) + j);
        p.a_mano = true; p.nx = dx / 4.8f; p.ny = dy / 4.8f; p.nz = std::sqrt(std::max(0.05f, 1 - d * d)); p.z = 14 + 3 * p.nz; p.col = rgb(236, 232, 220); p.lucido = 0.6f; p.grana = 0;
    }
}
void antenne(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_ANTENNE, 52);
    targa(s, *scritte, po::TARGA_ANTENNE.x, po::TARGA_ANTENNE.y, po::TARGA_ANTENNE.w, "", po::TARGA_ANTENNE.h);
    // il quadro smaltato: il cielo chiaro, il mare a fasce, il battello serigrafato
    const Rettangolo& q = po::QUADRO_ANTENNE;
    pezzo(s, f(q.x), f(q.y), f(q.w), f(q.h), 3, 1.4f, 1.4f, {rgb(188, 200, 202), 0.34f, 0.012f});
    const C3 nero = rgb(24, 28, 34), scafo = rgb(70, 78, 86);
    for (int y = q.y + 3; y < q.y + q.h - 3; ++y)
        for (int x = q.x + 3; x < q.x + q.w - 3; ++x) {
            const float onda = po::MARE_Y + 1.1f * std::sin(f(x) * 0.42f) + 0.6f * std::sin(f(x) * 0.17f + 1);
            Punto& p = s.at(x, y);
            if (f(y) < onda) continue;
            const int fascia = std::min(3, (y - po::MARE_Y) / 17);
            static const C3 MARE[4] = {rgb(98, 152, 176), rgb(72, 124, 154), rgb(52, 100, 134), rgb(38, 80, 116)};
            p.col = f(y) < onda + 1.0f ? rgb(232, 242, 242) : MARE[fascia];
        }
    const auto dentro = [&](float x, float y) { return std::fabs(y - po::SCAFO_Y) <= sagoma(x) * po::SCAFO_MEZZO; };
    const auto vela = [](float x, float y) { return x >= 53 + (po::SCAFO_Y - po::SCAFO_MEZZO - y) * 0.10f && x <= 74 && y < po::SCAFO_Y - po::SCAFO_MEZZO + 1 && y >= 374; };
    const auto coda = [](float x, float y) { const float dy = std::fabs(y - po::SCAFO_Y); return x >= 142 + (dy - 5) * 0.35f && x <= 150 && dy <= 13; };
    const auto pieno = [&](float x, float y) { return dentro(x, y) || vela(x, y) || coda(x, y); };
    for (int y = 370; y <= 410; ++y)
        for (int x = 24; x <= 158; ++x) {
            const float px = f(x) + 0.5f, py = f(y) + 0.5f;
            if (!pieno(px, py)) continue;
            const bool orlo = !pieno(px - 1, py) || !pieno(px + 1, py) || !pieno(px, py - 1) || !pieno(px, py + 1);
            s.at(x, y).col = orlo ? nero : scafo * (1.25f - 0.05f * (py - f(po::SCAFO_Y))); s.at(x, y).grana = 0.02f;
        }
    for (int k = -5; k <= 5; ++k) if (std::abs(k) > 1) punto_col(s, 157.5f, f(po::SCAFO_Y) + 0.5f + f(k), nero, 1.0f);   // l'elica
    riga(s, 153, f(po::SCAFO_Y) + 0.5f, 157, f(po::SCAFO_Y) + 0.5f, nero);
    riga(s, 48, 379.5f, 60, 379.5f, nero, 1.4f);                                                                          // i piani della vela
    barre(s, po::VETRO_ALBERO, true, 4), barre(s, po::VETRO_PERISCOPIO, true, 4);
    // il cavo galleggiante, a tratti fra le sue luci
    for (std::size_t k = 0; k + 1 < po::FILO.size(); ++k) riga(s, f(po::FILO[k].x), f(po::FILO[k].y), f(po::FILO[k + 1].x), f(po::FILO[k + 1].y), nero, 1.0f);
    l.filo.resize(po::LUCI_FILO);
    for (int k = 0; k < po::LUCI_FILO; ++k) {
        const po::PuntoFilo& p = po::FILO[static_cast<std::size_t>(k)];
        spia_tonda(s, f(p.x), f(p.y), 2.2f, AMBRA, st.luci, l.filo[static_cast<std::size_t>(k)]);
    }
    // la boa col suo galleggiante e la frusta; il satellite coi pannelli
    l.tondi.resize(2);
    const float bx = po::LUCE_BOA.x, by = po::LUCE_BOA.y;
    riga(s, bx, by - 10, bx, by, nero, 1.0f);
    for (int j = 0; j < 9; ++j) for (int i = -3; i <= 3; ++i) if (std::abs(i) < 3 || (j > 0 && j < 8)) s.at(po::LUCE_BOA.x + i, po::LUCE_BOA.y + 4 + j).col = std::abs(i) == 3 || j == 0 || j == 8 ? nero : rgb(232, 146, 40);
    spia_tonda(s, bx, by, 3.0f, VERDE, st.luci, l.tondi[0]);
    const float sx = po::LUCE_SATELLITE.x, sy = po::LUCE_SATELLITE.y;
    for (const float v : {-1.0f, 1.0f})
        for (int i = 5; i <= 15; ++i) for (int j = -3; j <= 3; ++j) {
            Punto& p = s.at(static_cast<int>(sx + v * f(i)), static_cast<int>(sy) + j);
            p.col = i == 5 || i == 10 || i == 15 || j == -3 || j == 3 ? nero : rgb(58, 92, 156);
        }
    spia_tonda(s, sx, sy, 3.0f, CIANA, st.luci, l.tondi[1]);
    // il contametri del filo
    constexpr float CX = po::CONTAMETRI_X, CY = po::CONTAMETRI_Y, R = po::CONTAMETRI_R;
    quadrante(s, CX, CY, R, QUADRO, 4.5f);
    for (int k = 0; k <= 12; ++k) {
        const float g = -135.0f + 22.5f * f(k);
        tacca(s, CX, CY, g, R - (k % 4 == 0 ? 6.0f : 3.5f), R - 1.5f, BIANCO_INCISO, k % 2 ? 0.55f : 1.0f);
        if (k % 4 == 0) numero(s, CX, CY, g, R - 6, std::to_string(k / 2), BIANCO_INCISO, 1.0f);
    }
    velo(s, CX, CY, R);
    l.comuni.push_back({CX, CY, 18, C3{0.046f, 0.042f, 0.032f}, 1.2f, 20});
    for (const auto& r : po::LEVA) leva(s, r, st.leve);
}
void ricevitori(Scena& s, Luci& l) {
    piastra(s, po::PIASTRA_RICEVITORI, 58);
    for (int k = 0; k < po::POTENZA; ++k) strumento(s, po::strumento(k), l.comuni, false);
}

// ------------------------------------------------------------------------------------------------- al centro: la telescrivente
void telescrivente(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo &p = po::PIASTRA_TELEX, &v = po::VANO_CARTA, &c = po::CARTA, &r = po::RULLO, &g = po::GUIDA;
    pezzo(s, f(p.x), f(p.y), f(p.w), f(p.h), 7, 5.0f, 4.0f, {rgb(96, 104, 104), 0.20f, 0.05f}, true);
    pezzo(s, f(v.x - 4), f(v.y - 4), f(v.w + 8), f(v.h + 24), 5, 1.4f, 1.6f, CORNICE);
    pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h + 18), 3, -9.0f, 3.0f, {rgb(17, 18, 21), 0.12f, 0.02f});
    for (int x = v.x + 3; x < v.x + v.w - 3; ++x) for (int y = v.y + 2; y < c.y + c.h; ++y) if (x < c.x || x >= c.x + c.w) s.at(x, y).col = s.at(x, y).col * (0.7f + 0.3f * f((x / 2) % 2));
    // la carta: viene su dal rullo e se ne va dietro il bordo; i fori del trascinamento sui due margini
    ombra(s, f(c.x), f(c.y + 6), f(c.w), f(c.h - 10), 1, 6, 6, 6, 0.6f);
    for (int y = c.y; y < c.y + c.h; ++y)
        for (int x = c.x; x < c.x + c.w; ++x) {
            const float t = f(y - c.y) / f(c.h), u = (f(x - c.x) + 0.5f) / f(c.w) * 2 - 1;
            Punto& q = s.at(x, y);
            q = {};
            q.a_mano = true;
            q.nx = 0.10f * u + 0.012f * std::sin(f(x) * 0.09f + f(y) * 0.013f);                    // appena imbarcata
            q.ny = t < 0.06f ? -0.75f * (1 - t / 0.06f) : t > 0.92f ? 0.85f * liscio((t - 0.92f) / 0.08f) : -0.03f + 0.02f * std::sin(f(y) * 0.05f);
            q.nz = std::sqrt(std::max(0.15f, 1 - q.nx * q.nx - q.ny * q.ny));
            q.z = 3 - 5 * (t > 0.92f ? liscio((t - 0.92f) / 0.08f) : 0.0f); q.col = rgb(230, 222, 198) * (st.notte ? 0.52f : 1.0f); q.lucido = 0.03f; q.grana = 0.022f;
            const int riga_ = (y - po::TESTO_CARTA.y + 1000) / po::RIGA_CARTA;                      // le bande chiare e verdine del modulo continuo
            if (riga_ % 4 < 2) q.col = q.col * C3{0.93f, 0.985f, 0.94f};
            if (x == c.x + 9 || x == c.x + c.w - 10) if (y % 3 != 0) q.col = q.col * 0.80f;          // la perforazione dei margini
        }
    for (int y = c.y + 8; y < c.y + c.h - 4; y += po::RIGA_CARTA)
        for (const float x : {f(c.x) + 4.5f, f(c.x + c.w) - 4.5f})
            for (int j = -2; j <= 2; ++j) for (int i = -2; i <= 2; ++i) {
                const int px = static_cast<int>(x) + i, py = y + j;
                if (const float d = std::hypot(f(i), f(j)); d < 2.3f) { Punto& q = s.at(px, py); q.col = mix(q.col, rgb(20, 20, 23), std::clamp(2.5f - d, 0.0f, 1.0f)); q.lucido = 0; }
            }
    // il rullo di gomma coi due pomoli zigrinati
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) {
            const bool pomo = x < r.x + 9 || x >= r.x + r.w - 9;
            const float raggio = pomo ? f(r.h) / 2 : f(r.h) / 2 - 1.5f, q = (f(y) + 0.5f - f(r.y) - f(r.h) / 2) / raggio;
            if (std::fabs(q) > 1) continue;
            Punto& t = s.at(x, y);
            t = {};
            t.a_mano = true; t.nx = 0; t.ny = q * 0.92f; t.nz = std::sqrt(std::max(0.08f, 1 - q * q)); t.z = 5 + 6 * t.nz; t.col = pomo ? rgb(150, 154, 158) : rgb(38, 39, 43); t.lucido = pomo ? 0.7f : 0.22f; t.grana = 0.03f;
            if (pomo && (y - r.y) % 3 == 0) t.col = t.col * 0.6f;
            if (x == r.x + 9 || x == r.x + r.w - 10) t.col = rgb(10, 10, 12);
        }
    // la guida del carrello: due tondini lucidi e la cinghia dentata
    pezzo(s, f(g.x), f(g.y) - 1, f(g.w), f(g.h) + 2, 1, -3.0f, 1.0f, NERO_OPACO);
    for (int x = g.x + 1; x < g.x + g.w - 1; ++x)
        for (int j = 0; j < g.h; ++j) {
            Punto& t = s.at(x, g.y + j);
            if (j == 2 || j == 3) { t.col = (x / 2) % 2 ? rgb(20, 20, 22) : rgb(46, 46, 48); t.lucido = 0.1f; continue; }
            const float n = j < 2 ? f(j) - 0.5f : f(j) - 4.5f;
            t.a_mano = true; t.ny = n * 1.1f; t.nz = 0.8f; t.z = 6; t.col = ACCIAIO.col; t.lucido = 0.85f; t.grana = 0.01f;
        }
    // il cofano, con la targhetta e le luci
    const Rettangolo& k = po::COFANO;
    pezzo(s, f(k.x), f(k.y), f(k.w), f(k.h), 5, 4.0f, 3.0f, LAMIERA_CHIARA, true);
    viti(s, k, 5, 64, 1.8f);
    targa(s, *scritte, po::TARGA_TELEX.x, po::TARGA_TELEX.y, po::TARGA_TELEX.w, "", po::TARGA_TELEX.h);
    for (int n = 0; n < 9; ++n) for (const int x0 : {po::COFANO.x + 18, po::COFANO.x + po::COFANO.w - 72}) pezzo(s, f(x0 + n * 6), f(k.y + 5), 3, 11, 1.5f, -2.4f, 1.0f, NERO_OPACO);   // le feritoie dell'aria
    l.telex.resize(po::LUCI_TELEX);
    const C3 colori[po::LUCI_TELEX] = {VERDE, CIANA, ROSSA, AMBRA};
    for (int n = 0; n < po::LUCI_TELEX; ++n) targa_luce(s, po::luce_telex(n), colori[n], st.luci, l.telex[static_cast<std::size_t>(n)]);
}
void testina(Scena& s) {   // il carrello a sinistra: la cartuccia del nastro, la testina ad aghi, il cavo piatto
    const Rettangolo& t = po::TESTINA;
    const float x = f(t.x), y = f(t.y);
    ombra(s, x + 3, y + 6, 20, 21, 3, 3, 4, 3, 0.55f);
    pezzo(s, x + 2, y + 9, 24, 18, 3, 9.0f, 2.6f, {rgb(150, 148, 136), 0.35f, 0.03f}, true);
    pezzo(s, x + 4, y + 12, 20, 8, 2, 2.0f, 1.4f, {rgb(44, 46, 52), 0.4f, 0.02f});
    for (const float cx : {x + 8.0f, x + 20.0f}) { disco(s, cx, y + 16, 2.6f, 1.2f, 1.2f, {rgb(190, 192, 194), 0.5f, 0.02f}, true); disco(s, cx, y + 16, 0.9f, -1.0f, 0.6f, NERO_OPACO); }
    pezzo(s, x + 10, y + 1, 8, 10, 1.5f, 6.0f, 2.0f, ACCIAIO, true);              // il naso che batte sulla carta
    pezzo(s, x + 12, y + 1, 4, 4, 0.5f, 1.0f, 0.8f, {rgb(30, 30, 33), 0.3f, 0});
    for (int i = 0; i < 24; i += 2) for (int j = 0; j < 2; ++j) s.at(static_cast<int>(x) + 3 + i, static_cast<int>(y) + 23 + j).col = rgb(176, 178, 182);
}
void tastiera(Scena& s, const Caratteri& c, const Stato& st, Luci& l) {
    const Rettangolo& v = po::VASCA_TASTI;
    pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h), 4, -2.0f, 2.0f, {rgb(60, 66, 74), 0.16f, 0.05f});
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) {
        const Rettangolo r = po::tasto(k);
        tasto(s, c, r.x, r.y, r.w, r.h, {"", "", "", st.tasti}, l.tasti[static_cast<std::size_t>(k)], st.premuti ? 4.5f : 8.0f);
    }
}

// ------------------------------------------------------------------------------------------------- a destra
void orologio(Scena& s, Luci& l) {
    piastra(s, po::PIASTRA_OROLOGIO, 66);
    constexpr float CX = po::OROLOGIO_X, CY = po::OROLOGIO_Y, R = po::OROLOGIO_R;
    quadrante(s, CX, CY, R, {rgb(238, 236, 222), 0.30f, 0.01f}, 6.0f, OTTONE);
    // i settori di silenzio della sala radio: rossi a 15-18 e 45-48 (500 kHz), verdi a 00-03 e 30-33 (2182 kHz)
    for (const auto& [da, c] : {std::pair{0, rgb(56, 154, 84)}, {15, rgb(206, 48, 40)}, {30, rgb(56, 154, 84)}, {45, rgb(206, 48, 40)}})
        for (float g = f(da) * 6; g <= f(da + 3) * 6; g += 0.7f) for (float q = 14.0f; q < R - 6; q += 0.6f) punto_col(s, CX + std::sin(rad(g)) * q, CY - std::cos(rad(g)) * q, c, 0.62f);
    for (int k = 0; k < 60; ++k) tacca(s, CX, CY, f(k) * 6, R - (k % 5 ? 3.0f : 4.6f), R - 1.2f, INCHIOSTRO, k % 5 ? 0.6f : 1.2f);
    for (int h = 0; h < 24; h += 3) numero(s, CX, CY, f(h) * 15, R - 5.0f, std::to_string(h), INCHIOSTRO, 1.0f);   // ventiquattro ore in un giro
    for (float g = 0; g < 360; g += 1.0f) punto_col(s, CX + std::sin(rad(g)) * 24.5f, CY - std::cos(rad(g)) * 24.5f, INCHIOSTRO, 0.30f);
    velo(s, CX, CY, R);
    l.comuni.push_back({CX, CY, 24, C3{0.050f, 0.046f, 0.036f}, 1.2f, 30});
}
void regole(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_ROE, 72);
    targa(s, *scritte, po::TARGA_ROE.x, po::TARGA_ROE.y, po::TARGA_ROE.w, "", po::TARGA_ROE.h);
    l.roe.resize(po::CATEGORIE * po::STATI);
    const C3 colori[po::STATI] = {VERDE, AMBRA, ROSSA};
    for (int c = 0; c < po::CATEGORIE; ++c) {
        const Rettangolo r = po::riga_roe(c);
        if (c) riga(s, f(r.x + 4), f(r.y), f(r.x + r.w - 4), f(r.y), rgb(92, 98, 100), 0.7f);
        for (int k = 0; k < po::STATI; ++k) spia_tonda(s, f(po::luce_roe(c, k).x), f(po::luce_roe(c, k).y), 4.4f, colori[k], st.luci, l.roe[static_cast<std::size_t>(c * po::STATI + k)]);
    }
}
void guardia(Scena& s, int stato) {   // la vasca a strisce, il pulsante rosso, il coperchio che si alza
    const Rettangolo& r = po::GUARDIA;
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) {
            if (sd(f(x) + 0.5f, f(y) + 0.5f, f(r.x), f(r.y), f(r.w), f(r.h), 3) > 0) continue;
            Punto& q = s.at(x, y);
            q.col = ((x + y) / 6) % 2 ? rgb(226, 170, 28) : rgb(22, 22, 24); q.lucido = 0.22f; q.grana = 0.04f;
        }
    const float cx = f(r.x) + f(r.w) / 2, cy = f(r.y) + 50;
    pezzo(s, f(r.x + 5), f(r.y + 5), f(r.w - 10), f(r.h - 10), 3, 1.6f, 1.6f, LAMIERA_CHIARA);
    const Materiale rosso{rgb(196, 30, 24), 0.55f, 0.02f};
    if (stato == 0) {   // il coperchio abbassato: una conchiglia di plastica rossa, cernierata in alto
        ombra(s, f(r.x + 7), f(r.y + 14), f(r.w - 14), f(r.h - 24), 5, 4, 5, 5, 0.5f);
        pezzo(s, f(r.x + 7), f(r.y + 12), f(r.w - 14), f(r.h - 22), 5, 13.0f, 5.0f, rosso, true);
        pezzo(s, f(r.x + 11), f(r.y + 28), f(r.w - 22), f(r.h - 48), 4, -2.0f, 2.0f, rosso);
        for (int k = 0; k < 3; ++k) pezzo(s, cx - 7, f(r.y + r.h) - 19 + f(k) * 3, 14, 1.6f, 0.8f, 1.6f, 0.8f, {rgb(150, 22, 18), 0.4f, 0});
    } else {
        disco(s, cx, cy, 13.5f, 2.6f, 1.6f, ACCIAIO, true);
        disco(s, cx, cy, 11.0f, -2.0f, 1.2f, NERO_OPACO);
        disco(s, cx, cy, 9.8f, stato == 2 ? 2.6f : 7.0f, 3.0f, rosso, true);
        if (stato == 1) { disco(s, cx, cy, 7.0f, -1.2f, 2.0f, rosso); }
        pezzo(s, f(r.x + 6), f(r.y + 9), f(r.w - 12), 16, 3, 15.0f, 4.0f, rosso, true);                 // il coperchio alzato, visto di taglio
        for (int x = r.x + 10; x < r.x + r.w - 10; ++x) for (int j = 0; j < 3; ++j) s.at(x, r.y + 19 + j).col = rgb(108, 14, 12);
    }
    for (const float x : {f(r.x) + 8.0f, f(r.x + r.w) - 8.0f}) disco(s, x, f(r.y) + 11, 2.4f, 2.0f, 1.4f, ACCIAIO, true);   // la cerniera
}
void trasmettitore(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_TX, 78);
    targa(s, *scritte, po::TARGA_TX.x, po::TARGA_TX.y, po::TARGA_TX.w, "", po::TARGA_TX.h);
    const float cx = po::SELETTORE_X, cy = po::SELETTORE_Y, R = po::SELETTORE_R;
    for (int k = 0; k < po::TIPI; ++k) {
        const auto g = static_cast<float>(po::angolo_tipo(k));
        tacca(s, cx, cy, g, R + 3.5f, R + 6.5f, BIANCO_INCISO, 1.1f);
        stampa_c(s, *piccole, static_cast<int>(std::lround(cx + std::sin(rad(g)) * (R + 11))), static_cast<int>(std::lround(cy - std::cos(rad(g)) * (R + 11))) - 2, std::to_string(k + 1), rgb(26, 30, 36), 1.0f);
    }
    // la manopola a becco d'anatra: un corpo tondo con la barra che indica
    disco(s, cx, cy, R + 1.5f, 2.0f, 1.5f, BACHELITE);
    disco(s, cx, cy, R - 1, 3.0f, 2.0f, BACHELITE, true);
    const float a = rad(static_cast<float>(po::angolo_tipo(st.tipo)));
    for (int y = static_cast<int>(cy - R) - 3; y <= static_cast<int>(cy + R) + 3; ++y)
        for (int x = static_cast<int>(cx - R) - 3; x <= static_cast<int>(cx + R) + 3; ++x) {
            const float dx = f(x) + 0.5f - cx, dy = f(y) + 0.5f - cy, u = dx * std::sin(a) - dy * std::cos(a), v = dx * std::cos(a) + dy * std::sin(a);
            const float mezza = u < -R + 2 || u > R + 2 ? 0.0f : 5.6f - (u > 6 ? (u - 6) * 0.30f : 0.0f);
            if (std::fabs(v) > mezza || mezza <= 0) continue;
            Punto& q = s.at(x, y);
            const float n = v / (mezza + 0.3f);
            q.a_mano = true; q.nx = n * std::cos(a) * 0.9f; q.ny = n * std::sin(a) * 0.9f; q.nz = std::sqrt(std::max(0.08f, 1 - n * n * 0.85f)); q.z = 9 + 4 * q.nz; q.col = rgb(36, 36, 40); q.lucido = 0.5f; q.grana = 0.02f;
            if (std::fabs(v) < 0.9f && u > 2) q.col = rgb(244, 244, 236), q.lucido = 0.1f;
        }
    l.tipi.resize(po::TIPI);
    for (int k = 0; k < po::TIPI; ++k) targa_luce(s, po::tipo(k), CIANA, st.luci, l.tipi[static_cast<std::size_t>(k)], 0.32f);
    display(s, po::DISPLAY_DURATA, l.comuni);
    vetrino(s, po::VETRO_VIA);
    strumento(s, po::strumento(po::POTENZA), l.comuni, true);
    l.onda.resize(1);
    targa_luce(s, po::LUCE_ONDA, ROSSA, st.luci, l.onda[0], 0.6f);
    guardia(s, st.guardia);
}
void basso(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& r = po::PIASTRA_BASSA;
    piastra(s, r, 84);
    for (const int x : {772, 868}) { for (int y = r.y + 6; y < r.y + r.h - 6; ++y) { s.at(x, y).col = s.at(x, y).col * 0.45f; s.at(x + 1, y).col = s.at(x + 1, y).col * 1.35f; } }   // le tre sezioni
    barre(s, po::VETRO_SCARICO, false, po::VETRO_SCARICO.w / po::BARRE_SCARICO);
    l.copertura.resize(1);
    targa_luce(s, po::LUCE_COPERTURA, VERDE, st.luci, l.copertura[0], 0.4f);
    // la rastrelliera delle boe: quattro fori, la testa arancione dell'AN/BRT-6 col suo anello
    for (int k = 0; k < po::BOE; ++k) {
        const float x = f(po::boa(k).x), y = f(po::boa(k).y), R = po::BOA_R;
        disco(s, x, y, R + 1.6f, 1.6f, 1.2f, ACCIAIO, true);
        disco(s, x, y, R, -7.0f, 1.6f, {rgb(10, 11, 13), 0.1f, 0});
        if (!st.boe) continue;
        disco(s, x, y, R - 0.8f, 8.0f, 2.2f, {rgb(232, 126, 34), 0.35f, 0.02f}, true);
        disco(s, x, y, 4.6f, -1.6f, 1.2f, {rgb(214, 214, 206), 0.4f, 0.01f});
        for (int g = 0; g < 360; g += 6) if ((g / 6) % 10 < 7) punto_col(s, x + std::sin(rad(f(g))) * 6.0f, y - std::cos(rad(f(g))) * 6.0f, rgb(120, 54, 12), 0.7f);
        disco(s, x, y, 1.8f, 2.0f, 1.4f, NERO_OPACO, true);     // la frusta ripiegata
    }
    display(s, po::DISPLAY_RITARDO, l.comuni);
    manopola_continua(s, po::MANOPOLA_X, po::MANOPOLA_Y, po::MANOPOLA_R, f(st.giro) / f(po::GIRI_MANOPOLA));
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
    usura(d.s, 0, 34, W, 511, 0.5f, 47, {0, 0, 0, 0});
    esm(d.s, st, d.l);
    antenne(d.s, st, d.l);
    ricevitori(d.s, d.l);
    telescrivente(d.s, st, d.l);
    tastiera(d.s, c, st, d.l);
    monitor(d.s, po::MOBILE, po::SCHERMO, d.l.comuni, 60);
    orologio(d.s, d.l);
    regole(d.s, st, d.l);
    trasmettitore(d.s, st, d.l);
    basso(d.s, st, d.l);
    striscia(d.s);
    usura(d.s, 0, 0, W, 34, 0.55f, 31);
    if (st.testina) testina(d.s);
    return d;
}
std::vector<const std::vector<Lampada>*> accese(const Luci& l) {
    return tutte({&l.tasti, &l.spie, &l.minaccia, &l.bande, &l.filo, &l.tondi, &l.telex, &l.roe, &l.tipi, &l.onda, &l.copertura});
}

void consolle(const Caratteri& c, bool notte, const std::string& file) {
    std::vector<Ritaglio> v;
    const Sala luce = sala(notte);
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) {
        v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, luce), {}});
    };
    const auto n = [](int k) { return std::to_string(k); };
    const auto i = [](int k) { return static_cast<std::size_t>(k); };
    Stato zero;
    zero.testina = false;
    zero.notte = notte;
    const Disegno fermo = costruisci(c, zero);
    aggiungi("sfondo", fermo, {0, 0, W, H});
    {   // la testina scorre: si tengono solo i punti che cambiano, l'ombra compresa
        Stato x;
        x.notte = notte;
        const Disegno d = costruisci(c, x);
        aggiungi("testina", d, po::TESTINA);
        const auto sotto = illumina(fermo.s, fermo.l.comuni, po::TESTINA, {}, luce);
        Ritaglio& r = v.back();
        for (std::size_t k = 0; k < r.px.size(); ++k) {
            const C3 &a = r.px[k], &b = sotto[k];
            r.pieno.push_back(std::fabs(a.r - b.r) + std::fabs(a.g - b.g) + std::fabs(a.b - b.b) > 0.012f);
        }
    }
    {   // le luci accese, le leve in su, la rastrelliera vuota, il pulsante scoperto
        Stato x = zero;
        x.luci = x.leve = true;
        x.boe = false;
        x.guardia = 1;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::SPIE; ++k) aggiungi("spia" + n(k), d, largo_di(po::spia(k), 1), {&d.l.spie[i(k)]});
        aggiungi("minaccia", d, largo_di(po::LUCE_MINACCIA, 3), {&d.l.minaccia[0]});
        for (int k = 0; k < po::BANDE; ++k) aggiungi("banda" + n(k), d, largo_di(po::banda(k), 1), {&d.l.bande[i(k)]});
        for (int k = 0; k < po::LUCI_FILO; ++k) aggiungi("filo" + n(k), d, {po::FILO[i(k)].x - 4, po::FILO[i(k)].y - 4, 8, 8}, {&d.l.filo[i(k)]});
        for (int k = 0; k < 2; ++k) { const auto& p = k ? po::LUCE_SATELLITE : po::LUCE_BOA; aggiungi(k ? "satellite" : "boa", d, {p.x - 5, p.y - 5, 10, 10}, {&d.l.tondi[i(k)]}); }
        for (int k = 0; k < po::LUCI_TELEX; ++k) aggiungi("telex" + n(k), d, largo_di(po::luce_telex(k), 2), {&d.l.telex[i(k)]});
        for (int q = 0; q < po::CATEGORIE; ++q) for (int k = 0; k < po::STATI; ++k) aggiungi("roe" + n(q) + n(k), d, {po::luce_roe(q, k).x - 7, po::luce_roe(q, k).y - 7, 14, 14}, {&d.l.roe[i(q * po::STATI + k)]});
        for (int k = 0; k < po::TIPI; ++k) aggiungi("tipo" + n(k), d, largo_di(po::tipo(k), 1), {&d.l.tipi[i(k)]});
        aggiungi("onda", d, largo_di(po::LUCE_ONDA, 3), {&d.l.onda[0]});
        aggiungi("copertura", d, largo_di(po::LUCE_COPERTURA, 2), {&d.l.copertura[0]});
        for (int k = 0; k < 2; ++k) aggiungi("leva" + n(k), d, largo_di(po::LEVA[i(k)], 2));
        for (int k = 0; k < po::BOE; ++k) aggiungi("vuota" + n(k), d, {po::boa(k).x - 10, po::boa(k).y - 10, 20, 20});
        aggiungi("guardia1", d, po::GUARDIA);
        x.guardia = 2;
        aggiungi("guardia2", costruisci(c, x), po::GUARDIA);
    }
    for (const auto& [nome, quale, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
        Stato x = zero;
        x.tasti = quale;
        x.premuti = premuti;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + "_" + nome, d, largo_di(po::tasto(k), po::MARGINE_TASTO - 1), {&d.l.tasti[i(k)]});
    }
    for (int k = 0; k < po::GIRI_MANOPOLA; ++k) {
        Stato x = zero;
        x.giro = k;
        x.tipo = k % po::TIPI;
        const Disegno d = costruisci(c, x);
        for (int m = 0; m < po::MANOPOLE_ESM; ++m) aggiungi("manopola" + n(m) + "_" + n(k), d, largo_di({po::MANOPOLA_ESM_X[i(m)] - po::MANOPOLA_ESM_R, po::MANOPOLA_ESM_Y - po::MANOPOLA_ESM_R, 2 * po::MANOPOLA_ESM_R, 2 * po::MANOPOLA_ESM_R}, 4));
        aggiungi("manopola2_" + n(k), d, largo_di({po::MANOPOLA_X - po::MANOPOLA_R, po::MANOPOLA_Y - po::MANOPOLA_R, 2 * po::MANOPOLA_R, 2 * po::MANOPOLA_R}, 4));
        if (k < po::TIPI) aggiungi("selettore" + n(k), d, largo_di({po::SELETTORE_X - po::SELETTORE_R, po::SELETTORE_Y - po::SELETTORE_R, 2 * po::SELETTORE_R, 2 * po::SELETTORE_R}, 3));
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
                st.notte = notte;
                if (acceso) { st.luci = st.leve = true; st.boe = false; st.tasti = 1; st.giro = 4; st.tipo = 3; st.guardia = 1; }
                const Disegno d = costruisci(c, st);
                const auto px = illumina(d.s, d.l.comuni, {0, 0, W, H}, accese(d.l), sala(notte));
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
    std::thread a([&] { consolle(c, false, D + "/radio_688_giorno.con"); });
    consolle(c, true, D + "/radio_688_notte.con");
    a.join();
    return 0;
}
