// Lo sfondo della postazione Carta del 688 a 960x540 (roadmap 40): il tavolo da carteggio della camera di controllo, senza
// scritte (le mette il gioco, nella sua lingua) e coi pezzi che cambiano: gli attrezzi del vassoio quando sono in mano, i
// tasti, le spie, le manopole a ogni scatto, il nastro di carta agli angoli del foglio. Due file: la luce bianca di giorno
// e quella rossa di notte. I colori sono 107, sparsi fra quelli della carta (carta_larga_posti.hpp).
// Uso: consolle_carta_688 <cartella di uscita>          (scrive carta_688_giorno.con e carta_688_notte.con)
//      consolle_carta_688 --prova <cartella>            (solo i due sfondi a colori pieni, in PPM, per guardarli in fretta)
#include <cstdio>
#include <fstream>
#include <functional>
#include <thread>

#include "carta_larga_posti.hpp"
#include "consolle_scrivi.hpp"
#include "rilievo.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_carta;

namespace {

struct Stato {
    int tasti = 0;                 // la luce di tutti i tasti (0, 1 ciano, 2 ambra)
    bool premuti = false, spie = false, vuoto = false, nastro = false;   // vuoto: gli attrezzi in mano; nastro: agli angoli del foglio
    int scatto = 14;
    bool notte = false;
};
struct Luci {
    std::vector<Lampada> comuni;
    std::vector<std::vector<Lampada>> tasti, spie;
};
const Font* scritte = nullptr;

const Materiale LEGNO{rgb(120, 70, 38), 0.34f, 0.03f};
const Materiale PANNO{rgb(24, 58, 48), 0.02f, 0.16f};
const Materiale LINOLEUM{rgb(40, 60, 54), 0.10f, 0.05f};
const Materiale AVORIO{rgb(228, 222, 198), 0.35f, 0.015f};
const Materiale PLEXI{rgb(150, 168, 138), 0.85f, 0.0f};

void banco(Scena& s) {
    for (auto& q : s.p) { q.col = LAMIERA.col; q.lucido = LAMIERA.lucido; q.grana = LAMIERA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, LAMIERA_CHIARA);            // l'architrave coi display
    pezzo(s, 722, 36, W - 722 + 8, 476, 3, 1.5f, 2.0f, LAMIERA);            // il montante di destra
}

void architrave(Scena& s, const Stato& st, Luci& l) {
    targa(s, *scritte, po::TARGA_SISTEMA.x, po::TARGA_SISTEMA.y, po::TARGA_SISTEMA.w, "", po::TARGA_SISTEMA.h);
    l.spie.resize(po::SPIE);
    static const C3 ACCESE[po::SPIE] = {rgb(96, 232, 150), rgb(255, 176, 60), rgb(110, 200, 255)}, SPENTE[po::SPIE] = {rgb(44, 62, 54), rgb(70, 58, 42), rgb(44, 56, 68)};
    for (int k = 0; k < po::SPIE; ++k) {
        const Rettangolo r = po::spia(k);
        const auto x = static_cast<float>(r.x);
        pezzo(s, x, 7, 52, 19, 2.5f, -2.0f, 1.2f, NERO_OPACO);
        const C3 c = ACCESE[k];
        pezzo(s, x + 2, 9, 48, 15, 1.5f, 3.0f, 1.5f, {st.spie ? c * 0.6f : SPENTE[k], 0.5f, 0.02f});
        if (!st.spie) continue;
        for (int y = 10; y < 23; ++y) for (int i = r.x + 3; i < r.x + 49; ++i) s.at(i, y).emette = c * (0.55f - 0.02f * std::fabs(static_cast<float>(y) - 16.0f));
        l.spie[static_cast<std::size_t>(k)].push_back({x + 26, 16, 8, c, 0.6f, 24});
    }
    for (const auto& r : po::DISPLAY) {
        pezzo(s, static_cast<float>(r.x), 7, static_cast<float>(r.w), 19, 2, -3.0f, 1.8f, {rgb(20, 6, 8), 0.7f, 0});
        l.comuni.push_back({static_cast<float>(r.x) + static_cast<float>(r.w) / 2, 16, 8, rgb(255, 50, 36), 0.35f, 20});
    }
    gemma(s, po::GEMMA_ACCESO_X, po::GEMME_Y, 5, rgb(80, 240, 130), true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 8, static_cast<int>(x) + 3, 2.6f); vite(s, x, 25, static_cast<int>(x) + 9, 2.6f); }
}

