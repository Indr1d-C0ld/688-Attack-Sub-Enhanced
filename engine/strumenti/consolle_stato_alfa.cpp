// Lo sfondo dello Stato dell'Alfa a 960x540 (roadmap 40): il pulto di «Ritm». Il vetro dello spaccato nella cornice di
// bachelite, il sinottico di smalto bianco (reattore «Gamma», rete «Tembr», impianti «Takt-T») con le lampade, i due strumenti
// e le finestre d'avaria, il televisore dei locali coi sette canali, i quadranti bianchi, i sei otsek con le scale di
// lampade e la porta di plexiglas, il registro a scarica di gas, lo schermo, i tasti. Senza scritte, coi pezzi che cambiano.
// Un file solo: il posto centrale dell'Alfa tiene la luce bianca anche di notte. La disposizione e' nostra (STIMA).
// Uso: consolle_stato_alfa [--prova] <cartella di uscita>      (scrive stato_alfa.con)
#include <cstdio>
#include <cstring>

#include "consolle_scrivi.hpp"
#include "pezzi_alfa.hpp"
#include "stato_alfa_posti.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_ritm;

namespace {

const Materiale SMALTO_BIANCO{rgb(234, 230, 212), 0.35f, 0.012f}, MOBILE_TV{rgb(74, 40, 24), 0.42f, 0.05f};
const C3 ROSSO_SCALA = rgb(186, 36, 30), VERDE_SCALA = rgb(46, 128, 74), GIALLO_SCALA = rgb(222, 170, 40), AZZURRO = rgb(58, 118, 180), BLU = rgb(84, 170, 255), LATTEA = rgb(255, 240, 206);

struct Stato {
    int tasti = 0, porte = 0;      // tasti: 0 spento, 1 acceso, 2 ambra; porte: 0 aperta, 1 si chiude, 2 chiusa
    int impianti = 0;              // il colore delle lampade del sinottico e delle squadre
    bool premuti = false, luci = false, scarse = false;   // scarse: l'ossigeno che manca, ambra; con `impianti` 2, rosso
};
using Gruppo_ = std::vector<std::vector<Lampada>>;
struct Luci {
    std::vector<Lampada> comuni;
    Gruppo_ tasti, spie, impianti, avarie, canali, nomi, livelli, squadre, porte;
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
void bombato(Scena& s, Rettangolo q, float curva = 1.0f) {
    for (int y = q.y; y < q.y + q.h; ++y)
        for (int x = q.x; x < q.x + q.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = ((f(x) + 0.5f - f(q.x)) / f(q.w) * 2 - 1) * curva; p.ny = ((f(y) + 0.5f - f(q.y)) / f(q.h) * 2 - 1) * curva;
        }
}
void architrave(Scena& s, const Stato& st, Luci& l) {
    targhetta(s, po::TARGA_SISTEMA);
    l.spie.resize(po::SPIE);
    const C3 colori[po::SPIE] = {BLU, ROSSA, AMBRA};
    for (int k = 0; k < po::SPIE; ++k) gemma(s, f(po::spia(k).x + 9), f(po::spia(k).y) + f(po::spia(k).h) / 2, po::SPIA_R, colori[k], st.luci, l.spie[z(k)]);
    for (int k = 0; k < po::MOSTRE; ++k) lampade_a_cifre(s, po::cifre(k), po::CIFRA_L, l.comuni);
    gemma(s, po::GEMMA_ACCESO_X, po::GEMME_Y, 4, VERDE, true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 7, static_cast<int>(x) + 3, 2.4f); vite(s, x, 26, static_cast<int>(x) + 9, 2.4f); }
}
void vetro_piatto(Scena& s, Rettangolo r) {   // una finestra a scarica di gas: la cornice nera, il vetro appena imbarcato
    pezzo(s, f(r.x - 4), f(r.y - 3), f(r.w + 8), f(r.h + 6), 3, 1.6f, 1.6f, CORNICE_NERA);
    pezzo(s, f(r.x - 1), f(r.y - 1), f(r.w + 2), f(r.h + 2), 1.5f, -3.0f, 1.4f, {rgb(16, 9, 7), 0.5f, 0});
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = (f(x) + 0.5f - f(r.x)) / f(r.w) * 2 - 1; q.ny = (f(y) + 0.5f - f(r.y)) / f(r.h) * 1.2f - 0.2f;
        }
}

