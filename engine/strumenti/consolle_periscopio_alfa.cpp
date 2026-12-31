// Lo sfondo del Periscopio dell'Alfa a 960x540 (roadmap 40): la testa del «Signal» coi suoi bracci di bachelite, il monitor
// della TV-1, l'orologio dell'esposizione, i polari, il telemetro, i tasti di plexiglas. Senza scritte, coi pezzi che
// cambiano; dentro l'oculare (o il monitor della testa) e' trasparente: ci si vede il mare. Un file solo: il posto centrale
// dell'Alfa tiene la luce bianca anche di notte. La disposizione e' nostra (STIMA).
// Uso: consolle_periscopio_alfa [--prova] <cartella di uscita>      (scrive periscopio_alfa.con)
#include <cstdio>
#include <cstring>
#include <functional>

#include "consolle_scrivi.hpp"
#include "periscopio_alfa_posti.hpp"
#include "pezzi_alfa.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_signal;

namespace {

constexpr const po::Posti& P = po::POSTI;
const Materiale GHISA{rgb(140, 154, 122), 0.20f, 0.06f}, BRONZO{rgb(168, 126, 66), 0.75f, 0.05f}, SMALTO_BIANCO{rgb(234, 230, 212), 0.35f, 0.012f};
const C3 BACHELITE_BRUNA = rgb(92, 44, 24);

struct Stato {
    int tasti = 0;
    bool premuti = false, spie = false, tv = false;
    int scatto = 0, giro = 0, volantino = 0;
};
struct Luci {
    std::vector<Lampada> comuni, lampada;
    std::vector<std::vector<Lampada>> tasti, spie, guardata;
};

void banco(Scena& s) {
    for (auto& q : s.p) { q.col = CREMA.col; q.lucido = CREMA.lucido; q.grana = CREMA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, AVORIO);
}
void pannello(Scena& s, Rettangolo r, int seme) {
    ombra(s, f(r.x), f(r.y), f(r.w), f(r.h), 4, 1, 2, 2.5f, 0.3f);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 4, 2.5f, 2.2f, VERDINO_CHIARO);
    viti(s, r, 5, seme, 1.6f);
}
void architrave(Scena& s, const Stato& st, Luci& l) {
    targhetta(s, po::TARGA_SISTEMA);
    l.spie.resize(po::SPIE + 1);
    const C3 colori[] = {VERDE, rgb(255, 240, 206), AMBRA};   // il bianco caldo serve anche alle scritte d'avorio
    for (int k = 0; k < po::SPIE; ++k) {
        const Rettangolo r = po::spia(k);
        gemma(s, f(r.x + 9), f(r.y) + f(r.h) / 2, po::SPIA_R, colori[k], st.spie, l.spie[static_cast<std::size_t>(k)]);
    }
    for (int k = 0; k < po::MOSTRE; ++k) lampade_a_cifre(s, po::cifre(k), po::CIFRA_L, l.comuni);
    gemma(s, po::GEMMA_AVARIA_X, po::GEMME_Y, 5, ROSSA, st.spie, l.spie[po::SPIE]);
    gemma(s, po::GEMMA_RETE_X, po::GEMME_Y, 4, VERDE, true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 7, static_cast<int>(x) + 3, 2.4f); vite(s, x, 26, static_cast<int>(x) + 9, 2.4f); }
}