// la vena del legno: lunga lungo il listello, fitta di traverso
C3 vena(float lungo, float traverso, int seme) {
    const float a = rumore(lungo * 0.030f, traverso * 0.55f + rumore(lungo * 0.012f, 3.0f, seme) * 4.0f, seme), b = rumore(lungo * 0.11f, traverso * 1.9f, seme + 1);
    C3 c = mix(rgb(70, 34, 17), rgb(158, 96, 50), std::clamp(a * 0.75f + b * 0.35f, 0.0f, 1.0f));
    if (rumore(lungo * 0.022f, traverso * 1.3f, seme + 2) > 0.74f) c = c * 0.62f;
    return c;
}

void tavolo(Scena& s, Luci& l) {
    const Rettangolo &t = po::TAVOLO, &c = po::CARTA;
    const auto f = [](int v) { return static_cast<float>(v); };
    pezzo(s, f(t.x - 2), f(t.y - 1), f(t.w + 4), f(t.h + 3), 6, -1.5f, 1.5f, {rgb(22, 24, 26), 0.1f, 0});
    pezzo(s, f(t.x), f(t.y), f(t.w), f(t.h), 5, 8.0f, 4.5f, LEGNO, true);
    for (int y = t.y; y < t.y + t.h; ++y)
        for (int x = t.x; x < t.x + t.w; ++x) {
            const int dx = std::min(x - t.x, t.x + t.w - 1 - x), dy = std::min(y - t.y, t.y + t.h - 1 - y);
            Punto& q = s.at(x, y);
            q.col = dy <= dx ? vena(f(x), f(y), y < t.y + 40 ? 51 : 61) : vena(f(y), f(x), x < t.x + 40 ? 71 : 81);
            if (std::abs(dx - dy) < 1 && dx < 13) q.col = q.col * 0.42f;   // il giunto a quarantacinque gradi
        }
    // dentro il bordo: il piano, il listello fra la carta e il vassoio, il vassoio foderato di panno
    pezzo(s, f(c.x - 3), f(c.y - 3), f(c.w + 6), f(c.h + 6), 1.5f, -7.0f, 2.5f, LINOLEUM);
    pezzo(s, f(po::VASSOIO.x - 3), f(po::VASSOIO.y - 3), f(po::VASSOIO.w + 6), f(po::TARGHETTE.y + po::TARGHETTE.h - po::VASSOIO.y + 6), 2, -8.0f, 3.0f, PANNO);
    pezzo(s, f(po::TARGHETTE.x - 1), f(po::TARGHETTE.y), f(po::TARGHETTE.w + 2), f(po::TARGHETTE.h), 1, 3.5f, 1.2f, TARGA);
    for (std::size_t k = 1; k < po::ATTREZZI; ++k) pezzo(s, f(po::SCOMPARTI[k]) - 1, f(po::VASSOIO.y - 1), 2, f(po::VASSOIO.h + 1), 0.5f, 4.0f, 0.8f, ACCIAIO);
    // gli angoli d'ottone
    for (int k = 0; k < 4; ++k) {
        const float x = k % 2 ? f(t.x + t.w) : f(t.x), y = k / 2 ? f(t.y + t.h) : f(t.y), sx = k % 2 ? -1.0f : 1.0f, sy = k / 2 ? -1.0f : 1.0f;
        const auto lato = [&](float w, float h) { pezzo(s, sx > 0 ? x : x - w, sy > 0 ? y : y - h, w, h, 3, 0.9f, 1.0f, OTTONE); };
        const float prima = s.at(static_cast<int>(x + sx * 6), static_cast<int>(y + sy * 6)).z;
        lato(26, 11), lato(11, 26);
        for (int j = 0; j < 11; ++j) for (int i = 0; i < 11; ++i) { Punto& q = s.at(static_cast<int>(x + sx * (f(i) + 0.5f)), static_cast<int>(y + sy * (f(j) + 0.5f))); q.z = std::min(q.z, prima + 0.9f); }
        vite(s, x + sx * 6.5f, y + sy * 6.5f, 120 + k, 2.2f);
        vite(s, x + sx * 21.0f, y + sy * 5.5f, 130 + k, 1.6f);
        vite(s, x + sx * 5.5f, y + sy * 21.0f, 140 + k, 1.6f);
    }
    // la carta e' chiara: rimanda luce sul bordo
    for (int x = c.x + 12; x < c.x + c.w; x += 24) for (const int y : {c.y + 8, c.y + c.h - 8}) l.comuni.push_back({f(x), f(y), 13, C3{0.20f, 0.34f, 0.46f}, 0.55f, 13});
    for (int y = c.y + 12; y < c.y + c.h; y += 24) for (const int x : {c.x + 8, c.x + c.w - 8}) l.comuni.push_back({f(x), f(y), 13, C3{0.20f, 0.34f, 0.46f}, 0.55f, 13});
}