// ------------------------------------------------------------------------------------------------- lo spaccato e il sinottico
void spaccato(Scena& s, Luci& l) {
    const Rettangolo &m = po::MOBILE_SPACCATO, &v = po::VETRO;
    ombra(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 2, 3, 3, 0.35f);
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 5.0f, 3.5f, CORNICE_NERA, true);
    pezzo(s, f(v.x - 3), f(v.y - 3), f(v.w + 6), f(v.h + 6), 4, -5.0f, 3.0f, {rgb(10, 12, 12), 0.4f, 0});
    bombato(s, v);
    viti(s, m, 4, 21, 1.8f);
    for (int k = 1; k < 6; ++k) for (const float y : {f(m.y) + 3.6f, f(m.y + m.h) - 4.0f}) vite(s, f(m.x) + f(m.w * k) / 6.0f, y, 30 + k, 1.6f);
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 11; ++i) l.comuni.push_back({f(v.x) + (f(i) + 0.5f) * f(v.w) / 11, f(v.y) + (f(j) + 0.5f) * f(v.h) / 4, 26, C3{0.010f, 0.042f, 0.085f}, 2.2f, 26});
}
void tratto(Scena& s, float x0, float y0, float x1, float y1, C3 c, float spesso) {   // una condotta dipinta sullo smalto
    const float L = std::max(1.0f, std::hypot(x1 - x0, y1 - y0)), nx = -(y1 - y0) / L, ny = (x1 - x0) / L;
    for (float q = -spesso / 2 + 0.25f; q < spesso / 2; q += 0.5f) riga(s, x0 + nx * q, y0 + ny * q, x1 + nx * q, y1 + ny * q, c, 1.0f);
}
void anello(Scena& s, float cx, float cy, float r, C3 c, float spesso) {
    for (float g = 0; g < 360; g += 2.0f) for (float q = r - spesso / 2; q <= r + spesso / 2; q += 0.5f) punto_col(s, cx + std::sin(rad(g)) * q, cy - std::cos(rad(g)) * q, c, 1.0f);
}
void campo(Scena& s, int x0, int y0, int x1, int y1, C3 c) { for (int y = y0; y < y1; ++y) for (int x = x0; x < x1; ++x) s.at(x, y).col = c; }
void strumentino(Scena& s, int k, Luci& l) {   // la potenza in percento, la temperatura del primario in gradi
    const float cx = f(po::strumento_x(k)), cy = po::STRUMENTO_Y, R = po::STRUMENTO_R;
    quadrante(s, cx, cy, R, SMALTO_BIANCO, 4.0f, CORNICE_NERA);
    for (int i = 0; i <= 10; ++i) {
        const auto g = static_cast<float>(po::angolo_strumento(i / 10.0));
        const bool rosso = k == 0 ? i >= 9 : i <= 1 || i >= 9;
        tacca(s, cx, cy, g, R - (i % 5 ? 4.0f : 6.0f), R - 1.2f, rosso ? ROSSO_SCALA : INCHIOSTRO, i % 5 ? 0.7f : 1.1f);
    }
    velo(s, cx, cy, R);
    l.comuni.push_back({cx, cy, 14, C3{0.05f, 0.046f, 0.034f}, 0.9f, 18});
}
void sinottico(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_SINOTTICO, 52);
    for (const auto& r : po::TARGA_GRUPPO) targhetta(s, r);
    const Rettangolo& q = po::QUADRO;
    pezzo(s, f(q.x - 2), f(q.y - 2), f(q.w + 4), f(q.h + 4), 5, 2.0f, 1.8f, CORNICE_NERA, true);
    pezzo(s, f(q.x + 1), f(q.y + 1), f(q.w - 2), f(q.h - 2), 3, -1.2f, 1.2f, SMALTO_BIANCO);
    const C3 nero = rgb(28, 30, 28), grigio = rgb(168, 170, 156);
    for (const int x : {754, 851}) for (int y = q.y + 6; y < q.y + q.h - 6; ++y) s.at(x, y).col = grigio;
    // «Gamma»: il reattore, i due rami del primario col generatore di vapore, la turbina, l'asse, l'elica
    constexpr float RX = 663, RY = 142;
    const C3 primario = rgb(206, 96, 40), vapore = rgb(196, 60, 50), condensa = AZZURRO;
    tratto(s, RX, RY - 14, RX + 26, RY - 14, primario, 3), tratto(s, RX, RY + 14, RX + 26, RY + 14, primario, 3);
    tratto(s, RX, RY - 14, RX, RY + 14, primario, 3);
    anello(s, RX, RY, 11.0f, nero, 2.0f);
    for (int y = -10; y <= 10; ++y) for (int x = -10; x <= 10; ++x) if (std::hypot(f(x), f(y)) < 9.6f) s.at(663 + x, 142 + y).col = rgb(232, 206, 150);
    for (int i = -2; i <= 2; ++i) if (i) tratto(s, RX + f(i) * 3.4f, RY - 16, RX + f(i) * 3.4f, RY - 7, nero, 1);          // le barre
    campo(s, 685, 122, 695, 163, nero), campo(s, 687, 124, 693, 161, rgb(226, 220, 190));                                  // il generatore di vapore
    for (int y = 126; y < 160; y += 4) for (int x = 687; x < 693; ++x) s.at(x, y + (x % 2)).col = primario;
    tratto(s, 695, 130, 706, 130, vapore, 2), tratto(s, 706, 130, 706, 137, vapore, 2);
    tratto(s, 695, 157, 716, 157, condensa, 2), tratto(s, 716, 151, 716, 157, condensa, 2);
    for (int x = 703; x < 730; ++x) {                                                                                     // la turbina, un trapezio
        const int h = 6 + (x - 703) * 6 / 26;
        for (int y = 142 - h; y <= 142 + h; ++y) s.at(x, y).col = x == 703 || x == 729 || std::abs(y - 142) >= h - 1 ? nero : rgb(204, 208, 190);
    }
    tratto(s, 730, 142, 746, 142, nero, 3);
    for (int j = -12; j <= 12; ++j) if (std::abs(j) > 1) for (int i = 0; i < (std::abs(j) > 9 || std::abs(j) < 4 ? 2 : 4); ++i) s.at(745 + i, 142 + j).col = nero;
    // «Tembr»: la sbarra con le sue derivazioni; «Takt-T»: la tubazione, una valvola per ramo
    tratto(s, po::SBARRA_X, 62, po::SBARRA_X, 169, ROSSO_SCALA, 3);
    tratto(s, po::TUBO_X, 68, po::TUBO_X, 161, AZZURRO, 3);
    for (int k = 0; k < po::SISTEMI_; ++k) {
        const po::PuntoStato p = po::lampada(k);
        if (p.x == 776) tratto(s, po::SBARRA_X, f(p.y), 772, f(p.y), nero, 1);
        else if (p.x == 876) {
            tratto(s, po::TUBO_X, f(p.y), 872, f(p.y), AZZURRO, 2);
            for (int i = -3; i <= 3; ++i) for (int j = -std::abs(i); j <= std::abs(i); ++j) s.at(867 + i, p.y + j).col = nero;
        }
    }
    l.impianti.resize(po::SISTEMI_);
    const C3 colori[] = {VERDE, AMBRA, ROSSA};
    for (int k = 0; k < po::SISTEMI_; ++k) spia_tonda(s, f(po::lampada(k).x), f(po::lampada(k).y), po::LAMPADA_R, colori[st.impianti], st.luci, l.impianti[z(k)]);
    for (int k = 0; k < po::STRUMENTI; ++k) strumentino(s, k, l);
    l.avarie.resize(po::AVARIE);
    for (int k = 0; k < po::AVARIE; ++k) targa_luce(s, po::avaria(k), ROSSA, st.luci, l.avarie[z(k)], 0.32f);
}

