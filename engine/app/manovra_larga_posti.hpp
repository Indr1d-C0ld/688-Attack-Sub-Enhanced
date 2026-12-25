#pragma once
// Le misure della postazione Manovra del 688 a 960x540 (roadmap 40): a sinistra il Ballast Control Panel (il soffiaggio
// d'emergenza, il sinottico delle casse, le aperture dello scafo, gli avvisi), al centro il pannello di governo coi
// quadranti e le due colonne a cloche, a destra lo schermo e il telegrafo di macchina. Le leggono il generatore dello
// sfondo (strumenti/consolle_manovra_688) e la stazione (manovra_larga): un posto solo, cosi' disegno e clic cadono sullo
// stesso pezzo. Le fonti dei pezzi: docs/ricerca/19_consolle_688_alfa.md §2.2 e §6.2.
#include <array>
#include <cstdint>

#include "grafica/tela.hpp"

namespace m688::posti_manovra {

inline constexpr int LARGO = 960, ALTO = 540;

// I colori: 0-15 gli EGA, 16-39 gli schermi, il resto della consolle (qui non si guarda fuori)
inline constexpr int I_FOSFORO = 16, N_FOSFORO = 12, I_ROSSO = 28, N_ROSSO = 8;
inline constexpr int I_CONSOLLE = 36, N_CONSOLLE = 256 - I_CONSOLLE;

// l'architrave: tre spie, i display a sette segmenti, la lampada
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 106, 15};
inline constexpr int SPIE = 3;   // il pilota automatico, la quota periscopica, la cavitazione
inline constexpr Rettangolo spia(int k) { return {126 + k * 58, 7, 52, 19}; }
enum Mostra { PRUA, NODI, QUOTA, MARE, CHIGLIA, ORA, TEMPO, MOSTRE };
inline constexpr std::array<Rettangolo, MOSTRE> DISPLAY{{{338, 7, 34, 19}, {409, 7, 42, 19}, {500, 7, 34, 19}, {573, 7, 18, 19}, {682, 7, 42, 19}, {796, 7, 68, 19}, {912, 7, 18, 19}}};
inline constexpr float GEMMA_ACCESO_X = 942, GEMME_Y = 16.5f;

// ---- a sinistra: il quadro delle casse
// il soffiaggio d'emergenza: le due leve, il manometro dell'aria delle bombole
inline constexpr Rettangolo PIASTRA_SOFFIO{6, 38, 258, 86}, TARGA_SOFFIO{66, 41, 138, 13};
inline constexpr std::array<Rettangolo, 2> LEVA{{{17, 44, 46, 74}, {207, 44, 46, 74}}};   // prua, poppa
inline constexpr int MANOMETRO_X = 135, MANOMETRO_Y = 90, MANOMETRO_R = 29;
inline constexpr double ARIA_BAR = 310.0, MANOMETRO_BAR = 350.0;   // bombole piene (4500 psi) e fondo scala
// il sinottico: il battello di fianco, la prua a sinistra; 238 pixel per 110,3 m
inline constexpr Rettangolo PIASTRA_SINOTTICO{6, 128, 258, 118};
inline constexpr int SCAFO_X = 16, SCAFO_L = 238, SCAFO_Y = 172, SCAFO_MEZZO = 15;   // l'asse e il mezzo diametro
inline constexpr double METRI_SCAFO = 110.3;
inline constexpr int x_scafo(double x_m) { return SCAFO_X + static_cast<int>((METRI_SCAFO / 2.0 - x_m) / METRI_SCAFO * SCAFO_L + 0.5); }   // x del kit, positiva a prua
inline constexpr std::array<Rettangolo, 2> FINESTRA_ZAVORRA{{{25, 161, 18, 23}, {223, 165, 13, 14}}};
inline constexpr std::array<Rettangolo, 3> FINESTRA_SENTINA{{{52, 164, 86, 17}, {145, 164, 14, 17}, {166, 165, 48, 15}}};   // siluri e centrale, reattore, macchine
inline constexpr std::array<Rettangolo, 2> SFOGO{{{28, 144, 12, 12}, {224, 148, 12, 12}}};   // le valvole sopra le casse
inline constexpr Rettangolo DISPLAY_ASSETTO{16, 220, 44, 19}, DISPLAY_IMBARCATA{212, 220, 44, 19};
inline constexpr Rettangolo SCALA_ASSETTO{68, 220, 136, 19};     // lo zero in mezzo, 15 t per parte
inline constexpr double FONDO_ASSETTO_T = 15.0;
// le aperture dello scafo: la barra verde e' chiuso, il cerchio rosso aperto
inline constexpr Rettangolo PIASTRA_APERTURE{6, 250, 258, 126};
inline constexpr int APERTURE = 18;
inline constexpr Rettangolo apertura(int k) { return {13 + k / 6 * 84, 269 + k % 6 * 17, 17, 13}; }
inline constexpr Rettangolo LUCE_SCAFO{160, 253, 90, 13};        // tutto chiuso, o aperto
// gli avvisi: quattro per due
inline constexpr Rettangolo PIASTRA_AVVISI{6, 380, 258, 48};
inline constexpr int AVVISI = 8;
inline constexpr Rettangolo avviso(int k) { return {12 + k % 4 * 62, 385 + k / 4 * 20, 59, 17}; }