// un'ombra morbida sul panno, sotto un attrezzo
void ombra(Scena& s, float x, float y, float w, float h, float r, float forza = 0.45f) {
    for (int py = static_cast<int>(y) - 2; py < static_cast<int>(y + h) + 7; ++py)
        for (int px = static_cast<int>(x) - 2; px < static_cast<int>(x + w) + 7; ++px) {
            if (!Scena::dentro(px, py)) continue;
            const float d = sd(static_cast<float>(px) + 0.5f, static_cast<float>(py) + 0.5f, x + 2.0f, y + 2.6f, w, h, r);
            if (d < 2.5f) s.at(px, py).ombra *= 1.0f - forza * std::clamp((2.5f - d) / 4.0f, 0.0f, 1.0f);
        }
}
// quel che resta quando l'attrezzo e' in mano: il panno segnato
void impronta(Scena& s, float x, float y, float w, float h, float r) { pezzo(s, x, y, w, h, r, -1.1f, 2.0f, {rgb(17, 43, 36), 0.02f, 0.16f}); }

// Un'asta tonda fra due punti: matite, gambe del compasso
void asta(Scena& s, float x0, float y0, float x1, float y1, const std::function<float(float)>& raggio, const std::function<C3(float, float)>& colore, float lucido, float z = 4.0f) {
    const float dx = x1 - x0, dy = y1 - y0, lungo = std::hypot(dx, dy), ux = dx / lungo, uy = dy / lungo;
    const int bx0 = static_cast<int>(std::min(x0, x1)) - 5, bx1 = static_cast<int>(std::max(x0, x1)) + 5, by0 = static_cast<int>(std::min(y0, y1)) - 5, by1 = static_cast<int>(std::max(y0, y1)) + 5;
    for (int y = by0; y <= by1; ++y)
        for (int x = bx0; x <= bx1; ++x) {
            const float px = static_cast<float>(x) + 0.5f - x0, py = static_cast<float>(y) + 0.5f - y0, k = px * ux + py * uy, v = -px * uy + py * ux;
            if (k < 0 || k > lungo || !Scena::dentro(x, y)) continue;
            const float r = raggio(k);
            if (r <= 0.2f || std::fabs(v) > r) continue;
            const float q = v / r;
            Punto& p = s.at(x, y);
            p.col = colore(k, q); p.lucido = lucido; p.grana = 0; p.ombra = 1; p.a_mano = true;
            p.nx = -uy * q * 0.85f; p.ny = ux * q * 0.85f; p.nz = std::sqrt(std::max(0.06f, 1 - q * q * 0.72f));
            p.z = std::max(p.z, z + r * std::sqrt(std::max(0.0f, 1 - q * q)));
        }
}
void ombra_asta(Scena& s, float x0, float y0, float x1, float y1, float r) {
    const float dx = x1 - x0, dy = y1 - y0, lungo = std::hypot(dx, dy), ux = dx / lungo, uy = dy / lungo;
    for (int y = static_cast<int>(std::min(y0, y1)) - 3; y <= static_cast<int>(std::max(y0, y1)) + 8; ++y)
        for (int x = static_cast<int>(std::min(x0, x1)) - 2; x <= static_cast<int>(std::max(x0, x1)) + 6; ++x) {
            const float px = static_cast<float>(x) - 1.5f - x0, py = static_cast<float>(y) - 2.6f - y0, k = px * ux + py * uy, v = std::fabs(-px * uy + py * ux);
            if (k < 0 || k > lungo || v > r + 1.5f || !Scena::dentro(x, y)) continue;
            s.at(x, y).ombra *= 1.0f - 0.5f * std::clamp(r + 1.5f - v, 0.0f, 1.0f);
        }
}

