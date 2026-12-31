// Lo sfondo della Carta dell'Alfa a 960x540 (roadmap 40): il plottatore automatico «Sozh» col carrello sulle rotaie,
// l'astuccio foderato di velluto con gli strumenti da carteggio, i contatori a tamburo della posizione; a sinistra il
// tabellone, i tasti di plexiglas, l'ecoscandaglio NEL-5, le manopole. Come le altre: senza scritte, coi pezzi che cambiano.
// Un file solo: il posto centrale dell'Alfa tiene la luce bianca anche di notte. I colori sono quelli liberi della carta.
// La disposizione e' nostra (STIMA).    Uso: consolle_carta_alfa [--prova] <cartella di uscita>      (scrive carta_alfa.con)
#include <cstdio>
#include <cstring>
#include <functional>

#include "carta_alfa_posti.hpp"
#include "consolle_scrivi.hpp"
#include "pezzi_alfa.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_sozh;
namespace pc = m688::posti_carta;

namespace {

constexpr const pc::Posti& P = po::POSTI;
const Materiale VELLUTO{rgb(30, 34, 82), 0.02f, 0.20f}, NICHEL{rgb(196, 196, 190), 0.9f, 0.02f}, SMALTO_BIANCO{rgb(236, 232, 214), 0.35f, 0.012f};
const Materiale NOCE{rgb(84, 46, 26), 0.42f, 0.10f}, CELLULOIDE{rgb(222, 176, 92), 0.85f, 0.0f};

struct Stato {
    int tasti = 0;                                  // 0 spenti, 1 accesi, 2 ambra
    bool premuti = false, spie = false, vuoto = false, carrello = false;
    int scatto = 14;
};
struct Luci {
    std::vector<Lampada> comuni, deriva;
    std::vector<std::vector<Lampada>> tasti, spie;
};

void banco(Scena& s) {
    for (auto& q : s.p) { q.col = CREMA.col; q.lucido = CREMA.lucido; q.grana = CREMA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, AVORIO);
}

void architrave(Scena& s, const Stato& st, Luci& l) {
    targhetta(s, po::TARGA_SISTEMA);
    l.spie.resize(po::SPIE);
    const C3 colori[] = {VERDE, AMBRA, rgb(120, 200, 255)};
    for (int k = 0; k < po::SPIE; ++k) {
        const Rettangolo r = po::spia(k);
        gemma(s, f(r.x + 9), f(r.y) + f(r.h) / 2, po::SPIA_R, colori[k], st.spie, l.spie[static_cast<std::size_t>(k)]);
    }
    for (int k = 0; k < static_cast<int>(po::CIFRE.size()); ++k) lampade_a_cifre(s, po::cifre(k), po::CIFRA_L, l.comuni);
    gemma(s, po::GEMMA_DERIVA_X, po::GEMME_Y, 5.5f, AMBRA, st.spie, l.deriva);
    gemma(s, po::GEMMA_RETE_X, po::GEMME_Y, 4, VERDE, true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 7, static_cast<int>(x) + 3, 2.4f); vite(s, x, 26, static_cast<int>(x) + 9, 2.4f); }
}