// ------------------------------------------------------------------------------------------------- la testa
void nastro(Scena& s, Luci& l) {   // il tamburo graduato dietro la finestra bassa: d'avorio, coi numeri neri
    const Rettangolo& r = P.nastro;
    pezzo(s, f(r.x - 6), f(r.y - 4), f(r.w + 12), f(r.h + 8), 4, 2.5f, 2.0f, BRONZO, true);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 2, -5.0f, 2.0f, QUADRO);
    for (int x = r.x; x < r.x + r.w; ++x)
        for (int y = r.y + 1; y < r.y + po::NASTRO_NUMERI; ++y) {
            const float u = (f(x) + 0.5f - f(r.x)) / f(r.w) * 2 - 1, v = (f(y) + 0.5f - f(r.y)) / f(po::NASTRO_NUMERI) * 2 - 1;
            Punto& q = s.at(x, y);
            q.col = SMALTO_BIANCO.col * std::max(0.05f, 1.0f - 0.72f * u * u) * (1.0f - 0.30f * v * v); q.lucido = 0.05f; q.grana = 0.01f;
        }
    for (int k = 0; k < 7; ++k)
        for (int i = -6 + k; i <= 6 - k; ++i) { Punto& q = s.at(P.occhio_x + i, r.y - 4 + k); q.col = LACCA_ROSSA.col; q.lucido = 0.6f; q.z += 2.0f - 0.2f * f(std::abs(i)); }
    for (int k = 0; k < 18; ++k) l.comuni.push_back({f(r.x) + (f(k) + 0.5f) * f(r.w) / 18, f(r.y) + 10, 18, C3{0.10f, 0.08f, 0.05f}, 0.8f, 20});
}
void testa(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& t = P.testa;
    ombra(s, f(t.x), f(t.y), f(t.w), f(t.h), 22, 5, 6, 9, 0.5f);
    pezzo(s, f(t.x), f(t.y), f(t.w), f(t.h), 22, 10.0f, 7.0f, GHISA, true);
    const float CX = f(P.occhio_x), CY = po::OCCHIO_Y;
    if (st.tv) {
        const Rettangolo& v = P.vista_tv;
        ombra(s, f(v.x - 15), f(v.y - 14), f(v.w + 30), f(v.h + 28), 16, 3, 4, 5, 0.45f);
        pezzo(s, f(v.x - 15), f(v.y - 14), f(v.w + 30), f(v.h + 28), 16, 7.0f, 4.5f, CORNICE_NERA, true);
        pezzo(s, f(v.x - 5), f(v.y - 5), f(v.w + 10), f(v.h + 10), 12, -8.0f, 5.0f, {rgb(12, 12, 13), 0.4f, 0});
        viti(s, {v.x - 15, v.y - 14, v.w + 30, v.h + 28}, 7, 210, 2.4f);
        for (int k = 0; k < 7; ++k) for (const float x : {f(P.testa.x) + 88 + f(k) * 14, f(P.testa.x) + 396 - f(k) * 14}) pezzo(s, x, 88, 8, 3, 1.5f, -3.5f, 1.2f, NERO_OPACO);
        targhetta(s, {P.occhio_x - 64, v.y + v.h + 23, 128, 14});
        gemma(s, f(v.x + v.w - 6), f(v.y + v.h) + 7.5f, 2.2f, VERDE, true, l.comuni);
        return;
    }
    const Scena prima = s;
    disco(s, CX, CY, 232.0f, 1.5f, 1.5f, GHISA);                    // la flangia, tagliata sotto il nastro e prima del bordo
    for (int y = 0; y < H; ++y) if (y < 78 || y > 503) for (int x = 0; x < W; ++x) s.at(x, y) = prima.at(x, y);
    for (int k = 0; k < 12; ++k) {                                  // dodici viti a taglio, in giro
        const float a = rad(15.0f + f(k) * 30.0f), x = CX + std::sin(a) * 226.0f, y = CY - std::cos(a) * 226.0f;
        if (y > 84 && y < 498) vite(s, x, y, 30 + k, 3.4f);
    }
}
void gomma(Scena& s) {   // la conchiglia di gomma nella ghiera di bronzo zigrinata
    const float CX = f(P.occhio_x), CY = po::OCCHIO_Y;
    ombra(s, CX - po::GOMMA_R, CY - po::GOMMA_R, 2 * po::GOMMA_R, 2 * po::GOMMA_R, po::GOMMA_R, 4, 6, 8, 0.5f);
    disco(s, CX, CY, po::GOMMA_R + 4.5f, 3.5f, 2.0f, BRONZO);
    for (int y = static_cast<int>(CY) - po::GOMMA_R - 6; y <= static_cast<int>(CY) + po::GOMMA_R + 6; ++y)
        for (int x = static_cast<int>(CX) - po::GOMMA_R - 6; x <= static_cast<int>(CX) + po::GOMMA_R + 6; ++x) {
            const float dx = f(x) + 0.5f - CX, dy = f(y) + 0.5f - CY, d = std::hypot(dx, dy);
            if (!Scena::dentro(x, y) || d > po::GOMMA_R + 4.5f) continue;
            Punto& q = s.at(x, y);
            if (d > po::GOMMA_R - 1.0f) { q.z += std::sin(std::atan2(dy, dx) * 260.0f) * 0.7f; continue; }
            const float u = (d - po::OCCHIO_R) / f(po::GOMMA_R - po::OCCHIO_R);
            q.z = 12.0f + 6.0f * std::sqrt(std::max(0.0f, 1.0f - (2 * u - 1.0f) * (2 * u - 1.0f) * 0.8f)) - 1.6f * std::exp(-std::pow((u - 0.52f) / 0.08f, 2.0f));   // due coste
            if (u < 0.12f) q.z -= 4.0f;
            q.col = rgb(44, 43, 44); q.lucido = 0.16f; q.grana = 0.04f;
            const float su = std::exp(-std::pow(std::atan2(dx, -dy) / 0.5f, 2.0f));   // consumata dalla fronte
            q.lucido += 0.35f * su * liscio((u - 0.2f) / 0.4f);
        }
}
void manopole(Scena& s, const Stato& st) {
    targhetta(s, P.targa_nome);
    for (const int x : P.manopola_x) {   // un selettore a becco, sul suo dischetto smaltato
        const float cx = f(x), cy = po::MANOPOLA_Y, r = po::MANOPOLA_R, a = rad(-80.0f + 40.0f * f(st.scatto)), ux = std::sin(a), uy = -std::cos(a);
        disco(s, cx, cy, r + 5.5f, 1.0f, 1.0f, SMALTO_BIANCO);
        for (int k = 0; k < po::SCATTI; ++k) tacca(s, cx, cy, -80.0f + 40.0f * f(k), r + 1.0f, r + 4.5f, INCHIOSTRO);
        disco(s, cx, cy, r - 1, 3.0f, 2.0f, {BACHELITE_BRUNA, 0.5f, 0.03f}, true);
        for (int py = static_cast<int>(cy - r) - 3; py <= static_cast<int>(cy + r) + 3; ++py)
            for (int px = static_cast<int>(cx - r) - 3; px <= static_cast<int>(cx + r) + 3; ++px) {
                const float dx = f(px) + 0.5f - cx, dy = f(py) + 0.5f - cy, k = dx * ux + dy * uy, q = std::fabs(-dx * uy + dy * ux);
                const float mezza = k > 0 ? 4.6f - 3.0f * std::clamp(k / (r + 1), 0.0f, 1.0f) : 4.6f;
                if (k < -r * 0.85f || k > r + 1.0f || q > mezza) continue;
                Punto& p = s.at(px, py);
                p.z = 9.0f + 4.0f * std::clamp((mezza - q) / 1.8f, 0.0f, 1.0f); p.col = BACHELITE_BRUNA * 0.75f; p.lucido = 0.6f; p.grana = 0.02f;
                if (k > r * 0.2f && q < 0.8f) p.col = rgb(244, 240, 226), p.lucido = 0.1f;
            }
    }
}
void lampada(Scena& s, const Stato& st, Luci& l) { gemma(s, f(P.lampada_x), po::LAMPADA_Y, po::LAMPADA_R, ROSSA, st.spie, l.lampada); }