// il righello a parallele: due regoli di plexiglas con i bracci d'ottone, la graduazione sui bordi
void righello(Scena& s) {
    const Rettangolo r = po::scomparto(po::RIGHELLO);
    const auto x = static_cast<float>(r.x + 7), y = static_cast<float>(r.y + 4);
    constexpr float L = 152, H1 = 11;
    for (const float dy : {0.0f, 17.0f}) {
        ombra(s, x + (dy > 0 ? 3.0f : 0.0f), y + dy, L, H1, 1.5f, 0.35f);
        const float x0 = x + (dy > 0 ? 3.0f : 0.0f);
        for (int j = 0; j < static_cast<int>(H1); ++j)
            for (int i = 0; i < static_cast<int>(L); ++i) {
                Punto& q = s.at(static_cast<int>(x0) + i, static_cast<int>(y + dy) + j);
                q.col = mix(q.col, PLEXI.col, 0.62f); q.lucido = 0.9f; q.grana *= 0.4f; q.z += 2.4f; q.ombra = std::max(q.ombra, 0.92f);
                if (j == 0 || i == 0) q.col = mix(q.col, rgb(236, 244, 222), 0.75f);
                if (j == static_cast<int>(H1) - 1 || i == static_cast<int>(L) - 1) q.col = q.col * 0.62f;
                const bool sopra = dy == 0.0f;   // la graduazione: sul bordo di fuori
                const int fondo = sopra ? j - 1 : static_cast<int>(H1) - 2 - j;
                if (i > 3 && i < static_cast<int>(L) - 4 && (i - 4) % 3 == 0 && fondo >= 0 && fondo < ((i - 4) % 30 == 0 ? 5 : (i - 4) % 15 == 0 ? 4 : 2)) q.col = rgb(26, 30, 30), q.lucido = 0.3f;
            }
        // una riga incisa a meta'
        for (int i = 6; i < static_cast<int>(L) - 6; ++i) { Punto& q = s.at(static_cast<int>(x0) + i, static_cast<int>(y + dy) + 6); q.col = mix(q.col, rgb(196, 60, 48), 0.45f); }
    }
    for (const float bx : {28.0f, 112.0f}) {   // i bracci, coi perni
        ombra_asta(s, x + bx, y + 6, x + bx + 16, y + 23, 2);
        asta(s, x + bx, y + 6, x + bx + 16, y + 23, [](float) { return 2.2f; }, [](float, float) { return OTTONE.col; }, 0.75f, 7);
        for (const auto& [px, py] : {std::pair{x + bx, y + 6}, {x + bx + 16, y + 23}}) disco(s, px, py, 3.0f, 2.0f, 2.0f, OTTONE, true), disco(s, px, py, 1.2f, 0.8f, 1.0f, ACCIAIO, true);
    }
}

void matita(Scena& s, float x0, float y0, float x1, float y1, C3 vernice, C3 mina) {
    ombra_asta(s, x0, y0, x1, y1, 2.6f);
    const float lungo = std::hypot(x1 - x0, y1 - y0);
    asta(s, x0, y0, x1, y1, [](float k) { return k < 9 ? 0.45f + k * 0.26f : 2.7f; },
         [&](float k, float q) {
             if (k < 3) return mina;
             if (k < 9.5f + 0.8f * std::sin(q * 6)) return rgb(222, 184, 132);
             if (k > lungo - 5) return mina * 0.9f + rgb(40, 40, 40) * 0.4f;
             if (k > lungo - 7) return rgb(214, 184, 90);
             return std::fabs(q) < 0.30f ? vernice * 1.18f : q < 0 ? vernice : vernice * 0.62f;   // le facce dell'esagono
         }, 0.45f);
}
void matite(Scena& s) {
    const Rettangolo r = po::scomparto(po::MATITE);
    const auto x = static_cast<float>(r.x), y = static_cast<float>(r.y);
    matita(s, x + 6, y + 8.5f, x + 98, y + 6.0f, rgb(196, 40, 34), rgb(170, 28, 26));
    matita(s, x + 100, y + 17.5f, x + 9, y + 19.5f, rgb(38, 74, 170), rgb(30, 52, 140));
    matita(s, x + 5, y + 31.0f, x + 96, y + 28.0f, rgb(232, 176, 40), rgb(34, 34, 38));
}

void compasso(Scena& s) {
    const Rettangolo r = po::scomparto(po::COMPASSO);
    const auto x = static_cast<float>(r.x), y = static_cast<float>(r.y);
    const float cx = x + 12, cy = y + 18.5f;
    for (const float punta : {8.0f, 29.5f}) {
        ombra_asta(s, cx, cy, x + 97, y + punta, 2.4f);
        asta(s, cx, cy, x + 97, y + punta, [](float k) { return k < 40 ? 3.0f - k * 0.012f : k < 44 ? 3.0f : std::max(0.42f, 2.2f - (k - 44) * 0.045f); },
             [](float k, float) { return k < 40 ? OTTONE.col : k < 44 ? OTTONE.col * 0.7f : ACCIAIO.col; }, 0.8f, 4);
    }
    // la vite che lo regola, fra le gambe, e la testa zigrinata
    asta(s, x + 42, y + 11.5f, x + 42, y + 26.0f, [](float) { return 1.1f; }, [](float k, float) { return static_cast<int>(k) % 2 ? ACCIAIO.col : ACCIAIO.col * 0.55f; }, 0.7f, 5);
    disco(s, x + 42, y + 18.7f, 3.2f, 5.0f, 2.0f, OTTONE, true);
    disco(s, cx, cy, 7.0f, 6.0f, 2.5f, OTTONE, true);
    disco(s, cx, cy, 3.4f, 1.6f, 1.6f, ACCIAIO, true);
    pezzo(s, x + 1.5f, cy - 2.2f, 6, 4.4f, 1.2f, 6, 1.5f, OTTONE, true);
}