// ------------------------------------------------------------------------------------------------- il plottatore
void plottatore(Scena& s, Luci& l) {
    const Rettangolo &t = po::TAVOLO, &c = P.carta;
    ombra(s, f(t.x), f(t.y), f(t.w), f(t.h), 6, 3, 5, 5, 0.4f);
    pezzo(s, f(t.x), f(t.y), f(t.w), f(t.h), 6, 7.0f, 3.5f, VERDINO_CHIARO, true);
    pezzo(s, f(c.x - 5), f(c.y - 11), f(c.w + 10), f(c.h + 20), 2.5f, -5.0f, 2.0f, {rgb(44, 48, 42), 0.12f, 0.05f});   // la gola delle rotaie
    pezzo(s, f(c.x - 2), f(c.y - 2), f(c.w + 4), f(c.h + 4), 1.0f, -2.0f, 1.0f, {rgb(20, 22, 20), 0.1f, 0.02f});
    for (const int y : {po::ROTAIA_SU, po::ROTAIA_GIU}) pezzo(s, f(c.x - 3), f(y) - 1.5f, f(c.w + 6), 4, 2.0f, 4.0f, 2.0f, ACCIAIO, true);
    for (int x = c.x + 4; x < c.x + c.w; x += 4)   // la cremagliera, sopra
        for (int j = 0; j < 2; ++j) s.at(x, po::ROTAIA_SU + 3 + j).col = rgb(110, 112, 104);
    for (int k = 0; k < 9; ++k) for (const int x : {t.x + 6, t.x + t.w - 7}) if (k % 2 == 0) vite(s, f(x) + 0.5f, f(t.y + 12 + k * 50), k * 3 + x, 2.0f);
    for (const int x : {t.x + 6, t.x + t.w - 7})   // le tacche incise ai lati, ogni dieci pixel del foglio
        for (int k = 0; k <= 39; ++k) for (int i = 0; i < (k % 5 ? 2 : 4); ++i) s.at(x < W / 2 ? c.x - 7 - i : c.x + c.w + 6 + i, c.y + k * 10).col = rgb(52, 58, 46);
    // il foglio e' illuminato da sotto: rischiara la gola
    for (int x = c.x + 12; x < c.x + c.w; x += 24) for (const int y : {c.y + 8, c.y + c.h - 8}) l.comuni.push_back({f(x), f(y), 13, C3{0.24f, 0.33f, 0.36f}, 0.5f, 13});
    for (int y = c.y + 12; y < c.y + c.h; y += 24) for (const int x : {c.x + 8, c.x + c.w - 8}) l.comuni.push_back({f(x), f(y), 13, C3{0.24f, 0.33f, 0.36f}, 0.5f, 13});
}

float dal_centro(int x, int y) { return std::hypot(f(x - po::CENTRO_X), f(y - po::CENTRO_Y)); }
bool sull_asta(int x) { const int d = std::abs(x - po::CENTRO_X); return d == po::ASTA || d == po::ASTA + 1; }
bool sul_pennino(int x, int y) { const float d = dal_centro(x, y); return (d <= po::PENNINO_R + 0.3f && d >= 5.6f) || (std::abs(y - po::CENTRO_Y) <= 1 && std::abs(x - po::CENTRO_X) >= 6 && std::abs(x - po::CENTRO_X) <= po::PENNINO_R); }
bool nel_blocco(const Rettangolo& r, int x, int y) { return sd(f(x) + 0.5f, f(y) + 0.5f, f(r.x), f(r.y), f(r.w), f(r.h), 2.0f) < 0; }

void carrello(Scena& s) {
    const auto pulisci = [&](Rettangolo r, float z) { for (int y = r.y; y < r.y + r.h; ++y) for (int x = r.x; x < r.x + r.w; ++x) if (Scena::dentro(x, y)) s.at(x, y) = Punto{}, s.at(x, y).z = z; };
    for (int y = P.carta.y; y < P.carta.y + P.carta.h; ++y)
        for (int x = po::ASTE.x; x < po::ASTE.x + po::ASTE.w; ++x) {
            if (!sull_asta(x)) continue;
            Punto& q = s.at(x, y);
            const bool sinistra = x == po::CENTRO_X - po::ASTA - 1 || x == po::CENTRO_X + po::ASTA;   // un tondino d'acciaio: il lato in luce e quello in ombra
            q = {}; q.a_mano = true; q.nx = sinistra ? -0.55f : 0.65f; q.ny = 0; q.nz = 0.8f; q.col = sinistra ? rgb(214, 214, 206) : rgb(108, 110, 106); q.lucido = 0.5f; q.grana = 0;
        }
    for (int y = po::PENNINO.y; y < po::PENNINO.y + po::PENNINO.h; ++y)   // l'anello di lacca rossa col bordo tornito
        for (int x = po::PENNINO.x; x < po::PENNINO.x + po::PENNINO.w; ++x) {
            if (!sul_pennino(x, y)) continue;
            const float dx = f(x - po::CENTRO_X), dy = f(y - po::CENTRO_Y), d = std::max(0.1f, std::hypot(dx, dy)), k = std::clamp((d - 7.4f) / 2.0f, -1.0f, 1.0f);
            Punto& q = s.at(x, y);
            q = {}; q.a_mano = true; q.nx = dx / d * k * 0.9f; q.ny = dy / d * k * 0.9f; q.nz = std::sqrt(std::max(0.1f, 1 - k * k * 0.8f)); q.col = LACCA_ROSSA.col; q.lucido = 0.55f; q.grana = 0;
        }
    for (const Rettangolo& r : {po::CARRELLO_SU, po::CARRELLO_GIU}) {
        pulisci({r.x - 1, r.y - 1, r.w + 2, r.h + 2}, 0);
        pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 2.0f, 6.0f, 2.0f, {rgb(46, 48, 50), 0.35f, 0.03f}, true);
        for (const int x : {r.x + 4, r.x + r.w - 5}) disco(s, f(x) + 0.5f, f(r.y) + f(r.h) / 2, 2.0f, 1.6f, 1.6f, NICHEL, true);
    }
    disco(s, f(po::CENTRO_X) + 0.5f, f(po::CARRELLO_SU.y) + 6, 4.0f, 2.0f, 2.0f, OTTONE, true);   // la vite che lo ferma
}

