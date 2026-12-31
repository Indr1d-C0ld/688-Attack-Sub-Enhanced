#pragma once
// Il rilievo delle consolle a 960x540 (roadmap 40): ogni pezzo (lamiera, cornici dei CRT, tasti, manopole, gemme, viti)
// scrive quota, colore del materiale e lucentezza; una passata sola calcola la luce della sala (il neon blu, il bagliore
// degli schermi e delle lampade, le ombre portate, gli angoli scuri), poi i colori veri vanno sugli indici riservati alla
// consolle. Lo usano la schermata di prova approvata (bozza_960) e i generatori delle consolle del gioco
// (consolle_sonar_688), che lasciano a data/motore/consolle lo sfondo gia' fatto: il gioco non lo calcola mai.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "grafica/font.hpp"
#include "grafica/palette.hpp"
#include "grafica/scala_cascata.hpp"
#include "grafica/tela.hpp"

namespace m688::rilievo {

constexpr int W = 960, H = 540;


struct C3 {
    float r = 0, g = 0, b = 0;
};
C3 operator+(C3 a, C3 b) { return {a.r + b.r, a.g + b.g, a.b + b.b}; }
C3 operator*(C3 a, float k) { return {a.r * k, a.g * k, a.b * k}; }
C3 operator*(C3 a, C3 b) { return {a.r * b.r, a.g * b.g, a.b * b.b}; }
inline C3 mix(C3 a, C3 b, float t) { return a * (1 - t) + b * t; }
inline C3 rgb(int r, int g, int b) {   // da sRGB a lineare
    const auto f = [](int v) { return std::pow(static_cast<float>(v) / 255.0f, 2.2f); };
    return {f(r), f(g), f(b)};
}

template <std::size_t N> void rampa(Palette& p, int primo, int n, const std::array<std::array<int, 3>, N>& c) {
    for (int i = 0; i < n; ++i) {
        const double x = static_cast<double>(i) / (n - 1) * (N - 1);
        const auto k = std::min(static_cast<std::size_t>(x), N - 2);
        const double t = x - static_cast<double>(k);
        const auto v = [&](std::size_t j) { return static_cast<std::uint8_t>(std::lround(c[k][j] + (c[k + 1][j] - c[k][j]) * t)); };
        p.imposta(primo + i, v(0), v(1), v(2));
    }
}
// --------------------------------------------------------------------------------------------------- il rilievo
inline float hash(int x, int y, int k = 0) {
    std::uint32_t h = static_cast<std::uint32_t>(x) * 374761393u + static_cast<std::uint32_t>(y) * 668265263u + static_cast<std::uint32_t>(k) * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return static_cast<float>(h & 0xffffffu) / 16777216.0f;
}
inline float liscio(float t) { t = std::clamp(t, 0.0f, 1.0f); return t * t * (3 - 2 * t); }
inline float rumore(float x, float y, int k) {   // rumore a valori, per macchie e usura
    const int xi = static_cast<int>(std::floor(x)), yi = static_cast<int>(std::floor(y));
    const float fx = liscio(x - static_cast<float>(xi)), fy = liscio(y - static_cast<float>(yi));
    const float a = hash(xi, yi, k), b = hash(xi + 1, yi, k), c = hash(xi, yi + 1, k), d = hash(xi + 1, yi + 1, k);
    return (a + (b - a) * fx) * (1 - fy) + (c + (d - c) * fx) * fy;
}

struct Punto {
    float z = 0;              // quota, pixel
    C3 col{};                 // il materiale
    float lucido = 0.1f;      // riflesso
    float grana = 0.0f;       // variazione fine del colore
    float inclina = 0.0f;     // piano inclinato verso l'alto (il banco)
    bool a_mano = false;      // la normale e' quella data (sfere, cilindri)
    bool vetro = false;       // il vetro di uno schermo: nx, ny sono la posizione (-1..1), la luce la fa vetro_schermo
    float nx = 0, ny = 0, nz = 1;
    float ombra = 1.0f;       // ombre posate a mano
    C3 emette{};
};
struct Scena {
    std::vector<Punto> p = std::vector<Punto>(static_cast<std::size_t>(W) * H);
    Punto& at(int x, int y) { return p[static_cast<std::size_t>(y) * W + static_cast<std::size_t>(x)]; }
    const Punto& at(int x, int y) const { return p[static_cast<std::size_t>(y) * W + static_cast<std::size_t>(x)]; }
    static bool dentro(int x, int y) { return x >= 0 && y >= 0 && x < W && y < H; }
};
struct Lampada {
    float x, y, z;
    C3 col;
    float forza, raggio;
};

// distanza dal bordo di un rettangolo stondato (negativa dentro)
inline float sd(float px, float py, float x, float y, float w, float h, float r) {
    const float qx = std::fabs(px - (x + w / 2)) - w / 2 + r, qy = std::fabs(py - (y + h / 2)) - h / 2 + r;
    return std::min(std::max(qx, qy), 0.0f) + std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f)) - r;
}
struct Materiale {
    C3 col;
    float lucido, grana;
};
// Un pezzo: rettangolo stondato alto dz sopra quello che c'e' (negativo: scavato), con lo smusso largo `smusso`
inline void pezzo(Scena& s, float x, float y, float w, float h, float r, float dz, float smusso, const Materiale& m, bool tondo = false) {
    for (int py = static_cast<int>(y) - 1; py <= static_cast<int>(y + h) + 1; ++py)
        for (int px = static_cast<int>(x) - 1; px <= static_cast<int>(x + w) + 1; ++px) {
            if (!Scena::dentro(px, py)) continue;
            const float d = sd(static_cast<float>(px) + 0.5f, static_cast<float>(py) + 0.5f, x, y, w, h, r);
            if (d >= 0.5f) continue;
            const float cop = std::clamp(0.5f - d, 0.0f, 1.0f);
            float t = smusso > 0 ? std::clamp(-d / smusso, 0.0f, 1.0f) : 1.0f;
            if (tondo) t = std::sqrt(std::max(0.0f, 1 - (1 - t) * (1 - t)));
            Punto& q = s.at(px, py);
            q.z += dz * t * (smusso > 0 ? 1.0f : cop);
            q.col = mix(q.col, m.col, cop);
            q.lucido = q.lucido * (1 - cop) + m.lucido * cop;
            q.grana = q.grana * (1 - cop) + m.grana * cop;
        }
}
inline void disco(Scena& s, float cx, float cy, float r, float dz, float smusso, const Materiale& m, bool tondo = false) {
    pezzo(s, cx - r, cy - r, 2 * r, 2 * r, r, dz, smusso, m, tondo);
}