void cronometro(Scena& s) {
    constexpr float CX = po::CRONO_X + 0.5f, CY = po::CRONO_Y + 0.5f;
    ombra(s, CX - 16, CY - 16, 32, 32, 16, 0.5f);
    pezzo(s, CX - 2.5f, CY - 20, 5, 5, 1, 4, 1.2f, ACCIAIO, true);
    disco(s, CX, CY, 16, 6, 3.5f, ACCIAIO, true);
    disco(s, CX, CY, po::CRONO_R + 0.5f, -1.4f, 1.0f, AVORIO);
    for (int k = 0; k < 60; ++k) {
        const float a = static_cast<float>(k) * 0.10472f;
        for (float q = po::CRONO_R - (k % 15 == 0 ? 4.0f : k % 5 == 0 ? 3.0f : 1.4f); q < po::CRONO_R - 0.4f; q += 0.5f) {
            Punto& p = s.at(static_cast<int>(CX + std::sin(a) * q), static_cast<int>(CY - std::cos(a) * q));
            p.col = k % 5 == 0 ? rgb(30, 32, 36) : mix(p.col, rgb(60, 62, 66), 0.35f);
        }
    }
}

// il regolo di Ekelund: il corpo d'avorio, lo scorrevole, il cursore di vetro
void regolo(Scena& s) {
    const Rettangolo r = po::scomparto(po::REGOLO);
    const auto x = static_cast<float>(r.x + 6), y = static_cast<float>(r.y + 6);
    constexpr float L = 146, A = 26;
    ombra(s, x, y, L, A, 1.5f, 0.5f);
    pezzo(s, x, y, L, A, 1.5f, 4.5f, 1.6f, AVORIO);
    pezzo(s, x + 1, y + 8, L - 2, 10, 0.5f, -0.9f, 0.8f, {rgb(236, 228, 196), 0.35f, 0.015f});
    const auto scala = [&](float riga, float verso, float sposta, C3 col, float decadi) {   // logaritmica, come le vere
        for (int d = 0; d < static_cast<int>(decadi); ++d)
            for (int k = 10; k < 100; ++k) {
                if (k >= 50 ? k % 5 : k >= 20 ? k % 2 : 0) continue;
                const float px = x + 4 + sposta + (static_cast<float>(d) + std::log10(static_cast<float>(k) / 10.0f)) * (L - 14) / decadi;
                const int alta = k % 10 == 0 ? 4 : k % 5 == 0 ? 3 : 2;
                for (int j = 0; j < alta; ++j) if (px < x + L - 2) s.at(static_cast<int>(px), static_cast<int>(riga + verso * static_cast<float>(j))).col = col;
            }
    };
    scala(y + 7, -1, 0, rgb(28, 30, 34), 1);
    scala(y + 8, 1, 9, rgb(170, 34, 28), 1);
    scala(y + 16, -1, 5, rgb(28, 30, 34), 2);
    scala(y + 18, 1, 0, rgb(28, 60, 120), 2);
    // il cursore
    ombra(s, x + 86, y - 2, 22, A + 4, 1.5f, 0.35f);
    for (int j = -2; j < static_cast<int>(A) + 2; ++j)
        for (int i = 0; i < 22; ++i) {
            Punto& q = s.at(static_cast<int>(x) + 86 + i, static_cast<int>(y) + j);
            const bool telaio = j < 1 || j > static_cast<int>(A) - 2;
            if (telaio) { q.col = ACCIAIO.col; q.lucido = 0.75f; q.z = 9; q.grana = 0.02f; continue; }
            q.col = mix(q.col, rgb(206, 226, 230), 0.22f); q.lucido = 0.9f; q.z += 2.0f;
            if (i == 0 || i == 21) q.col = mix(q.col, rgb(250, 252, 252), 0.6f);
            if (i == 11) q.col = rgb(190, 26, 22);
        }
}

