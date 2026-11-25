#include "importatore/formati.hpp"

#include "nucleo/inflate.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace m688::importatore {

namespace {

std::uint16_t u16(std::span<const std::uint8_t> d, std::size_t p) {
    if (p + 2 > d.size()) throw std::runtime_error("dati troncati");
    return static_cast<std::uint16_t>(d[p] | (d[p + 1] << 8));
}
std::uint32_t u32(std::span<const std::uint8_t> d, std::size_t p) {
    return u16(d, p) | (std::uint32_t{u16(d, p + 2)} << 16);
}

}  // namespace

std::map<std::string, Byte> leggi_mlb(std::span<const std::uint8_t> d) {
    std::map<std::string, Byte> voci;
    const int n = u16(d, 0);
    std::size_t p = 4;
    for (int i = 0; i < n; ++i, p += 21) {
        const std::uint32_t off = u32(d, p), lun = u32(d, p + 4);
        if (p + 21 > d.size() || off > d.size() || lun > d.size() - off) throw std::runtime_error("MLB: voce fuori dal file");
        std::string nome;
        for (std::size_t k = p + 8; k < p + 21 && d[k] != 0; ++k) nome += static_cast<char>(d[k]);
        std::transform(nome.begin(), nome.end(), nome.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        voci[nome] = Byte(d.begin() + off, d.begin() + off + lun);
    }
    return voci;
}

Byte decomprimi_lzw(std::span<const std::uint8_t> d) {
    int conta = u16(d, 0);
    std::size_t pos = 4 * 8;
    auto leggi = [&](int larghezza) {
        int v = 0;
        for (int i = 0; i < larghezza; ++i) {
            const std::size_t b = pos + static_cast<std::size_t>(i);
            if ((b >> 3) >= d.size()) throw std::runtime_error("LZW: flusso troncato");
            v |= ((d[b >> 3] >> (b & 7)) & 1) << i;
        }
        pos += static_cast<std::size_t>(larghezza);
        return v;
    };
    std::vector<int> prefisso(0x1000, -1);
    std::vector<std::uint8_t> suffisso(0x1000, 0);
    for (int i = 0; i < 256; ++i) suffisso[static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(i);
    int prossimo = 0x100, larghezza = 8, limite = 0x100;
    auto azzera = [&] { std::fill(prefisso.begin(), prefisso.end(), -1); prossimo = 0x100; larghezza = 8; limite = 0x100; };
    Byte s;
    auto espandi = [&](int codice) {
        s.clear();
        for (;;) {
            if (codice < 0 || codice >= 0x1000) throw std::runtime_error("LZW: codice non valido");
            s.push_back(suffisso[static_cast<std::size_t>(codice)]);
            const int p = codice >= 256 ? prefisso[static_cast<std::size_t>(codice)] : -1;
            if (p < 0) break;
            codice = p;
        }
        std::reverse(s.begin(), s.end());
    };
    Byte out;
    int vecchio = leggi(larghezza);
    espandi(vecchio);
    out.insert(out.end(), s.begin(), s.end());
    std::uint8_t car = s.empty() ? 0 : s[0];
    --conta;
    while (conta > 0) {
        if (prossimo == 0x1000) azzera();
        if (prossimo >= limite) ++larghezza, limite <<= 1;
        const int codice = leggi(larghezza);
        if (codice != prossimo) {
            espandi(codice);
            out.insert(out.end(), s.begin(), s.end());
            const std::uint8_t nuovo = s[0];
            if (prossimo < 0x1000) {
                prefisso[static_cast<std::size_t>(prossimo)] = vecchio;
                suffisso[static_cast<std::size_t>(prossimo)] = nuovo;
                ++prossimo;
            }
            car = nuovo;
        } else {
            if (prossimo < 0x1000) {
                prefisso[static_cast<std::size_t>(prossimo)] = vecchio;
                suffisso[static_cast<std::size_t>(prossimo)] = car;
                ++prossimo;
            }
            espandi(codice);
            out.insert(out.end(), s.begin(), s.end());
            car = s[0];
        }
        vecchio = codice;
        --conta;
    }
    return out;
}

ImmagineEnc decodifica_enc(std::span<const std::uint8_t> d) {
    ImmagineEnc im;
    im.larghezza = u16(d, 0);
    im.altezza = u16(d, 2) + 1;
    if (im.larghezza > 2000 || im.altezza > 2000) throw std::runtime_error("ENC: dimensioni impossibili");
    const std::size_t per_riga = static_cast<std::size_t>(im.larghezza + 1) / 2, serve = per_riga * static_cast<std::size_t>(im.altezza);
    Byte grezzi;
    std::size_t p = 4;
    while (p < d.size() && grezzi.size() < serve) {
        const std::uint8_t c = d[p++];
        if (c & 0x80) {
            if (p >= d.size()) throw std::runtime_error("ENC: dati troncati");
            grezzi.insert(grezzi.end(), static_cast<std::size_t>((c & 0x7f) + 3), d[p++]);
        } else {
            const std::size_t n = static_cast<std::size_t>(c) + 1;
            if (p + n > d.size()) throw std::runtime_error("ENC: dati troncati");
            grezzi.insert(grezzi.end(), d.begin() + p, d.begin() + p + n);
            p += n;
        }
    }
    if (grezzi.size() < serve) throw std::runtime_error("ENC: immagine incompleta");
    im.pixel.resize(static_cast<std::size_t>(im.larghezza) * static_cast<std::size_t>(im.altezza));
    for (int y = 0; y < im.altezza; ++y) {
        const int riga_alto = im.altezza - 1 - y;   // nel file dal basso
        for (int x = 0; x < im.larghezza; ++x) {
            const std::uint8_t b = grezzi[static_cast<std::size_t>(y) * per_riga + static_cast<std::size_t>(x / 2)];
            im.pixel[static_cast<std::size_t>(riga_alto) * static_cast<std::size_t>(im.larghezza) + static_cast<std::size_t>(x)] =
                (x % 2 == 0) ? (b >> 4) : (b & 15);
        }
    }
    return im;
}

Byte immagine_exe(std::span<const std::uint8_t> d) {
    if (d.size() < 0x1c || d[0] != 'M' || d[1] != 'Z') throw std::runtime_error("EXE: non e' un MZ");
    const std::size_t intestazione = std::size_t{u16(d, 8)} * 16;
    if (intestazione > d.size()) throw std::runtime_error("EXE: intestazione oltre il file");
    const std::span<const std::uint8_t> img = d.subspan(intestazione);
    const std::size_t xh = std::size_t{u16(d, 0x16)} * 16;   // CS iniziale: lo stub di EXEPACK
    const bool rb16 = xh + 16 <= img.size() && img[xh + 14] == 'R' && img[xh + 15] == 'B';
    const bool rb18 = xh + 18 <= img.size() && img[xh + 16] == 'R' && img[xh + 17] == 'B';
    if (!rb16 && !rb18) return Byte(img.begin(), img.end());   // non compresso
    const std::size_t lunghezza = std::size_t{u16(img, xh + 12)} * 16;   // dest_len in paragrafi
    const std::span<const std::uint8_t> comp = img.first(xh);
    Byte dst(lunghezza, 0);
    if (comp.size() > dst.size()) throw std::runtime_error("EXEPACK: immagine piu' corta dei dati compressi");
    std::copy(comp.begin(), comp.end(), dst.begin());
    std::size_t si = comp.size();
    while (si > 0 && comp[si - 1] == 0xff) --si;
    std::size_t di = dst.size();
    for (;;) {
        if (si < 3) throw std::runtime_error("EXEPACK: comandi troncati");
        const std::uint8_t cmd = comp[si - 1];
        const std::size_t n = comp[si - 3] | (comp[si - 2] << 8);
        si -= 3;
        if ((cmd & 0xfe) == 0xb0) {
            if (si < 1 || di < n) throw std::runtime_error("EXEPACK: riempimento fuori dall'immagine");
            const std::uint8_t b = comp[--si];
            std::fill(dst.begin() + static_cast<std::ptrdiff_t>(di - n), dst.begin() + static_cast<std::ptrdiff_t>(di), b);
            di -= n;
        } else if ((cmd & 0xfe) == 0xb2) {
            if (si < n || di < n) throw std::runtime_error("EXEPACK: copia fuori dall'immagine");
            std::copy(comp.begin() + static_cast<std::ptrdiff_t>(si - n), comp.begin() + static_cast<std::ptrdiff_t>(si),
                      dst.begin() + static_cast<std::ptrdiff_t>(di - n));
            si -= n; di -= n;
        } else {
            throw std::runtime_error("EXEPACK: comando sconosciuto");
        }
        if (cmd & 1) break;
    }
    std::copy(comp.begin(), comp.begin() + static_cast<std::ptrdiff_t>(si), dst.begin());   // la testa non compressa
    return dst;
}

std::map<std::string, Byte> leggi_zip(std::span<const std::uint8_t> d) {
    // la fine della directory centrale: firma 06054b50 negli ultimi 64 KiB + 22 byte
    if (d.size() < 22) throw std::runtime_error("zip: file troppo corto");
    std::size_t fine = std::string::npos;
    for (std::size_t p = d.size() - 22 + 1; p-- > 0 && d.size() - p <= 22 + 65535;)
        if (u32(d, p) == 0x06054b50u) { fine = p; break; }
    if (fine == std::string::npos) throw std::runtime_error("zip: directory centrale non trovata");
    const int voci = u16(d, fine + 10);
    std::size_t p = u32(d, fine + 16);
    std::map<std::string, Byte> out;
    for (int i = 0; i < voci; ++i) {
        if (u32(d, p) != 0x02014b50u) throw std::runtime_error("zip: voce della directory non valida");
        const int metodo = u16(d, p + 10);
        const std::uint32_t compressi = u32(d, p + 20), interi = u32(d, p + 24);
        const std::size_t ln = u16(d, p + 28), le = u16(d, p + 30), lc = u16(d, p + 32);
        const std::size_t locale = u32(d, p + 42);
        if (p + 46 + ln > d.size()) throw std::runtime_error("zip: nome troncato");
        std::string nome(reinterpret_cast<const char*>(d.data() + p + 46), ln);
        p += 46 + ln + le + lc;
        if (nome.empty() || nome.back() == '/') continue;   // cartelle
        if (u32(d, locale) != 0x04034b50u) throw std::runtime_error("zip: intestazione locale non valida");
        const std::size_t dati = locale + 30 + u16(d, locale + 26) + u16(d, locale + 28);
        if (dati > d.size() || compressi > d.size() - dati) throw std::runtime_error("zip: dati oltre il file");
        if (metodo == 0) {
            if (compressi != interi) throw std::runtime_error("zip: voce memorizzata di lunghezza incoerente");
            out[nome] = Byte(d.begin() + static_cast<std::ptrdiff_t>(dati), d.begin() + static_cast<std::ptrdiff_t>(dati + compressi));
        } else if (metodo == 8) {
            out[nome] = interno::inflate(d.data() + dati, compressi, interi);
        } else {
            throw std::runtime_error("zip: metodo di compressione non supportato (" + nome + ")");
        }
    }
    return out;
}

}  // namespace m688::importatore
