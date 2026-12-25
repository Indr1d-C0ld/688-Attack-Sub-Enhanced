// Lo sfondo della postazione Periscopio del 688 a 960x540 (roadmap 40): la testa del periscopio con l'oculare di gomma (o
// il monitor della TV), le due maniglie, i quadranti e i tasti, senza scritte (le mette il gioco, nella sua lingua) e coi
// pezzi che cambiano: i tasti, le spie, le manopole, le maniglie che girano, le luci dell'esposizione. Dentro l'oculare e'
// trasparente: ci si vede il mare. Due file: la luce bianca di giorno e quella rossa di notte. I colori sono 69, quelli che
// la vista lascia liberi (periscopio_largo_posti.hpp).
// Uso: consolle_periscopio_688 <cartella di uscita>    (scrive periscopio_688_giorno.con e periscopio_688_notte.con)
//      consolle_periscopio_688 --prova <cartella>      (solo gli sfondi a colori pieni, in PPM, per guardarli in fretta)
#include <cstdio>
#include <fstream>
#include <functional>
#include <thread>

#include "consolle_scrivi.hpp"
#include "periscopio_largo_posti.hpp"
#include "rilievo.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_periscopio;

namespace {

struct Stato {
    int tasti = 0;                 // la luce di tutti i tasti (0, 1 ciano, 2 ambra)
    bool premuti = false, spie = false, tv = false;   // spie: tutte le luci accese; tv: il monitor al posto dell'oculare
    int scatto = 0, giro = 0, volantino = 0;
};
struct Luci {
    std::vector<Lampada> comuni;
    std::vector<std::vector<Lampada>> tasti, spie, barra, guardata;
    std::vector<Lampada> lampada;
};
const Font *scritte = nullptr, *piccole = nullptr;

const Materiale GHISA{rgb(150, 158, 156), 0.20f, 0.06f};          // la fusione della testa, smaltata chiara
const Materiale GOMMA{rgb(50, 51, 55), 0.12f, 0.03f};
const Materiale AVORIO{rgb(228, 222, 198), 0.35f, 0.015f};
const Materiale QUADRO{rgb(17, 18, 20), 0.10f, 0.02f};            // il nero opaco dei quadranti
const Materiale CIFRE{rgb(20, 6, 8), 0.7f, 0.0f};
const C3 BIANCO_INCISO = rgb(222, 224, 214);

float f(int v) { return static_cast<float>(v); }

void punto_col(Scena& s, float x, float y, C3 c, float forza = 1.0f) {   // un tratto dipinto, coi bordi morbidi
    const int x0 = static_cast<int>(std::floor(x - 0.5f)), y0 = static_cast<int>(std::floor(y - 0.5f));
    for (int j = 0; j < 2; ++j)
        for (int i = 0; i < 2; ++i) {
            if (!Scena::dentro(x0 + i, y0 + j)) continue;
            const float w = (1 - std::fabs(x - 0.5f - f(x0 + i))) * (1 - std::fabs(y - 0.5f - f(y0 + j)));
            Punto& q = s.at(x0 + i, y0 + j);
            q.col = mix(q.col, c, std::clamp(w * forza, 0.0f, 1.0f));
        }
}
void tacca(Scena& s, float cx, float cy, float gradi, float r0, float r1, C3 c, float forza = 1.0f) {   // 0 in alto, orario
    const float a = gradi * 0.0174533f;
    for (float q = r0; q <= r1; q += 0.5f) punto_col(s, cx + std::sin(a) * q, cy - std::cos(a) * q, c, forza * 0.75f);
}
// un'ombra morbida, spostata come la fa la luce della sala
void ombra(Scena& s, float x, float y, float w, float h, float r, float dx, float dy, float sfuma, float forza) {
    for (int py = static_cast<int>(y + dy - sfuma) - 1; py < static_cast<int>(y + h + dy + sfuma) + 1; ++py)
        for (int px = static_cast<int>(x + dx - sfuma) - 1; px < static_cast<int>(x + w + dx + sfuma) + 1; ++px) {
            if (!Scena::dentro(px, py)) continue;
            const float d = sd(f(px) + 0.5f, f(py) + 0.5f, x + dx, y + dy, w, h, r);
            s.at(px, py).ombra *= 1.0f - forza * liscio((sfuma - d) / (2 * sfuma));
        }
}
void display(Scena& s, Rettangolo r, Luci& l, float forza = 0.35f) {
    pezzo(s, f(r.x - 2), f(r.y - 2), f(r.w + 4), f(r.h + 4), 3, 1.2f, 1.2f, CORNICE);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 2, -4.0f, 1.8f, CIFRE);
    l.comuni.push_back({f(r.x) + f(r.w) / 2, f(r.y) + f(r.h) / 2, 8, rgb(255, 50, 36), forza, 18.0f + f(r.h) * 0.2f});
}
void viti(Scena& s, Rettangolo r, float dentro, int seme, float raggio = 2.0f) {
    for (int k = 0; k < 4; ++k) vite(s, k % 2 ? f(r.x + r.w) - dentro - 0.5f : f(r.x) + dentro + 0.5f, k / 2 ? f(r.y + r.h) - dentro - 0.5f : f(r.y) + dentro + 0.5f, seme + k, raggio);
}
void piastra(Scena& s, Rettangolo r, int seme) {
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 4, 2.5f, 2.2f, LAMIERA_CHIARA);
    viti(s, r, 5, seme, 1.8f);
}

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