// ------------------------------------------------------------------------------------------------- l'astuccio
void asta(Scena& s, float x0, float y0, float x1, float y1, const std::function<float(float)>& raggio, const std::function<C3(float, float)>& colore, float lucido, float z = 4.0f) {
    const float dx = x1 - x0, dy = y1 - y0, lungo = std::hypot(dx, dy), ux = dx / lungo, uy = dy / lungo;
    for (int y = static_cast<int>(std::min(y0, y1)) - 5; y <= static_cast<int>(std::max(y0, y1)) + 8; ++y)
        for (int x = static_cast<int>(std::min(x0, x1)) - 5; x <= static_cast<int>(std::max(x0, x1)) + 7; ++x) {
            if (!Scena::dentro(x, y)) continue;
            const auto misura = [&](float px, float py) { return std::pair{px * ux + py * uy, -px * uy + py * ux}; };
            const float px = f(x) + 0.5f - x0, py = f(y) + 0.5f - y0;
            const auto [k, v] = misura(px, py);
            Punto& p = s.at(x, y);
            const float r = k < 0 || k > lungo ? 0.0f : raggio(k);
            if (r <= 0.2f || std::fabs(v) > r) {   // fuori: l'ombra sul velluto
                const auto [ko, vo] = misura(px - 1.5f, py - 2.6f);
                if (ko > 0 && ko < lungo && !p.a_mano) p.ombra *= 1.0f - 0.45f * std::clamp(raggio(ko) + 1.0f - std::fabs(vo), 0.0f, 1.0f);
                continue;
            }
            const float q = v / r;
            p.col = colore(k, q); p.lucido = lucido; p.grana = 0; p.ombra = 1; p.a_mano = true;
            p.nx = -uy * q * 0.85f; p.ny = ux * q * 0.85f; p.nz = std::sqrt(std::max(0.06f, 1 - q * q * 0.72f));
            p.z = std::max(p.z, z + r * std::sqrt(std::max(0.0f, 1 - q * q)));
        }
}
void impronta(Scena& s, float x, float y, float w, float h, float r) { pezzo(s, x, y, w, h, r, -1.6f, 1.6f, {rgb(19, 21, 56), 0.02f, 0.18f}); }
void sagoma(Scena& s, int k) {   // l'incavo nel velluto: si vede quando lo strumento e' in mano
    const Rettangolo r = P.scomparto(k);
    const float x = f(r.x), y = f(r.y);
    if (k == pc::RIGHELLO) { impronta(s, x + 4, y + 25, 103, 10, 1.5f); impronta(s, x + 29, y + 1, 54, 25, 12); }
    if (k == pc::MATITE) for (const float dy : {4.0f, 15.0f, 26.0f}) impronta(s, x + 4, y + dy, 84, 7, 3);
    if (k == pc::COMPASSO) { impronta(s, x + 2, y + 10, 18, 18, 9); impronta(s, x + 16, y + 11, 66, 16, 5); }
    if (k == pc::CRONOMETRO) impronta(s, f(P.crono_x) - 16, f(P.crono_y) - 16, 33, 33, 16);
    if (k == pc::REGOLO) impronta(s, x + 4, y + 6, 92, 25, 2);
    if (k == pc::GOMMA) impronta(s, x + 7, y + 8, 46, 21, 3);
}

