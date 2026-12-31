// Lo sfondo della Radio dell'Alfa a 960x540 (roadmap 40): il pulto di «Molnija» e «Bulava» con la sezione «Bukhta». La
// telescrivente di ghisa verde con la carta grigia, lo smalto delle antenne, il tubo tondo dei rilevamenti, le nove bande a
// lampade, l'oscilloscopio, il registro a scarica di gas, l'orologio nero di Mosca, le regole a tessere, il trasmettitore
// col pulsante in gabbia, i tasti di plexiglas. Senza scritte, coi pezzi che cambiano. Un file solo: il posto centrale
// dell'Alfa tiene la luce bianca anche di notte. La disposizione e' nostra (STIMA).
// Uso: consolle_radio_alfa [--prova] <cartella di uscita>      (scrive radio_alfa.con)
#include <cstdio>
#include <cstring>

#include "consolle_scrivi.hpp"
#include "pezzi_alfa.hpp"
#include "radio_alfa_posti.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_molnija;

namespace {

const Materiale SMALTO_BIANCO{rgb(234, 230, 212), 0.35f, 0.012f}, GHISA{rgb(70, 86, 72), 0.30f, 0.11f}, GHISA_CHIARA{rgb(96, 112, 94), 0.34f, 0.09f};
const C3 ROSSO_SCALA = rgb(186, 36, 30), VERDE_SCALA = rgb(46, 128, 74), AZZURRO = rgb(70, 128, 186), LATTEA = rgb(255, 240, 206);

struct Stato {
    int tasti = 0, tipi = 0;                    // 0 spento, 1 acceso, 2 ambra
    bool premuti = false, luci = false, leve = false, boe = true, testina = true;
    int giro = 0, guardia = 0;                  // la gabbietta: 0 chiusa, 1 alzata, 2 il pulsante a fondo
};
using Gruppo_ = std::vector<std::vector<Lampada>>;
struct Luci {
    std::vector<Lampada> comuni;
    Gruppo_ tasti, tipi, spie, minaccia, bande, filo, boa, telex, roe, onda;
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
    const C3 colori[po::SPIE] = {VERDE, ROSSA, AMBRA};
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
void tubo_tondo(Scena& s, int cx, int cy, int r, float ghiera, std::vector<Lampada>& l, float forza) {
    quadrante(s, f(cx), f(cy), f(r), {rgb(7, 10, 9), 0.95f, 0.0f}, ghiera, CORNICE_NERA);
    for (int y = cy - r; y <= cy + r; ++y)
        for (int x = cx - r; x <= cx + r; ++x) {
            const float u = (f(x) + 0.5f - f(cx)) / f(r), v = (f(y) + 0.5f - f(cy)) / f(r);
            if (std::hypot(u, v) >= 0.985f) continue;
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = u * 0.8f; q.ny = v * 0.8f;
        }
    l.push_back({f(cx), f(cy), f(r) * 0.6f, C3{0.020f, 0.070f, 0.030f}, forza, f(r) * 0.75f});
}
void lampadina(Scena& s, Rettangolo r, C3 c, bool su, std::vector<Lampada>& l) {   // la spia tonda a sinistra della sua scritta
    spia_tonda(s, f(r.x) + 7.5f, f(r.y) + f(r.h) / 2, 4.0f, c, su, l);
}

// ------------------------------------------------------------------------------------------------- la telescrivente
void telescrivente(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo &p = po::PIASTRA_TELEX, &v = po::VANO_CARTA, &c = po::CARTA, &r = po::RULLO, &g = po::GUIDA, &k = po::COFANO;
    ombra(s, f(p.x), f(p.y), f(p.w), f(p.h), 12, 2, 3, 3, 0.4f);
    pezzo(s, f(p.x), f(p.y), f(p.w), f(p.h), 12, 6.0f, 5.0f, GHISA, true);
    pezzo(s, f(v.x - 4), f(v.y - 3), f(v.w + 8), f(v.h + 24), 8, 1.8f, 2.2f, GHISA_CHIARA, true);
    pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h + 18), 5, -10.0f, 3.5f, {rgb(20, 21, 20), 0.12f, 0.02f});
    // la carta grigia di seconda scelta: le fibre, un filo di sporco, il bordo tagliato a mano
    ombra(s, f(c.x), f(c.y + 6), f(c.w), f(c.h - 10), 1, 6, 6, 6, 0.6f);
    for (int y = c.y; y < c.y + c.h; ++y)
        for (int x = c.x; x < c.x + c.w; ++x) {
            const float bordo = 0.8f * rumore(f(y) * 0.11f, 3.0f, 71), destro = 0.8f * rumore(f(y) * 0.13f, 9.0f, 72);
            if (f(x) < f(c.x) + bordo || f(x) > f(c.x + c.w) - 1 - destro) continue;
            const float t = f(y - c.y) / f(c.h), u = (f(x - c.x) + 0.5f) / f(c.w) * 2 - 1;
            Punto& q = s.at(x, y);
            q = {};
            q.a_mano = true;
            q.nx = 0.13f * u + 0.014f * std::sin(f(x) * 0.07f + f(y) * 0.021f);
            q.ny = t < 0.06f ? -0.75f * (1 - t / 0.06f) : t > 0.92f ? 0.85f * liscio((t - 0.92f) / 0.08f) : 0.02f * std::sin(f(y) * 0.06f);
            q.nz = std::sqrt(std::max(0.15f, 1 - q.nx * q.nx - q.ny * q.ny));
            q.z = 3 - 5 * (t > 0.92f ? liscio((t - 0.92f) / 0.08f) : 0.0f);
            q.col = rgb(214, 211, 198) * (0.965f + 0.05f * rumore(f(x) * 0.030f, f(y) * 0.045f, 73)); q.lucido = 0.02f; q.grana = 0.030f;
            const float h = hash(x / 3, y, 74);
            if (h > 0.985f) q.col = q.col * 0.86f; else if (h < 0.010f) q.col = q.col * 1.07f;   // le fibre di legno
        }
    // la barra che la stende, coi due rulli gommati
    pezzo(s, f(c.x - 6), f(c.y + c.h) - 13, f(c.w + 12), 3, 1.5f, 5.0f, 1.4f, ACCIAIO, true);
    // il rullo nero coi pomoli di bachelite
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) {
            const bool pomo = x < r.x + 9 || x >= r.x + r.w - 9;
            const float raggio = pomo ? f(r.h) / 2 : f(r.h) / 2 - 1.5f, q = (f(y) + 0.5f - f(r.y) - f(r.h) / 2) / raggio;
            if (std::fabs(q) > 1) continue;
            Punto& t = s.at(x, y);
            t = {};
            t.a_mano = true; t.ny = q * 0.92f; t.nz = std::sqrt(std::max(0.08f, 1 - q * q)); t.z = 5 + 6 * t.nz; t.col = pomo ? rgb(92, 44, 24) : rgb(34, 34, 34); t.lucido = pomo ? 0.6f : 0.20f; t.grana = 0.03f;
            if (pomo && (x - r.x) % 3 == 0) t.col = t.col * 0.55f;
        }
    // la cremagliera del carrello
    pezzo(s, f(g.x), f(g.y) - 1, f(g.w), f(g.h) + 2, 1, -3.0f, 1.0f, NERO_OPACO);
    for (int x = g.x + 1; x < g.x + g.w - 1; ++x)
        for (int j = 0; j < g.h; ++j) {
            Punto& t = s.at(x, g.y + j);
            const bool dente = j < 3 && x % 4 < 2;
            t.a_mano = true; t.ny = j < 3 ? -0.3f : 0.5f; t.nz = 0.85f; t.z = 5; t.col = dente ? rgb(34, 32, 28) : OTTONE.col * 0.85f; t.lucido = 0.6f; t.grana = 0.02f;
        }
    pezzo(s, f(k.x), f(k.y), f(k.w), f(k.h), 8, 3.0f, 3.0f, GHISA_CHIARA, true);
    viti(s, k, 6, 64, 1.8f);
    targhetta(s, po::TARGA_TELEX);
    for (int n = 0; n < 9; ++n) for (const int x0 : {k.x + 20, k.x + k.w - 72}) pezzo(s, f(x0 + n * 6), f(k.y + 5), 3, 11, 1.5f, -2.4f, 1.0f, NERO_OPACO);
    l.telex.resize(po::LUCI_TELEX);
    const C3 colori[po::LUCI_TELEX] = {VERDE, LATTEA, ROSSA, AMBRA};
    for (int n = 0; n < po::LUCI_TELEX; ++n) lampadina(s, po::luce_telex(n), colori[n], st.luci, l.telex[z(n)]);
}
void testina(Scena& s) {   // il ventaglio delle leve coi caratteri, il nastro rosso e nero sulle due bobine
    const Rettangolo& t = po::TESTINA;
    const float x = f(t.x), y = f(t.y), cx = x + f(t.w) / 2;
    ombra(s, x + 2, y + 8, f(t.w) - 6, 22, 4, 3, 4, 3, 0.55f);
    pezzo(s, x + 1, y + 13, f(t.w) - 2, 18, 5, 8.0f, 2.6f, {rgb(44, 46, 44), 0.4f, 0.03f}, true);
    for (int g = -66; g <= 66; g += 6) for (float q = 4; q < 15; q += 0.5f) punto_col(s, cx + std::sin(rad(f(g))) * q, y + 28 - std::cos(rad(f(g))) * q, rgb(176, 178, 172), g % 12 ? 0.55f : 0.95f);
    for (const float bx : {x + 6.5f, x + f(t.w) - 6.5f}) {
        disco(s, bx, y + 13, 5.6f, 3.0f, 1.4f, ACCIAIO, true);
        disco(s, bx, y + 13, 4.2f, -1.0f, 0.8f, {rgb(26, 24, 26), 0.2f, 0.02f});
        disco(s, bx, y + 13, 1.4f, 1.4f, 0.8f, OTTONE, true);
    }
    for (int i = 9; i < t.w - 9; ++i) for (int j = 0; j < 4; ++j) { Punto& q = s.at(t.x + i, t.y + 7 + j); q.col = j < 2 ? rgb(30, 28, 32) : rgb(168, 28, 24); q.lucido = 0.1f; q.grana = 0.04f; }
    pezzo(s, cx - 3, y + 3, 6, 9, 1, 5.0f, 1.6f, ACCIAIO, true);                  // la guida dove batte il carattere
    pezzo(s, cx - 1.5f, y + 4, 3, 3, 0.5f, -1.5f, 0.6f, NERO_OPACO);
}