// i materiali (sRGB sotto la luce bianca; la sala li tinge)
const Materiale LAMIERA{rgb(118, 128, 132), 0.16f, 0.055f};      // smalto grigio degli apparati
const Materiale LAMIERA_CHIARA{rgb(142, 150, 150), 0.18f, 0.05f};
const Materiale BANCO{rgb(98, 108, 114), 0.14f, 0.06f};
const Materiale CORNICE{rgb(52, 56, 62), 0.30f, 0.05f};          // fusione scura attorno ai tubi
const Materiale CORNICE_DENTRO{rgb(30, 32, 37), 0.42f, 0.03f};
const Materiale VETRO{rgb(7, 9, 12), 0.95f, 0.0f};
const Materiale NERO_OPACO{rgb(24, 25, 28), 0.12f, 0.04f};
const Materiale BACHELITE{rgb(28, 28, 31), 0.55f, 0.02f};
const Materiale ACCIAIO{rgb(172, 176, 180), 0.75f, 0.03f};
const Materiale OTTONE{rgb(186, 150, 84), 0.7f, 0.03f};
const Materiale TASTO{rgb(206, 206, 194), 0.22f, 0.03f};         // plastica avorio grigia
const Materiale TASTO_SCURO{rgb(70, 74, 80), 0.25f, 0.03f};
const Materiale ROSSO_GUARDIA{rgb(176, 30, 24), 0.4f, 0.03f};
const Materiale CARTA{rgb(222, 214, 188), 0.04f, 0.03f};
const Materiale TARGA{rgb(16, 16, 18), 0.35f, 0.02f};