// ------------------------------------------------------------------------------------------------- la testa
void nastro_rilevamenti(Scena& s, Luci& l) {
    const Rettangolo& r = po::NASTRO;
    pezzo(s, f(r.x - 5), f(r.y - 4), f(r.w + 10), f(r.h + 8), 4, 2.5f, 2.0f, CORNICE, true);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 2, -5.0f, 2.0f, QUADRO);
    for (int x = r.x; x < r.x + r.w; ++x)   // il tamburo: il nero si schiarisce al centro, dove il cilindro viene avanti
        for (int y = r.y + 1; y < r.y + po::NASTRO_NUMERI; ++y) {
            const float u = (f(x) + 0.5f - f(r.x)) / f(r.w) * 2 - 1, v = (f(y) + 0.5f - f(r.y)) / f(po::NASTRO_NUMERI) * 2 - 1;
            Punto& q = s.at(x, y);
            q.col = rgb(30, 32, 35) * (1.25f - 0.95f * u * u) * (1.0f - 0.35f * v * v); q.lucido = 0.05f; q.grana = 0.0f;
        }
    for (int x = r.x; x < r.x + r.w; ++x) s.at(x, r.y + po::NASTRO_NUMERI).col = rgb(8, 9, 10);
    // la linea di fede: due punte d'ottone, sopra e sotto il tamburo
    for (int k = 0; k < 5; ++k)
        for (int i = -4 + k; i <= 4 - k; ++i) {
            Punto& q = s.at(po::OCCHIO_X + i, r.y - 3 + k);
            q.col = OTTONE.col; q.lucido = 0.7f; q.z += 2.0f - 0.2f * f(std::abs(i));
        }
    for (int k = 0; k < 6; ++k) l.comuni.push_back({f(r.x) + (f(k) + 0.5f) * f(r.w) / 6, f(r.y) + 10, 14, C3{0.03f, 0.10f, 0.085f}, 1.0f, 14});
}
void bullone(Scena& s, float cx, float cy, int seme) {   // a testa esagonale, con la rondella
    disco(s, cx, cy, 8.5f, 1.2f, 1.2f, ACCIAIO);
    const float giro = hash(seme, 3) * 1.0472f;
    for (int y = static_cast<int>(cy) - 8; y <= static_cast<int>(cy) + 8; ++y)
        for (int x = static_cast<int>(cx) - 8; x <= static_cast<int>(cx) + 8; ++x) {
            const float dx = f(x) + 0.5f - cx, dy = f(y) + 0.5f - cy;
            float d = -9;
            for (int k = 0; k < 3; ++k) { const float a = giro + f(k) * 1.0472f; d = std::max(d, std::fabs(dx * std::cos(a) + dy * std::sin(a)) - 5.6f); }
            if (d > 0 || !Scena::dentro(x, y)) continue;
            Punto& q = s.at(x, y);
            q.z += 4.0f * std::clamp(-d / 1.6f + 0.35f, 0.0f, 1.0f); q.col = rgb(150, 155, 160); q.lucido = 0.7f; q.grana = 0.05f;
        }
}
void testa(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& t = po::TESTA;
    ombra(s, f(t.x), f(t.y), f(t.w), f(t.h), 14, 5, 6, 9, 0.55f);
    pezzo(s, f(t.x), f(t.y), f(t.w), f(t.h), 15, 10.0f, 6.0f, GHISA, true);
    pezzo(s, f(t.x + 9), f(t.y + 34), f(t.w - 18), f(t.h - 43), 10, -1.6f, 2.5f, GHISA);   // il ribasso attorno all'oculare
    constexpr float CX = po::OCCHIO_X, CY = po::OCCHIO_Y;
    if (st.tv) {
        const Rettangolo& v = po::VISTA_TV;
        ombra(s, f(v.x - 15), f(v.y - 14), f(v.w + 30), f(v.h + 28), 12, 3, 4, 5, 0.45f);
        pezzo(s, f(v.x - 15), f(v.y - 14), f(v.w + 30), f(v.h + 28), 12, 7.0f, 4.5f, CORNICE, true);
        pezzo(s, f(v.x - 5), f(v.y - 5), f(v.w + 10), f(v.h + 10), 8, -8.0f, 5.0f, CORNICE_DENTRO);
        viti(s, {v.x - 15, v.y - 14, v.w + 30, v.h + 28}, 6, 210, 2.4f);
        for (int k = 0; k < 7; ++k) for (const float x : {322 + f(k) * 14, 630 - f(k) * 14}) pezzo(s, x, 88, 8, 3, 1.5f, -3.5f, 1.2f, NERO_OPACO);   // le feritoie
        targa(s, *scritte, po::OCCHIO_X - 64, po::VISTA_TV.y + po::VISTA_TV.h + 24, 128, "");
        gemma(s, f(v.x + v.w - 6), f(v.y + v.h) + 7.5f, 2.2f, rgb(96, 240, 140), true, l.comuni);
        for (int j = 0; j < 4; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(v.x) + (f(i) + 0.5f) * f(v.w) / 6, f(v.y) + (f(j) + 0.5f) * f(v.h) / 4, 34, C3{0.055f, 0.060f, 0.066f}, 2.0f, 26});
        return;
    }
    // la targa e i quattro bulloni della flangia
    for (int k = 0; k < 4; ++k) bullone(s, CX + (k % 2 ? 163.5f : -163.5f), CY + (k / 2 ? 163.5f : -163.5f), 30 + k);
}
void gomma(Scena& s) {   // l'oculare di gomma: una costa tonda, e dentro la gola verso la lente
    constexpr float CX = po::OCCHIO_X, CY = po::OCCHIO_Y;
    ombra(s, CX - po::GOMMA_R, CY - po::GOMMA_R, 2 * po::GOMMA_R, 2 * po::GOMMA_R, po::GOMMA_R, 4, 6, 8, 0.5f);
    disco(s, CX, CY, po::GOMMA_R + 3.5f, 2.5f, 1.5f, ACCIAIO);
    for (int y = static_cast<int>(CY) - po::GOMMA_R - 1; y <= static_cast<int>(CY) + po::GOMMA_R + 1; ++y)
        for (int x = static_cast<int>(CX) - po::GOMMA_R - 1; x <= static_cast<int>(CX) + po::GOMMA_R + 1; ++x) {
            const float dx = f(x) + 0.5f - CX, dy = f(y) + 0.5f - CY, d = std::hypot(dx, dy);
            if (d > po::GOMMA_R || !Scena::dentro(x, y)) continue;
            Punto& q = s.at(x, y);
            const float u = (d - po::OCCHIO_R) / f(po::GOMMA_R - po::OCCHIO_R);   // 0 alla lente, 1 fuori
            q.z = 12.0f + 7.0f * std::sqrt(std::max(0.0f, 1.0f - (2 * u - 1.15f) * (2 * u - 1.15f) * 0.72f)) - 1.0f * std::exp(-std::pow((u - 0.78f) / 0.07f, 2.0f));
            if (u < 0.12f) q.z -= 4.0f;
            q.col = GOMMA.col; q.lucido = GOMMA.lucido; q.grana = GOMMA.grana;
            // consumata dove si appoggia la fronte e il viso
            const float su = std::exp(-std::pow((std::atan2(dx, -dy)) / 0.55f, 2.0f)) + 0.7f * std::exp(-std::pow((std::atan2(-dx, dy)) / 0.4f, 2.0f));
            q.lucido += 0.35f * std::clamp(su, 0.0f, 1.0f) * liscio((u - 0.2f) / 0.4f);
        }
}
void manopole(Scena& s, const Stato& st) {
    targa(s, *scritte, po::TARGA_NOME.x, po::TARGA_NOME.y, po::TARGA_NOME.w, "", po::TARGA_NOME.h);
    for (const int x : po::MANOPOLA_X) {
        const auto cx = f(x), cy = f(po::MANOPOLA_Y), r = f(po::MANOPOLA_R);
        disco(s, cx, cy, r + 5.5f, -1.2f, 1.2f, LAMIERA);
        for (int k = 0; k < po::SCATTI; ++k) tacca(s, cx, cy, -80.0f + 40.0f * f(k), r + 2.0f, r + 5.0f, BIANCO_INCISO);
        disco(s, cx, cy, r, 7.0f, 2.2f, BACHELITE);
        for (int py = static_cast<int>(cy - r); py <= static_cast<int>(cy + r); ++py)
            for (int px = static_cast<int>(cx - r); px <= static_cast<int>(cx + r); ++px) {
                const float dx = f(px) + 0.5f - cx, dy = f(py) + 0.5f - cy, d = std::hypot(dx, dy);
                if (d > r || d < r * 0.60f) continue;
                s.at(px, py).z += std::sin(std::atan2(dy, dx) * 22.0f) * 0.9f;
            }
        // il becco: la barra che si prende con due dita
        const float a = (-80.0f + 40.0f * f(st.scatto)) * 0.0174533f, ux = std::sin(a), uy = -std::cos(a);
        for (int py = static_cast<int>(cy - r); py <= static_cast<int>(cy + r); ++py)
            for (int px = static_cast<int>(cx - r); px <= static_cast<int>(cx + r); ++px) {
                const float dx = f(px) + 0.5f - cx, dy = f(py) + 0.5f - cy, k = dx * ux + dy * uy, q = std::fabs(-dx * uy + dy * ux);
                if (k < -r * 0.80f || k > r * 0.92f || q > 3.6f) continue;
                Punto& p = s.at(px, py);
                p.z += 4.0f * std::clamp((3.6f - q) / 1.6f, 0.0f, 1.0f); p.col = rgb(44, 44, 48); p.lucido = 0.5f;
                if (k > r * 0.15f && q < 0.8f) p.col = rgb(240, 240, 232), p.lucido = 0.1f;
            }
    }
}
void lampada(Scena& s, const Stato& st, Luci& l) { gemma(s, po::LAMPADA_X, po::LAMPADA_Y, po::LAMPADA_R, rgb(255, 48, 34), st.spie, l.lampada); }

