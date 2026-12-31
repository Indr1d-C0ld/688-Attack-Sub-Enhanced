#pragma once
// Le misure del Periscopio dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.5 e §6.3, 20 §4.1): la testa del «Signal» a
// sinistra, con le sue due maniglie; a destra il monitor della TV-1, che mostra la telecamera della vela mentre si guarda
// nell'oculare, l'orologio dell'esposizione, il tabellone, i polari, il telemetro a reticolo, i tasti. Le leggono il
// generatore dello sfondo (strumenti/consolle_periscopio_alfa) e la stazione. La disposizione e' nostra (STIMA).
#include "periscopio_largo_posti.hpp"
#include "sonar_alfa_posti.hpp"

namespace m688::posti_signal {

using namespace posti_periscopio;
using posti_okean::CIFRA_L, posti_okean::SPIA_R;
using posti_okean::TARGA_SISTEMA;

// Otto grigi per la TV-1 soltanto: la vista puo' essere verde dell'intensificatore, il monitor resta in bianco e nero
inline constexpr int N_CONSOLLE_ALFA = 61, N_GRIGI_TV = 8;
inline constexpr std::array<std::uint8_t, N_GRIGI_TV> GRIGI_TV{94, 95, 248, 249, 250, 251, 252, 253};
static_assert(COLORI_CONSOLLE[N_CONSOLLE_ALFA - 1] == 93 && COLORI_CONSOLLE[N_CONSOLLE_ALFA] == GRIGI_TV[0]);

// l'architrave: il periscopio, la TV-1, l'ESM; le lampade a cifre; l'avaria e la corrente
inline constexpr Rettangolo spia(int k) { return {k == 0 ? 114 : k == 1 ? 206 : 264, 7, k == 0 ? 90 : k == 1 ? 56 : 48, 20}; }
struct Cifre { int x, quante; };
inline constexpr std::array<Cifre, MOSTRE> CIFRE{{{346, 3}, {411, 4}, {502, 3}, {566, 1}, {643, 3}, {714, 8}, {844, 2}}};
inline constexpr Rettangolo cifre(int k) { return {CIFRE[static_cast<std::size_t>(k)].x, 6, CIFRE[static_cast<std::size_t>(k)].quante * CIFRA_L, 21}; }
inline constexpr float GEMMA_AVARIA_X = 921, GEMMA_RETE_X = 942;

inline constexpr int VIA = -112;                                // quanto la testa sta piu' a sinistra di quella del 688
inline constexpr Rettangolo sposta(Rettangolo r) { return {r.x + VIA, r.y, r.w, r.h}; }

// a sinistra della testa: gli strumenti a nastro, l'elevazione, la mira
inline constexpr Rettangolo PIASTRA_STRUMENTI{6, 40, 111, 150}, PIASTRA_ELEVAZIONE{6, 194, 111, 158}, PIASTRA_MIRINO{6, 396, 111, 112};
inline constexpr int CIFRA_GRANDE = 20;                         // le cinque lampade grandi del rilevamento
inline constexpr Rettangolo CIFRE_RILEVAMENTO{11, 413, 100, 34}, CIFRE_RELATIVO{13, 471, 40, 21}, CIFRE_CAMPO{87, 471, 20, 21};

// a destra: l'orologio, il monitor, i polari, il telemetro
inline constexpr Rettangolo PIASTRA_OROLOGIO{620, 40, 108, 150};
inline constexpr int OROLOGIO_X = 674, OROLOGIO_Y = 100, OROLOGIO_R = 38;
inline constexpr Rettangolo guardata(int k) { return k < 3 ? Rettangolo{687 + k * 12, 160, 9, 7} : Rettangolo{711, 175, 9, 7}; }
inline constexpr Rettangolo MOBILE_TV1{620, 194, 196, 158}, TV1{634, 206, 168, 126};
inline constexpr Rettangolo PIASTRA_POLARI{820, 194, 134, 158};
inline constexpr Rettangolo PIASTRA_TELEMETRO{618, 396, 110, 112};
inline constexpr int FONTE_X = 622, FONTE_Y = 463;

inline constexpr Posti POSTI{
    OCCHIO_X + VIA, sposta(TESTA), sposta(VISTA_TV), sposta(NASTRO), sposta(TARGA_NOME), LAMPADA_X + VIA,
    {MANOPOLA_X[0] + VIA, MANOPOLA_X[1] + VIA}, {SCRITTA_MANOPOLA[0] + VIA, SCRITTA_MANOPOLA[1] + VIA}, {sposta(MANIGLIA[0]), sposta(MANIGLIA[1])},
    {37, 213, 50, 21}, {736, 364, 30, 21}, {732, 40, 222, 150}, {743, 51, 200, 120}, 887, 273, 58, {{{28, 54, 17, 104}, {78, 54, 17, 104}}},
    22, 322, 80, -17, 63, 645, 428, 17, 0, {{{703, 412, 20, 21}, {673, 446, 50, 21}, {673, 480, 50, 21}}}, {{{820, 361, 72, 26}, {900, 361, 22, 26}, {930, 361, 22, 26}}}, {742, 38, 210, 340}};

}  // namespace m688::posti_signal