// Il braccio: il perno di ghisa, l'asta, l'impugnatura di bachelite bruna a barile coi solchi per le dita, il pomo d'ottone
void maniglia(Scena& s, int quale, int giro) {
    const Rettangolo& r = P.maniglia[static_cast<std::size_t>(quale)];
    const float asse = f(r.y) + f(r.h) / 2;
    ombra(s, f(r.x), asse - 11, f(r.w), 22, 10, 5, 10, 7, 0.55f);
    const auto raggio = [](float u) -> float {
        if (u < 6) return 15.5f;
        if (u < 10) return 12.0f - (u - 6) * 0.8f;
        if (u < 26) return 6.0f;
        if (u < 30) return 10.0f;
        if (u < 100) return 11.0f + 2.0f * std::sin((u - 30.0f) / 70.0f * 3.14159f) - 0.9f * std::fabs(std::cos((u - 30.0f) / 70.0f * 12.56636f));
        if (u < 103) return 8.5f;
        return u < 111 ? std::sqrt(std::max(0.0f, 1.0f - std::pow((u - 105.0f) / 6.2f, 2.0f))) * 8.5f : 0.0f;
    };
    for (int x = r.x; x < r.x + r.w; ++x) {
        const float u = quale ? f(x - r.x) + 0.5f : f(r.x + r.w - x) - 0.5f, ra = raggio(u);
        if (ra <= 0.3f) continue;
        for (int y = r.y - 2; y < r.y + r.h + 2; ++y) {
            const float v = (f(y) + 0.5f - asse) / ra;
            if (std::fabs(v) > 1) continue;
            Punto& q = s.at(x, y);
            q = {}; q.a_mano = true; q.ny = v * 0.92f; q.nz = std::sqrt(std::max(0.04f, 1 - v * v * 0.85f)); q.z = 6.0f + 0.55f * ra * std::sqrt(1 - v * v);
            const bool legno = u >= 30 && u < 100;
            q.nx = legno ? (raggio(u - 1.0f) - raggio(u + 1.0f)) * 0.45f * (quale ? 1.0f : -1.0f) : 0.0f;
            q.col = legno ? BACHELITE_BRUNA * 1.25f : u < 10 ? GHISA.col : u >= 100 ? OTTONE.col : rgb(178, 182, 180);
            q.lucido = legno ? 0.65f : u < 10 ? 0.25f : 0.8f; q.grana = legno ? 0.05f : 0.03f;
            const float ang = std::asin(std::clamp(v, -1.0f, 1.0f)) + f(giro) / f(po::GIRI_MANIGLIA) * 0.7854f;
            if (legno) {   // otto coste lunghe che girano
                const float onda = std::cos(ang * 8.0f);
                q.ny += 0.35f * std::sin(ang * 8.0f); q.col = q.col * (onda < -0.6f ? 0.45f : 1.0f + 0.15f * onda);
            } else if (u >= 26 && u < 30) q.nx = 0.5f * std::sin(ang * 24.0f);
        }
    }
    vite(s, quale ? f(r.x) + 3.0f : f(r.x + r.w) - 3.0f, asse, 60 + quale, 1.8f);
}