void celluloide_sopra(Scena& s, int x, int y, bool orlo, float quanto = 0.55f) {   // la celluloide gialla sopra quello che c'e'
    Punto& q = s.at(x, y);
    q.col = mix(q.col, orlo ? rgb(250, 226, 160) : CELLULOIDE.col, orlo ? 0.85f : quanto); q.lucido = 0.8f; q.grana *= 0.3f; q.z += 1.8f;
}
void righello(Scena& s) {   // il goniometro di celluloide sopra la riga d'acciaio
    const Rettangolo r = P.scomparto(pc::RIGHELLO);
    const int cx = r.x + 56, base = r.y + 24;
    for (int y = r.y + 1; y <= base; ++y)
        for (int x = cx - 25; x <= cx + 25; ++x) {
            const float dx = f(x - cx), dy = f(base - y), d = std::hypot(dx, dy);
            if (d > 23.5f) { if (std::hypot(dx - 1.5f, dy + 2.0f) < 23.5f) s.at(x, y).ombra *= 0.6f; continue; }
            if (d < 11.5f && dy > 3) { if (d > 10.4f) celluloide_sopra(s, x, y, true); continue; }   // la finestra
            celluloide_sopra(s, x, y, d > 22.4f || y == base);
        }
    for (int g = -90; g <= 90; g += 10) tacca(s, f(cx) + 0.5f, f(base) + 0.5f, f(g), g % 30 ? 19.0f : 16.0f, 22.0f, rgb(40, 24, 12), g % 30 ? 0.7f : 1.0f);
    const float x = f(r.x + 5), y = f(r.y + 26);
    ombra(s, x, y, 100, 8, 1, 1.5f, 2.5f, 1.5f, 0.5f);
    pezzo(s, x, y, 100, 8, 0.8f, 3.0f, 1.0f, {rgb(178, 180, 176), 0.6f, 0.05f});
    for (int i = 0; i < 48; ++i) for (int j = 0; j < (i % 10 == 0 ? 5 : i % 5 == 0 ? 4 : 2); ++j) s.at(r.x + 7 + i * 2, r.y + 27 + j).col = rgb(36, 38, 40);
}
void matite(Scena& s) {
    const Rettangolo r = P.scomparto(pc::MATITE);
    const float x = f(r.x), y = f(r.y), L = 82;
    const auto matita = [&](float dy0, float dy1, bool doppia, C3 vernice, C3 altra, C3 mina) {
        asta(s, x + 5, y + dy0, x + 5 + L, y + dy1, [=](float k) { const float q = doppia ? std::min(k, L - k) : k; return q < 8 ? 0.45f + q * 0.28f : 2.7f; },
             [=](float k, float q) {
                 const bool in_coda = doppia && k > L / 2;
                 const float d = in_coda ? L - k : k;
                 const C3 v = in_coda ? altra : vernice;
                 if (d < 2.6f) return in_coda ? altra * 0.8f : mina;
                 if (d < 8.6f + 0.7f * std::sin(q * 6)) return rgb(222, 184, 132);
                 if (!doppia && k > L - 4) return rgb(206, 172, 84);
                 if (!doppia && k > L - 30 && k < L - 10 && std::fabs(q) < 0.22f && static_cast<int>(k) % 3) return rgb(214, 184, 100);   // la marca dorata
                 return std::fabs(q) < 0.30f ? v * 1.2f : q < 0 ? v : v * 0.6f;
             }, 0.45f);
    };
    matita(7.0f, 8.0f, true, rgb(196, 34, 30), rgb(34, 70, 176), rgb(170, 24, 22));   // la rossa e blu dei comandanti
    matita(19.0f, 18.0f, false, rgb(26, 92, 62), {}, rgb(34, 34, 38));
    matita(29.0f, 30.5f, false, rgb(112, 26, 36), {}, rgb(34, 34, 38));
}
void compasso(Scena& s) {   // il compasso a punte fisse, nichelato
    const Rettangolo r = P.scomparto(pc::COMPASSO);
    const float x = f(r.x), y = f(r.y), cx = x + 11, cy = y + 19;
    for (const float punta : {11.5f, 26.5f})
        asta(s, cx, cy, x + 83, y + punta, [](float k) { return k < 34 ? 2.9f - k * 0.02f : std::max(0.42f, 2.0f - (k - 34) * 0.045f); },
             [](float k, float) { return k < 34 ? NICHEL.col : k < 37 ? rgb(90, 92, 92) : rgb(158, 162, 164); }, 0.9f, 4);
    pezzo(s, x + 1.5f, cy - 2.0f, 6, 4, 1.2f, 6, 1.5f, NICHEL, true);
    disco(s, cx, cy, 6.5f, 6.0f, 2.5f, NICHEL, true);
    disco(s, cx, cy, 2.6f, 1.2f, 1.2f, {rgb(70, 72, 74), 0.6f, 0}, true);
}
void cronometro(Scena& s) {
    const float cx = f(P.crono_x) + 0.5f, cy = f(P.crono_y) + 0.5f;
    ombra(s, cx - 16, cy - 16, 32, 32, 16, 2, 2.6f, 2, 0.5f);
    pezzo(s, cx - 2.5f, cy - 20, 5, 5, 1, 4, 1.2f, NICHEL, true);
    pezzo(s, cx + 9.5f, cy - 16, 4, 4, 1, 4, 1.2f, NICHEL, true);
    disco(s, cx, cy, 16, 6, 3.5f, NICHEL, true);
    disco(s, cx, cy, 13.5f, -1.4f, 1.0f, SMALTO_BIANCO);
    for (int k = 0; k < 60; ++k) tacca(s, cx, cy, f(k * 6), k % 15 == 0 ? 8.5f : k % 5 == 0 ? 10.0f : 11.8f, 12.8f, k % 15 == 0 ? rgb(176, 26, 20) : INCHIOSTRO, k % 5 ? 0.35f : 1.0f);
}
void regolo(Scena& s) {   // noce fuori, celluloide bianca sopra, il cursore di vetro
    const Rettangolo r = P.scomparto(pc::REGOLO);
    const float x = f(r.x + 5), y = f(r.y + 7), L = 90, A = 23;
    ombra(s, x, y, L, A, 1.5f, 2, 2.6f, 2, 0.5f);
    pezzo(s, x, y, L, A, 1.0f, 4.5f, 1.2f, NOCE);
    pezzo(s, x + 1, y + 2, L - 2, A - 4, 0.5f, 0.6f, 0.6f, SMALTO_BIANCO);
    for (const float dy : {8.0f, 15.0f}) riga(s, x + 1, y + dy, x + L - 1, y + dy, rgb(96, 84, 66), 0.8f);
    const auto scala = [&](float y0, float verso, float sposta, C3 col, int decadi) {
        for (int d = 0; d < decadi; ++d)
            for (int k = 10; k < 100; ++k) {
                if (k >= 50 ? k % 10 : k >= 20 ? k % 5 : k % 2) continue;
                const float px = x + 4 + sposta + (f(d) + std::log10(f(k) / 10)) * (L - 12) / f(decadi);
                for (int j = 0; j < (k % 10 == 0 ? 4 : 2); ++j) if (px < x + L - 2) s.at(static_cast<int>(px), static_cast<int>(y0 + verso * f(j))).col = col;
            }
    };
    scala(y + 7, -1, 0, INCHIOSTRO, 1);
    scala(y + 9, 1, 7, rgb(170, 34, 28), 1);
    scala(y + 16, 1, 0, INCHIOSTRO, 2);
    for (int j = -2; j < static_cast<int>(A) + 2; ++j)
        for (int i = 0; i < 17; ++i) {
            Punto& q = s.at(static_cast<int>(x) + 52 + i, static_cast<int>(y) + j);
            if (j < 1 || j > static_cast<int>(A) - 2) { q.col = NICHEL.col; q.lucido = 0.75f; q.z = 9; q.grana = 0.02f; continue; }
            q.col = mix(q.col, rgb(206, 226, 230), 0.2f); q.lucido = 0.9f; q.z += 2.0f;
            if (i == 0 || i == 16) q.col = rgb(250, 252, 252);
            if (i == 8) q.col = rgb(190, 26, 22);
        }
}
void gomma(Scena& s) {   // la gomma bianca nella sua fascetta di carta verde, consumata da una parte
    const Rettangolo r = P.scomparto(pc::GOMMA);
    const float x = f(r.x + 8), y = f(r.y + 9);
    ombra(s, x, y, 44, 18, 4, 2, 2.6f, 2, 0.5f);
    pezzo(s, x, y, 44, 18, 4.0f, 6, 3.0f, {rgb(218, 212, 198), 0.06f, 0.05f}, true);
    pezzo(s, x + 15, y - 0.5f, 30, 19, 0.8f, 1.0f, 0.8f, {rgb(44, 112, 84), 0.16f, 0.03f});
    for (int i = 17; i < 43; ++i) for (const int j : {3, 14}) s.at(static_cast<int>(x) + i, static_cast<int>(y) + j).col = rgb(226, 222, 200);
    for (int j = 0; j < 18; ++j) for (int i = 0; i < 6; ++i) if (hash(i, j, 77) > 0.35f + f(i) * 0.1f) { Punto& q = s.at(static_cast<int>(x) + i, static_cast<int>(y) + j); if (q.z > 6) q.col = mix(q.col, rgb(84, 80, 82), 0.5f); }
    for (int k = 0; k < 12; ++k) s.at(r.x + 3 + static_cast<int>(hash(k, 5, 91) * 52), r.y + 30 + static_cast<int>(hash(k, 6, 91) * 6)).col = rgb(168, 164, 160);
}
void astuccio(Scena& s, const Stato& st) {
    const Rettangolo &a = po::ASTUCCIO, &g = po::TARGHETTE;
    pezzo(s, f(a.x), f(a.y), f(a.w), f(a.h), 3, 3.0f, 2.0f, NOCE, true);
    pezzo(s, f(a.x + 3), f(a.y + 3), f(a.w - 6), f(a.h - 6), 1.5f, -6.0f, 2.0f, VELLUTO);
    pezzo(s, f(g.x - 1), f(g.y), f(g.w + 2), f(g.h), 1, 3.5f, 1.2f, LACCA_ROSSA);
    for (std::size_t k = 1; k < po::ATTREZZI; ++k) pezzo(s, f(P.scomparti[k]) - 1, f(po::VASSOIO.y), 2, f(po::VASSOIO.h), 0.5f, 3.0f, 0.8f, {rgb(52, 58, 122), 0.04f, 0.12f});
    for (int k = 0; k < po::ATTREZZI; ++k) sagoma(s, k);
    if (st.vuoto) return;
    righello(s); matite(s); compasso(s); cronometro(s); regolo(s); gomma(s);
}

