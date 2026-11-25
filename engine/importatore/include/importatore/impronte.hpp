#pragma once
// Impronte SHA-1 e SHA-256 (FIPS 180-4) per l'importatore dei file originali (docs/30_importatore_originale.md): lo
// SHA-256 riconosce la versione del gioco e controlla ogni file prodotto; i primi 10 caratteri dello SHA-1 legano le
// traduzioni al testo inglese della copia del giocatore (lo stesso id di tools/re/lza_testi.py).

#include <cstdint>
#include <span>
#include <string>
#include <string_view>

namespace m688::importatore {

std::string sha1_esadecimale(std::span<const std::uint8_t> d);
std::string sha256_esadecimale(std::span<const std::uint8_t> d);

inline std::string sha1_esadecimale(std::string_view s) {
    return sha1_esadecimale(std::span(reinterpret_cast<const std::uint8_t*>(s.data()), s.size()));
}
inline std::string sha256_esadecimale(std::string_view s) {
    return sha256_esadecimale(std::span(reinterpret_cast<const std::uint8_t*>(s.data()), s.size()));
}

// L'id di un testo: i primi 10 caratteri esadecimali dello SHA-1 dei suoi byte
inline std::string impronta_testo(std::string_view s) { return sha1_esadecimale(s).substr(0, 10); }

}  // namespace m688::importatore