// ------------------------------------------------------------------------------------------------- a sinistra
void strumenti(Scena& s) {   // il tremolio e la testa sull'acqua: due strumenti di taglio
    pannello(s, po::PIASTRA_STRUMENTI, 80);
    for (const int k : {0, 1}) {
        const Rettangolo& r = P.strumento[static_cast<std::size_t>(k)];
        pezzo(s, f(r.x - 5), f(r.y - 5), f(r.w + 10), f(r.h + 10), 5, 3.0f, 2.0f, CORNICE_NERA, true);
        pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 1, -4.0f, 1.8f, SMALTO_BIANCO);
        const int passi = k ? 15 : 10;
        for (int j = 0; j <= passi; ++j) {
            const int y = r.y + r.h - 5 - j * (r.h - 10) / passi, lunga = j % 5 == 0 ? 7 : 4;
            for (int i = 0; i < lunga; ++i) s.at(r.x + r.w - 2 - i, y).col = INCHIOSTRO;
            if (k && j % 5 == 0) stampa(s, *piccole, r.x + 2, y - 2, std::to_string(j / 5), INCHIOSTRO, 1.0f);
        }
        if (!k) for (int y = r.y + 5; y < r.y + r.h - 5; ++y) {
            const float u = f(r.y + r.h - 5 - y) / f(r.h - 10);
            for (int i = 0; i < 3; ++i) s.at(r.x + 2 + i, y).col = u > 0.5f ? rgb(190, 40, 32) : u > 0.05f ? rgb(214, 170, 40) : rgb(52, 140, 74);
        }
    }
}
void elevazione(Scena& s, Luci& l) {   // il settore graduato, bianco, nella sua cornice nera
    pannello(s, po::PIASTRA_ELEVAZIONE, 90);
    lampade_a_cifre(s, P.display_elevazione, po::CIFRA_L, l.comuni);
    const float CX = f(P.quadrante_x), CY = f(P.quadrante_y), R = f(P.quadrante_r);
    for (int y = static_cast<int>(CY - R) - 5; y < static_cast<int>(CY) + 32; ++y)
        for (int x = static_cast<int>(CX) - 10; x < static_cast<int>(CX + R) + 6; ++x) {
            const float dx = f(x) + 0.5f - CX, dy = CY - f(y) - 0.5f, d = std::hypot(dx, dy), a = std::atan2(dy, dx) * 57.29578f;
            const float fuori = std::max({d - R, (a - 66.0f) * 0.0174533f * d, (-19.0f - a) * 0.0174533f * d});
            if (fuori > 3.5f || !Scena::dentro(x, y)) continue;
            Punto& q = s.at(x, y);
            q.z += fuori > 0 ? 3.0f * std::sqrt(std::max(0.0f, 1 - std::pow(fuori / 1.75f - 1, 2.0f))) : -3.5f * std::clamp(-fuori / 1.5f, 0.0f, 1.0f);
            q.col = fuori > 0 ? CORNICE_NERA.col : SMALTO_BIANCO.col; q.lucido = 0.3f; q.grana = 0.015f;
        }
    for (int g = -15; g <= 60; g += 5) tacca(s, CX, CY, 90.0f - f(g), R - (g % 15 == 0 ? 8.0f : 5.0f), R - 1.5f, g < 0 ? LACCA_ROSSA.col : INCHIOSTRO, g % 15 ? 0.6f : 1.0f);
    for (int g = 0; g <= 60; g += 15) numero(s, CX, CY, 90.0f - f(g), R - 9.0f, std::to_string(g), INCHIOSTRO, 1.0f);
    disco(s, CX, CY, 6.0f, 6.0f, 2.0f, {rgb(24, 24, 25), 0.5f, 0.02f}, true);
}
void mirino(Scena& s, Luci& l) {
    pannello(s, po::PIASTRA_MIRINO, 95);
    lampade_a_cifre(s, po::CIFRE_RILEVAMENTO, po::CIFRA_GRANDE, l.comuni);
    lampade_a_cifre(s, po::CIFRE_RELATIVO, po::CIFRA_L, l.comuni);
    lampade_a_cifre(s, po::CIFRE_CAMPO, po::CIFRA_L, l.comuni);
}