void contatori(Scena& s) {   // i tamburi numerati dietro la loro finestra
    const Rettangolo& c = po::CONTATORI;
    pezzo(s, f(c.x), f(c.y), f(c.w), f(c.h), 3, 2.5f, 2.0f, CORNICE_NERA, true);
    viti(s, c, 4, 150, 1.6f);
    for (int riga_ = 0; riga_ < 2; ++riga_) {
        const Rettangolo a = po::tamburo(riga_, riga_ ? 0 : 1), z = po::tamburo(riga_, po::TAMBURI - 1);
        pezzo(s, f(a.x - 2), f(a.y - 1), f(z.x + z.w - a.x + 4), f(a.h + 2), 1.5f, -4.0f, 1.5f, {rgb(8, 8, 8), 0.2f, 0});
        for (int k = riga_ ? 0 : 1; k < po::TAMBURI; ++k) {
            const Rettangolo t = po::tamburo(riga_, k);
            const bool decimi = k == 5;   // il tamburo dei decimi e' rosso, come nei contachilometri
            for (int y = t.y; y < t.y + t.h; ++y)
                for (int x = t.x; x < t.x + t.w; ++x) {
                    const float v = (f(y - t.y) + 0.5f) / f(t.h) * 2 - 1;
                    Punto& q = s.at(x, y);
                    q = {}; q.a_mano = true; q.nx = x == t.x ? -0.4f : x == t.x + t.w - 1 ? 0.4f : 0; q.ny = v * 0.85f; q.nz = std::sqrt(1 - v * v * 0.72f);
                    q.col = decimi ? rgb(150, 26, 22) : rgb(30, 30, 32); q.lucido = 0.12f; q.grana = 0.02f; q.z = 0;
                }
        }
        const Rettangolo g = po::tamburo(riga_, 3), d = po::tamburo(riga_, 5);
        disco(s, f(g.x) - 2.5f, f(g.y) + 3.5f, 1.6f, 0.5f, 0.5f, {rgb(214, 208, 188), 0.1f, 0});   // il segno dei gradi, il punto dei decimi
        disco(s, f(d.x) - 2.0f, f(d.y + d.h) - 3.0f, 1.2f, 0.5f, 0.5f, {rgb(214, 208, 188), 0.1f, 0});
    }
}