// ------------------------------------------------------------------------------------------------- il televisore, i quadranti
void televisore(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo &m = po::MOBILE_TV, &q = po::LENTE;
    ombra(s, f(m.x), f(m.y), f(m.w), f(m.h), 10, 2, 3, 3, 0.4f);
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 10, 6.0f, 5.0f, MOBILE_TV, true);
    pezzo(s, f(q.x - 7), f(q.y - 6), f(q.w + 14), f(q.h + 11), 12, 1.5f, 1.5f, ARGENTO, true);
    pezzo(s, f(q.x - 5), f(q.y - 4), f(q.w + 10), f(q.h + 7), 10, -7.0f, 4.0f, {rgb(12, 12, 13), 0.4f, 0});
    bombato(s, q, 1.15f);
    l.canali.resize(po::CANALI);
    for (int k = 0; k < po::CANALI; ++k) targa_luce(s, po::canale(k), k == po::OTSEK ? VERDE : AMBRA, st.luci, l.canali[z(k)], 0.25f);
    for (const float x : {f(m.x) + 6, f(m.x + m.w) - 6}) for (const float y : {f(m.y) + 6, f(m.y + m.h) - 6}) vite(s, x, y, static_cast<int>(x + y), 1.8f);
    for (int j = 0; j < 3; ++j) for (int i = 0; i < 5; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 5, f(q.y) + (f(j) + 0.5f) * f(q.h) / 3, 34, C3{0.050f, 0.058f, 0.064f}, 1.7f, 24});
}
void quadranti(Scena& s, Luci& l) {
    pannello(s, po::PIASTRA_QUADRANTI, 80);
    constexpr float R = po::QUADRANTE_R, CY = po::QUADRANTE_Y;
    const auto arco = [&](float cx, double da, double a, C3 c) {
        for (double g = da; g <= a; g += 0.7) for (float q = R - 3.4f; q < R - 1.2f; q += 0.5f) punto_col(s, cx + std::sin(rad(static_cast<float>(g))) * q, CY - std::cos(rad(static_cast<float>(g))) * q, c, 0.95f);
    };
    for (int k = 0; k < po::QUADRANTI; ++k) {
        const float cx = f(po::quadrante_x(k));
        quadrante(s, cx, CY, R, SMALTO_BIANCO, 4.6f, CORNICE_NERA);
        if (k == posti_stato::Q_QUOTA) {
            arco(cx, po::angolo_quota(po::COLLAUDO_M), po::angolo_quota(po::FONDO_QUOTA_M), ROSSO_SCALA);
            for (int m = 0; m <= 600; m += 50) {
                const auto g = static_cast<float>(po::angolo_quota(m));
                tacca(s, cx, CY, g, R - (m % 100 ? 5.0f : 7.0f), R - 1.5f, INCHIOSTRO, m % 100 ? 0.6f : 1.0f);
                if (m % 200 == 0) numero(s, cx, CY, g, R - 7.5f, std::to_string(m / 100), INCHIOSTRO, 1.0f);
            }
        } else if (k == posti_stato::Q_ASSETTO) {
            for (int a = -30; a <= 30; a += 5) {
                const auto g = static_cast<float>(posti_stato::angolo_assetto(a));
                tacca(s, cx, CY, g, R - (a % 15 ? 4.5f : 7.0f), R - 1.5f, std::abs(a) > 20 ? ROSSO_SCALA : INCHIOSTRO, a % 15 ? 0.7f : 1.1f);
                if (std::abs(a) == 15) numero(s, cx, CY, g, R - 7.5f, "15", INCHIOSTRO, 1.0f);
            }
            for (const float v : {-1.0f, 1.0f}) riga(s, cx + v * (R - 8), CY, cx + v * 9, CY, INCHIOSTRO, 0.35f);
        } else {
            arco(cx, posti_stato::angolo_frazione(0), posti_stato::angolo_frazione(0.25), ROSSO_SCALA);
            arco(cx, posti_stato::angolo_frazione(0.25), posti_stato::angolo_frazione(0.5), GIALLO_SCALA);
            arco(cx, posti_stato::angolo_frazione(0.5), posti_stato::angolo_frazione(1), VERDE_SCALA);
            for (int m = 0; m <= 10; ++m) {
                const auto g = static_cast<float>(posti_stato::angolo_frazione(m / 10.0));
                tacca(s, cx, CY, g, R - (m % 5 ? 5.0f : 7.0f), R - 1.5f, INCHIOSTRO, m % 5 ? 0.6f : 1.0f);
                if (m % 5 == 0) numero(s, cx, CY, g, R - 7.5f, std::to_string(m * 10), INCHIOSTRO, 1.0f);
            }
        }
        velo(s, cx, CY, R);
        l.comuni.push_back({cx, CY, 20, C3{0.05f, 0.046f, 0.034f}, 1.0f, 24});
    }
}

