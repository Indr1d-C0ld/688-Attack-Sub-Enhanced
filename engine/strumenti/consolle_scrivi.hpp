#pragma once
// Dal rilievo al file di una consolle a 960x540 (roadmap 40): i ritagli illuminati (lo sfondo e i pezzi che cambiano), i
// colori scelti su tutti insieme, il formato CON1 che legge app/consolle_larga. Lo usano consolle_sonar_688 e
// consolle_carta_688.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "rilievo.hpp"

namespace m688::rilievo {

struct Ritaglio {
    std::string nome;
    Rettangolo r;
    std::vector<C3> px;
    std::vector<char> pieno;   // vuoto: tutto; altrimenti 0 dove il pezzo e' trasparente (si vede quello che c'e' sotto)
};
// `comuni` le luci della sala, `sue` quelle del solo pezzo del ritaglio
inline std::vector<C3> illumina(const Scena& s, const std::vector<Lampada>& comuni, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue,
                                const Sala& sala = {}) {
    std::vector<Lampada> luci = comuni;
    for (const auto* v : sue) luci.insert(luci.end(), v->begin(), v->end());
    std::vector<C3> px(static_cast<std::size_t>(r.w) * static_cast<std::size_t>(r.h));
    const auto fascia = [&](int da, int a) {
        const auto tono = [](float k) { return k / (1.0f + k * 0.42f); };
        for (int y = da; y < a; ++y)
            for (int x = 0; x < r.w; ++x) {
                const C3 v = luce_sala(s, r.x + x, r.y + y, luci, sala);
                px[static_cast<std::size_t>(y) * static_cast<std::size_t>(r.w) + static_cast<std::size_t>(x)] = {tono(v.r), tono(v.g), tono(v.b)};
            }
    };
    if (r.h < 100) { fascia(0, r.h); return px; }
    std::vector<std::thread> t;   // lo sfondo intero: a fasce
    constexpr int N = 6;
    for (int k = 0; k < N; ++k) t.emplace_back(fascia, r.h * k / N, r.h * (k + 1) / N);
    for (auto& x : t) x.join();
    return px;
}
inline Rettangolo largo_di(Rettangolo r, int m) { return {r.x - m, r.y - m, r.w + 2 * m, r.h + 2 * m}; }

// I colori della consolle, dal `primo` al 255, scelti su tutti i ritagli insieme (OKLab, i rari contano), poi l'indice di
// ogni punto; 0 dove il pezzo e' trasparente
inline void scrivi(const std::string& file, const std::vector<Ritaglio>& v, int primo) {
    const int N = 256 - primo;
    std::map<std::uint32_t, std::pair<Lab, float>> isto;
    for (const auto& r : v)
        for (std::size_t i = 0; i < r.px.size(); ++i) {
            if (!r.pieno.empty() && !r.pieno[i]) continue;
            const Lab l = oklab(r.px[i]);
            const auto q = [](float x, float k) { return static_cast<std::uint32_t>(std::clamp(x * k + 512.0f, 0.0f, 1023.0f)); };
            auto& e = isto[(q(l.L, 190) << 20) | (q(l.a, 160) << 10) | q(l.b, 160)];
            e.first = l;
            e.second += 1;
        }
    std::vector<std::pair<Lab, float>> u;
    for (const auto& [k, e] : isto) u.push_back({e.first, std::pow(e.second, 0.42f)});
    std::vector<Lab> c{u.front().first};
    std::vector<float> d(u.size(), 1e9f);
    while (static_cast<int>(c.size()) < N) {
        std::size_t meglio = 0;
        float m = -1;
        for (std::size_t i = 0; i < u.size(); ++i) {
            d[i] = std::min(d[i], dist(u[i].first, c.back()));
            if (const float x = d[i] * u[i].second; x > m) m = x, meglio = i;
        }
        c.push_back(u[meglio].first);
    }
    for (int giro = 0; giro < 24; ++giro) {
        std::vector<std::array<double, 4>> somma(c.size());
        for (const auto& [l, peso] : u) {
            float m = 1e9f;
            std::size_t di = 0;
            for (std::size_t k = 0; k < c.size(); ++k) if (const float x = dist(l, c[k]); x < m) m = x, di = k;
            const double p = static_cast<double>(peso);
            somma[di][0] += static_cast<double>(l.L) * p; somma[di][1] += static_cast<double>(l.a) * p; somma[di][2] += static_cast<double>(l.b) * p; somma[di][3] += p;
        }
        for (std::size_t k = 0; k < c.size(); ++k)
            if (somma[k][3] > 0) c[k] = {static_cast<float>(somma[k][0] / somma[k][3]), static_cast<float>(somma[k][1] / somma[k][3]), static_cast<float>(somma[k][2] / somma[k][3])};
    }
    std::sort(c.begin(), c.end(), [](Lab a, Lab b) { return a.L < b.L; });
    std::ofstream o(file, std::ios::binary);
    if (!o) throw std::runtime_error("non si scrive " + file);
    const auto u16 = [&](int x) { o.put(static_cast<char>(x & 255)); o.put(static_cast<char>((x >> 8) & 255)); };
    o.write("CON1", 4);
    u16(W); u16(H); u16(primo); u16(N);
    for (const auto& k : c) {
        const C3 x = da_oklab(k);
        for (const float y : {x.r, x.g, x.b}) o.put(static_cast<char>(static_cast<unsigned char>(std::lround(std::pow(std::clamp(y, 0.0f, 1.0f), 1 / 2.2f) * 255.0f))));
    }
    u16(static_cast<int>(v.size()));
    for (const auto& r : v) {
        o.put(static_cast<char>(r.nome.size()));
        o << r.nome;
        u16(r.r.x); u16(r.r.y); u16(r.r.w); u16(r.r.h);
        for (int y = 0; y < r.r.h; ++y)
            for (int x = 0; x < r.r.w; ++x) {
                if (!r.pieno.empty() && !r.pieno[static_cast<std::size_t>(y) * static_cast<std::size_t>(r.r.w) + static_cast<std::size_t>(x)]) { o.put(0); continue; }
                Lab l = oklab(r.px[static_cast<std::size_t>(y) * static_cast<std::size_t>(r.r.w) + static_cast<std::size_t>(x)]);
                l.L += (static_cast<float>(cascate::soglia_bayer(r.r.x + x, r.r.y + y)) - 0.5f) * 0.016f;   // un velo di retino, fermo sullo schermo
                float m = 1e9f;
                std::size_t di = 0;
                for (std::size_t k = 0; k < c.size(); ++k) if (const float q = dist(l, c[k]); q < m) m = q, di = k;
                o.put(static_cast<char>(static_cast<unsigned char>(primo + static_cast<int>(di))));
            }
    }
}

}  // namespace m688::rilievo
