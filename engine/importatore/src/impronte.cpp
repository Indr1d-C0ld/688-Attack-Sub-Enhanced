#include "importatore/impronte.hpp"

#include <array>
#include <vector>

namespace m688::importatore {

namespace {

constexpr std::uint32_t ruota(std::uint32_t x, int n) { return (x << n) | (x >> (32 - n)); }
constexpr std::uint32_t ruota_d(std::uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

// Il messaggio con il riempimento: 0x80, zeri, lunghezza in bit a 64 bit big endian (blocchi da 64 byte)
std::vector<std::uint8_t> riempito(std::span<const std::uint8_t> d) {
    std::vector<std::uint8_t> m(d.begin(), d.end());
    const std::uint64_t bit = static_cast<std::uint64_t>(d.size()) * 8;
    m.push_back(0x80);
    while (m.size() % 64 != 56) m.push_back(0);
    for (int i = 7; i >= 0; --i) m.push_back(static_cast<std::uint8_t>(bit >> (8 * i)));
    return m;
}

std::uint32_t parola(const std::uint8_t* p) {
    return (std::uint32_t{p[0]} << 24) | (std::uint32_t{p[1]} << 16) | (std::uint32_t{p[2]} << 8) | p[3];
}

template <std::size_t N>
std::string esadecimale(const std::array<std::uint32_t, N>& h) {
    static constexpr char cifre[] = "0123456789abcdef";
    std::string s;
    for (std::uint32_t x : h)
        for (int i = 28; i >= 0; i -= 4) s += cifre[(x >> i) & 15];
    return s;
}

}  // namespace

std::string sha1_esadecimale(std::span<const std::uint8_t> d) {
    std::array<std::uint32_t, 5> h{0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u};
    const auto m = riempito(d);
    for (std::size_t b = 0; b < m.size(); b += 64) {
        std::array<std::uint32_t, 80> w{};
        for (int i = 0; i < 16; ++i) w[i] = parola(&m[b + 4 * i]);
        for (int i = 16; i < 80; ++i) w[i] = ruota(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        auto [a, bb, c, dd, e] = h;
        for (int i = 0; i < 80; ++i) {
            std::uint32_t f, k;
            if (i < 20) f = (bb & c) | (~bb & dd), k = 0x5A827999u;
            else if (i < 40) f = bb ^ c ^ dd, k = 0x6ED9EBA1u;
            else if (i < 60) f = (bb & c) | (bb & dd) | (c & dd), k = 0x8F1BBCDCu;
            else f = bb ^ c ^ dd, k = 0xCA62C1D6u;
            const std::uint32_t t = ruota(a, 5) + f + e + k + w[i];
            e = dd; dd = c; c = ruota(bb, 30); bb = a; a = t;
        }
        h[0] += a; h[1] += bb; h[2] += c; h[3] += dd; h[4] += e;
    }
    return esadecimale(h);
}

std::string sha256_esadecimale(std::span<const std::uint8_t> d) {
    static constexpr std::array<std::uint32_t, 64> K{
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98,
        0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
        0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8,
        0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
        0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819,
        0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
        0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7,
        0xc67178f2};
    std::array<std::uint32_t, 8> h{0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                                   0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    const auto m = riempito(d);
    for (std::size_t b = 0; b < m.size(); b += 64) {
        std::array<std::uint32_t, 64> w{};
        for (int i = 0; i < 16; ++i) w[i] = parola(&m[b + 4 * i]);
        for (int i = 16; i < 64; ++i) {
            const std::uint32_t s0 = ruota_d(w[i - 15], 7) ^ ruota_d(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const std::uint32_t s1 = ruota_d(w[i - 2], 17) ^ ruota_d(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        auto v = h;
        for (int i = 0; i < 64; ++i) {
            const std::uint32_t S1 = ruota_d(v[4], 6) ^ ruota_d(v[4], 11) ^ ruota_d(v[4], 25);
            const std::uint32_t ch = (v[4] & v[5]) ^ (~v[4] & v[6]);
            const std::uint32_t t1 = v[7] + S1 + ch + K[i] + w[i];
            const std::uint32_t S0 = ruota_d(v[0], 2) ^ ruota_d(v[0], 13) ^ ruota_d(v[0], 22);
            const std::uint32_t maj = (v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]);
            const std::uint32_t t2 = S0 + maj;
            v[7] = v[6]; v[6] = v[5]; v[5] = v[4]; v[4] = v[3] + t1;
            v[3] = v[2]; v[2] = v[1]; v[1] = v[0]; v[0] = t1 + t2;
        }
        for (int i = 0; i < 8; ++i) h[i] += v[i];
    }
    return esadecimale(h);
}

}  // namespace m688::importatore