void gomma(Scena& s) {
    const Rettangolo r = po::scomparto(po::GOMMA);
    const auto x = static_cast<float>(r.x + 12), y = static_cast<float>(r.y + 8);
    ombra(s, x, y, 52, 20, 4, 0.5f);
    pezzo(s, x, y, 52, 20, 4.5f, 6, 3.5f, {rgb(206, 104, 92), 0.06f, 0.05f}, true);
    for (int j = 0; j < 20; ++j)   // la meta' blu, e la fascetta
        for (int i = 0; i < 52; ++i) {
            Punto& q = s.at(static_cast<int>(x) + i, static_cast<int>(y) + j);
            if (q.z < s.at(static_cast<int>(x) + 26, static_cast<int>(y) + 10).z - 5.5f) continue;
            const float taglio = 33.0f + static_cast<float>(j) * 0.18f;
            if (static_cast<float>(i) > taglio) q.col = rgb(64, 92, 132);
            if (i < 5 && j > 12) q.col = mix(q.col, rgb(70, 62, 66), 0.45f);   // sporca di grafite dove si usa
        }
    for (int k = 0; k < 16; ++k) {   // le briciole
        const int px = r.x + 3 + static_cast<int>(hash(k, 5, 91) * 74.0f), py = r.y + 27 + static_cast<int>(hash(k, 6, 91) * 9.0f);
        if (px < r.x + r.w - 2 && py < r.y + r.h - 1) s.at(px, py).col = mix(rgb(206, 104, 92), rgb(120, 60, 56), hash(k, 7, 91));
    }
}

void vassoio(Scena& s, const Stato& st) {
    if (!st.vuoto) { righello(s); matite(s); compasso(s); cronometro(s); regolo(s); gomma(s); return; }
    const auto r = [](int k) { return po::scomparto(k); };
    const auto f = [](int v) { return static_cast<float>(v); };
    impronta(s, f(r(po::RIGHELLO).x + 7), f(r(po::RIGHELLO).y + 4), 155, 28, 2);
    for (const float y : {4.5f, 15.5f, 26.5f}) impronta(s, f(r(po::MATITE).x + 6), f(r(po::MATITE).y) + y, 94, 6, 3);
    impronta(s, f(r(po::COMPASSO).x + 4), f(r(po::COMPASSO).y + 7), 94, 23, 10);
    impronta(s, po::CRONO_X - 15.5f, po::CRONO_Y - 15.5f, 32, 32, 16);
    impronta(s, f(r(po::REGOLO).x + 6), f(r(po::REGOLO).y + 6), 146, 26, 2);
    impronta(s, f(r(po::GOMMA).x + 12), f(r(po::GOMMA).y + 8), 52, 20, 4);
}

void schermo(Scena& s, Luci& l) {
    const Rettangolo &m = po::MOBILE, &q = po::SCHERMO;
    const auto f = [](int v) { return static_cast<float>(v); };
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 5, 5.0f, 3.5f, CORNICE, true);
    pezzo(s, f(q.x - 3), f(q.y - 3), f(q.w + 6), f(q.h + 6), 4, -6.0f, 4.0f, CORNICE_DENTRO);
    for (int y = q.y; y < q.y + q.h; ++y)
        for (int x = q.x; x < q.x + q.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = (f(x) + 0.5f - f(q.x)) / f(q.w) * 2 - 1; p.ny = (f(y) + 0.5f - f(q.y)) / f(q.h) * 2 - 1;
        }
    for (int k = 0; k < 4; ++k) vite(s, f(k % 2 ? m.x + m.w - 6 : m.x + 6) + 0.5f, f(k / 2 ? m.y + m.h - 7 : m.y + 6) + 0.5f, 60 + k, 2.2f);
    gemma(s, f(m.x + m.w - 20), f(m.y + m.h) - 9.5f, 2.2f, rgb(96, 240, 140), true, l.comuni);
    for (int j = 0; j < 5; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 5, 34, C3{0.012f, 0.070f, 0.060f}, 2.5f, 24});
}

void tastiera(Scena& s, const Caratteri& c, const Stato& st, Luci& l) {
    const Rettangolo& v = po::VASCA_TASTI;
    pezzo(s, static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.w), static_cast<float>(v.h), 4, -2.0f, 2.0f, {rgb(60, 66, 74), 0.16f, 0.05f});
    l.tasti.resize(po::TASTI + 1);
    for (int k = 0; k <= po::TASTI; ++k) {
        const Rettangolo r = k < po::TASTI ? po::tasto(k) : po::CENTRA;
        tasto(s, c, r.x, r.y, r.w, r.h, {"", "", "", st.tasti}, l.tasti[static_cast<std::size_t>(k)], st.premuti ? 4.5f : 8.0f);
    }
}