// ------------------------------------------------------------------------------------------------- a destra
void orologio(Scena& s, const Stato& st, Luci& l) {   // l'orologio di bordo: un giro un minuto, coi settori della guardata
    pannello(s, po::PIASTRA_OROLOGIO, 100);
    constexpr float CX = po::OROLOGIO_X, CY = po::OROLOGIO_Y, R = po::OROLOGIO_R;
    quadrante(s, CX, CY, R, SMALTO_BIANCO, 6.0f, CORNICE_NERA);
    for (int y = static_cast<int>(CY - R); y <= static_cast<int>(CY + R); ++y)
        for (int x = static_cast<int>(CX - R); x <= static_cast<int>(CX + R); ++x) {
            const float dx = f(x) + 0.5f - CX, dy = f(y) + 0.5f - CY, d = std::hypot(dx, dy);
            if (d > R - 1.5f || d < R - 6.0f) continue;
            float g = std::atan2(dx, -dy) * 57.29578f;
            if (g < 0) g += 360;
            s.at(x, y).col = g < 48 ? rgb(70, 160, 84) : g < 144 ? rgb(226, 176, 44) : g < 180 ? rgb(214, 100, 34) : rgb(186, 36, 30);
        }
    for (int k = 0; k < 60; ++k) tacca(s, CX, CY, f(k * 6), k % 5 ? R - 5.0f : R - 9.0f, R - 1.5f, INCHIOSTRO, k % 5 ? 0.45f : 1.0f);
    for (int k = 0; k < 12; k += 2) numero(s, CX, CY, f(k * 30), R - 9.5f, std::to_string(k ? k * 5 : 60), INCHIOSTRO, 1.0f);
    velo(s, CX, CY, R);
    disco(s, CX, CY + R + 9.0f, 4.0f, 4.0f, 2.0f, LACCA_ROSSA, true);   // il pulsante dell'azzeramento
    l.guardata.resize(po::LUCI_GUARDATA);
    for (int k = 0; k < po::LUCI_GUARDATA; ++k) targa_luce(s, po::guardata(k), VERDE, st.spie, l.guardata[static_cast<std::size_t>(k)], 0.35f);
}
void schermo(Scena& s, Rettangolo m, Rettangolo q, C3 luce, Luci& l, int seme) {
    ombra(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 2, 3, 3, 0.35f);
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 5.0f, 3.5f, CORNICE_NERA, true);
    pezzo(s, f(q.x - 4), f(q.y - 4), f(q.w + 8), f(q.h + 8), 7, -6.0f, 4.0f, {rgb(10, 12, 12), 0.4f, 0});
    for (int y = q.y; y < q.y + q.h; ++y)
        for (int x = q.x; x < q.x + q.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = (f(x) + 0.5f - f(q.x)) / f(q.w) * 2 - 1; p.ny = (f(y) + 0.5f - f(q.y)) / f(q.h) * 2 - 1;
        }
    viti(s, m, 5, seme, 1.9f);
    gemma(s, f(m.x + m.w - 20), f(m.y + m.h) - 9.5f, 2.2f, VERDE, true, l.comuni);
    if (luce.g > 0) for (int j = 0; j < 4; ++j) for (int i = 0; i < 6; ++i) l.comuni.push_back({f(q.x) + (f(i) + 0.5f) * f(q.w) / 6, f(q.y) + (f(j) + 0.5f) * f(q.h) / 4, 34, luce, 2.4f, 24});
}
void polari(Scena& s) {
    pannello(s, po::PIASTRA_POLARI, 120);
    const float CX = f(P.cerchio_x), CY = f(P.cerchio_y), R = f(P.cerchio_r);
    disco(s, CX, CY, R + 4, 4.0f, 3.0f, CORNICE_NERA, true);
    disco(s, CX, CY, R, -5.0f, 2.0f, QUADRO);
    for (int g = 0; g < 360; g += 5) tacca(s, CX, CY, f(g), R - (g % 30 == 0 ? 7.0f : g % 10 == 0 ? 5.0f : 3.0f), R - 1.5f, BIANCO_INCISO, g % 10 ? 0.6f : 1.0f);
    for (int g = 0; g < 360; g += 30) numero(s, CX, CY, f(g), R - 7.0f, std::to_string(g > 180 ? 360 - g : g), g > 180 ? rgb(255, 120, 96) : g > 0 && g < 180 ? rgb(120, 230, 150) : BIANCO_INCISO, 0.95f);   // rosso a sinistra, verde a dritta
    // l'Alfa dall'alto: la goccia di titanio, la vela lunga e bassa raccordata, i timoni in croce a poppa
    for (int y = -22; y <= 22; ++y)
        for (int x = -10; x <= 10; ++x) {
            const float v = f(y) / 22.0f, u = f(x);
            const float scafo = v < -0.45f ? 4.4f * std::sqrt(std::max(0.0f, 1 - std::pow((v + 0.45f) / 0.55f, 2.0f))) : v < 0.1f ? 4.4f : 4.4f * std::max(0.08f, 1 - std::pow((v - 0.1f) / 0.9f, 1.5f));
            const float vela = v > -0.42f && v < 0.22f ? 1.9f * std::sqrt(std::max(0.0f, 1 - std::pow((v + 0.10f) / 0.32f, 2.0f))) : 0.0f;
            const bool piani = y >= 16 && y <= 18 && std::abs(x) <= 7;
            if (std::fabs(u) > scafo && !piani) continue;
            Punto& q = s.at(static_cast<int>(CX) + x, static_cast<int>(CY) + y);
            q.col = std::fabs(u) <= vela ? rgb(190, 194, 188) : rgb(104, 112, 112) * (1.0f - 0.06f * u); q.lucido = 0.15f;
        }
}
void telemetro(Scena& s, const Stato& st, Luci& l) {
    pannello(s, po::PIASTRA_TELEMETRO, 110);
    const float cx = f(P.stadimetro_x), cy = f(P.stadimetro_y), r = f(P.stadimetro_r), giro = f(st.volantino) / f(po::GIRI_VOLANTINO);
    disco(s, cx, cy, r + 4.0f, 1.2f, 1.0f, SMALTO_BIANCO);
    for (int k = 0; k < 24; ++k) tacca(s, cx, cy, f(k * 15), r + 1.0f, r + 3.5f, INCHIOSTRO, k % 6 ? 0.5f : 1.0f);
    manopola_continua(s, cx, cy, r - 1.0f, giro);
    for (const Rettangolo& d : P.display_stadimetro) lampade_a_cifre(s, d, po::CIFRA_L, l.comuni);
}
void tastiera(Scena& s, const Stato& st, Luci& l) {
    const Rettangolo& v = po::VASCA_TASTI;
    pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h), 4, 2.0f, 2.0f, VERDINO);
    lampade_a_cifre(s, P.display_ingrandimento, po::CIFRA_L, l.comuni);
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) tasto_plexi(s, P.tasto(k), k < 6 || k == 13 || k == 14 ? Plexi::bianco : k == 12 ? Plexi::rosso : Plexi::nero, st.tasti, st.premuti, l.tasti[static_cast<std::size_t>(k)]);
}