// ------------------------------------------------------------------------------------------------- le antenne
void leva(Scena& s, Rettangolo r, bool su) {   // l'interruttore a coltello in piccolo: la forcella d'ottone, il pomello nero
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 3, 2.0f, 1.6f, {rgb(92, 44, 24), 0.4f, 0.04f});
    const float cx = f(r.x) + f(r.w) / 2, alto = f(r.y) + 6, basso = f(r.y + r.h) - 6, mezzo = (alto + basso) / 2, y1 = su ? alto : basso;
    for (const float y : {alto, basso}) for (const float d : {-4.0f, 4.0f}) pezzo(s, cx + d - 1.5f, y - 3, 3, 6, 1, 4.0f, 1.2f, OTTONE, true);
    for (const float d : {-5.0f, 5.0f}) disco(s, cx + d, mezzo, 2.2f, 3.0f, 1.2f, OTTONE, true);
    ombra(s, cx - 3, std::min(mezzo, y1), 6, std::fabs(y1 - mezzo), 2, 3, 4, 3, 0.5f);
    pezzo(s, cx - 2, std::min(mezzo, y1), 4, std::fabs(y1 - mezzo), 1, 8.0f, 1.4f, OTTONE, true);
    ombra(s, cx - 6, y1 - 5, 12, 10, 5, 3, 4, 3, 0.5f);
    pezzo(s, cx - 7, y1 - 4.5f, 14, 9, 4.5f, 12.0f, 3.5f, {rgb(26, 26, 28), 0.6f, 0.01f}, true);
}
float mezzo_scafo(float u) {   // u da 0 a prua a 1 a poppa: la goccia del 705
    if (u < 0.16f) return std::sqrt(std::max(0.0f, 1 - std::pow(1 - u / 0.16f, 2.0f)));
    return u < 0.58f ? 1.0f : std::max(0.10f, 1 - std::pow((u - 0.58f) / 0.42f, 1.7f));
}
void barre(Scena& s, Rettangolo r) {
    vetrino(s, r);
    for (int y = r.y + 4; y < r.y + r.h; y += 4) for (int x = r.x; x < r.x + r.w; ++x) s.at(x, y).col = rgb(24, 30, 26);
}
void antenne(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_ANTENNE, 52);
    targhetta(s, po::TARGA_ANTENNE);
    const Rettangolo& q = po::QUADRO_ANTENNE;
    pezzo(s, f(q.x - 2), f(q.y - 2), f(q.w + 4), f(q.h + 4), 5, 2.0f, 1.8f, CORNICE_NERA, true);
    pezzo(s, f(q.x + 1), f(q.y + 1), f(q.w - 2), f(q.h - 2), 3, -1.2f, 1.2f, SMALTO_BIANCO);
    const C3 nero = rgb(28, 30, 28);
    for (int y = q.y + 3; y < q.y + q.h - 3; ++y)
        for (int x = q.x + 3; x < q.x + q.w - 3; ++x) {
            const float onda = f(po::MARE_Y) + 1.2f * std::sin(f(x) * 0.38f) + 0.7f * std::sin(f(x) * 0.15f + 1);
            if (f(y) < onda) continue;
            static const C3 MARE[4] = {rgb(148, 178, 166), rgb(118, 156, 148), rgb(92, 134, 130), rgb(70, 112, 112)};
            const float v = f(y - po::MARE_Y) / 20.0f + (hash(x, y, 5) - 0.5f) * 0.25f;   // le fasce si sfrangiano, come a tampone
            s.at(x, y).col = f(y) < onda + 1.0f ? rgb(240, 240, 226) : MARE[std::clamp(static_cast<int>(v), 0, 3)];
        }
    // il battello: la goccia di titanio, la vela lunga raccordata, i timoni, l'elica
    constexpr float M = po::SCAFO_MEZZO, CY = po::SCAFO_Y;
    const C3 titanio = rgb(118, 126, 122);
    const auto vela = [](float u) { const float v = (u - 0.28f) / 0.34f; return v > 0 && v < 1 ? 9.0f * std::pow(std::sin(v * 3.14159f), 0.45f) : 0.0f; };
    const auto pieno = [&](int i, int j) {   // j dal centro
        const float u = (f(i) + 0.5f) / f(po::SCAFO_L), h = mezzo_scafo(u) * M, d = f(j) + 0.5f;
        if (u <= 0 || u >= 1) return false;
        return std::fabs(d) < h || (vela(u) > 0 && d < 0 && d > -M - vela(u)) || (u > 0.87f && u < 0.94f && std::fabs(d) < 14);
    };
    for (int i = 0; i < po::SCAFO_L; ++i)
        for (int j = -22; j <= 16; ++j) {
            if (!pieno(i, j)) continue;
            const bool orlo = !pieno(i - 1, j) || !pieno(i + 1, j) || !pieno(i, j - 1) || !pieno(i, j + 1);
            Punto& p = s.at(po::SCAFO_X + i, po::SCAFO_Y + j);
            p.col = orlo ? nero : titanio * (1.02f - 0.036f * f(j)); p.grana = 0.02f;
        }
    for (int j = -7; j <= 7; ++j) if (std::abs(j) > 1) punto_col(s, f(po::SCAFO_X + po::SCAFO_L) + 1.5f, CY + f(j), nero, 1.0f);
    barre(s, po::VETRO_ALBERO), barre(s, po::VETRO_PERISCOPIO);
    l.filo.resize(po::LUCI_FILO);
    for (int k = 0; k + 1 < po::LUCI_FILO; ++k) riga(s, f(po::filo(k).x), f(po::filo(k).y), f(po::filo(k + 1).x), f(po::filo(k + 1).y), nero, 1.0f);
    for (int k = 0; k < po::LUCI_FILO; ++k) spia_tonda(s, f(po::filo(k).x), f(po::filo(k).y), 2.0f, AMBRA, st.luci, l.filo[z(k)]);
    // la boa: il galleggiante rosso con la frusta
    l.boa.resize(1);
    riga(s, f(po::LUCE_BOA.x), f(po::LUCE_BOA.y) - 12, f(po::LUCE_BOA.x), f(po::LUCE_BOA.y), nero, 1.0f);
    for (int j = 0; j < 9; ++j) for (int i = -3; i <= 3; ++i) if (std::abs(i) < 3 || (j > 0 && j < 8)) s.at(po::LUCE_BOA.x + i, po::LUCE_BOA.y + 4 + j).col = std::abs(i) == 3 || j == 0 || j == 8 ? nero : rgb(196, 44, 32);
    spia_tonda(s, f(po::LUCE_BOA.x), f(po::LUCE_BOA.y), 3.0f, VERDE, st.luci, l.boa[0]);
    // il contametri, bianco
    constexpr float CX = po::CONTAMETRI_X, YC = po::CONTAMETRI_Y, R = po::CONTAMETRI_R;
    quadrante(s, CX, YC, R, SMALTO_BIANCO, 4.5f, CORNICE_NERA);
    for (int k = 0; k <= 12; ++k) {
        const float g = -135.0f + 22.5f * f(k);
        tacca(s, CX, YC, g, R - (k % 4 == 0 ? 6.0f : 3.5f), R - 1.5f, k >= 11 ? ROSSO_SCALA : INCHIOSTRO, k % 2 ? 0.55f : 1.0f);
        if (k % 4 == 0) numero(s, CX, YC, g, R - 6, std::to_string(k / 2), INCHIOSTRO, 1.0f);
    }
    velo(s, CX, YC, R);
    for (const auto& r : po::LEVA) leva(s, r, st.leve);
    // le boe nei loro pozzetti
    for (int k = 0; k < po::BOE; ++k) {
        const float x = f(po::boa(k).x), y = f(po::boa(k).y), B = po::BOA_R;
        disco(s, x, y, B + 1.8f, 1.6f, 1.2f, OTTONE, true);
        disco(s, x, y, B, -7.0f, 1.6f, {rgb(12, 12, 12), 0.1f, 0});
        if (!st.boe) continue;
        disco(s, x, y, B - 0.8f, 8.0f, 2.2f, {rgb(186, 34, 26), 0.4f, 0.02f}, true);
        for (const float a : {0.0f, 120.0f, 240.0f}) disco(s, x + std::sin(rad(a)) * 3.6f, y - std::cos(rad(a)) * 3.6f, 1.0f, 0.6f, 0.6f, ACCIAIO, true);
        disco(s, x, y, 1.9f, 1.6f, 1.2f, NERO_OPACO, true);
    }
    lampade_a_cifre(s, po::CIFRE_RITARDO, po::CIFRA_L, l.comuni);
    manopola_continua(s, po::MANOPOLA_X, po::MANOPOLA_Y, po::MANOPOLA_R, f(st.giro) / f(po::GIRI_MANOPOLA));
}