// La maniglia: il perno sulla testa, l'asta d'acciaio, l'impugnatura di gomma scanalata col pomo. Il giro sposta le scanalature
void maniglia(Scena& s, int quale, int giro) {
    const Rettangolo& r = po::MANIGLIA[static_cast<std::size_t>(quale)];
    const float asse = f(r.y) + f(r.h) / 2;
    const auto a_x = [&](float u) { return quale ? f(r.x) + u : f(r.x + r.w) - u; };   // u: quanto fuori dalla testa
    ombra(s, quale ? f(r.x) : f(r.x), asse - 11, f(r.w), 22, 10, 5, 10, 7, 0.60f);
    const auto raggio = [](float u) -> float {
        if (u < 5) return 15.5f;
        if (u < 9) return 12.5f;
        if (u < 27) return 7.0f;
        if (u < 31) return 11.0f;
        if (u < 101) return 12.6f - 1.2f * std::pow((u - 66.0f) / 36.0f, 2.0f);
        if (u < 104) return 10.0f;
        return u < 111 ? std::sqrt(std::max(0.0f, 1.0f - std::pow((u - 104.0f) / 7.2f, 2.0f))) * 10.5f : 0.0f;
    };
    for (int x = r.x; x < r.x + r.w; ++x) {
        const float u = quale ? f(x - r.x) + 0.5f : f(r.x + r.w - x) - 0.5f, ra = raggio(u);
        if (ra <= 0.3f) continue;
        for (int y = r.y - 2; y < r.y + r.h + 2; ++y) {
            const float v = (f(y) + 0.5f - asse) / ra;
            if (std::fabs(v) > 1) continue;
            Punto& q = s.at(x, y);
            q = {};
            q.a_mano = true; q.nx = 0; q.ny = v * 0.92f; q.nz = std::sqrt(std::max(0.04f, 1 - v * v * 0.85f));
            q.z = 6.0f + 0.55f * ra * std::sqrt(1 - v * v);
            const bool gomma = u >= 31 && u < 101;
            q.col = gomma ? rgb(40, 41, 44) : u < 9 ? GHISA.col : rgb(178, 182, 186);
            q.lucido = gomma ? 0.16f : u < 9 ? 0.25f : 0.8f; q.grana = 0.03f;
            if (gomma) {   // dodici scanalature attorno, tre solchi di traverso
                const float ang = std::asin(std::clamp(v, -1.0f, 1.0f)) + f(giro) / f(po::GIRI_MANIGLIA) * 0.5236f, onda = std::cos(ang * 12.0f);
                q.ny += 0.55f * std::sin(ang * 12.0f); q.col = q.col * (onda < -0.45f ? 0.45f : 1.0f + 0.25f * onda);
                for (const float solco : {38.0f, 66.0f, 94.0f}) if (std::fabs(u - solco) < 1.1f) q.col = rgb(14, 14, 16), q.ny = v * 0.9f;
            } else if (u >= 27 && u < 31) {   // la ghiera zigrinata
                q.nx = 0.5f * std::sin((std::asin(std::clamp(v, -1.0f, 1.0f)) + f(giro) / f(po::GIRI_MANIGLIA) * 0.5236f) * 24.0f);
            } else if (u >= 104) q.nx = (quale ? 1.0f : -1.0f) * (u - 104.0f) / 8.0f;
        }
    }
    (void)a_x;
    vite(s, quale ? f(r.x) + 2.5f : f(r.x + r.w) - 2.5f, asse, 60 + quale, 1.6f);
}

