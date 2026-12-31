#pragma once
// Un compressore piccolo e veloce per le immagini delle postazioni in rete (docs/33): scrive blocchi nel formato LZ4, che
// l'app legge con poche righe. La differenza fra due immagini vicine e' quasi tutta zeri: 518 KB diventano 2-3.
#include <array>
#include <cstdint>
#include <cstring>
#include <optional>
#include <vector>

namespace m688::lz4 {

// Aggiunge in coda a `u` il blocco che vale gli `n` byte di `d`
inline void comprimi(const std::uint8_t* d, std::size_t n, std::vector<std::uint8_t>& u) {
    constexpr std::size_t MINIMO = 4, CODA = 5, FINE = 12;   // le regole del formato: gli ultimi 5 byte sono letterali
    const auto quattro = [&](std::size_t i) { std::uint32_t v; std::memcpy(&v, d + i, 4); return v; };
    const auto lungo = [&](std::size_t x) { for (; x >= 255; x -= 255) u.push_back(255); u.push_back(static_cast<std::uint8_t>(x)); };
    const auto sequenza = [&](std::size_t da, std::size_t letterali, std::size_t indietro, std::size_t uguali) {
        const std::size_t m = indietro ? uguali - MINIMO : 0;
        u.push_back(static_cast<std::uint8_t>((letterali < 15 ? letterali : 15) << 4 | (m < 15 ? m : 15)));
        if (letterali >= 15) lungo(letterali - 15);
        u.insert(u.end(), d + da, d + da + letterali);
        if (!indietro) return;
        u.push_back(static_cast<std::uint8_t>(indietro));
        u.push_back(static_cast<std::uint8_t>(indietro >> 8));
        if (m >= 15) lungo(m - 15);
    };
    std::array<std::uint32_t, 1 << 13> posti{};   // posizione + 1 dell'ultima quaterna con quell'impronta
    std::size_t inizio = 0, i = 0;
    while (n > FINE && i < n - FINE) {
        std::uint32_t& p = posti[(quattro(i) * 2654435761u) >> 19];
        const std::size_t prima = p;
        p = static_cast<std::uint32_t>(i + 1);
        if (!prima || i - (prima - 1) > 65535 || quattro(prima - 1) != quattro(i)) { ++i; continue; }
        const std::size_t indietro = i - (prima - 1);
        std::size_t k = i + MINIMO;
        while (k < n - CODA && d[k] == d[k - indietro]) ++k;
        sequenza(inizio, i - inizio, indietro, k - i);
        inizio = i = k;
    }
    sequenza(inizio, n - inizio, 0, 0);
}

// Il contrario, controllato: niente se il blocco non vale esattamente `n` byte (le prove; l'app ha il suo in Kotlin)
inline std::optional<std::vector<std::uint8_t>> espandi(const std::uint8_t* d, std::size_t quanti, std::size_t n) {
    std::vector<std::uint8_t> u;
    u.reserve(n);
    std::size_t i = 0;
    const auto lungo = [&](std::size_t x) -> std::optional<std::size_t> {
        if (x < 15) return x;
        for (;;) {
            if (i >= quanti) return std::nullopt;
            const std::uint8_t b = d[i++];
            x += b;
            if (b != 255) return x;
        }
    };
    while (i < quanti) {
        const std::uint8_t t = d[i++];
        const auto l = lungo(t >> 4);
        if (!l || *l > quanti - i || *l > n - u.size()) return std::nullopt;
        u.insert(u.end(), d + i, d + i + *l);
        i += *l;
        if (i == quanti) break;
        if (quanti - i < 2) return std::nullopt;
        const std::size_t indietro = d[i] | static_cast<std::size_t>(d[i + 1]) << 8;
        i += 2;
        const auto m = lungo(t & 15);
        if (!m || !indietro || indietro > u.size() || *m + 4 > n - u.size()) return std::nullopt;
        for (std::size_t k = 0; k < *m + 4; ++k) u.push_back(u[u.size() - indietro]);
    }
    if (u.size() != n) return std::nullopt;
    return u;
}

}  // namespace m688::lz4
