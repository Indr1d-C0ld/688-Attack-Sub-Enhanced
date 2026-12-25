#pragma once
// Le misure della postazione Sonar del 688 a 960x540 (roadmap 40): dove stanno schermi, tasti, spie, display e manopole.
// Le leggono il generatore dello sfondo (strumenti/consolle_sonar_688) e la stazione (sonar_largo): un posto solo, cosi' il
// disegno e i clic cadono sempre sullo stesso pezzo.
#include <array>

#include "grafica/tela.hpp"

namespace m688::posti_sonar {

inline constexpr int LARGO = 960, ALTO = 540;

// i colori: 0-15 gli EGA di sempre (ritoccati), poi le rampe degli schermi, dal 118 la consolle
inline constexpr int I_CASCATA = 16, N_CASCATA = 64;
inline constexpr int I_FOSFORO = 80, N_FOSFORO = 12;
inline constexpr int I_AMBRA = 92, N_AMBRA = 10;
inline constexpr int I_VERDE = 102, N_VERDE = 8;
inline constexpr int I_ROSSO = 110, N_ROSSO = 8;
inline constexpr int I_CONSOLLE = 118;

// i due tubi (l'immagine sul vetro), il plasma dei contatti, la striscia dei messaggi
inline constexpr Rettangolo TUBO_A{8, 40, 464, 312}, TUBO_B{488, 40, 464, 312};
inline constexpr Rettangolo A{30, 62, 420, 268}, B{510, 62, 420, 268}, PLASMA{308, 381, 344, 104};
inline constexpr Rettangolo STRISCIA{14, 516, 932, 16};

// l'architrave: le spie dei sensori, i display a sette segmenti (l'incasso; la scritta finisce 5 pixel prima)
inline constexpr int SPIE = 4;
inline constexpr Rettangolo spia(int k) { return {134 + k * 58, 7, 52, 19}; }
inline constexpr std::array<Rettangolo, 5> DISPLAY{{{402, 7, 34, 19}, {473, 7, 42, 19}, {570, 7, 34, 19}, {663, 7, 76, 19}, {794, 7, 18, 19}}};
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 104, 15}, TARGA_ALLARME{840, 9, 48, 15};
inline constexpr float GEMMA_ALLARME_X = 902, GEMMA_ACCESO_X = 922, GEMME_Y = 16.5f;

// i tasti a funzione variabile: quattro per fila, tre file
inline constexpr int TASTI = 12;
inline constexpr Rettangolo tasto(int k) { return {16 + (k % 4) * 67, 381 + (k / 4) * 41, 60, 34}; }
inline constexpr int MARGINE_TASTO = 3;   // il pezzo attorno al cappuccio che cambia con la luce

// la sfera e le manopole: 0 guadagno, 1 fascio, 2 cuffia; la corsa va da -140 a +140 gradi in 29 scatti
inline constexpr int SFERA_X = 732, SFERA_Y = 432, SFERA_R = 31, GIRI_SFERA = 8;
inline constexpr std::array<int, 3> MANOPOLA_X{828, 880, 931};
inline constexpr int MANOPOLA_Y = 396, MANOPOLA_R = 14, SCATTI = 29;
inline constexpr Rettangolo manopola(int k) { return {MANOPOLA_X[static_cast<std::size_t>(k)] - 17, MANOPOLA_Y - 17, 34, 34}; }
inline constexpr Rettangolo SFERA{SFERA_X - 33, SFERA_Y - 33, 66, 66};
inline constexpr Rettangolo BLOCCO{803, 434, 78, 74};   // il blocco del sonarista
inline constexpr Rettangolo NASTRO{682, 374, 98, 13};

}  // namespace m688::posti_sonar