// --------------------------------------------------------------------------------------------------- le scritte
struct Caratteri {
    Font f57, f79, i5, i7, c5, c6;
};
inline int largo(const Font& f, const std::string& s, int scala = 1) { return f.larghezza(s, scala, f.spazio_predefinito()); }
// il testo come maschera (0-3) per inciderlo o stamparlo nel rilievo
template <class F> void maschera(const Font& f, int x, int y, const std::string& s, F&& metti) {
    const int w = largo(f, s) + 4, h = f.righe() + 4;
    Tela t(w, h);
    f.scrivi_toni(t, 1, 1, s, {1, 2, 3});
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i)
            if (const int v = t.at(i, j)) {
                const int px = x + i - 1, py = y + j - 1;
                if (Scena::dentro(px, py)) metti(px, py, v > 1 ? 1.0f : f.righe() < 6 ? 0.12f : 0.40f);   // nel corpo piccolo l'alone impasta
            }
}
inline void stampa(Scena& s, const Font& f, int x, int y, const std::string& t, C3 col, float forza = 1.0f, float scavo = 0.0f) {
    maschera(f, x, y, t, [&](int px, int py, float v) {
        Punto& q = s.at(px, py);
        q.col = mix(q.col, col, v * forza);
        q.z -= scavo * v;
    });
}
inline void stampa_c(Scena& s, const Font& f, int cx, int y, const std::string& t, C3 col, float forza = 1.0f, float scavo = 0.0f) {
    stampa(s, f, cx - largo(f, t) / 2, y, t, col, forza, scavo);
}