// ------------------------------------------------------------------------------------------------- a sinistra
void schermo(Scena& s, Luci& l) {
    const Rettangolo &m = po::MOBILE, &q = po::SCHERMO;
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 5, 5.0f, 3.5f, CORNICE, true);
    pezzo(s, f(q.x - 3), f(q.y - 3), f(q.w + 6), f(q.h + 6), 4, -6.0f, 4.0f, CORNICE_DENTRO);
    for (int y = q.y; y < q.y + q.h; ++y)
        for (int x = q.x; x < q.x + q.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = (f(x) + 0.5f - f(q.x)) / f(q.w) * 2 - 1; p.ny = (f(y) + 0.5f - f(q.y)) / f(q.h) * 2 - 1;
        }
    for (int k = 0; k < 4; ++k) vite(s, f(k % 2 ? m.x + m.w - 6 : m.x + 6) + 0.5f, f(k / 2 ? m.y + m.h - 7 : m.y + 6) + 0.5f, 60 + k, 2.2f);
    gemma(s, f(m.x + m.w - 20), f(m.y + m.h) - 9.5f, 2.2f, rgb(96, 240, 140), true, l.comuni);
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 4, 34, C3{0.012f, 0.070f, 0.060f}, 2.5f, 24});
}
void cerchio(Scena& s) {
    piastra(s, po::PIASTRA_CERCHIO, 80);
    constexpr float CX = po::CERCHIO_X, CY = po::CERCHIO_Y, R = po::CERCHIO_R;
    disco(s, CX, CY, R + 4, 4.0f, 3.0f, CORNICE, true);
    disco(s, CX, CY, R, -5.0f, 2.0f, QUADRO);
    for (int g = 0; g < 360; g += 5) tacca(s, CX, CY, f(g), R - (g % 30 == 0 ? 8.0f : g % 10 == 0 ? 5.5f : 3.0f), R - 1.5f, BIANCO_INCISO, g % 10 ? 0.6f : 1.0f);
    for (int g = 0; g < 360; g += 30) {
        const float a = f(g) * 0.0174533f;
        const std::string n = std::to_string(g > 180 ? 360 - g : g);
        stampa(s, *piccole, static_cast<int>(std::lround(CX + std::sin(a) * (R - 15))) - largo(*piccole, n) / 2, static_cast<int>(std::lround(CY - std::cos(a) * (R - 14))) - 2, n, BIANCO_INCISO, 0.9f);
    }
    // il 688 dall'alto, la prua in su: lo scafo, la vela coi timoni, i piani e la schiera sul fianco
    for (int y = -27; y <= 27; ++y)
        for (int x = -12; x <= 12; ++x) {
            const float v = f(y) / 27.0f, u = f(x);
            const float mezza = v < -0.72f ? 3.7f * std::sqrt(std::max(0.0f, 1 - std::pow((v + 0.72f) / 0.28f, 2.0f))) : v < 0.45f ? 3.7f : 3.7f * std::max(0.12f, 1 - std::pow((v - 0.45f) / 0.55f, 1.6f));
            const bool scafo = std::fabs(u) <= mezza, piani = y >= 21 && y <= 23 && std::abs(x) <= 8, vela = std::abs(x) <= 1 && y >= -13 && y <= -6, timoni = y >= -11 && y <= -10 && std::abs(x) <= 7;
            if (!scafo && !piani && !timoni) continue;
            Punto& q = s.at(static_cast<int>(CX) + x, static_cast<int>(CY) + y);
            q.col = vela || (timoni && std::abs(x) > 1) ? rgb(196, 200, 198) : rgb(112, 120, 122) * (1.0f - 0.07f * u); q.lucido = 0.15f;
        }
    for (const int k : {0, 1}) {   // i due strumenti a nastro, incassati di taglio
        const Rettangolo& r = po::STRUMENTO[static_cast<std::size_t>(k)];
        pezzo(s, f(r.x - 4), f(r.y - 4), f(r.w + 8), f(r.h + 8), 3, 2.5f, 2.0f, CORNICE, true);
        pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1, -4.0f, 1.8f, AVORIO);
        for (int j = 0; j <= (k ? 15 : 10); ++j) {
            const int y = r.y + r.h - 5 - j * (r.h - 10) / (k ? 15 : 10), lunga = j % 5 == 0 ? 7 : 4;
            for (int i = 0; i < lunga; ++i) s.at(r.x + r.w - 2 - i, y).col = rgb(24, 26, 30);
            if (k && j % 5 == 0) stampa(s, *piccole, r.x + 2, y - 2, std::to_string(j / 5), rgb(24, 26, 30), 1.0f);
        }
        if (!k) for (int y = r.y + 5; y < r.y + r.h - 5; ++y) {   // il tremolio: il verde, il giallo, il rosso
            const float u = f(r.y + r.h - 5 - y) / f(r.h - 10);
            for (int i = 0; i < 3; ++i) s.at(r.x + 2 + i, y).col = u > 0.5f ? rgb(190, 40, 32) : u > 0.05f ? rgb(214, 170, 40) : rgb(52, 140, 74);
        }
    }
}
void mira(Scena& s, Luci& l) {
    piastra(s, po::PIASTRA_MIRA, 90);
    for (const Rettangolo& r : {po::DISPLAY_RILEVAMENTO, po::DISPLAY_RELATIVO, po::DISPLAY_CAMPO}) display(s, r, l);
    // il quadrante dell'elevazione: uno spicchio nero, i gradi sull'arco, i due fermi a molla d'ottone
    constexpr float CX = po::QUADRANTE_X, CY = po::QUADRANTE_Y, R = po::QUADRANTE_R;
    for (int y = static_cast<int>(CY - R) - 5; y < static_cast<int>(CY) + 24; ++y)
        for (int x = static_cast<int>(CX) - 8; x < static_cast<int>(CX + R) + 6; ++x) {
            const float dx = f(x) + 0.5f - CX, dy = CY - f(y) - 0.5f, d = std::hypot(dx, dy), a = std::atan2(dy, dx) * 57.29578f;
            const float fuori = std::max({d - R, (a - 79.0f) * 0.0174533f * d, (-13.0f - a) * 0.0174533f * d});
            if (fuori > 3.5f || !Scena::dentro(x, y)) continue;
            Punto& q = s.at(x, y);
            q.z += fuori > 0 ? 3.0f * std::sqrt(std::max(0.0f, 1 - std::pow(fuori / 1.75f - 1, 2.0f))) : -3.5f * std::clamp(-fuori / 1.5f, 0.0f, 1.0f);
            q.col = fuori > 0 ? CORNICE.col : QUADRO.col; q.lucido = fuori > 0 ? 0.3f : 0.1f; q.grana = 0.02f;
        }
    for (int g = -10; g <= 75; g += 5) tacca(s, CX, CY, 90.0f - f(g), R - (g % 10 == 0 ? 7.0f : 4.0f), R - 1.5f, BIANCO_INCISO, g % 10 ? 0.6f : 1.0f);
    for (int g = 0; g <= 60; g += 20) {
        const float a = f(g) * 0.0174533f;
        const std::string n = std::to_string(g);
        stampa(s, *piccole, static_cast<int>(std::lround(CX + std::cos(a) * (R - 14))) - largo(*piccole, n) / 2, static_cast<int>(std::lround(CY - std::sin(a) * (R - 14))) - 2, n, BIANCO_INCISO, 0.9f);
    }
    for (const float g : {14.0f, 44.0f}) {
        const float a = g * 0.0174533f;
        disco(s, CX + std::cos(a) * (R - 25), CY - std::sin(a) * (R - 25), 2.2f, 1.8f, 1.8f, OTTONE, true);
    }
    disco(s, CX, CY, 6.0f, 6.0f, 2.0f, ACCIAIO, true);
}