// ------------------------------------------------------------------------------------------------- «Bukhta» e «Bulava»
void bukhta(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_BUKHTA, 40);
    targhetta(s, po::TARGA_BUKHTA);
    constexpr float CX = po::DF_X, CY = po::DF_Y, R = po::DF_R;
    ombra(s, CX - R - 9, CY - R - 9, 2 * R + 18, 2 * R + 18, R + 9, 2, 4, 4, 0.4f);
    disco(s, CX, CY, R + 10, 3.0f, 2.0f, GOMMA, true);                                   // la cappa di gomma attorno al tubo
    tubo_tondo(s, po::DF_X, po::DF_Y, po::DF_R, 8.0f, l.comuni, 5.0f);
    for (int g = 0; g < 360; g += 10) tacca(s, CX, CY, f(g), R + (g % 90 ? 2.6f : 2.0f), R + (g % 30 ? 4.4f : 6.4f), g % 90 ? AVORIO.col : ROSSA, g % 30 ? 0.6f : 1.0f);
    l.minaccia.resize(1);
    gemma(s, f(po::LUCE_MINACCIA.x) + 9, f(po::LUCE_MINACCIA.y) + f(po::LUCE_MINACCIA.h) / 2, 6.5f, ROSSA, st.luci, l.minaccia[0]);
    // le nove bande: una vasca nera, cinque finestrelle per colonna, sotto il tasto
    const Rettangolo a = po::colonna(0), b = po::colonna(po::BANDE - 1);
    pezzo(s, f(a.x - 5), f(a.y - 4), f(b.x + b.w - a.x + 10), f(po::banda(0).y + po::banda(0).h + 5 - a.y + 4), 4, 1.8f, 1.8f, CORNICE_NERA);
    for (int k = 0; k < po::BANDE; ++k) for (int n = 0; n < po::LAMPADE_BANDA; ++n) pezzo(s, f(po::colonna(k).x + 1), f(po::colonna(k).y + 1 + n * 9), 12, 7, 1, -2.0f, 1.0f, {rgb(26, 15, 10), 0.6f, 0});
    l.bande.resize(po::BANDE);
    for (int k = 0; k < po::BANDE; ++k) {
        const Rettangolo r = po::banda(k);
        pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1.5f, 5.0f, 1.8f, {st.luci ? mix(rgb(224, 220, 200), AMBRA, 0.5f) : rgb(206, 202, 184), 0.28f, 0.01f});
        if (!st.luci) continue;
        for (int y = r.y; y < r.y + r.h; ++y) for (int x = r.x; x < r.x + r.w; ++x) s.at(x, y).emette = AMBRA * 0.26f;
        l.bande[z(k)].push_back({f(r.x) + f(r.w) / 2, f(r.y) + f(r.h) / 2, 6, AMBRA, 0.20f, 10});
    }
    // l'oscilloscopio
    ombra(s, po::TEMPO_X - 43, po::TEMPO_Y - 43, 86, 86, 43, 2, 3, 3, 0.35f);
    tubo_tondo(s, po::TEMPO_X, po::TEMPO_Y, po::TEMPO_R, 6.0f, l.comuni, 4.0f);
    for (int g = 0; g < 360; g += 30) tacca(s, po::TEMPO_X, po::TEMPO_Y, f(g), po::TEMPO_R + 1.6f, po::TEMPO_R + 4.6f, AVORIO.col, g ? 0.7f : 1.2f);
    for (const int y : po::MANOPOLA_ESM_Y) {
        for (int g = 0; g < 360; g += 30) tacca(s, po::MANOPOLA_ESM_X, f(y), f(g), po::MANOPOLA_ESM_R + 4.0f, po::MANOPOLA_ESM_R + 6.0f, INCHIOSTRO, 0.7f);
        manopola_continua(s, po::MANOPOLA_ESM_X, f(y), po::MANOPOLA_ESM_R, f(st.giro) / f(po::GIRI_MANOPOLA));
    }
    vetro_piatto(s, po::VETRO_SCRITTA);
}
void strumento(Scena& s, const po::Strumento& m, std::vector<Lampada>& luci, bool potenza) {
    const Rettangolo& r = m.r;
    ombra(s, f(r.x), f(r.y), f(r.w), f(r.h), 3, 2, 3, 3, 0.4f);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 3, 5.0f, 2.4f, CORNICE_NERA, true);
    pezzo(s, f(r.x + 4), f(r.y + 4), f(r.w - 8), f(r.h - 12), 2, -3.4f, 1.6f, SMALTO_BIANCO);
    const float cx = f(r.x) + f(r.w) / 2, cy = f(r.y + r.h + m.perno), g = static_cast<float>(m.gradi), R = f(m.raggio);
    for (float a = -g; a <= g; a += 0.4f) punto_col(s, cx + std::sin(rad(a)) * R, cy - std::cos(rad(a)) * R, INCHIOSTRO, 0.9f);
    for (int k = 0; k <= 10; ++k) tacca(s, cx, cy, -g + 2 * g * f(k) / 10, R, R + (k % 5 == 0 ? 6.0f : 3.5f), INCHIOSTRO, k % 5 ? 0.7f : 1.2f);
    for (float a = g * 0.50f; a <= g; a += 0.4f) for (float q = 1.5f; q < 3.4f; q += 0.5f) punto_col(s, cx + std::sin(rad(a)) * (R - q), cy - std::cos(rad(a)) * (R - q), potenza ? ROSSO_SCALA : VERDE_SCALA, 0.95f);
    pezzo(s, f(r.x + 4), f(r.y + r.h - 8), f(r.w - 8), 5, 1, 0.8f, 0.8f, CORNICE_NERA);
    vite(s, cx, f(r.y + r.h) - 5.0f, r.x, 1.5f);
    luci.push_back({cx, f(r.y) + 14, 16, C3{0.07f, 0.062f, 0.044f}, 1.0f, 24});
}
void bulava(Scena& s, Luci& l) {
    pannello(s, po::PIASTRA_BULAVA, 48);
    targhetta(s, po::TARGA_BULAVA);
    vetro_piatto(s, po::VETRO_LISTA);
    for (int i = 0; i < 6; ++i) l.comuni.push_back({f(po::VETRO_LISTA.x) + 23 + f(i) * 46, f(po::VETRO_LISTA.y) + 36, 24, rgb(255, 118, 36), 0.045f, 30});
    pannello(s, po::PIASTRA_RICEVITORI, 58);
    for (int k = 0; k < po::POTENZA; ++k) strumento(s, po::strumento(k), l.comuni, false);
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
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 4, 34, C3{0.020f, 0.070f, 0.034f}, 2.4f, 24});
}
void orologio(Scena& s, Luci& l) {   // l'orologio di bordo: nero, le cifre avorio, la ghiera d'ottone
    pannello(s, po::PIASTRA_OROLOGIO, 66);
    constexpr float CX = po::OROLOGIO_X, CY = po::OROLOGIO_Y, R = po::OROLOGIO_R;
    quadrante(s, CX, CY, R, {rgb(20, 21, 22), 0.30f, 0.01f}, 6.0f, OTTONE);
    const C3 avorio = rgb(236, 230, 206);
    for (const auto& [da, c] : {std::pair{0, rgb(60, 170, 92)}, {15, rgb(216, 48, 40)}, {30, rgb(60, 170, 92)}, {45, rgb(216, 48, 40)}})
        for (float g = f(da) * 6; g <= f(da + 3) * 6; g += 0.6f) for (float q = R - 5.5f; q < R - 1.0f; q += 0.5f) punto_col(s, CX + std::sin(rad(g)) * q, CY - std::cos(rad(g)) * q, c, 0.85f);
    for (int k = 0; k < 60; ++k) tacca(s, CX, CY, f(k) * 6, R - (k % 5 ? 3.0f : 5.0f), R - 1.2f, avorio, k % 5 ? 0.55f : 1.2f);
    for (int h = 0; h < 24; h += 3) numero(s, CX, CY, f(h) * 15, R - 6.0f, std::to_string(h), avorio, 1.0f);
    for (float g = 0; g < 360; g += 1.0f) punto_col(s, CX + std::sin(rad(g)) * 24.0f, CY - std::cos(rad(g)) * 24.0f, avorio, 0.28f);
    velo(s, CX, CY, R);
    l.comuni.push_back({CX, CY, 24, C3{0.046f, 0.044f, 0.034f}, 1.2f, 30});
}
void regole(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_ROE, 72);
    targhetta(s, po::TARGA_ROE);
    const Rettangolo a = po::luce_roe(0, 0), b = po::luce_roe(po::CATEGORIE - 1, po::STATI - 1);
    pezzo(s, f(a.x - 4), f(a.y - 3), f(b.x + b.w - a.x + 8), f(b.y + b.h - a.y + 6), 3, 1.6f, 1.4f, CORNICE_NERA);
    l.roe.resize(po::CATEGORIE * po::STATI);
    const C3 colori[po::STATI] = {VERDE, AMBRA, ROSSA};
    for (int c = 0; c < po::CATEGORIE; ++c)
        for (int k = 0; k < po::STATI; ++k) targa_luce(s, po::luce_roe(c, k), colori[k], st.luci, l.roe[z(c * po::STATI + k)], 0.30f);
}
void gabbia(Scena& s, int stato) {   // il pulsante rosso sotto la gabbietta di tondino, incernierata in alto
    const Rettangolo& r = po::GUARDIA;
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 4, 2.0f, 1.6f, CORNICE_NERA);
    for (int y = r.y + 2; y < r.y + r.h - 2; ++y)
        for (int x = r.x + 2; x < r.x + r.w - 2; ++x)
            if (sd(f(x) + 0.5f, f(y) + 0.5f, f(r.x + 6), f(r.y + 20), f(r.w - 12), f(r.h - 26), 4) > 0) s.at(x, y).col = (x + y) / 5 % 2 ? rgb(226, 178, 40) : rgb(26, 26, 26);
    pezzo(s, f(r.x + 6), f(r.y + 20), f(r.w - 12), f(r.h - 26), 4, 1.0f, 1.4f, VERDINO);
    const float cx = f(r.x) + f(r.w) / 2, cy = f(r.y) + 46;
    disco(s, cx, cy, 14.0f, 2.6f, 1.6f, ACCIAIO, true);
    disco(s, cx, cy, 11.4f, -2.0f, 1.2f, NERO_OPACO);
    disco(s, cx, cy, 10.4f, stato == 2 ? 2.4f : 8.0f, 4.0f, {rgb(196, 28, 22), 0.55f, 0.01f}, true);
    const Materiale tondino{rgb(214, 210, 196), 0.85f, 0.02f};
    const auto ferro = [&](float x, float y, float w, float h, float su) { ombra(s, x, y, w, h, 1, su * 0.4f, su * 0.5f, 2.5f, 0.45f); pezzo(s, x, y, w, h, 1.2f, su, 1.2f, tondino, true); };
    if (stato == 0) {
        for (const float x : {-13.0f, -4.5f, 4.0f, 12.5f}) ferro(cx + x - 1, f(r.y) + 13, 2.5f, 55, 13.0f);
        for (const float y : {29.0f, 45.0f, 61.0f}) ferro(cx - 15, f(r.y) + y, 30, 2.5f, 14.0f);
        disco(s, cx, f(r.y) + 69, 3.2f, 6.0f, 1.6f, {rgb(120, 122, 124), 0.5f, 0.04f}, true);      // il piombino del sigillo
    } else {                                                                                       // alzata: si vede di taglio
        for (const float x : {-13.0f, -4.5f, 4.0f, 12.5f}) ferro(cx + x - 1, f(r.y) + 3, 2.5f, 12, 15.0f);
        ferro(cx - 15, f(r.y) + 2, 30, 3.0f, 17.0f);
    }
    ferro(cx - 17, f(r.y) + 13, 34, 3.0f, 8.0f);                                                   // la cerniera
}
void trasmettitore(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_TX, 78);
    targhetta(s, po::TARGA_TX);
    lampade_a_cifre(s, po::CIFRE_DURATA, po::CIFRA_L, l.comuni);
    vetro_piatto(s, po::VETRO_VIA);
    strumento(s, po::strumento(po::POTENZA), l.comuni, true);
    l.onda.resize(1);
    lampadina(s, po::LUCE_ONDA, ROSSA, st.luci, l.onda[0]);
    gabbia(s, st.guardia);
}
void tastiera(Scena& s, const Stato& st, Luci& l) {
    l.tasti.resize(po::TASTI), l.tipi.resize(po::TIPI);
    for (int k = 0; k < po::TASTI; ++k) tasto_plexi(s, po::tasto(k), k == 6 ? Plexi::rosso : k <= 1 || k == 8 || k == 10 || k == 13 ? Plexi::nero : Plexi::bianco, st.tasti, st.premuti, l.tasti[z(k)]);
    for (int k = 0; k < po::TIPI; ++k) tasto_plexi(s, po::tipo(k), Plexi::bianco, st.tipi, false, l.tipi[z(k)]);
}