// ------------------------------------------------------------------------------------------------- gli otsek
void simbolo(Scena& s, int cx, int y, int quale) {   // la goccia, la fiamma, il fumo, l'ossigeno: 7x7 pixel
    static constexpr const char* DISEGNO[po::LIVELLI][7] = {{"...#...", "..###..", "..###..", ".#####.", ".#####.", ".#####.", "..###.."},
                                                          {"..#....", "..##.#.", ".####..", ".#####.", "###.###", "##...##", ".##.##."},
                                                          {".......", "..###..", ".#####.", "#######", "#######", ".......", "#.##.##"},
                                                          {"###....", "#.#....", "#.#....", "#.#.##.", "###...#", ".....#.", "....###"}};
    for (int j = 0; j < 7; ++j) for (int i = 0; i < 7; ++i) if (DISEGNO[quale][j][i] == '#') s.at(cx - 3 + i, y + j).col = INCHIOSTRO;
}
void otsek(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_OTSEK, 64);
    targhetta(s, po::TARGA_OTSEK);
    l.nomi.resize(po::OTSEK), l.livelli.resize(po::LIVELLI), l.squadre.resize(1), l.porte.resize(po::OTSEK);
    const C3 colori[po::LIVELLI] = {BLU, ROSSA, LATTEA, VERDE}, squadre[] = {VERDE, AMBRA, BLU};
    for (int c = 0; c < po::OTSEK; ++c) {
        targa_luce(s, po::nome_otsek(c), st.impianti == 2 ? ROSSA : AMBRA, st.luci, l.nomi[z(c)], 0.30f);
        const Rettangolo v = po::scala(c);
        pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h), 3, -1.6f, 1.4f, {rgb(44, 48, 44), 0.18f, 0.03f});
        for (int k = 0; k < po::LIVELLI; ++k) {
            for (int n = 0; n < po::LAMPADE; ++n) {   // si accende solo la quarta del primo otsek: le altre sono lei, spostata
                const po::PuntoStato p = po::lampada_livello(c, k, n);
                spia_tonda(s, f(p.x), f(p.y) - 0.5f, 2.6f, k == 3 && st.scarse ? (st.impianti == 2 ? ROSSA : AMBRA) : colori[k], st.luci && c == 0 && n == 3, l.livelli[z(k)]);
            }
            simbolo(s, po::lampada_livello(c, k, 0).x, v.y + v.h + 3, k);
        }
        for (int k = 0; k < po::SQUADRE; ++k) spia_tonda(s, f(po::squadra(c, k).x), f(po::squadra(c, k).y), po::SQUADRA_R, squadre[st.impianti], st.luci && c == 0 && k == 0, l.squadre[0]);
        tasto_plexi(s, po::porta(c), c == po::COMANDO ? Plexi::nero : st.porte == 2 ? Plexi::rosso : Plexi::bianco, st.porte == 1 ? 2 : st.porte ? 1 : 0, false, l.porte[z(c)]);
    }
}
void sistemi(Scena& s, Luci& l) {
    pannello(s, po::PIASTRA_SISTEMI, 48);
    targhetta(s, po::TARGA_SISTEMI);
    vetro_piatto(s, po::VETRO_SISTEMI);
    for (int j = 0; j < 2; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(po::VETRO_SISTEMI.x) + 24 + f(i) * 48, f(po::VETRO_SISTEMI.y) + 32 + f(j) * 62, 24, rgb(255, 118, 36), 0.045f, 30});
}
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
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 4, 34, C3{0.020f, 0.070f, 0.034f}, 2.4f, 24});
}
void tastiera(Scena& s, const Stato& st, Luci& l) {
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) tasto_plexi(s, po::tasto(k), k == 6 ? Plexi::rosso : k >= 13 || k == 4 || k == 5 ? Plexi::nero : Plexi::bianco, st.tasti, st.premuti, l.tasti[z(k)]);
}