// ------------------------------------------------------------------------------------------------- la colonna di sinistra
void tabellone(Scena& s, Luci& l) {
    const Rettangolo &m = P.mobile, &q = P.schermo;
    ombra(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 3, 4, 4, 0.4f);
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 6.0f, 3.5f, CORNICE_NERA, true);
    pezzo(s, f(q.x - 3), f(q.y - 3), f(q.w + 6), f(q.h + 6), 5, -7.0f, 4.0f, {rgb(8, 16, 16), 0.4f, 0});
    for (int y = q.y; y < q.y + q.h; ++y)
        for (int x = q.x; x < q.x + q.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = (f(x - q.x) + 0.5f) / f(q.w) * 2 - 1; p.ny = (f(y - q.y) + 0.5f) / f(q.h) * 2 - 1;
        }
    pezzo(s, f(m.x + 5), f(m.y - 1), f(m.w - 10), 9, 4, 7.0f, 4.0f, GOMMA, true);   // la visiera
    for (const int x : {m.x + 7, m.x + m.w - 7}) vite(s, f(x), f(m.y + m.h) - 8.0f, x, 2.2f);
    gemma(s, f(m.x + m.w - 24), f(m.y + m.h) - 9.5f, 2.2f, VERDE, true, l.comuni);
    for (int j = 0; j < 5; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 5, 34, C3{0.012f, 0.070f, 0.058f}, 2.2f, 24});
}
void tasti(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& v = P.vasca;
    pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h), 4, 2.0f, 2.0f, VERDINO);
    l.tasti.resize(po::TASTI + 1);
    for (int k = 0; k < po::TASTI; ++k) tasto_plexi(s, P.tasto(k), k < 6 ? Plexi::bianco : Plexi::nero, st.tasti, st.premuti, l.tasti[static_cast<std::size_t>(k)]);
}
void ecoscandaglio(Scena& s, Luci& l) {   // il NEL-5: la carta elettrotermica, e la profondita' nelle lampade a cifre
    const Rettangolo &e = P.eco, &c = P.carta_eco;
    pezzo(s, f(e.x), f(e.y), f(e.w), f(e.h), 5, 3.5f, 2.5f, VERDINO_CHIARO, true);
    pezzo(s, f(c.x - 3), f(c.y - 3), f(c.w + 6), f(c.h + 6), 3, 1.5f, 1.5f, BACHELITE, true);
    pezzo(s, f(c.x), f(c.y), f(c.w), f(c.h), 1, -5.0f, 2.0f, {rgb(204, 204, 190), 0.10f, 0.02f});
    for (int y = c.y; y < c.y + c.h; ++y)   // carta grigia, il reticolo azzurro, i fori di trascinamento
        for (int x = c.x; x < c.x + c.w; ++x) {
            Punto& q = s.at(x, y);
            const int i = x - c.x, j = y - c.y;
            if (j > 5 && j < c.h - 6 && ((j - 6) % 10 == 0 || i % 18 == 17)) q.col = mix(q.col, rgb(96, 124, 140), 0.4f);
            if ((j == 2 || j == c.h - 4) && i % 6 < 2) q.col = rgb(64, 64, 58);
            if ((j == 3 || j == c.h - 3) && i % 6 < 2) q.col = rgb(112, 112, 100);
        }
    lampade_a_cifre(s, P.display_eco, po::CIFRA_L, l.comuni);
    for (const auto& [x, y] : {std::pair{e.x + 5, e.y + 5}, {e.x + e.w - 5, e.y + 5}, {e.x + 5, e.y + e.h - 5}}) vite(s, f(x), f(y), x + y, 1.6f);
}
void pomelli(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo p{134, P.eco.y, 100, P.eco.h};
    pezzo(s, f(p.x), f(p.y), f(p.w), f(p.h), 5, 2.5f, 2.5f, VERDINO_CHIARO, true);
    for (std::size_t k = 0; k < P.manopola_x.size(); ++k) {
        manopola(s, *scritte, f(P.manopola_x[k]), f(P.manopola_y), pc::MANOPOLA_R, -140.0f + 10.0f * f(st.scatto), "");
        lampade_a_cifre(s, P.display_pomelli[k], po::CIFRA_L, l.comuni);
    }
    tasto_plexi(s, P.centra, Plexi::rosso, st.tasti, st.premuti, l.tasti[po::TASTI]);
}

