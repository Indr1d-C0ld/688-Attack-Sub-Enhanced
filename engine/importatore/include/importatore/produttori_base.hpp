#pragma once
// I passi della tappa A dell'importatore (src/produttori_base.cpp): ognuno rifa' alcuni file di data/motore dalla copia
// del 1989. Lanciano std::runtime_error se un file d'origine manca o non torna.

#include "importatore/importatore.hpp"

namespace m688::importatore {

Byte immagine_game_exe(const CopiaOriginale& c);                     // l'immagine di GAME.EXE decompressa (EXEPACK)
const std::vector<std::string>& campioni_classici();                 // EXP1, PROP2, ... (DISK2.MLB)

Prodotti produci_palette(const CopiaOriginale& c, const Ricette& r);   // palette/giorno.pal, notte.pal
Prodotti produci_titolo(const CopiaOriginale& c, const Ricette& r);    // immagini/TITLE.img, .pal
Prodotti produci_main(const CopiaOriginale& c, const Ricette& r);      // immagini/MAIN.img, .pal
Prodotti produci_font(const CopiaOriginale& c, const Ricette& r);      // font/originale.fnt
Prodotti produci_campioni(const CopiaOriginale& c, const Ricette& r);  // suoni_classici/*.t
Prodotti produci_messaggi(const CopiaOriginale& c, const Ricette& r);  // testi/messaggi_bordo.tsv
Prodotti produci_classico_en(const CopiaOriginale& c, const Ricette& r);  // lingua/en/classico.tsv (dai .CLS)

}  // namespace m688::importatore