// ------------------------------------------------------------------------------------------------- a destra
void esposti(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_ESPOSTI, 100);
    display(s, po::DISPLAY_ESPOSTI, l, 0.45f);
    const Rettangolo& b = po::BARRA_ESPOSTI;
    pezzo(s, f(b.x), f(b.y), f(b.w), f(b.h), 2, -3.0f, 1.5f, NERO_OPACO);
    l.barra.resize(po::LUCI_BARRA);
    l.guardata.resize(po::LUCI_GUARDATA);
    const auto led = [&](Rettangolo r, C3 c, std::vector<Lampada>& sue) {
        pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1, 2.0f, 1.2f, {st.spie ? c * 0.7f : c * 0.16f, 0.5f, 0});
        if (!st.spie) return;
        for (int y = r.y; y < r.y + r.h; ++y) for (int x = r.x; x < r.x + r.w; ++x) s.at(x, y).emette = c * ((y == r.y || y == r.y + r.h - 1 || x == r.x || x == r.x + r.w - 1) ? 0.45f : 0.95f);
        sue.push_back({f(r.x) + f(r.w) / 2, f(r.y) + f(r.h) / 2, 5, c, 0.35f, 9});
    };
    for (int k = 0; k < po::LUCI_BARRA; ++k) led(po::luce_barra(k), k < 8 ? rgb(70, 230, 110) : k < 24 ? rgb(255, 176, 40) : rgb(255, 56, 36), l.barra[static_cast<std::size_t>(k)]);
    for (int k = 0; k < po::LUCI_GUARDATA; ++k) {
        const Rettangolo r = po::luce_guardata(k);
        pezzo(s, f(r.x - 1), f(r.y - 1), f(r.w + 2), f(r.h + 2), 1.5f, -1.5f, 1.0f, NERO_OPACO);
        led(r, rgb(70, 230, 110), l.guardata[static_cast<std::size_t>(k)]);
    }
}
void stadimetro(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_STADIMETRO, 110);
    targa(s, *scritte, po::TARGA_STADIMETRO.x, po::TARGA_STADIMETRO.y, po::TARGA_STADIMETRO.w, "", po::TARGA_STADIMETRO.h);
    constexpr float CX = po::STADIMETRO_X, CY = po::STADIMETRO_Y, R = po::STADIMETRO_R;
    ombra(s, CX - R, CY - R, 2 * R, 2 * R, R, 4, 5, 5, 0.45f);
    disco(s, CX, CY, R + 3, 6.0f, 3.0f, ACCIAIO, true);
    for (int y = static_cast<int>(CY - R) - 4; y <= static_cast<int>(CY + R) + 4; ++y)   // il bordo zigrinato
        for (int x = static_cast<int>(CX - R) - 4; x <= static_cast<int>(CX + R) + 4; ++x) {
            const float dx = f(x) + 0.5f - CX, dy = f(y) + 0.5f - CY, d = std::hypot(dx, dy);
            if (d > R + 3 || d < R || !Scena::dentro(x, y)) continue;
            s.at(x, y).z += std::sin(std::atan2(dy, dx) * 90.0f) * 0.8f;
        }
    disco(s, CX, CY, R, -1.2f, 1.2f, {rgb(26, 23, 23), 0.40f, 0.02f});           // il disco delle distanze, di bachelite
    disco(s, CX, CY, po::DISCO_R + 1.0f, -0.8f, 1.0f, QUADRO);
    disco(s, CX, CY, po::DISCO_R, 2.4f, 1.4f, AVORIO);                            // quello delle altezze, d'avorio
    // la linea di fede: la punta d'ottone in alto
    for (int k = 0; k < 7; ++k)
        for (int i = -5 + k; i <= 5 - k; ++i) {
            Punto& q = s.at(po::STADIMETRO_X + i, po::STADIMETRO_Y - po::STADIMETRO_R - 5 + k);
            q.col = OTTONE.col; q.lucido = 0.7f; q.z += 3.0f - 0.35f * f(std::abs(i)); q.grana = 0.02f;
        }
    // il volantino, con la manovella
    constexpr float RV = po::VOLANTINO_R;
    ombra(s, CX - RV, CY - RV, 2 * RV, 2 * RV, RV, 3, 4, 4, 0.5f);
    disco(s, CX, CY, RV, 7.0f, 3.0f, BACHELITE, true);
    for (int y = static_cast<int>(CY - RV); y <= static_cast<int>(CY + RV); ++y)
        for (int x = static_cast<int>(CX - RV); x <= static_cast<int>(CX + RV); ++x) {
            const float dx = f(x) + 0.5f - CX, dy = f(y) + 0.5f - CY, d = std::hypot(dx, dy);
            if (d > RV || d < RV - 5) continue;
            s.at(x, y).z += std::sin((std::atan2(dy, dx) - f(st.volantino) / f(po::GIRI_VOLANTINO) * 6.283185f) * 24.0f) * 1.0f;
        }
    disco(s, CX, CY, 8.0f, 1.5f, 1.5f, ACCIAIO, true);
    const float a = f(st.volantino) / f(po::GIRI_VOLANTINO) * 6.283185f, mx = CX + std::sin(a) * 13.0f, my = CY - std::cos(a) * 13.0f;
    ombra(s, mx - 4, my - 4, 8, 8, 4, 3, 4, 2.5f, 0.55f);
    disco(s, mx, my, 5.0f, 6.0f, 5.0f, {rgb(150, 26, 24), 0.7f, 0.0f}, true);
    for (const Rettangolo& r : po::DISPLAY_STADIMETRO) display(s, r, l);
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
    schermo(d.s, d.l);
    cerchio(d.s);
    mira(d.s, d.l);
    display(d.s, po::DISPLAY_ELEVAZIONE, d.l);
    display(d.s, po::DISPLAY_INGRANDIMENTO, d.l);
    esposti(d.s, st, d.l);
    stadimetro(d.s, st, d.l);
    tastiera(d.s, c, st, d.l);
    striscia(d.s);
    testa(d.s, st, d.l);
    usura(d.s, 0, 0, W, 34, 0.55f, 21);
    usura(d.s, 0, 34, 234, 511, 0.8f, 22, {0, 0, 0, 0});
    usura(d.s, 234, 34, 726, 511, 0.7f, 23, {0, 0, 0, 0});
    usura(d.s, 726, 34, W, 511, 0.8f, 24, po::VASCA_TASTI);
    nastro_rilevamenti(d.s, d.l);
    if (!st.tv) gomma(d.s);
    manopole(d.s, st);
    lampada(d.s, st, d.l);
    for (const int k : {0, 1}) maniglia(d.s, k, st.giro);
    return d;
}
// dentro l'oculare e nello schermo della TV si vede la vista, non la consolle
bool buco(bool tv, int x, int y) {
    if (tv) { const Rettangolo& v = po::VISTA_TV; return x >= v.x && y >= v.y && x < v.x + v.w && y < v.y + v.h; }
    return std::hypot(f(x) + 0.5f - po::OCCHIO_X, f(y) + 0.5f - po::OCCHIO_Y) <= po::OCCHIO_R;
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
    const auto col_buco = [&](bool tv) {
        Ritaglio& r = v.back();
        r.pieno.resize(r.px.size());
        for (int j = 0; j < r.r.h; ++j) for (int i = 0; i < r.r.w; ++i) r.pieno[static_cast<std::size_t>(j) * static_cast<std::size_t>(r.r.w) + static_cast<std::size_t>(i)] = !buco(tv, r.r.x + i, r.r.y + j);
    };
    const auto n = [](int k) { return std::to_string(k); };
    aggiungi("sfondo", costruisci(c, {}), {0, 0, W, H});
    col_buco(false);
    for (const bool tv : {false, true}) {   // le manopole, sulla testa con l'oculare e su quella col monitor
        for (int k = 0; k < po::SCATTI; ++k) {
            Stato x;
            x.scatto = k, x.tv = tv;
            const Disegno d = costruisci(c, x);
            if (tv && !k) aggiungi("testa_tv", d, po::TESTA), col_buco(true);
            for (int m = 0; m < 2; ++m) aggiungi("manopola" + n(m) + (tv ? "_tv_" : "_") + n(k), d, po::manopola(m));
        }
        Stato x;
        x.spie = true, x.tv = tv;
        const Disegno d = costruisci(c, x);
        aggiungi(tv ? "lampada_tv" : "lampada", d, {po::LAMPADA_X - 18, po::LAMPADA_Y - 16, 34, 32}, {&d.l.lampada});
        if (tv) continue;
        for (int k = 0; k < po::SPIE; ++k) aggiungi("spia" + n(k), d, largo_di(po::spia(k), 3), {&d.l.spie[static_cast<std::size_t>(k)]});
        for (int k = 0; k < po::LUCI_BARRA; ++k) { const Rettangolo r = po::luce_barra(k); aggiungi("barra" + n(k), d, {r.x - 1, r.y - 2, 6, r.h + 4}, {&d.l.barra[static_cast<std::size_t>(k)]}); }
        for (int k = 0; k < po::LUCI_GUARDATA; ++k) aggiungi("guardata" + n(k), d, largo_di(po::luce_guardata(k), 2), {&d.l.guardata[static_cast<std::size_t>(k)]});
    }
    for (const auto& [nome, quale, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
        Stato x;
        x.tasti = quale;
        x.premuti = premuti;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + "_" + nome, d, largo_di(po::tasto(k), po::MARGINE_TASTO), {&d.l.tasti[static_cast<std::size_t>(k)]});
    }
    for (int k = 0; k < po::GIRI_VOLANTINO; ++k) {
        Stato x;
        x.volantino = k;
        x.giro = k % po::GIRI_MANIGLIA;
        const Disegno d = costruisci(c, x);
        aggiungi("volantino_" + n(k), d, po::VOLANTINO);
        if (k < po::GIRI_MANIGLIA) for (int m = 0; m < 2; ++m) aggiungi("maniglia" + n(m) + "_" + n(k), d, po::MANIGLIA[static_cast<std::size_t>(m)]);
    }
    scrivi(file, v, 256 - po::N_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

void prova(const Caratteri& c, const std::string& cartella) {   // gli sfondi a colori pieni, senza passare dalla palette
    std::vector<std::thread> t;
    for (const bool notte : {false, true})
        for (const bool tv : {false, true})
            t.emplace_back([&c, &cartella, notte, tv] {
                Stato st;
                st.tv = st.spie = tv;
                st.tasti = tv ? 1 : 0;
                st.scatto = tv ? 3 : 0;
                st.volantino = tv ? 5 : 0;
                const Disegno d = costruisci(c, st);
                std::vector<const std::vector<Lampada>*> sue;
                if (tv) { for (const auto* g : {&d.l.tasti, &d.l.spie, &d.l.barra, &d.l.guardata}) for (const auto& x : *g) sue.push_back(&x); sue.push_back(&d.l.lampada); }
                const auto px = illumina(d.s, d.l.comuni, {0, 0, W, H}, sue, sala(notte));
                std::ofstream o(cartella + "/" + (notte ? "notte" : "giorno") + (tv ? "_tv" : "") + ".ppm", std::ios::binary);
                o << "P6\n" << W << " " << H << "\n255\n";
                for (std::size_t i = 0; i < px.size(); ++i)
                    for (const float y : {px[i].r, px[i].g, px[i].b})
                        o.put(buco(tv, static_cast<int>(i % W), static_cast<int>(i / W)) ? '\0' : static_cast<char>(static_cast<unsigned char>(std::lround(std::pow(std::clamp(y, 0.0f, 1.0f), 1 / 2.2f) * 255.0f))));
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
    std::thread a([&] { consolle(c, false, D + "/periscopio_688_giorno.con"); });
    consolle(c, true, D + "/periscopio_688_notte.con");
    a.join();
    return 0;
}
