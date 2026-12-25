#pragma once
// I pezzi che la stazione Sonar disegna in tutte e due le tele (sonar_enhanced.cpp a 640x360, sonar_largo.cpp a 960x540):
// la banda del LOFAR, il normalizzatore, i colori delle righe della libreria, le schede. Solo per quei due file

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

#include "grafica/palette.hpp"
#include "nucleo/analisi_acustica.hpp"

namespace m688::sonar_interni {

inline constexpr double F_MIN_BANDA = 10.0, F_MIN_ALTO = 100.0, F_MAX = 410.0, BIN_HZ = 0.1;   // righe strette come nella banca dati
inline constexpr double C_SUONO = 1500.0;   // m/s, come confronta_rapporti per la velocita' radiale
// gli EGA della stazione che la palette colori:: non nomina: il rosso chiaro dei tracker e del fascio, il blu e il viola
// del colore per rilevamento (chiari e scuri)
inline constexpr std::uint8_t ROSSO_CHIARO = 12, BLU_CHIARO = 9, VIOLA = 13, VIOLA_SCURO = 5;

inline constexpr const char* SCHEDE[] = {"navale", "biologico", "geofisico", "meteo", "umano"};

// Normalizzatore a finestra divisa (split window): a ogni pixel si toglie la media dei pixel da 4 a 24 di distanza
// da una parte e dall'altra, senza il pixel e i vicini; via il continuo a banda larga, restano le righe strette
inline void finestra_divisa(std::vector<float>& px) {
    const int n = static_cast<int>(px.size());
    std::vector<float> somma(px.size());
    float acc = 0.0f;
    for (int x = 0; x < n; ++x) somma[static_cast<std::size_t>(x)] = acc += px[static_cast<std::size_t>(x)];
    const auto tra = [&](int a, int b) {   // somma dei pixel in [a, b], ritagliata alla riga
        a = std::max(a, 0);
        b = std::min(b, n - 1);
        if (a > b) return std::pair<float, int>{0.0f, 0};
        return std::pair<float, int>{somma[static_cast<std::size_t>(b)] - (a ? somma[static_cast<std::size_t>(a - 1)] : 0.0f), b - a + 1};
    };
    std::vector<float> out(px.size());
    for (int x = 0; x < n; ++x) {
        const auto [s1, n1] = tra(x - 24, x - 4);
        const auto [s2, n2] = tra(x + 4, x + 24);
        out[static_cast<std::size_t>(x)] = px[static_cast<std::size_t>(x)] - (n1 + n2 ? (s1 + s2) / static_cast<float>(n1 + n2) : 0.0f);
    }
    px = std::move(out);
}

// Lo spettro sui `w` pixel della finestra [f0, f1]: il massimo dei bin nel pixel (o il bin del centro, se il pixel ne
// copre meno di uno), poi il normalizzatore
inline std::vector<float> pixel_lofar(const Spettro& s, double f0, double f1, int w) {
    std::vector<float> px(static_cast<std::size_t>(w), 0.0f);
    if (s.snr_db.empty()) return px;
    const double n = static_cast<double>(s.snr_db.size());
    const auto bin = [&](double f) { return (f - s.f0_hz) / s.df_hz; };
    for (int x = 0; x < w; ++x) {
        const double fa = f0 + (f1 - f0) * x / w, fb = f0 + (f1 - f0) * (x + 1) / w;
        const double ba = std::clamp(bin(fa), 0.0, n - 1.0), bb = std::clamp(bin(fb), 0.0, n);
        const auto i0 = static_cast<std::size_t>(ba);
        const auto i1 = std::max(i0 + 1, static_cast<std::size_t>(bb));
        float v = 0.0f;
        for (std::size_t i = i0; i < i1 && i < s.snr_db.size(); ++i) v = std::max(v, s.snr_db[i]);
        px[static_cast<std::size_t>(x)] = v;
    }
    finestra_divisa(px);
    return px;
}

inline std::string maiuscolo(std::string s) {
    for (auto& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

// Colore delle righe della libreria sovrapposte, per tipo
inline std::uint8_t colore_riga(TipoRiga t) {
    switch (t) {
        case TipoRiga::rete: return colori::CIANO_CHIARO;
        case TipoRiga::elica: return colori::GIALLO;
        case TipoRiga::biologico: return colori::VERDE_CHIARO;
        case TipoRiga::geofisico: return colori::MARRONE;
        case TipoRiga::industriale: return colori::ROSSO;
        default: return colori::BIANCO;
    }
}

inline std::string tempo_indietro(double s) {
    char b[16];
    const int v = static_cast<int>(std::lround(s));
    std::snprintf(b, sizeof b, "-%02d:%02d", v / 60, v % 60);
    return b;
}

}  // namespace m688::sonar_interni
