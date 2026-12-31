#pragma once
// Le misure della Manovra dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.1, §3.2, §3.5 e §6.2): il pulto di «Boksit».
// A sinistra la velocita' e il telegrafo a tasti; al centro i due canali gemelli, rotta e profondita', ognuno col quadrante
// bianco, il contatore a rulli dell'ordine e i tre modi; sotto, la leva unica fra gli strumenti dei timoni; a destra lo
// schermo e il quadro delle casse (ПОКС) a tasti luminosi. Le leggono il generatore dello sfondo
// (strumenti/consolle_manovra_alfa) e la stazione. La disposizione e' nostra (STIMA).
#include "manovra_larga_posti.hpp"
#include "sonar_alfa_posti.hpp"

namespace m688::posti_boksit {

using posti_manovra::LARGO, posti_manovra::ALTO, posti_manovra::I_FOSFORO, posti_manovra::N_FOSFORO, posti_manovra::I_ROSSO, posti_manovra::N_ROSSO;
using posti_manovra::I_CONSOLLE, posti_manovra::N_CONSOLLE, posti_manovra::CAMPANE, posti_manovra::STOP, posti_manovra::TASTI, posti_manovra::AVVISI;
using posti_manovra::MOBILE, posti_manovra::SCHERMO, posti_manovra::STRISCIA, posti_manovra::MARGINE_TASTO, posti_manovra::MOSTRE, posti_manovra::GIRI_MANOPOLA;
using posti_manovra::RATEO_M_MIN, posti_manovra::FONDO_ASSETTO_T, posti_manovra::ARIA_BAR;
using posti_okean::CIFRA_L, posti_okean::SPIA_R, posti_okean::TARGA_SISTEMA;

// l'architrave: tre spie tonde, le lampade a cifre, l'avaria delle casse, la corrente
inline constexpr int SPIE = 3;   // il programma, la quota periscopica, la cavitazione
inline constexpr Rettangolo spia(int k) { return {112 + k * 78, 7, 76, 20}; }
struct Cifre { int x, quante; };
inline constexpr std::array<Cifre, MOSTRE> CIFRE{{{383, 3}, {452, 4}, {547, 3}, {612, 1}, {680, 4}, {764, 8}, {894, 2}}};
inline constexpr Rettangolo cifre(int k) { return {CIFRE[static_cast<std::size_t>(k)].x, 6, CIFRE[static_cast<std::size_t>(k)].quante * CIFRA_L, 21}; }
inline constexpr float GEMMA_ACCESO_X = 939, GEMME_Y = 16.5f;

// ---- a sinistra: la velocita', il telegrafo
inline constexpr Rettangolo PIASTRA_VELOCITA{6, 38, 200, 160};
inline constexpr int VELOCITA_X = 106, VELOCITA_Y = 124, VELOCITA_R = 62;
inline constexpr double VELOCITA_MIN = -10.0, VELOCITA_MAX = 45.0, VELOCITA_GIRO = 300.0;   // 41 nodi, l'Alfa
inline constexpr double angolo_velocita(double kn) { return -150.0 + (kn - VELOCITA_MIN) / (VELOCITA_MAX - VELOCITA_MIN) * VELOCITA_GIRO; }
inline constexpr Rettangolo PIASTRA_TELEGRAFO{6, 202, 200, 306}, TARGA_TELEGRAFO{14, 208, 96, 14};
inline constexpr int CAMPANA_Y = 230, CAMPANA_PASSO = 30;                                   // la massima in alto, indietro tutta in basso
inline constexpr Rettangolo campana(int c) { return {15, CAMPANA_Y + (CAMPANE - 1 - c) * CAMPANA_PASSO, 106, 24}; }
inline constexpr Rettangolo RISPOSTA{133, 230, 20, 264};                                    // la scala dei giri veri, accanto ai tasti
inline constexpr double y_risposta(double c) { return CAMPANA_Y + 12.0 + (CAMPANE - 1 - c) * CAMPANA_PASSO; }
inline constexpr std::array<Rettangolo, 3> CIFRE_MACCHINA{{{166, 264, 30, 21}, {166, 344, 30, 21}, {166, 424, 30, 21}}};   // nodi ordinati, giri, cavitazione

// ---- al centro: i due canali
inline constexpr std::array<Rettangolo, 2> CANALE{{{212, 38, 236, 274}, {454, 38, 236, 274}}};
inline constexpr int QUADRANTE_R = 74, QUADRANTI_Y = 138, ROTTA_X = 344, QUOTA_X = 550;
inline constexpr double QUOTA_FONDO = 600.0, QUOTA_GIRO = 320.0;                            // collaudo 400 m, collasso 600
inline constexpr double angolo_quota(double m) { return -160.0 + m / QUOTA_FONDO * QUOTA_GIRO; }
inline constexpr int TAPPE = 9;                                                             // le lampade del programma, la prima in alto
inline constexpr Rettangolo tappa(int k) { return {220, 63 + k * 16, 34, 13}; }
inline constexpr Rettangolo RATEO{652, 62, 24, 146};
inline constexpr int ORDINI = 3, MANOPOLA_R = 11, MANOPOLE_Y = 246;                         // rotta, quota, angolo massimo
struct Contatore { int x, rulli, manopola; };
inline constexpr int RULLO_L = 15, RULLO_H = 22;
inline constexpr std::array<Contatore, ORDINI> CONTATORE{{{224, 3, 290}, {466, 3, 532}, {592, 2, 643}}};
inline constexpr Rettangolo rullo(int k, int c) { return {CONTATORE[static_cast<std::size_t>(k)].x + c * RULLO_L, MANOPOLE_Y - RULLO_H / 2, RULLO_L - 1, RULLO_H}; }
inline constexpr Rettangolo manopola(int k) { return {CONTATORE[static_cast<std::size_t>(k)].manopola - 16, MANOPOLE_Y - 16, 32, 32}; }
inline constexpr Rettangolo CIFRE_VIRATA{346, 235, 40, 21};                                 // gradi al minuto
inline constexpr int MODI = 3;                                                              // manuale, automatico, a programma
inline constexpr Rettangolo modo(int asse, int m) { return {CANALE[static_cast<std::size_t>(asse)].x + 10 + m * 74, 275, 68, 27}; }

// ---- sotto: la leva unica, i timoni, i pendoli
inline constexpr Rettangolo PIASTRA_LEVA{212, 316, 478, 192};
inline constexpr int LEVA_X = 451, LEVA_Y = 396, LEVA_R = 64, LEVE_X = 9, LEVE_Y = 7;       // le posizioni: a sinistra e a dritta, avanti e indietro
inline constexpr Rettangolo LEVA{LEVA_X - 84, LEVA_Y - 74, 168, 146};
inline constexpr double LEVA_BARRA = 30.0, LEVA_PIANI = 20.0;
inline constexpr std::array<int, 3> INDICATORE_X{587, 278, 651}, INDICATORE_Y{353, 359, 353}, INDICATORE_R{24, 34, 24};   // piani di prua, timone, piani di poppa
inline constexpr std::array<int, 3> INDICATORE_GRADI{25, 35, 25};
struct Pendolo { int x, y; };
inline constexpr int PENDOLO_R = 40;
inline constexpr std::array<Pendolo, 2> PENDOLO{{{278, 418}, {619, 418}}};                  // sbandamento, assetto: il perno
inline constexpr double PENDOLO_GRADI = 30.0, PENDOLO_APRE = 48.0;

// ---- a destra: ПОКС
inline constexpr Rettangolo PIASTRA_POKS{696, 214, 258, 294}, TARGA_POKS{704, 220, 54, 14};
inline constexpr Rettangolo CIFRE_IMBARCATA{803, 220, 40, 21}, CIFRE_ASSETTO{803, 247, 40, 21}, SCALA_ASSETTO{704, 249, 90, 19};
inline constexpr int MANOMETRO_X = 872, MANOMETRO_Y = 243, MANOMETRO_R = 18;
inline constexpr double MANOMETRO_BAR = 350.0;
inline constexpr Rettangolo SOFFIO{904, 221, 40, 38};                                       // il tasto rosso sotto il coperchio
inline constexpr int SCAFO_X = 706, SCAFO_L = 238, SCAFO_Y = 299, SCAFO_MEZZO = 14;
inline constexpr double METRI_SCAFO = 81.4;
inline constexpr int x_scafo(double x_m) { return SCAFO_X + static_cast<int>((METRI_SCAFO / 2.0 - x_m) / METRI_SCAFO * SCAFO_L + 0.5); }
inline constexpr std::array<Rettangolo, 2> FINESTRA_ZAVORRA{{{716, 293, 13, 13}, {921, 295, 8, 9}}};
inline constexpr int LOCALI = 6;                                                            // i sei compartimenti (data/motore/scafi/alfa.toml)
inline constexpr std::array<double, LOCALI + 1> PARATIE_M{31.7, 21.7, 11.7, 0.7, -9.3, -21.3, -31.3};
inline constexpr Rettangolo locale(int k) {
    const int a = x_scafo(PARATIE_M[static_cast<std::size_t>(k)]) + 2, b = x_scafo(PARATIE_M[static_cast<std::size_t>(k) + 1]);
    return {a, 292, b - a, k == LOCALI - 1 ? 13 : 15};
}
inline constexpr int APERTURE = 12;                                                         // lampade tonde: verde chiuso, rosso aperto
inline constexpr Rettangolo apertura(int k) { return {702 + k % 4 * 62, 322 + k / 4 * 13, 62, 12}; }
inline constexpr Rettangolo avviso(int k) { return {704 + k % 4 * 62, 366 + k / 4 * 17, 56, 13}; }   // le finestrelle rosse

// I tasti: dodici a ПОКС, otto sotto la leva. I numeri sono quelli del 688; l'ottavo qui e' il Tan
inline constexpr std::array<int, TASTI> POSTO_TASTO{0, 1, 2, 4, 6, 7, 8, 9, 3, 18, 19, 17, 12, 13, 14, 5, 15, 16, 10, 11};
inline constexpr Rettangolo tasto(int k) {
    const int p = POSTO_TASTO[static_cast<std::size_t>(k)];
    if (p < 12) return {703 + p % 4 * 62, 405 + p / 4 * 34, 58, 27};
    return {219 + (p - 12) * 58, 474, 54, 27};
}

}  // namespace m688::posti_boksit
