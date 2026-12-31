#pragma once
// Le misure della Radio dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.1, §3.2 e §6.8; 08 §6): il pulto unico di
// «Molnija» (la radio) e «Bulava» (l'intercettazione), con la sezione «Bukhta» dell'ESM. A sinistra la telescrivente con la
// carta grigia e le antenne; al centro il tubo tondo dei rilevamenti, le nove bande a lampade, l'oscilloscopio, il registro
// a scarica di gas e gli strumenti; a destra lo schermo, l'orologio di Mosca, le regole, il trasmettitore; in basso i tasti
// di plexiglas. Le leggono il generatore dello sfondo (strumenti/consolle_radio_alfa) e la stazione. La disposizione e'
// nostra (STIMA): di questa sala non c'e' una fotografia pubblicata.
#include "radio_larga_posti.hpp"
#include "sonar_alfa_posti.hpp"

namespace m688::posti_molnija {

using posti_radio::LARGO, posti_radio::ALTO, posti_radio::I_FOSFORO, posti_radio::N_FOSFORO, posti_radio::I_ROSSO, posti_radio::N_ROSSO, posti_radio::I_VERDE, posti_radio::N_VERDE;
using posti_radio::I_CONSOLLE, posti_radio::N_CONSOLLE, posti_radio::SPIE, posti_radio::MOSTRE, posti_radio::BANDE, posti_radio::LUCI_FILO, posti_radio::STRUMENTI, posti_radio::POTENZA;
using posti_radio::RIGA_CARTA, posti_radio::RIGHE_CARTA, posti_radio::LUCI_TELEX, posti_radio::TASTI, posti_radio::MARGINE_TASTO, posti_radio::CATEGORIE, posti_radio::STATI, posti_radio::TIPI;
using posti_radio::BOE, posti_radio::GIRI_MANOPOLA, posti_radio::FILO_M, posti_radio::MOBILE, posti_radio::SCHERMO, posti_radio::STRISCIA, posti_radio::PuntoFilo, posti_radio::Strumento;
using posti_okean::CIFRA_L, posti_okean::SPIA_R;

// l'architrave: tre spie tonde, le lampade a cifre
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 126, 16};
inline constexpr Rettangolo spia(int k) { return {146 + k * 76, 7, 70, 20}; }
struct Cifre { int x, quante; };
inline constexpr std::array<Cifre, MOSTRE> CIFRE{{{400, 3}, {466, 4}, {556, 3}, {626, 2}, {718, 5}, {808, 5}, {908, 2}}};   // l'ora senza i secondi: li dice l'orologio
inline constexpr Rettangolo cifre(int k) { return {CIFRE[static_cast<std::size_t>(k)].x, 6, CIFRE[static_cast<std::size_t>(k)].quante * CIFRA_L, 21}; }
inline constexpr float GEMMA_ACCESO_X = 942, GEMME_Y = 16.5f;

// ---- a sinistra: la telescrivente
inline constexpr int VERSO_SINISTRA = -306;                          // quella del 688, spostata: lo stesso rotolo ci sta uguale
inline constexpr Rettangolo sposta(Rettangolo r) { return {r.x + VERSO_SINISTRA, r.y, r.w, r.h}; }
inline constexpr Rettangolo PIASTRA_TELEX = sposta(posti_radio::PIASTRA_TELEX), VANO_CARTA = sposta(posti_radio::VANO_CARTA), CARTA = sposta(posti_radio::CARTA);
inline constexpr Rettangolo TESTO_CARTA = sposta(posti_radio::TESTO_CARTA), RULLO = sposta(posti_radio::RULLO), GUIDA = sposta(posti_radio::GUIDA), COFANO = sposta(posti_radio::COFANO);
inline constexpr Rettangolo TESTINA{26, 286, 36, 32}, TARGA_TELEX{104, 323, 140, 14};
inline constexpr Rettangolo luce_telex(int k) { return {18 + k * 80, 341, 78, 15}; }

// le antenne: lo smalto col battello, il contametri, le due leve, le boe
inline constexpr Rettangolo PIASTRA_ANTENNE{6, 368, 336, 140}, TARGA_ANTENNE{14, 373, 112, 14}, QUADRO_ANTENNE{14, 392, 200, 108};
inline constexpr int MARE_Y = 420, SCAFO_X = 28, SCAFO_L = 138, SCAFO_Y = 472, SCAFO_MEZZO = 10;
inline constexpr Rettangolo VETRO_ALBERO{76, 402, 5, 52}, VETRO_PERISCOPIO{88, 406, 5, 48};
inline constexpr PuntoFilo filo(int k) { return {112 + k * 7, 421 + (13 - k) * (13 - k) * 34 / 169}; }
inline constexpr PuntoFilo LUCE_BOA{148, 411};
inline constexpr int CONTAMETRI_X = 247, CONTAMETRI_Y = 412, CONTAMETRI_R = 22;
inline constexpr std::array<Rettangolo, 2> LEVA{{{279, 388, 27, 34}, {309, 388, 27, 34}}};   // l'albero, il filo
inline constexpr PuntoFilo boa(int k) { return {231 + k * 21, 467}; }
inline constexpr int BOA_R = 7;
inline constexpr Rettangolo CIFRE_RITARDO{311, 455, 2 * CIFRA_L, 21};
inline constexpr int MANOPOLA_X = 321, MANOPOLA_Y = 491, MANOPOLA_R = 9;

