#pragma once
// Le misure della postazione Radio del 688 a 960x540 (roadmap 40): a sinistra il ricevitore ESM AN/WLR-8 coi suoi due
// tubi, le antenne, gli strumenti dei ricevitori; al centro la telescrivente UGC-136 con la carta e i tasti; a destra lo
// schermo, l'orologio della sala radio, le regole d'ingaggio, il trasmettitore, il satellite e le boe SLOT. Le leggono il
// generatore dello sfondo (strumenti/consolle_radio_688) e la stazione (radio_larga): un posto solo, cosi' disegno e clic
// cadono sullo stesso pezzo. Le fonti degli apparati: docs/ricerca/08_comunicazioni_radio.md §3.3 e 19 §2.5.
#include <array>
#include <cstdint>

#include "grafica/tela.hpp"

namespace m688::posti_radio {

inline constexpr int LARGO = 960, ALTO = 540;

// I colori: 0-15 gli EGA, 16-43 gli schermi e i display, il resto della consolle
inline constexpr int I_FOSFORO = 16, N_FOSFORO = 12, I_ROSSO = 28, N_ROSSO = 8, I_VERDE = 36, N_VERDE = 8;
inline constexpr int I_CONSOLLE = 44, N_CONSOLLE = 256 - I_CONSOLLE;

// l'architrave: tre spie, i display a sette segmenti, la lampada
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 106, 15};
inline constexpr int SPIE = 3;   // un messaggio in arrivo, la minaccia all'ESM, si trasmette (o il radar e' acceso)
inline constexpr Rettangolo spia(int k) { return {126 + k * 58, 7, 52, 19}; }
enum Mostra { PRUA, NODI, QUOTA, PERSI, FINESTRA, ORA, TEMPO, MOSTRE };
inline constexpr std::array<Rettangolo, MOSTRE> DISPLAY{{{338, 7, 34, 19}, {409, 7, 42, 19}, {500, 7, 34, 19}, {573, 7, 18, 19}, {676, 7, 48, 19}, {796, 7, 68, 19}, {912, 7, 18, 19}}};
inline constexpr float GEMMA_ACCESO_X = 942, GEMME_Y = 16.5f;

// ---- a sinistra: il ricevitore ESM
inline constexpr Rettangolo PIASTRA_ESM{6, 38, 300, 264}, TARGA_ESM{74, 41, 164, 13};
inline constexpr Rettangolo MOBILE_ESM{12, 58, 196, 134}, SCHERMO_ESM{24, 70, 172, 110};   // le due tracce: la panoramica e il tempo
inline constexpr int PAN_Y = 57, TEMPO_Y = 95;                      // le due linee di base, dal bordo del vetro
inline constexpr int DF_X = 258, DF_Y = 104, DF_R = 38;             // il tubo tondo dei rilevamenti, la prua in alto
inline constexpr Rettangolo LUCE_MINACCIA{216, 156, 84, 17};
inline constexpr int BANDE = 9;                                     // B .. J
inline constexpr Rettangolo banda(int k) { return {13 + k * 22, 199, 19, 16}; }
inline constexpr int MANOPOLE_ESM = 2, GIRI_MANOPOLA = 12;          // la traccia scelta, la scala dei tempi
inline constexpr int MANOPOLA_ESM_Y = 194, MANOPOLA_ESM_R = 9;
inline constexpr std::array<int, MANOPOLE_ESM> MANOPOLA_ESM_X{234, 280};
inline constexpr Rettangolo VETRO_LISTA{18, 224, 276, 72};          // il registro delle intercettazioni

// le antenne: il battello serigrafato coi suoi alberi e il filo, il contametri, le due leve
inline constexpr Rettangolo PIASTRA_ANTENNE{6, 306, 300, 118}, TARGA_ANTENNE{96, 309, 120, 13};
inline constexpr Rettangolo QUADRO_ANTENNE{12, 326, 196, 92};       // lo smalto del disegno
inline constexpr int MARE_Y = 350, SCAFO_X = 26, SCAFO_L = 128, SCAFO_Y = 394, SCAFO_MEZZO = 8;
inline constexpr Rettangolo VETRO_ALBERO{57, 334, 5, 40}, VETRO_PERISCOPIO{65, 338, 5, 36};   // le corse degli alberi, a barre luminose
inline constexpr int LUCI_FILO = 14;
struct PuntoFilo { int x, y; };
inline constexpr std::array<PuntoFilo, LUCI_FILO> FILO{{{74, 380}, {82, 379}, {90, 377}, {98, 374}, {106, 370}, {114, 366}, {122, 361}, {130, 357}, {139, 354}, {149, 352}, {160, 351}, {171, 351}, {182, 351}, {193, 351}}};
inline constexpr PuntoFilo LUCE_BOA{118, 340}, LUCE_SATELLITE{186, 334};
inline constexpr int CONTAMETRI_X = 256, CONTAMETRI_Y = 351, CONTAMETRI_R = 24;
inline constexpr double FILO_M = 600.0;                             // STIMA: il cavo filato [APL99: oltre 305 m]
inline constexpr std::array<Rettangolo, 2> LEVA{{{218, 384, 36, 30}, {260, 384, 36, 30}}};   // l'albero, il filo