// ----------------------------------------------------------------------------------------------- i pezzi della consolle
inline void vite(Scena& s, float cx, float cy, int seme, float r = 3.4f) {
    disco(s, cx, cy, r + 1.2f, -0.9f, 1.0f, {rgb(40, 44, 48), 0.1f, 0.02f});
    disco(s, cx, cy, r, 1.9f, 2.0f, ACCIAIO, true);
    const float a = hash(seme, 7) * 3.14159f;   // l'intaglio, ognuno a modo suo
    for (int k = -30; k <= 30; ++k) {
        const float t = static_cast<float>(k) / 30.0f * (r - 0.7f);
        for (const float g : {0.0f, 1.5708f}) {
            const int px = static_cast<int>(std::floor(cx + std::cos(a + g) * t)), py = static_cast<int>(std::floor(cy + std::sin(a + g) * t));
            if (Scena::dentro(px, py)) s.at(px, py).col = rgb(34, 36, 40);
        }
    }
}
// targhetta di laminato nero incisa in bianco, coi due ribattini
inline void targa(Scena& s, const Font& f, int x, int y, int w, const std::string& t, int h = 13) {
    pezzo(s, static_cast<float>(x), static_cast<float>(y), static_cast<float>(w), static_cast<float>(h), 1.5f, 1.4f, 1.2f, TARGA);
    if (!t.empty()) stampa_c(s, f, x + w / 2, y + (h - f.righe()) / 2, t, rgb(226, 228, 220), 0.95f, 0.5f);
    for (const int rx : {x + 4, x + w - 5})
        if (w > largo(f, t) + 18) disco(s, static_cast<float>(rx) + 0.5f, static_cast<float>(y) + static_cast<float>(h) / 2, 1.4f, 0.8f, 1.2f, ACCIAIO, true);
}
// il nastro a rilievo della sala: qualcuno l'ha attaccato storto
inline void nastro(Scena& s, const Font& f, int x, int y, const std::string& t, C3 col) {
    const int w = largo(f, t) + 8;
    for (int i = 0; i < w; ++i) {
        const int giu = i * 1 / std::max(1, w - 1);
        for (int j = 0; j < 12; ++j) {
            Punto& q = s.at(x + i, y + j + giu);
            q.z += 0.7f; q.col = col; q.lucido = 0.45f; q.grana = 0.02f;
        }
    }
    stampa(s, f, x + 4, y + 2, t, rgb(236, 236, 232), 0.9f, -0.5f);
}
// graffi e scrostature: la vernice saltata sui bordi alti lascia vedere il metallo, col bordino scuro sotto
inline void usura(Scena& s, int x0, int y0, int x1, int y1, float quanto, int seme, Rettangolo tasti = {12, 377, 273, 126}) {
    const auto sui_tasti = [&](int x, int y) { return x >= tasti.x && x < tasti.x + tasti.w && y >= tasti.y && y < tasti.y + tasti.h; };
    std::vector<float> z(static_cast<std::size_t>(W) * H);
    for (std::size_t i = 0; i < z.size(); ++i) z[i] = s.p[i].z;
    const auto zz = [&](int x, int y) { return z[static_cast<std::size_t>(std::clamp(y, 0, H - 1)) * W + static_cast<std::size_t>(std::clamp(x, 0, W - 1))]; };
    for (int y = y0; y < y1; ++y)
        for (int x = x0; x < x1; ++x) {
            const float spigolo = zz(x, y) * 4 - zz(x - 2, y) - zz(x + 2, y) - zz(x, y - 2) - zz(x, y + 2);   // convesso: positivo
            const float n = rumore(static_cast<float>(x) * 0.23f, static_cast<float>(y) * 0.23f, seme) * 0.6f + hash(x, y, seme) * 0.4f;
            Punto& q = s.at(x, y);
            if (q.lucido > 0.25f || sui_tasti(x, y)) continue;   // solo sulla lamiera verniciata, non sui tasti
            if (spigolo > 1.6f && n > 1.0f - 0.34f * quanto) { q.col = rgb(186, 190, 192); q.lucido = 0.6f; q.z -= 0.25f; }
        }
    const int graffi = static_cast<int>(static_cast<float>((x1 - x0) * (y1 - y0)) / 5200.0f * quanto);
    for (int k = 0; k < graffi; ++k) {
        float x = static_cast<float>(x0) + hash(k, 1, seme) * static_cast<float>(x1 - x0), y = static_cast<float>(y0) + hash(k, 2, seme) * static_cast<float>(y1 - y0);
        const float a = hash(k, 3, seme) * 6.283f;
        const int lungo = 4 + static_cast<int>(hash(k, 4, seme) * 16);
        for (int i = 0; i < lungo; ++i, x += std::cos(a), y += std::sin(a) * 0.6f) {
            const int px = static_cast<int>(x), py = static_cast<int>(y);
            if (!Scena::dentro(px, py) || s.at(px, py).lucido > 0.25f || sui_tasti(px, py)) continue;
            s.at(px, py).col = s.at(px, py).col * 1.32f;
            if (Scena::dentro(px, py + 1)) s.at(px, py + 1).col = s.at(px, py + 1).col * 0.86f;
        }
    }
}
// la manopola: gonna graduata, corpo zigrinato, cappello d'alluminio, la tacca bianca
inline void manopola(Scena& s, const Font& f, float cx, float cy, float r, float gradi, const std::string& nome) {   // `nome` vuoto: la scritta la mette il gioco
    for (int k = 0; k <= 10; ++k) {   // la scala incisa attorno
        const float a = (-140.0f + 28.0f * static_cast<float>(k)) * 3.14159f / 180.0f;
        for (float q = r + 4.0f; q < r + (k % 5 == 0 ? 8.5f : 6.5f); q += 0.5f) {
            const int px = static_cast<int>(cx + std::sin(a) * q), py = static_cast<int>(cy - std::cos(a) * q);
            if (Scena::dentro(px, py)) s.at(px, py).col = rgb(222, 224, 216);
        }
    }
    disco(s, cx, cy, r + 2.0f, 2.0f, 1.5f, BACHELITE);
    disco(s, cx, cy, r, 7.0f, 2.2f, BACHELITE);
    for (int py = static_cast<int>(cy - r); py <= static_cast<int>(cy + r); ++py)   // la zigrinatura
        for (int px = static_cast<int>(cx - r); px <= static_cast<int>(cx + r); ++px) {
            const float dx = static_cast<float>(px) + 0.5f - cx, dy = static_cast<float>(py) + 0.5f - cy, d = std::hypot(dx, dy);
            if (d > r || d < r * 0.66f || !Scena::dentro(px, py)) continue;
            s.at(px, py).z += std::sin(std::atan2(dy, dx) * 26.0f) * 0.9f;
        }
    disco(s, cx, cy, r * 0.66f, 1.0f, 1.2f, {rgb(150, 154, 158), 0.8f, 0.05f});
    const float a = gradi * 3.14159f / 180.0f;
    for (float q = r * 0.15f; q < r * 0.98f; q += 0.4f) {
        const int px = static_cast<int>(cx + std::sin(a) * q), py = static_cast<int>(cy - std::cos(a) * q);
        if (Scena::dentro(px, py)) { s.at(px, py).col = rgb(240, 240, 232); s.at(px, py).lucido = 0.1f; }
    }
    if (!nome.empty()) stampa_c(s, f, static_cast<int>(cx), static_cast<int>(cy + r) + 8, nome, rgb(222, 224, 216), 0.95f, 0.3f);
}