void ecoscandaglio(Scena& s, Luci& l) {
    const Rettangolo &e = po::ECO, &c = po::CARTA_ECO, &d = po::DISPLAY_ECO;
    const auto f = [](int v) { return static_cast<float>(v); };
    pezzo(s, f(e.x), f(e.y), f(e.w), f(e.h), 4, 3.5f, 2.5f, LAMIERA_CHIARA);
    pezzo(s, f(c.x - 3), f(c.y - 3), f(c.w + 6), f(c.h + 6), 3, 1.5f, 1.5f, CORNICE, true);
    pezzo(s, f(c.x), f(c.y), f(c.w), f(c.h), 1, -5.0f, 2.0f, {rgb(214, 206, 178), 0.10f, 0.02f});
    for (int y = c.y; y < c.y + c.h; ++y)   // la carta termica, col reticolo stampato e i fori di trascinamento
        for (int x = c.x; x < c.x + c.w; ++x) {
            Punto& q = s.at(x, y);
            const int i = x - c.x, j = y - c.y;
            if (j > 5 && j < c.h - 6 && ((j - 6) % 10 == 0 || i % 18 == 17)) q.col = mix(q.col, rgb(150, 126, 88), (j - 6) % 10 == 0 && i % 18 == 17 ? 0.6f : 0.34f);
            if ((j == 2 || j == c.h - 4) && i % 6 < 2) q.col = rgb(70, 62, 48);
            if ((j == 3 || j == c.h - 3) && i % 6 < 2) q.col = rgb(120, 108, 84);
        }
    pezzo(s, f(d.x), f(d.y), f(d.w), f(d.h), 2, -3.0f, 1.8f, {rgb(20, 6, 8), 0.7f, 0});
    l.comuni.push_back({f(d.x) + f(d.w) / 2, f(d.y) + f(d.h) / 2, 8, rgb(255, 50, 36), 0.35f, 18});
    for (int k = 0; k < 4; ++k) vite(s, f(k % 2 ? e.x + e.w - 5 : e.x + 5) - 0.5f, f(k / 2 ? e.y + e.h - 5 : e.y + 5) - 0.5f, 90 + k, 1.8f);
}