struct Disegno { Scena s; Luci l; };
Disegno costruisci(const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    spaccato(d.s, d.l);
    sinottico(d.s, st, d.l);
    quadranti(d.s, d.l);
    otsek(d.s, st, d.l);
    sistemi(d.s, d.l);
    schermo(d.s, d.l);
    pezzo(d.s, f(po::VASCA_TASTI.x), f(po::VASCA_TASTI.y), f(po::VASCA_TASTI.w), f(po::VASCA_TASTI.h), 4, -1.5f, 1.6f, VERDINO);
    usura(d.s, 0, 0, W, 34, 0.4f, 21);
    usura(d.s, 0, 34, W, 511, 0.45f, 22, {0, 0, 0, 0});
    televisore(d.s, st, d.l);
    tastiera(d.s, st, d.l);
    striscia(d.s);
    return d;
}
std::vector<const std::vector<Lampada>*> accese(const Luci& l) { return tutte({&l.tasti, &l.spie, &l.impianti, &l.avarie, &l.canali, &l.nomi, &l.livelli, &l.squadre, &l.porte}); }

void consolle(const std::string& file) {
    std::vector<Ritaglio> v;
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) {
        v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, LUCE), {}});
    };
    // una luce tonda: solo il suo cerchio, che l'alone non faccia un quadrato
    const auto tonda = [&](const std::string& nome, const Disegno& d, float cx, float cy, float raggio, const std::vector<Lampada>& sue) {
        const int R = static_cast<int>(std::ceil(raggio)) + 1, x0 = static_cast<int>(std::floor(cx)) - R, y0 = static_cast<int>(std::floor(cy)) - R;
        aggiungi(nome, d, {x0, y0, 2 * R + 1, 2 * R + 1}, {&sue});
        Ritaglio& r = v.back();
        for (int y = 0; y < r.r.h; ++y) for (int x = 0; x < r.r.w; ++x) r.pieno.push_back(std::hypot(f(x0 + x) + 0.5f - cx, f(y0 + y) + 0.5f - cy) <= raggio);
    };
    const auto n = [](int k) { return std::to_string(k); };
    aggiungi("sfondo", costruisci({}), {0, 0, W, H});
    for (int q = 0; q < 3; ++q) {   // le luci accese, un colore alla volta
        Stato x;
        x.luci = true;
        x.impianti = q;
        x.scarse = q > 0;
        const Disegno d = costruisci(x);
        tonda("impianto_" + n(q), d, f(po::lampada(0).x), f(po::lampada(0).y), 5.4f, d.l.impianti[0]);
        tonda("squadra_" + n(q), d, f(po::squadra(0, 0).x), f(po::squadra(0, 0).y), 5.4f, d.l.squadre[0]);
        const auto livello = [&](const std::string& nome, int k) { tonda(nome, d, f(po::lampada_livello(0, k, 3).x), f(po::lampada_livello(0, k, 3).y) - 0.5f, 3.6f, d.l.livelli[z(k)]); };
        if (q) livello("livello_3" + n(q), 3);                     // l'ossigeno scarso, poi pericoloso
        else for (int k = 0; k < po::LIVELLI; ++k) livello("livello_" + n(k), k);
        if (q) for (int k = 0; k < po::OTSEK; ++k) aggiungi("nome" + n(k) + "_" + n(q - 1), d, largo_di(po::nome_otsek(k), 2), {&d.l.nomi[z(k)]});
        if (q) continue;
        for (int k = 0; k < po::SPIE; ++k) tonda("spia" + n(k), d, f(po::spia(k).x + 9), f(po::spia(k).y) + f(po::spia(k).h) / 2, po::SPIA_R + 4.0f, d.l.spie[z(k)]);
        for (int k = 0; k < po::AVARIE; ++k) aggiungi("avaria" + n(k), d, largo_di(po::avaria(k), 1), {&d.l.avarie[z(k)]});
        for (int k = 0; k < po::CANALI; ++k) aggiungi("canale" + n(k), d, largo_di(po::canale(k), 1), {&d.l.canali[z(k)]});
    }
    for (int q = 1; q < 3; ++q) {
        Stato x;
        x.porte = q;
        const Disegno d = costruisci(x);
        for (int k = 0; k < po::OTSEK; ++k) if (k != po::COMANDO) aggiungi("porta" + n(k) + "_" + n(q), d, largo_di(po::porta(k), 3), {&d.l.porte[z(k)]});
    }
    for (int quale = 0; quale < 3; ++quale) {
        Stato x;
        x.tasti = quale == 2 ? 0 : quale + 1;
        x.premuti = quale == 2;
        const Disegno d = costruisci(x);
        const char* nome[] = {"_acceso", "_ambra", "_premuto"};
        for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + nome[quale], d, largo_di(po::tasto(k), po::MARGINE_TASTO - 1), {&d.l.tasti[z(k)]});
    }
    scrivi(file, v, 256 - po::N_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

void prova(const std::string& cartella) {   // gli sfondi a colori pieni, spenti e accesi
    for (const bool su : {false, true}) {
        Stato st;
        if (su) { st.luci = true; st.tasti = 1; st.porte = 2; st.impianti = 1; }
        const Disegno d = costruisci(st);
        const auto px = illumina(d.s, d.l.comuni, {0, 0, W, H}, accese(d.l), LUCE);
        std::ofstream o(cartella + (su ? "/stato_acceso.ppm" : "/stato_spento.ppm"), std::ios::binary);
        o << "P6\n" << W << " " << H << "\n255\n";
        for (const C3& p : px)
            for (const float y : {p.r, p.g, p.b}) o.put(static_cast<char>(static_cast<unsigned char>(std::lround(std::pow(std::clamp(y, 0.0f, 1.0f), 1 / 2.2f) * 255.0f))));
    }
}

}  // namespace

int main(int argc, char** argv) {
    const bool solo = argc > 2 && !std::strcmp(argv[1], "--prova");
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", D = argv[argc - 1];
    const Font i7 = Font::carica(FO + "incisione688_7.fnt"), i5 = Font::carica(FO + "incisione960_5.fnt");
    scritte = &i7;
    piccole = &i5;
    if (solo) prova(D); else consolle(D + "/stato_alfa.con");
    return 0;
}