struct Tasto {
    const char* numero;
    const char* nome;
    const char* sotto;
    int luce;   // 0 spento, 1 acceso ciano, 2 ambra; -1 il cappuccio rosso, spento, -2 acceso
};
// un tasto a funzione variabile: la vasca, il cappuccio concavo, la leggenda stampata, la luce sotto il cappuccio
inline void tasto(Scena& s, const Caratteri& c, int x, int y, int w, int h, const Tasto& k, std::vector<Lampada>& luci, float alto = 8.0f) {
    const auto fx = static_cast<float>(x), fy = static_cast<float>(y), fw = static_cast<float>(w), fh = static_cast<float>(h);
    pezzo(s, fx - 2, fy - 2, fw + 4, fh + 4, 3.5f, -3.0f, 1.5f, NERO_OPACO);
    const C3 tinta = k.luce == 1 ? rgb(72, 214, 196) : k.luce == 2 ? rgb(255, 164, 54) : k.luce == -2 ? rgb(255, 62, 40) : C3{};
    const bool acceso = k.luce > 0 || k.luce == -2;
    const Materiale capp = k.luce == -1 ? Materiale{rgb(170, 44, 36), 0.3f, 0.03f} : acceso ? Materiale{mix(k.luce < 0 ? rgb(190, 60, 46) : TASTO.col, tinta, 0.5f), 0.25f, 0.02f} : TASTO;
    pezzo(s, fx, fy, fw, fh, 3.0f, alto, 3.2f, capp);
    for (int j = y; j < y + h; ++j)   // la conca per il dito
        for (int i = x; i < x + w; ++i) {
            const float u = (static_cast<float>(i - x) + 0.5f) / fw * 2 - 1, v = (static_cast<float>(j - y) + 0.5f) / fh * 2 - 1;
            const float q = std::max(0.0f, 1 - u * u) * std::max(0.0f, 1 - v * v);
            Punto& pt = s.at(i, j);
            pt.z -= q * 1.6f;
            if (acceso) pt.emette = pt.emette + tinta * (0.06f + 0.42f * q);
        }
    const C3 inchiostro = k.luce < 0 ? rgb(244, 236, 224) : acceso ? rgb(6, 16, 18) : rgb(18, 20, 26);
    const auto scritta = [&](const Font& f, int px, int py, const std::string& t, float forza) {
        maschera(f, px, py, t, [&](int qx, int qy, float v) {
            Punto& q = s.at(qx, qy);
            q.col = mix(q.col, inchiostro, v * forza);
            q.emette = q.emette * (1 - v * 0.92f);
        });
    };
    scritta(c.i7, x + 4, y + 3, k.numero, 0.9f);
    const std::string nome = k.nome;
    const Font& fn = largo(c.i7, nome) <= w - 8 ? c.i7 : c.i5;
    scritta(fn, x + (w - largo(fn, nome)) / 2, y + (*k.sotto ? 11 : 14), nome, 1.0f);
    if (*k.sotto) scritta(c.i7, x + (w - largo(c.i7, k.sotto)) / 2, y + h - 14, k.sotto, 0.80f);
    if (acceso) luci.push_back({fx + fw / 2, fy + fh / 2, 10.0f, tinta, 0.55f, 26.0f});
}
// lampada a gemma nella sua ghiera
inline void gemma(Scena& s, float cx, float cy, float r, C3 col, bool accesa, std::vector<Lampada>& luci) {
    disco(s, cx, cy, r + 2.2f, 2.2f, 1.4f, ACCIAIO);
    disco(s, cx, cy, r, 2.2f, r, {accesa ? col : col * 0.18f, 0.8f, 0.0f}, true);
    if (!accesa) return;
    for (int y = static_cast<int>(cy - r); y <= static_cast<int>(cy + r); ++y)
        for (int x = static_cast<int>(cx - r); x <= static_cast<int>(cx + r); ++x) {
            const float d = std::hypot(static_cast<float>(x) + 0.5f - cx, static_cast<float>(y) + 0.5f - cy) / r;
            if (d < 1 && Scena::dentro(x, y)) s.at(x, y).emette = col * (1.3f - 0.8f * d) + C3{1, 1, 1} * (0.5f * std::max(0.0f, 1 - d * 2.2f));
        }
    luci.push_back({cx, cy, 6.0f, col, 0.7f, 18.0f});
}
// il tubo: cornice fusa, gola inclinata verso il vetro, il vetro bombato. Restituisce il rettangolo dell'immagine
inline Rettangolo tubo(Scena& s, int x, int y, int w, int h, int seme) {
    const auto fx = static_cast<float>(x), fy = static_cast<float>(y), fw = static_cast<float>(w), fh = static_cast<float>(h);
    pezzo(s, fx - 2, fy - 2, fw + 4, fh + 4, 9.0f, -1.6f, 1.6f, {rgb(20, 22, 26), 0.1f, 0.0f});
    pezzo(s, fx, fy, fw, fh, 8.0f, 7.0f, 4.0f, CORNICE, true);
    pezzo(s, fx + 11, fy + 11, fw - 22, fh - 22, 9.0f, -9.0f, 7.0f, CORNICE_DENTRO);
    const float gx = fx + 18, gy = fy + 18, gw = fw - 36, gh = fh - 36;
    for (int j = static_cast<int>(gy) - 1; j <= static_cast<int>(gy + gh) + 1; ++j)
        for (int i = static_cast<int>(gx) - 1; i <= static_cast<int>(gx + gw) + 1; ++i) {
            const float d = sd(static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, gx, gy, gw, gh, 10.0f);
            if (d >= 0) continue;
            Punto& q = s.at(i, j);
            const float u = (static_cast<float>(i) - gx) / gw * 2 - 1, v = (static_cast<float>(j) - gy) / gh * 2 - 1;
            q.col = VETRO.col; q.lucido = VETRO.lucido; q.grana = 0;
            q.vetro = true; q.nx = u; q.ny = v;
            if (d > -1.6f) { q.vetro = false; q.col = rgb(12, 13, 16); q.lucido = 0.3f; }
        }
    for (int k = 0; k < 4; ++k) vite(s, k % 2 ? fx + fw - 6.5f : fx + 6.5f, k / 2 ? fy + fh - 6.5f : fy + 6.5f, seme + k, 2.8f);
    return {x + 22, y + 22, w - 44, h - 44};
}