struct Disegno { Scena s; Luci l; };
Disegno costruisci(const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    strumenti(d.s);
    elevazione(d.s, d.l);
    mirino(d.s, d.l);
    orologio(d.s, st, d.l);
    schermo(d.s, P.mobile, P.schermo, C3{0.012f, 0.070f, 0.058f}, d.l, 60);
    schermo(d.s, po::MOBILE_TV1, po::TV1, C3{}, d.l, 70);
    polari(d.s);
    telemetro(d.s, st, d.l);
    tastiera(d.s, st, d.l);
    striscia(d.s);
    testa(d.s, st, d.l);
    usura(d.s, 0, 0, W, 34, 0.4f, 21);
    usura(d.s, 0, 34, P.testa.x, 511, 0.45f, 22, {0, 0, 0, 0});
    usura(d.s, P.testa.x, 34, P.testa.x + P.testa.w, 511, 0.55f, 23, {0, 0, 0, 0});
    nastro(d.s, d.l);
    if (!st.tv) gomma(d.s);
    manopole(d.s, st);
    lampada(d.s, st, d.l);
    for (const int k : {0, 1}) maniglia(d.s, k, st.giro);
    return d;
}
bool buco(bool tv, int x, int y) {
    if (tv) { const Rettangolo& v = P.vista_tv; return x >= v.x && y >= v.y && x < v.x + v.w && y < v.y + v.h; }
    return std::hypot(f(x) + 0.5f - f(P.occhio_x), f(y) + 0.5f - po::OCCHIO_Y) <= po::OCCHIO_R;
}

}  // namespace