struct Disegno { Scena s; Luci l; };
Disegno costruisci(const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    tabellone(d.s, d.l);
    tasti(d.s, st, d.l);
    ecoscandaglio(d.s, d.l);
    pomelli(d.s, st, d.l);
    striscia(d.s);
    plottatore(d.s, d.l);
    usura(d.s, 0, 0, W, 510, 0.55f, 23, P.vasca);
    astuccio(d.s, st);
    contatori(d.s);
    if (st.carrello) carrello(d.s);
    return d;
}

}  // namespace

int main(int argc, char** argv) {
    const bool prova = argc > 2 && !std::strcmp(argv[1], "--prova");
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", file = std::string(argv[argc - 1]) + "/carta_alfa.con";
    const Font sette = Font::carica(FO + "incisione688_7.fnt"), cinque = Font::carica(FO + "incisione960_5.fnt");
    scritte = &sette;
    piccole = &cinque;
    std::vector<Ritaglio> v;
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) { v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, LUCE), {}}); };
    const auto forato = [&](const std::function<bool(int, int)>& pieno) {   // l'ultimo aggiunto: dove non e' pieno si vede il foglio
        Ritaglio& r = v.back();
        for (int y = 0; y < r.r.h; ++y) for (int x = 0; x < r.r.w; ++x) r.pieno.push_back(pieno(r.r.x + x, r.r.y + y));
    };
    aggiungi("sfondo", costruisci({}), {0, 0, W, H});
    Stato x;
    x.spie = x.vuoto = x.carrello = true;
    const Disegno d = costruisci(x);
    aggiungi("carrello_su", d, po::CARRELLO_SU), forato([](int a, int b) { return nel_blocco(po::CARRELLO_SU, a, b); });
    aggiungi("carrello_giu", d, po::CARRELLO_GIU), forato([](int a, int b) { return nel_blocco(po::CARRELLO_GIU, a, b); });
    aggiungi("aste", d, po::ASTE), forato([](int a, int) { return sull_asta(a); });
    aggiungi("pennino", d, po::PENNINO), forato(sul_pennino);
    if (!prova) {
        for (int k = 0; k < po::SPIE; ++k) { const auto r = po::spia(k); aggiungi("spia" + std::to_string(k), d, {r.x + 1, r.y + 2, 16, 16}); }
        aggiungi("deriva", d, {885, 8, 17, 17});
        for (int k = 0; k < po::ATTREZZI; ++k) aggiungi("via" + std::to_string(k), d, P.scomparto(k));
        for (const auto& [nome, luce, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
            Stato y;
            y.tasti = luce;
            y.premuti = premuti;
            const Disegno q = costruisci(y);
            for (int k = 0; k <= po::TASTI; ++k)
                aggiungi("tasto" + std::to_string(k) + "_" + nome, q, largo_di(k < po::TASTI ? P.tasto(k) : P.centra, po::MARGINE_TASTO), {&q.l.tasti[static_cast<std::size_t>(k)]});
        }
        for (int k = 0; k < po::SCATTI; ++k) {
            Stato y;
            y.scatto = k;
            const Disegno q = costruisci(y);
            for (int m = 0; m < 2; ++m) aggiungi("manopola" + std::to_string(m) + "_" + std::to_string(k), q, P.manopola(m));
        }
    }
    scrivi(file, v, 256 - pc::N_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
    return 0;
}