// ----------------------------------------------------------------------------------------------------- la luce
// Il vetro bombato: quasi nero, un velo che sale verso il neon e il riflesso del tubo, curvo come la superficie
inline C3 vetro_schermo(float u, float v, C3 riflesso = {1, 1, 1}, float porta = 1.0f) {
    const float orlo = std::max(std::fabs(u), std::fabs(v));
    C3 c = rgb(9, 13, 18) * (1.15f - 0.5f * v) + C3{0.004f, 0.006f, 0.011f} * (1 - v);
    const float asse = -0.80f + 0.07f * u * u + 0.03f * u, d = std::fabs(v - asse) / 0.050f;   // il neon
    const float lungo = liscio((u + 0.86f) / 0.10f) * liscio((0.10f - u) / 0.16f);
    c = c + C3{0.055f, 0.078f, 0.115f} * riflesso * (std::exp(-d * d) * lungo);
    const float d2 = std::hypot((u - 0.80f) / 0.10f, (v - 0.76f) / 0.10f);                       // la porta, lontana
    c = c + C3{0.030f, 0.012f, 0.008f} * (porta * std::exp(-d2 * d2));
    return c * (1.0f - 0.45f * liscio((orlo - 0.90f) / 0.10f));
}

// La luce della sala: di serie il neon blu della sala sonar; la camera di controllo ha il bianco di giorno e il rosso di notte
struct Sala {
    C3 neon{0.58f, 0.76f, 1.16f};
    C3 ambiente{0.050f, 0.062f, 0.115f};
    C3 corridoio{0.13f, 0.075f, 0.055f};   // la lampada rossa del corridoio
    float forza = 1.30f;
    C3 riflesso{1, 1, 1};                  // quanto del tubo si specchia nei vetri
    float porta = 1.0f;                    // e della lampada rossa della porta: su uno schermo piccolo pare una macchia
    C3 vetro{1, 1, 1};                     // la tinta dei vetri spenti: quelli del 688 tirano al blu
};
inline C3 luce_sala(const Scena& s, int x, int y, const std::vector<Lampada>& luci, const Sala& sala = {}) {
    const Punto& q = s.at(x, y);
    if (q.vetro) return vetro_schermo(q.nx, q.ny, sala.riflesso, sala.porta) * sala.vetro;
    const auto z = [&](int i, int j) { return s.at(std::clamp(i, 0, W - 1), std::clamp(j, 0, H - 1)).z; };
    float nx = q.nx, ny = q.ny, nz = q.nz;
    if (!q.a_mano) {
        nx = (z(x - 1, y) - z(x + 1, y)) * 0.5f;
        ny = (z(x, y - 1) - z(x, y + 1)) * 0.5f;
        nz = 1.15f;
    }
    ny -= q.inclina;
    const float n = std::sqrt(nx * nx + ny * ny + nz * nz);
    nx /= n; ny /= n; nz /= n;
    // angoli scuri: quanto i dintorni stanno sopra
    float sopra = 0;
    for (const int r : {2, 4, 8})
        for (const auto& [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}})
            sopra += std::clamp((z(x + dx * r, y + dy * r) - q.z) / static_cast<float>(r), 0.0f, 1.4f);
    const float ao = 1.0f / (1.0f + sopra * 0.10f);
    // il neon blu sopra l'operatore, con l'ombra portata
    constexpr float LX = -0.36f, LY = -0.70f, LZ = 0.62f;
    float ombra = 1;
    for (int k = 1; k <= 26; ++k) {
        const float d = static_cast<float>(k);
        const int px = x + static_cast<int>(std::lround(LX / 0.787f * d)), py = y + static_cast<int>(std::lround(LY / 0.787f * d));
        if (!Scena::dentro(px, py)) break;
        const float sopra_raggio = s.at(px, py).z - (q.z + d * (LZ / 0.787f) * 0.62f);
        if (sopra_raggio > 0) ombra = std::min(ombra, 1.0f - std::clamp(sopra_raggio * 0.55f, 0.0f, 0.78f));
    }
    ombra *= q.ombra;
    const float diff = std::max(0.0f, nx * LX + ny * LY + nz * LZ);
    // il neon sta al centro in alto: il banco e i lati ne prendono meno
    const float lontano = 1.0f / (1.0f + std::pow(std::hypot(static_cast<float>(x) - 430.0f, (static_cast<float>(y) + 60.0f) * 1.15f) / 620.0f, 2.2f));
    const C3 neon = sala.neon * (sala.forza * lontano);
    C3 luce = sala.ambiente * ao + neon * (diff * ombra * (0.45f + 0.55f * ao));
    luce = luce + sala.corridoio * (std::max(0.0f, nx * 0.6f + ny * 0.5f + nz * 0.35f) * ao);
    // riflesso del neon
    const float hx = LX, hy = LY, hz = LZ + 1.0f, hn = std::sqrt(hx * hx + hy * hy + hz * hz);
    const float sp = std::pow(std::max(0.0f, (nx * hx + ny * hy + nz * hz) / hn), 10.0f + 60.0f * q.lucido);
    C3 riflesso = neon * (sp * q.lucido * 1.1f * ombra);
    // schermi e lampade
    for (const auto& l : luci) {
        const float dx = l.x - (static_cast<float>(x) + 0.5f), dy = l.y - (static_cast<float>(y) + 0.5f);
        const float d2 = dx * dx + dy * dy;
        if (d2 > l.raggio * l.raggio * 36.0f) continue;
        const float d = std::sqrt(d2 + l.z * l.z);
        const float inc = std::max(0.0f, (nx * dx + ny * dy + nz * l.z) / d);
        const float cade = 1.0f / (1.0f + d2 / (l.raggio * l.raggio));
        luce = luce + l.col * (l.forza * inc * cade * (0.4f + 0.6f * ao));
        riflesso = riflesso + l.col * (std::pow(inc, 24.0f) * q.lucido * l.forza * cade * 0.9f);
    }
    float g = 1;
    if (q.grana > 0) {
        const float fine = hash(x, y, 3) - 0.5f, macchie = rumore(static_cast<float>(x) / 34.0f, static_cast<float>(y) / 26.0f, 5) - 0.5f,
                    medie = rumore(static_cast<float>(x) / 7.0f, static_cast<float>(y) / 5.0f, 9) - 0.5f;
        g = 1 + q.grana * (fine * 1.5f + macchie * 2.6f + medie * 1.4f);
    }
    return q.col * g * luce + riflesso + q.emette;
}