// ---- al centro: «Bukhta», l'ESM
inline constexpr Rettangolo PIASTRA_BUKHTA{348, 38, 300, 208}, TARGA_BUKHTA{356, 43, 96, 14};
inline constexpr int DF_X = 420, DF_Y = 129, DF_R = 58;              // il tubo tondo dei rilevamenti, la prua in alto
inline constexpr Rettangolo LUCE_MINACCIA{372, 204, 96, 17};
inline constexpr int LAMPADE_BANDA = 5;                              // la forza del segnale piu' alto della banda
inline constexpr Rettangolo colonna(int b) { return {496 + b * 16, 60, 14, LAMPADE_BANDA * 9 + 1}; }
inline constexpr Rettangolo banda(int b) { return {497 + b * 16, 112, 12, 13}; }
inline constexpr int TEMPO_X = 540, TEMPO_Y = 178, TEMPO_R = 37;     // l'oscilloscopio a scansione circolare: un giro e' la finestra di tempo
inline constexpr int MANOPOLE_ESM = 2, MANOPOLA_ESM_X = 617, MANOPOLA_ESM_R = 9;
inline constexpr std::array<int, MANOPOLE_ESM> MANOPOLA_ESM_Y{151, 192};
inline constexpr Rettangolo VETRO_SCRITTA{356, 226, 284, 13};        // il radar scelto e il suo giro
// «Bulava», l'intercettazione: il registro a scarica di gas
inline constexpr Rettangolo PIASTRA_BULAVA{348, 250, 300, 98}, TARGA_BULAVA{356, 254, 96, 14}, VETRO_LISTA{360, 271, 276, 72};
// gli strumenti dei ricevitori: ELF, VLF, HF, la copia; l'ultimo e' la potenza in antenna
inline constexpr Rettangolo PIASTRA_RICEVITORI{348, 352, 300, 80};
inline constexpr Strumento strumento(int k) { return k == POTENZA ? Strumento{{850, 350, 44, 38}, 10, 33, 33.0} : Strumento{{356 + k * 73, 357, 65, 44}, 14, 44, 39.0}; }

// ---- a destra: lo schermo, l'orologio, le regole, il trasmettitore
inline constexpr Rettangolo PIASTRA_OROLOGIO{654, 214, 116, 112};
inline constexpr int OROLOGIO_X = 712, OROLOGIO_Y = 265, OROLOGIO_R = 43;   // l'ora di Mosca, 24 ore, mezzanotte in alto
inline constexpr double MOSCA_H = 3.0;                               // avanti su Greenwich
inline constexpr Rettangolo PIASTRA_ROE{774, 214, 180, 112}, TARGA_ROE{782, 218, 164, 14};
inline constexpr Rettangolo luce_roe(int c, int s) { return {852 + s * 32, 244 + c * 16, 28, 11}; }
inline constexpr Rettangolo riga_roe(int c) { return {778, 242 + c * 16, 172, 16}; }
inline constexpr Rettangolo PIASTRA_TX{654, 330, 300, 102}, TARGA_TX{662, 334, 180, 14};
inline constexpr Rettangolo tipo(int k) { return {664 + k % 2 * 92, 355 + k / 2 * 18, 86, 12}; }
inline constexpr Rettangolo CIFRE_DURATA{710, 409, 4 * CIFRA_L, 21}, VETRO_VIA{760, 411, 82, 17};
inline constexpr Rettangolo LUCE_ONDA{846, 406, 52, 17};
inline constexpr Rettangolo GUARDIA{902, 352, 44, 76};               // il pulsante rosso dentro la sua gabbietta

// i tasti: due file da dieci
inline constexpr Rettangolo VASCA_TASTI{348, 436, 606, 72};
inline constexpr Rettangolo tasto(int k) { return {355 + k % 10 * 60, 442 + k / 10 * 33, 55, 27}; }

static_assert(TESTO_CARTA.w == posti_radio::TESTO_CARTA.w && VETRO_LISTA.w == posti_radio::VETRO_LISTA.w && VETRO_LISTA.h == posti_radio::VETRO_LISTA.h);

}  // namespace m688::posti_molnija