void pomelli(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& p = po::POMELLI;
    const auto f = [](int v) { return static_cast<float>(v); };
    pezzo(s, f(p.x), f(p.y), f(p.w), f(p.h), 4, 2.5f, 2.5f, LAMIERA_CHIARA);
    for (std::size_t k = 0; k < po::MANOPOLA_X.size(); ++k) {
        manopola(s, *scritte, static_cast<float>(po::MANOPOLA_X[k]), po::MANOPOLA_Y, po::MANOPOLA_R, -140.0f + 10.0f * static_cast<float>(st.scatto), "");
        const Rettangolo d = po::DISPLAY_POMELLI[k];
        pezzo(s, f(d.x), f(d.y), f(d.w), f(d.h), 2, -3.0f, 1.8f, {rgb(20, 6, 8), 0.7f, 0});
        l.comuni.push_back({f(d.x) + f(d.w) / 2, f(d.y) + f(d.h) / 2, 8, rgb(255, 50, 36), 0.35f, 16});
    }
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

// il nastro di carta agli angoli del foglio: strisce di traverso, strappate a mano, mezze trasparenti
constexpr int NASTRO_W = 34, NASTRO_H = 30;
Rettangolo angolo(int k) {
    const Rettangolo& c = po::CARTA;
    return {k % 2 ? c.x + c.w - NASTRO_W + 3 : c.x - 3, k / 2 ? c.y + c.h - NASTRO_H + 3 : c.y - 3, NASTRO_W, NASTRO_H};
}
bool sul_nastro(int k, int i, int j) {   // coordinate del ritaglio
    const float u = k % 2 ? static_cast<float>(NASTRO_W - 1 - i) : static_cast<float>(i), v = k / 2 ? static_cast<float>(NASTRO_H - 1 - j) : static_cast<float>(j);
    const float asse = u * 0.66f + v * 0.75f, lungo = -u * 0.75f + v * 0.66f;   // asse: quanto dentro il foglio
    const float strappo = 1.6f * (rumore(asse * 0.9f, static_cast<float>(k) * 7.0f, 33) - 0.5f);
    return asse > 6.0f && asse < 17.0f && std::fabs(lungo) < 17.0f + strappo;
}
void nastri(Scena& s) {
    for (int k = 0; k < 4; ++k) {
        const Rettangolo r = angolo(k);
        for (int j = 0; j < r.h; ++j)
            for (int i = 0; i < r.w; ++i) {
                if (!sul_nastro(k, i, j)) continue;
                Punto& q = s.at(r.x + i, r.y + j);
                q = {};
                q.z = 6.0f; q.col = mix(rgb(196, 178, 126), rgb(222, 206, 158), rumore(static_cast<float>(i) * 0.4f, static_cast<float>(j) * 0.4f, 40 + k)); q.lucido = 0.12f; q.grana = 0.05f;
            }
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
    schermo(d.s, d.l);
    tastiera(d.s, c, st, d.l);
    ecoscandaglio(d.s, d.l);
    pomelli(d.s, st, d.l);
    striscia(d.s);
    usura(d.s, 0, 0, W, 34, 0.55f, 21);
    usura(d.s, 722, 34, W, 511, 0.8f, 22, po::VASCA_TASTI);
    tavolo(d.s, d.l);
    vassoio(d.s, st);
    if (st.nastro) nastri(d.s);
    return d;
}

Sala sala(bool notte) {
    if (notte) return {{0.92f, 0.085f, 0.045f}, {0.060f, 0.012f, 0.012f}, {0.10f, 0.020f, 0.014f}, 1.10f, {0.60f, 0.06f, 0.02f}};
    return {{0.98f, 1.00f, 0.98f}, {0.075f, 0.080f, 0.088f}, {0.07f, 0.055f, 0.045f}, 1.12f, {0.34f, 0.32f, 0.26f}};
}

void consolle(const Caratteri& c, bool notte, const std::string& file) {
    std::vector<Ritaglio> v;
    const Sala luce = sala(notte);
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) {
        v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, luce), {}});
    };
    Stato st;
    st.notte = notte;
    aggiungi("sfondo", costruisci(c, st), {0, 0, W, H});
    for (const auto& [nome, quale, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
        Stato x = st;
        x.tasti = quale;
        x.premuti = premuti;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k <= po::TASTI; ++k)
            aggiungi("tasto" + std::to_string(k) + "_" + nome, d, largo_di(k < po::TASTI ? po::tasto(k) : po::CENTRA, po::MARGINE_TASTO), {&d.l.tasti[static_cast<std::size_t>(k)]});
    }
    {
        Stato x = st;
        x.spie = x.vuoto = x.nastro = true;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::SPIE; ++k) aggiungi("spia" + std::to_string(k), d, largo_di(po::spia(k), 3), {&d.l.spie[static_cast<std::size_t>(k)]});
        for (int k = 0; k < po::ATTREZZI; ++k) aggiungi("via" + std::to_string(k), d, po::scomparto(k));
        for (int k = 0; k < 4; ++k) {
            aggiungi("nastro" + std::to_string(k), d, angolo(k));
            Ritaglio& r = v.back();
            r.pieno.resize(r.px.size());
            for (int j = 0; j < r.r.h; ++j) for (int i = 0; i < r.r.w; ++i) r.pieno[static_cast<std::size_t>(j) * static_cast<std::size_t>(r.r.w) + static_cast<std::size_t>(i)] = sul_nastro(k, i, j);
        }
    }
    for (int k = 0; k < po::SCATTI; ++k) {
        Stato x = st;
        x.scatto = k;
        const Disegno d = costruisci(c, x);
        for (int m = 0; m < 2; ++m) aggiungi("manopola" + std::to_string(m) + "_" + std::to_string(k), d, po::manopola(m));
    }
    scrivi(file, v, 256 - po::N_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

void prova(const Caratteri& c, const std::string& cartella) {   // gli sfondi a colori pieni, senza passare dalla palette
    for (const bool notte : {false, true})
        for (const bool vuoto : {false, true}) {
            Stato st;
            st.vuoto = st.nastro = vuoto;
            st.spie = vuoto;
            st.tasti = vuoto ? 1 : 0;
            const Disegno d = costruisci(c, st);
            std::vector<const std::vector<Lampada>*> sue;
            if (vuoto) { for (const auto& x : d.l.tasti) sue.push_back(&x); for (const auto& x : d.l.spie) sue.push_back(&x); }
            const auto px = illumina(d.s, d.l.comuni, {0, 0, W, H}, sue, sala(notte));
            std::ofstream o(cartella + "/" + (notte ? "notte" : "giorno") + (vuoto ? "_vuoto" : "") + ".ppm", std::ios::binary);
            o << "P6\n" << W << " " << H << "\n255\n";
            for (const auto& q : px) for (const float y : {q.r, q.g, q.b}) o.put(static_cast<char>(static_cast<unsigned char>(std::lround(std::pow(std::clamp(y, 0.0f, 1.0f), 1 / 2.2f) * 255.0f))));
        }
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", D = argv[1];
    const Caratteri c{Font::carica(FO + "fosforo688_5x7.fnt"), Font::carica(FO + "fosforo688_7x9.fnt"), Font::carica(FO + "incisione960_5.fnt"),
                      Font::carica(FO + "incisione688_7.fnt"), Font::carica(FO + "cifre_5x9.fnt"), Font::carica(FO + "cifre_6x11.fnt")};
    scritte = &c.i7;
    if (D == "--prova") { prova(c, argc > 2 ? argv[2] : "."); return 0; }
    std::thread a([&] { consolle(c, false, D + "/carta_688_giorno.con"); });
    consolle(c, true, D + "/carta_688_notte.con");
    a.join();
    return 0;
}