int main(int argc, char** argv) {
    const bool prova = argc > 2 && !std::strcmp(argv[1], "--prova");
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", file = std::string(argv[argc - 1]) + "/periscopio_alfa.con";
    const Font sette = Font::carica(FO + "incisione688_7.fnt"), cinque = Font::carica(FO + "incisione960_5.fnt");
    scritte = &sette;
    piccole = &cinque;
    std::vector<Ritaglio> v;
    const auto n = [](int k) { return std::to_string(k); };
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) { v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, LUCE), {}}); };
    const auto col_buco = [&](bool tv) {
        Ritaglio& r = v.back();
        for (int j = 0; j < r.r.h; ++j) for (int i = 0; i < r.r.w; ++i) r.pieno.push_back(!buco(tv, r.r.x + i, r.r.y + j));
    };
    aggiungi("sfondo", costruisci({}), {0, 0, W, H});
    col_buco(false);
    for (const bool tv : {false, true}) {
        if (prova) break;
        for (int k = 0; k < po::SCATTI; ++k) {
            Stato x;
            x.scatto = k, x.tv = tv;
            const Disegno d = costruisci(x);
            if (tv && !k) aggiungi("testa_tv", d, P.testa), col_buco(true);
            for (int m = 0; m < 2; ++m) aggiungi("manopola" + n(m) + (tv ? "_tv_" : "_") + n(k), d, P.manopola(m));
        }
        Stato x;
        x.spie = true, x.tv = tv;
        const Disegno d = costruisci(x);
        aggiungi(tv ? "lampada_tv" : "lampada", d, {P.lampada_x - 18, po::LAMPADA_Y - 16, 34, 32}, {&d.l.lampada});
        if (tv) continue;
        for (int k = 0; k < po::SPIE; ++k) { const Rettangolo r = po::spia(k); aggiungi("spia" + n(k), d, {r.x + 1, r.y + 2, 16, 16}, {&d.l.spie[static_cast<std::size_t>(k)]}); }
        aggiungi("avaria", d, {913, 8, 16, 17}, {&d.l.spie[po::SPIE]});
        for (int k = 0; k < po::LUCI_GUARDATA; ++k) aggiungi("guardata" + n(k), d, largo_di(po::guardata(k), 2), {&d.l.guardata[static_cast<std::size_t>(k)]});
    }
    if (!prova) {
        for (const auto& [nome, luce, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
            Stato x;
            x.tasti = luce, x.premuti = premuti;
            const Disegno d = costruisci(x);
            for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + "_" + nome, d, largo_di(P.tasto(k), po::MARGINE_TASTO), {&d.l.tasti[static_cast<std::size_t>(k)]});
        }
        for (int k = 0; k < po::GIRI_VOLANTINO; ++k) {
            Stato x;
            x.volantino = k, x.giro = k % po::GIRI_MANIGLIA;
            const Disegno d = costruisci(x);
            aggiungi("volantino_" + n(k), d, {P.stadimetro_x - 18, P.stadimetro_y - 18, 36, 36});
            if (k < po::GIRI_MANIGLIA) for (int m = 0; m < 2; ++m) aggiungi("maniglia" + n(m) + "_" + n(k), d, P.maniglia[static_cast<std::size_t>(m)]);
        }
    }
    scrivi(file, v, 256 - po::N_CONSOLLE_ALFA);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
    return 0;
}