struct Disegno { Scena s; Luci l; };
Disegno costruisci(const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    antenne(d.s, st, d.l);
    bukhta(d.s, st, d.l);
    bulava(d.s, d.l);
    schermo(d.s, d.l);
    orologio(d.s, d.l);
    regole(d.s, st, d.l);
    trasmettitore(d.s, st, d.l);
    pezzo(d.s, f(po::VASCA_TASTI.x), f(po::VASCA_TASTI.y), f(po::VASCA_TASTI.w), f(po::VASCA_TASTI.h), 4, -1.5f, 1.6f, VERDINO);
    usura(d.s, 0, 0, W, 34, 0.4f, 21);
    usura(d.s, 0, 34, W, 511, 0.45f, 22, {0, 0, 0, 0});
    telescrivente(d.s, st, d.l);   // la carta e i cappucci non si graffiano
    tastiera(d.s, st, d.l);
    striscia(d.s);
    if (st.testina) testina(d.s);
    return d;
}
std::vector<const std::vector<Lampada>*> accese(const Luci& l) { return tutte({&l.tasti, &l.tipi, &l.spie, &l.minaccia, &l.bande, &l.filo, &l.boa, &l.telex, &l.roe, &l.onda}); }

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
    Stato zero;
    zero.testina = false;
    const Disegno fermo = costruisci(zero);
    aggiungi("sfondo", fermo, {0, 0, W, H});
    {   // la testina scorre: solo i punti che cambiano, l'ombra compresa
        Stato x;
        const Rettangolo r = largo_di(po::TESTINA, 6);
        aggiungi("testina", costruisci(x), r);
        const auto sotto = illumina(fermo.s, fermo.l.comuni, r, {}, LUCE);
        Ritaglio& q = v.back();
        for (std::size_t k = 0; k < q.px.size(); ++k) {
            const C3 &a = q.px[k], &b = sotto[k];
            q.pieno.push_back(std::fabs(a.r - b.r) + std::fabs(a.g - b.g) + std::fabs(a.b - b.b) > 0.012f);
        }
    }
    {
        Stato x = zero;
        x.luci = x.leve = true;
        x.boe = false;
        x.guardia = 1;
        const Disegno d = costruisci(x);
        for (int k = 0; k < po::SPIE; ++k) tonda("spia" + n(k), d, f(po::spia(k).x + 9), f(po::spia(k).y) + f(po::spia(k).h) / 2, po::SPIA_R + 4.0f, d.l.spie[z(k)]);
        const auto mezzo = [](Rettangolo r) { return f(r.y) + f(r.h) / 2; };
        tonda("minaccia", d, f(po::LUCE_MINACCIA.x) + 9, mezzo(po::LUCE_MINACCIA), 11.0f, d.l.minaccia[0]);
        for (int k = 0; k < po::BANDE; ++k) aggiungi("banda" + n(k), d, largo_di(po::banda(k), 1), {&d.l.bande[z(k)]});
        for (int k = 0; k < po::LUCI_FILO; ++k) tonda("filo" + n(k), d, f(po::filo(k).x), f(po::filo(k).y), 3.6f, d.l.filo[z(k)]);
        tonda("boa", d, f(po::LUCE_BOA.x), f(po::LUCE_BOA.y), 4.4f, d.l.boa[0]);
        for (int k = 0; k < po::LUCI_TELEX; ++k) tonda("telex" + n(k), d, f(po::luce_telex(k).x) + 7.5f, mezzo(po::luce_telex(k)), 7.0f, d.l.telex[z(k)]);
        for (int c = 0; c < po::CATEGORIE; ++c) for (int k = 0; k < po::STATI; ++k) aggiungi("roe" + n(c) + n(k), d, largo_di(po::luce_roe(c, k), 1), {&d.l.roe[z(c * po::STATI + k)]});
        tonda("onda", d, f(po::LUCE_ONDA.x) + 7.5f, mezzo(po::LUCE_ONDA), 7.0f, d.l.onda[0]);
        for (int k = 0; k < 2; ++k) aggiungi("leva" + n(k), d, largo_di(po::LEVA[z(k)], 1));
        for (int k = 0; k < po::BOE; ++k) aggiungi("vuota" + n(k), d, {po::boa(k).x - 10, po::boa(k).y - 10, 20, 20});
        aggiungi("guardia1", d, po::GUARDIA);
        x.guardia = 2;
        aggiungi("guardia2", costruisci(x), po::GUARDIA);
    }
    for (int quale = 0; quale < 3; ++quale) {
        Stato x = zero;
        x.tasti = x.tipi = quale == 2 ? 0 : quale + 1;
        x.premuti = quale == 2;
        const Disegno d = costruisci(x);
        const char* nome[] = {"_acceso", "_ambra", "_premuto"};
        for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + nome[quale], d, largo_di(po::tasto(k), po::MARGINE_TASTO - 1), {&d.l.tasti[z(k)]});
        if (quale == 0) for (int k = 0; k < po::TIPI; ++k) aggiungi("tipo" + n(k), d, largo_di(po::tipo(k), 2), {&d.l.tipi[z(k)]});
    }
    for (int k = 0; k < po::GIRI_MANOPOLA; ++k) {
        Stato x = zero;
        x.giro = k;
        const Disegno d = costruisci(x);
        const auto pomo = [&](int m, int cx, int cy, int r) { aggiungi("manopola" + n(m) + "_" + n(k), d, largo_di({cx - r, cy - r, 2 * r, 2 * r}, 3)); };
        for (int m = 0; m < po::MANOPOLE_ESM; ++m) pomo(m, po::MANOPOLA_ESM_X, po::MANOPOLA_ESM_Y[z(m)], po::MANOPOLA_ESM_R);
        pomo(2, po::MANOPOLA_X, po::MANOPOLA_Y, po::MANOPOLA_R);
    }
    scrivi(file, v, po::I_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

void prova(const std::string& cartella) {   // gli sfondi a colori pieni, spenti e accesi
    for (const bool su : {false, true}) {
        Stato st;
        if (su) { st.luci = st.leve = true; st.boe = false; st.tasti = st.tipi = 1; st.giro = 4; st.guardia = 1; }
        const Disegno d = costruisci(st);
        const auto px = illumina(d.s, d.l.comuni, {0, 0, W, H}, accese(d.l), LUCE);
        std::ofstream o(cartella + (su ? "/radio_acceso.ppm" : "/radio_spento.ppm"), std::ios::binary);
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
    if (solo) prova(D); else consolle(D + "/radio_alfa.con");
    return 0;
}
