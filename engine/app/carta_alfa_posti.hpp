#pragma once
// Le misure della Carta dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.1): il plottatore automatico «Sozh» a destra,
// col carrello sulle rotaie e il pennino sul battello, l'astuccio degli strumenti e i contatori della posizione sotto il
// foglio; a sinistra il tabellone, i tasti, l'ecoscandaglio NEL-5, le manopole. Le leggono il generatore dello sfondo
// (strumenti/consolle_carta_alfa) e la stazione. L'architrave e' quello di Okean (sonar_alfa_posti.hpp).
// La disposizione e' nostra (STIMA): del Sozh vero si sa che tracciava da solo la rotta sulla carta.
#include "carta_larga_posti.hpp"
#include "sonar_alfa_posti.hpp"

namespace m688::posti_sozh {

using posti_carta::I_FOSFORO, posti_carta::I_ROSSO, posti_carta::TASTI, posti_carta::SCATTI, posti_carta::MARGINE_TASTO, posti_carta::ATTREZZI, posti_carta::VASSOIO, posti_carta::STRISCIA;
using posti_okean::TARGA_SISTEMA, posti_okean::SPIE, posti_okean::spia, posti_okean::SPIA_R, posti_okean::CIFRA_L, posti_okean::CIFRE, posti_okean::cifre;

inline constexpr float GEMMA_DERIVA_X = 893, GEMMA_RETE_X = 941, GEMME_Y = 16.5f;

inline constexpr Rettangolo TAVOLO{241, 38, 714, 471}, TARGHETTE{254, 488, 516, 12}, ASTUCCIO{251, 447, 522, 56};
inline constexpr posti_carta::Posti POSTI{
    {254, 50, 688, 392}, {18, 53, 204, 188}, {6, 41, 228, 220}, {6, 264, 228, 130}, {6, 398, 124, 110}, {14, 406, 108, 70}, {80, 481, 40, 21}, {143, 482, 82, 20},
    {254, 368, 462, 550, 606, 708, 770}, 578, 470, {11, 270, 70, 26}, {160, 208}, 421, {{{150, 454, 20, 21}, {198, 454, 20, 21}}}};

// il carrello: due aste tese fra la rotaia di sopra e quella di sotto, il pennino che ci corre in mezzo. I pezzi sono
// disegnati al centro del foglio, il gioco li sposta
inline constexpr int CENTRO_X = POSTI.carta.x + POSTI.carta.w / 2, CENTRO_Y = POSTI.carta.y + POSTI.carta.h / 2;
inline constexpr int ROTAIA_SU = POSTI.carta.y - 8, ROTAIA_GIU = POSTI.carta.y + POSTI.carta.h + 3, ASTA = 8, PENNINO_R = 9;
inline constexpr Rettangolo CARRELLO_SU{CENTRO_X - 17, ROTAIA_SU - 4, 35, 12}, CARRELLO_GIU{CENTRO_X - 13, ROTAIA_GIU - 3, 27, 7};
inline constexpr Rettangolo ASTE{CENTRO_X - ASTA - 1, POSTI.carta.y, 2 * ASTA + 3, POSTI.carta.h}, PENNINO{CENTRO_X - PENNINO_R, CENTRO_Y - PENNINO_R, 2 * PENNINO_R + 1, 2 * PENNINO_R + 1};

// i contatori a tamburo della posizione: sei cifre la latitudine, sette la longitudine; l'ultima e' l'emisfero
inline constexpr Rettangolo CONTATORI{777, 447, 168, 56};
inline constexpr int TAMBURI = 7, TAMBURO_L = 13, TAMBURO_H = 18;
inline constexpr Rettangolo tamburo(int riga, int k) { return {832 + k * TAMBURO_L + (k >= 3 ? 5 : 0) + (k >= 5 ? 4 : 0) + (k >= 6 ? 3 : 0), 453 + riga * 25, TAMBURO_L - 1, TAMBURO_H}; }

}  // namespace m688::posti_sozh