// ---- al centro: il pannello di governo
inline constexpr Rettangolo PIASTRA_GOVERNO{270, 38, 420, 274};
inline constexpr int QUADRANTE_R = 63;
inline constexpr int VELOCITA_X = 341, ROTTA_X = 480, QUOTA_X = 619, QUADRANTI_Y = 110;
inline constexpr double VELOCITA_MIN = -10.0, VELOCITA_MAX = 35.0, VELOCITA_GIRO = 300.0;   // gradi di scala, lo zero dove cade
inline constexpr double QUOTA_FONDO = 500.0, QUOTA_GIRO = 320.0;                           // metri in fondo alla scala
inline constexpr double angolo_velocita(double kn) { return -150.0 + (kn - VELOCITA_MIN) / (VELOCITA_MAX - VELOCITA_MIN) * VELOCITA_GIRO; }   // 0 in alto, orario
inline constexpr double angolo_quota(double m) { return -160.0 + m / QUOTA_FONDO * QUOTA_GIRO; }
// i tre indicatori d'angolo: i piani della vela, il timone, i piani di poppa
inline constexpr std::array<int, 3> INDICATORE_X{392, 480, 568}, INDICATORE_R{36, 42, 36};
inline constexpr int INDICATORI_Y = 238;
inline constexpr std::array<int, 3> INDICATORE_GRADI{25, 35, 25};   // a fondo scala, a 120 gradi dallo zero
// l'assetto: una fiala curva con la bolla; il rateo della quota: uno strumento a nastro
inline constexpr int FIALA_X = 396, FIALA_Y = 244, FIALA_R = 100;    // il centro dell'arco e il raggio, a sinistra
inline constexpr double FIALA_GRADI = 30.0, FIALA_APRE = 30.0;      // 30 gradi d'assetto in 30 gradi d'arco per parte
inline constexpr Rettangolo RATEO{650, 188, 22, 112};
inline constexpr double RATEO_M_MIN = 120.0;

// il piedistallo fra le cloche: la livella dello sbandamento, i tre ordini con le manopole
inline constexpr Rettangolo PIASTRA_CLOCHE{270, 316, 420, 192}, PIEDISTALLO{430, 322, 100, 182};
inline constexpr Rettangolo LIVELLA{441, 331, 78, 13};
inline constexpr double LIVELLA_GRADI = 15.0;
inline constexpr int ORDINI = 3;                                    // rotta, quota, angolo
inline constexpr Rettangolo display_ordine(int k) { return {440, 368 + k * 46, 44, 19}; }
inline constexpr int MANOPOLA_X = 507, MANOPOLA_R = 12, GIRI_MANOPOLA = 12;
inline constexpr int manopola_y(int k) { return 377 + k * 46; }
inline constexpr Rettangolo manopola(int k) { return {MANOPOLA_X - 16, manopola_y(k) - 16, 32, 32}; }

// le due cloche: a sinistra il pianista (si spinge e si tira), a destra il timoniere (si gira)
inline constexpr int CLOCHE_Y = 402, CLOCHE_R = 52;
inline constexpr std::array<int, 2> CLOCHE_X{350, 610};
inline constexpr Rettangolo cloche(int k) {   // quanto cambia quando si muove, ombra compresa
    return k ? Rettangolo{CLOCHE_X[1] - 62, CLOCHE_Y - 62, 138, 140} : Rettangolo{CLOCHE_X[0] - 68, CLOCHE_Y - 74, 148, 164};
}
inline constexpr int GIRI_TIMONE = 29, SPINTE = 9;                  // ogni 2,5 gradi di barra; ogni 5 di piani
inline constexpr double VOLANTE_PER_GRADO = 3.0;                    // 3,5 sul battello [NSTM-561]
inline constexpr double PIANI_MAX = 20.0;

// ---- a destra: lo schermo, il telegrafo, i tasti
inline constexpr Rettangolo MOBILE{696, 38, 258, 172}, SCHERMO{708, 50, 234, 140};
inline constexpr Rettangolo PIASTRA_TELEGRAFO{696, 214, 258, 178}, TARGA_TELEGRAFO{860, 220, 88, 13};
inline constexpr int TELEGRAFO_X = 780, TELEGRAFO_Y = 303, TELEGRAFO_R = 78, CAMPANE = 9, STOP = 3;
inline constexpr double angolo_campana(double c) { return (c - STOP) * 32.0; }   // STOP in alto, avanti in senso orario
inline constexpr int LEVA_TELEGRAFO_R = 34;                         // il mozzo con la leva: gira a scatti, una campana per volta
inline constexpr std::array<Rettangolo, 3> DISPLAY_MACCHINA{{{896, 246, 46, 19}, {896, 290, 46, 19}, {896, 334, 46, 19}}};   // nodi ordinati, giri, cavitazione
inline constexpr Rettangolo VASCA_TASTI{696, 396, 258, 112}, VASCA_CASSE{6, 432, 258, 76};
inline constexpr int TASTI = 20, TASTI_CASSE = 8;                  // otto al quadro delle casse, dodici a destra
inline constexpr Rettangolo tasto(int k) {
    if (k < TASTI_CASSE) return {12 + k % 4 * 62, 438 + k / 4 * 35, 58, 28};
    return {702 + (k - TASTI_CASSE) % 4 * 62, 402 + (k - TASTI_CASSE) / 4 * 36, 58, 28};
}
inline constexpr int MARGINE_TASTO = 3;

inline constexpr Rettangolo STRISCIA{14, 516, 932, 16};            // i messaggi, come nelle altre postazioni

}  // namespace m688::posti_manovra
