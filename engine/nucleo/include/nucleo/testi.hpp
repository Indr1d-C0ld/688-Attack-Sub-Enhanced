#pragma once
// Testi tradotti in formato TSV (codice, TAB, testo): messaggi di bordo (data/motore/testi/).

#include <map>
#include <string>

namespace m688 {

// In inglese (nucleo/lingua.hpp) sopra ogni testo va quello del file accanto `<nome>_en.tsv`, se c'e', messo in forma con
// forma_1989 (i messaggi del 1989 vi stanno come in GAME.EXE); dove l'inglese manca resta l'italiano
std::map<int, std::string> carica_testi(const std::string& percorso);   // lancia std::runtime_error

// Un messaggio del 1989 com'e' in GAME.EXE («torpedo launched captain») nella forma della barra del remake: maiuscola
// in testa, l'allocuzione finale («captain», «sir») come segnaposto {COMANDANTE} dopo la virgola, il punto finale se
// manca, i refusi dell'originale corretti. Un testo gia' in forma (i messaggi del motore) resta com'e'
std::string forma_1989(const std::string& testo);

// Sostituisce {COMANDANTE} con la forma di cortesia del lato (USA: "Comandante"; URSS: "Compagno comandante"; in
// inglese "Captain" e "Comrade Captain").
std::string componi_messaggio(const std::string& testo, bool lato_sovietico);

}  // namespace m688
