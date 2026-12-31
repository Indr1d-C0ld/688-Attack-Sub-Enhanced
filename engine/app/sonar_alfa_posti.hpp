#pragma once
// Le misure del pulto «Okean» dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.3, §3.5 e §6.6): il tubo tondo di
// Enisej sotto la cappa nera, i due strumenti a fondo bianco, il tubo dell'analisi del fascio, i tasti, il tabellone dei
// contatti, il volantino del cursore. Le leggono il generatore dello sfondo (strumenti/consolle_sonar_alfa) e la stazione.
// Il tubo B, la sua immagine e la striscia sono quelli del 688 (sonar_largo_posti.hpp): lo stesso disegno ci sta dentro.
#include <array>

#include "grafica/tela.hpp"
#include "sonar_largo_posti.hpp"

namespace m688::posti_okean {

using posti_sonar::I_CONSOLLE, posti_sonar::B, posti_sonar::TUBO_B, posti_sonar::STRISCIA, posti_sonar::TASTI, posti_sonar::SCATTI, posti_sonar::MARGINE_TASTO;

// l'architrave: la targhetta rossa, le spie tonde col nome accanto, le lampade a cifre
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 92, 16};
inline constexpr int SPIE = 3;
inline constexpr Rettangolo spia(int k) { return {114 + k * 92, 7, 90, 20}; }
inline constexpr int SPIA_R = 5;                            // il centro: x + 9, a meta' altezza
inline constexpr int CIFRA_L = 10;                          // ogni cifra nel suo palloncino di vetro
struct Cifre { int x, quante; };
inline constexpr std::array<Cifre, 5> CIFRE{{{428, 3}, {500, 4}, {600, 3}, {688, 8}, {814, 2}}};
inline constexpr int CIFRE_Y = 6, CIFRE_H = 21;
inline constexpr Rettangolo cifre(int k) { return {CIFRE[static_cast<std::size_t>(k)].x, CIFRE_Y, CIFRE[static_cast<std::size_t>(k)].quante * CIFRA_L, CIFRE_H}; }
inline constexpr float GEMMA_ALLARME_X = 893, GEMMA_LUCH_X = 941, GEMME_Y = 16.5f;

// il tubo tondo: il vetro, i dati, la cappa
inline constexpr int ENISEJ_X = 174, ENISEJ_Y = 197, ENISEJ_R = 144, CAPPA_R = 161;

// la colonna fra i due tubi: due strumenti, tre lampade, il piccolo tabellone dei valori
inline constexpr int STRUMENTO_X = 411, PELENG_Y = 85, LIVELLO_Y = 183, STRUMENTO_R = 38;
inline constexpr std::array<int, 3> LAMPADA_X{366, 411, 456};
inline constexpr int LAMPADA_Y = 253, LAMPADA_R = 6;
inline constexpr Rettangolo VALORI{348, 292, 126, 53};

// i tasti: due file da sei
inline constexpr Rettangolo tasto(int k) { return {14 + (k % 6) * 60, 380 + (k / 6) * 41, 54, 34}; }

// le tre manopole in fila sotto i tasti; il nome a destra
inline constexpr std::array<int, 3> MANOPOLA_X{40, 158, 276};
inline constexpr int MANOPOLA_Y = 487, MANOPOLA_R = 12;
inline constexpr Rettangolo manopola(int k) { return {MANOPOLA_X[static_cast<std::size_t>(k)] - 15, MANOPOLA_Y - 15, 30, 30}; }

inline constexpr Rettangolo TABELLONE{388, 381, 344, 104};
inline constexpr int VOLANTE_X = 806, VOLANTE_Y = 432, VOLANTE_R = 48, GIRI_VOLANTE = 16;
inline constexpr Rettangolo VOLANTE{VOLANTE_X - 58, VOLANTE_Y - 58, 118, 118};
inline constexpr Rettangolo GIORNALE{872, 438, 78, 70};    // il giornale di bordo del sonarista

}  // namespace m688::posti_okean
