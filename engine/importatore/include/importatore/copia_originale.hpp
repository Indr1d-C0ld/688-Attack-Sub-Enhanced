#pragma once
// La copia del gioco originale del giocatore: una cartella (anche con dentro la cartella del gioco) o lo zip. Se ne
// leggono, in sola lettura, i sei file che servono all'importatore (docs/30_importatore_originale.md §1).

#include "importatore/formati.hpp"

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace m688::importatore {

// I file del 1989 che l'importatore legge (nomi DOS, in maiuscolo)
inline const std::vector<std::string>& file_necessari() {
    static const std::vector<std::string> f{"GAME.EXE", "CALLS.EXE", "TITLE.PAK", "TITLE.PAL", "DISK1.MLB", "DISK2.MLB"};
    return f;
}

struct CopiaOriginale {
    std::filesystem::path origine;          // la cartella del gioco, o lo zip
    std::string dentro_zip;                 // la cartella nello zip ("688 attack sub/"), vuota se non e' uno zip
    std::map<std::string, Byte> file;       // nome DOS in maiuscolo -> contenuto (solo i necessari trovati)
    std::vector<std::string> mancanti;      // necessari non trovati

    bool ha(const std::string& nome) const { return file.count(nome) != 0; }
    const Byte& operator[](const std::string& nome) const;   // std::runtime_error se manca
};

// Apre la copia in `percorso`: una cartella che contiene GAME.EXE (o una sua sottocartella fino a 3 livelli), oppure
// uno zip che lo contiene. Nomi senza distinzione fra maiuscole e minuscole. Vuoto se GAME.EXE non c'e'
std::optional<CopiaOriginale> apri_copia(const std::filesystem::path& percorso);

// Cerca copie del gioco (GAME.EXE con DISK1.MLB accanto) sotto le cartelle date (fino a `profondita` livelli; anche gli zip con «688» nel nome).
// Restituisce i percorsi da passare ad apri_copia, senza doppioni
std::vector<std::filesystem::path> cerca_copie(const std::vector<std::filesystem::path>& radici, int profondita = 3);

// Le cartelle dove cercare da sole: la casa, ~/Games, ~/dosbox, ~/.dosbox, ~/Scaricati, ~/Downloads, /media, /run/media
std::vector<std::filesystem::path> radici_di_ricerca();

}  // namespace m688::importatore