// gli strumenti dei ricevitori: VLF, HF, UHF, la copia del messaggio in onda; l'ultimo, a destra, e' la potenza in antenna
inline constexpr Rettangolo PIASTRA_RICEVITORI{6, 428, 300, 80};
struct Strumento {
    Rettangolo r;
    int perno, raggio;      // il perno sotto il bordo del quadrante, la lunghezza dell'ago
    double gradi;           // l'escursione, per parte
};
inline constexpr int STRUMENTI = 5, POTENZA = 4;
inline constexpr Strumento strumento(int k) {
    return k == POTENZA ? Strumento{{850, 358, 44, 38}, 10, 33, 33.0} : Strumento{{14 + k * 73, 434, 65, 44}, 14, 44, 39.0};
}

// ---- al centro: la telescrivente
inline constexpr Rettangolo PIASTRA_TELEX{312, 38, 336, 326};
inline constexpr Rettangolo VANO_CARTA{322, 44, 316, 254}, CARTA{334, 44, 292, 252};         // il vano buio, la carta
inline constexpr Rettangolo TESTO_CARTA{342, 52, 276, 232};          // 46 colonne, 23 righe
inline constexpr int RIGA_CARTA = 10, RIGHE_CARTA = 23;
inline constexpr Rettangolo RULLO{318, 296, 324, 14}, GUIDA{322, 312, 316, 6};               // il rullo di gomma, la guida del carrello
inline constexpr Rettangolo TESTINA{334, 288, 28, 30};               // il carrello a sinistra: poi scorre fino in fondo alla riga
inline constexpr Rettangolo COFANO{318, 320, 324, 40}, TARGA_TELEX{418, 324, 124, 13};
inline constexpr int LUCI_TELEX = 4;                                 // linea, copia, FLASH, segue
inline constexpr Rettangolo luce_telex(int k) { return {326 + k * 78, 341, 74, 14}; }
// i tasti: quattro file da cinque
inline constexpr Rettangolo VASCA_TASTI{312, 368, 336, 140};
inline constexpr int TASTI = 20;
inline constexpr Rettangolo tasto(int k) { return {318 + k % 5 * 65, 374 + k / 5 * 33, 61, 28}; }
inline constexpr int MARGINE_TASTO = 3;

// ---- a destra: lo schermo, l'orologio, le regole d'ingaggio, il trasmettitore, il satellite e le boe
inline constexpr Rettangolo MOBILE{654, 38, 300, 172}, SCHERMO{666, 50, 276, 140};
inline constexpr Rettangolo PIASTRA_OROLOGIO{654, 214, 116, 118};
inline constexpr int OROLOGIO_X = 712, OROLOGIO_Y = 266, OROLOGIO_R = 43;                    // 24 ore, mezzanotte in alto
inline constexpr Rettangolo PIASTRA_ROE{774, 214, 180, 118}, TARGA_ROE{786, 217, 156, 13};
inline constexpr int CATEGORIE = 5, STATI = 3;
inline constexpr PuntoFilo luce_roe(int c, int s) { return {862 + s * 26, 247 + c * 17}; }
inline constexpr Rettangolo riga_roe(int c) { return {778, 239 + c * 17, 172, 17}; }
inline constexpr Rettangolo PIASTRA_TX{654, 336, 300, 104}, TARGA_TX{724, 339, 160, 13};
inline constexpr int SELETTORE_X = 684, SELETTORE_Y = 392, SELETTORE_R = 17, TIPI = 6;       // che cosa si trasmette
inline constexpr double angolo_tipo(int k) { return -60.0 + 24.0 * k; }
inline constexpr Rettangolo tipo(int k) { return {714 + k % 2 * 66, 358 + k / 2 * 18, 63, 15}; }
inline constexpr Rettangolo DISPLAY_DURATA{728, 415, 40, 19}, VETRO_VIA{774, 415, 69, 19};
inline constexpr Rettangolo LUCE_ONDA{850, 418, 44, 15};
inline constexpr Rettangolo GUARDIA{902, 356, 44, 78};               // il pulsante rosso sotto la sua guardia
inline constexpr Rettangolo PIASTRA_BASSA{654, 444, 300, 64};
inline constexpr int BARRE_SCARICO = 16;
inline constexpr Rettangolo VETRO_SCARICO{662, 471, 100, 12}, LUCE_COPERTURA{662, 489, 100, 13};
inline constexpr int BOE = 4;
inline constexpr PuntoFilo boa(int k) { return {789 + k * 21, 480}; }
inline constexpr int BOA_R = 8;
inline constexpr Rettangolo DISPLAY_RITARDO{874, 471, 34, 19};
inline constexpr int MANOPOLA_X = 931, MANOPOLA_Y = 480, MANOPOLA_R = 12;

inline constexpr Rettangolo STRISCIA{14, 516, 932, 16};             // i messaggi, come nelle altre postazioni

}  // namespace m688::posti_radio
