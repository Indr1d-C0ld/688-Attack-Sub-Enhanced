#pragma once
// I formati dei file di 688 Attack Sub (1989) che servono all'importatore, portati da tools/re (mlb.py, lzw.py,
// assets.py, unexepack.py), e lo zip della copia del giocatore. Ogni funzione lancia std::runtime_error su dati che
// non tornano: l'importatore scarta il file che ne dipende.

#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <vector>

namespace m688::importatore {

using Byte = std::vector<std::uint8_t>;

// Archivio .MLB: u16 numero, u16 ?, poi per voce u32 offset, u32 lunghezza, nome 8.3 di 13 byte. Nomi in maiuscolo
std::map<std::string, Byte> leggi_mlb(std::span<const std::uint8_t> d);

// LZW di GAME.EXE (segmento 2283h): u16 numero di codici, u16 lunghezza attesa, flusso di bit LSB-first, codici da 8
// a 12 bit, dizionario azzerato a 1000h. Restituisce tutto cio' che esce (come lzw.py, anche oltre la lunghezza)
Byte decomprimi_lzw(std::span<const std::uint8_t> d);

// Immagine .ENC: u16 larghezza, u16 altezza-1, RLE (ctrl & 80h: byte ripetuto (ctrl & 7Fh) + 3 volte, se no ctrl + 1
// letterali), due pixel per byte (nibble alto a sinistra). Le righe sono nel file dal basso: qui escono dall'alto
struct ImmagineEnc {
    int larghezza = 0, altezza = 0;
    Byte pixel;   // indici 0..15, riga per riga dall'alto
};
ImmagineEnc decodifica_enc(std::span<const std::uint8_t> d);

// Immagine caricata di un EXE MZ: dopo l'intestazione; se compresso con Microsoft EXEPACK, decompressa (come
// unexepack.py, senza ricostruire l'intestazione: serve solo l'immagine)
Byte immagine_exe(std::span<const std::uint8_t> d);

// Zip (PKWARE APPNOTE): voci memorizzate (metodo 0) o compresse con DEFLATE (8). Chiave: il percorso nell'archivio
std::map<std::string, Byte> leggi_zip(std::span<const std::uint8_t> d);

}  // namespace m688::importatore