// ---------------------------------------------------------------------------------------- dai colori veri ai 145 indici
struct Lab {
    float L, a, b;
};
inline Lab oklab(C3 c) {
    const float l = std::cbrt(0.4122214708f * c.r + 0.5363325363f * c.g + 0.0514459929f * c.b);
    const float m = std::cbrt(0.2119034982f * c.r + 0.6806995451f * c.g + 0.1073969566f * c.b);
    const float s = std::cbrt(0.0883024619f * c.r + 0.2817188376f * c.g + 0.6299787005f * c.b);
    return {0.2104542553f * l + 0.7936177850f * m - 0.0040720468f * s, 1.9779984951f * l - 2.4285922050f * m + 0.4505937099f * s,
            0.0259040371f * l + 0.7827717662f * m - 0.8086757660f * s};
}
inline C3 da_oklab(Lab c) {
    const float l = std::pow(c.L + 0.3963377774f * c.a + 0.2158037573f * c.b, 3.0f), m = std::pow(c.L - 0.1055613458f * c.a - 0.0638541728f * c.b, 3.0f),
                s = std::pow(c.L - 0.0894841775f * c.a - 1.2914855480f * c.b, 3.0f);
    return {4.0767416621f * l - 3.3077115913f * m + 0.2309699292f * s, -1.2684380046f * l + 2.6097574011f * m - 0.3413193965f * s,
            -0.0041960863f * l - 0.7034186147f * m + 1.7076147010f * s};
}
inline float dist(Lab a, Lab b) { return (a.L - b.L) * (a.L - b.L) * 1.0f + ((a.a - b.a) * (a.a - b.a) + (a.b - b.b) * (a.b - b.b)) * 2.2f; }

}  // namespace m688::rilievo
