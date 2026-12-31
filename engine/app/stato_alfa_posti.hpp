#pragma once
// Le misure dello Stato dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.5 e §6.7): il pulto di «Ritm», che sorveglia un
// battello con pochi uomini e i locali tecnici vuoti. In alto a sinistra lo spaccato dietro il vetro, a destra il sinottico di
// smalto coi tre gruppi di lampade (reattore «Gamma», rete «Tembr», impianti «Takt-T») e le finestre rosse d'avaria; sotto il
// televisore dei locali coi suoi sette canali, i quadranti bianchi, i sei otsek con le scale di lampade e le porte, il
// registro a scarica di gas coi sistemi, lo schermo dei rapporti, i tasti di plexiglas. Le leggono il generatore dello sfondo
// (strumenti/consolle_stato_alfa) e la stazione. La disposizione e' nostra (STIMA): di questo pulto non c'e' una fotografia.
#include "sonar_alfa_posti.hpp"
#include "stato_largo_posti.hpp"

namespace m688::posti_ritm {

using posti_stato::LARGO, posti_stato::ALTO, posti_stato::I_FOSFORO, posti_stato::N_FOSFORO, posti_stato::I_ROSSO, posti_stato::N_ROSSO, posti_stato::I_VERDE, posti_stato::N_VERDE;
using posti_stato::SPIE, posti_stato::MOSTRE, posti_stato::QUADRANTI, posti_stato::SISTEMI_, posti_stato::RIGA_SISTEMA, posti_stato::PRIMO_SISTEMA, posti_stato::TASTI, posti_stato::MARGINE_TASTO;
using posti_stato::LIVELLI, posti_stato::MOBILE, posti_stato::SCHERMO, posti_stato::STRISCIA, posti_stato::PuntoStato;
using posti_okean::CIFRA_L, posti_okean::SPIA_R;

// I colori: come sul 688, coi primi dodici della consolle dati ai grigi del televisore
inline constexpr int N_TV = 12, N_CONSOLLE = posti_stato::N_CONSOLLE - N_TV;
inline constexpr std::uint8_t tv(int k) { return posti_stato::COLORI_CONSOLLE[static_cast<std::size_t>(k)]; }

// l'architrave: tre spie tonde, le lampade a cifre
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 126, 16};
inline constexpr Rettangolo spia(int k) { return {k == 0 ? 146 : k == 1 ? 236 : 310, 7, k == 0 ? 88 : k == 1 ? 72 : 52, 20}; }
struct Cifre { int x, quante; };
inline constexpr std::array<Cifre, MOSTRE> CIFRE{{{432, 3}, {520, 3}, {590, 4}, {692, 4}, {796, 5}, {908, 2}}};
inline constexpr Rettangolo cifre(int k) { return {CIFRE[static_cast<std::size_t>(k)].x, 6, CIFRE[static_cast<std::size_t>(k)].quante * CIFRA_L, 21}; }
inline constexpr float GEMMA_ACCESO_X = 942, GEMME_Y = 16.5f;

// ---- in alto a sinistra: lo spaccato dietro il vetro, la fascia degli otsek sotto la chiglia
inline constexpr Rettangolo MOBILE_SPACCATO{6, 38, 626, 202}, VETRO{16, 46, 606, 186}, SPACCATO{16, 46, 606, 170}, FASCIA{16, 216, 606, 16};

// ---- in alto a destra: il sinottico
inline constexpr Rettangolo PIASTRA_SINOTTICO{638, 38, 316, 178}, QUADRO{644, 56, 304, 118};
enum Gruppo { GAMMA, TEMBR, TAKT, GRUPPI };
inline constexpr std::array<Rettangolo, GRUPPI> TARGA_GRUPPO{{{646, 41, 106, 13}, {757, 41, 92, 13}, {854, 41, 92, 13}}};
inline constexpr int STRUMENTI = 2, STRUMENTO_Y = 82, STRUMENTO_R = 19;   // la potenza e la temperatura del primario
inline constexpr int strumento_x(int k) { return 673 + k * 52; }
inline constexpr double TEMP_DA = 150.0, TEMP_A = 350.0;
inline constexpr double angolo_strumento(double u) { return -120.0 + 240.0 * u; }
// una lampada per sistema, nell'ordine di Sistema (nucleo/battello.hpp)
inline constexpr int SBARRA_X = 763, TUBO_X = 861, LAMPADA_R = 4;
inline constexpr PuntoStato lampada(int s) {
    constexpr std::array<PuntoStato, SISTEMI_> P{{{776, 83}, {776, 115}, {776, 131}, {776, 99}, {716, 142}, {776, 147}, {876, 74}, {876, 101}, {663, 142}, {876, 128}, {876, 155}, {776, 67}, {776, 163}}};
    return P[static_cast<std::size_t>(s)];
}
inline constexpr int AVARIE = 6;
inline constexpr Rettangolo avaria(int k) { return {646 + k % 3 * 101, 179 + k / 3 * 17, 97, 14}; }

// ---- a sinistra: il televisore dei locali, i quadranti
inline constexpr Rettangolo MOBILE_TV{6, 244, 272, 156}, LENTE{18, 253, 248, 126};
inline constexpr int OTSEK = 6, CANALI = OTSEK + 1;                  // l'ultimo: segue da solo il locale piu' colpito
inline constexpr Rettangolo canale(int k) { return {17 + k * 36, 385, 33, 11}; }
inline constexpr Rettangolo PIASTRA_QUADRANTI{6, 403, 272, 106};
inline constexpr int QUADRANTE_Y = 443, QUADRANTE_R = 27;
inline constexpr int quadrante_x(int k) { return 43 + k * 66; }
inline constexpr double FONDO_QUOTA_M = 600.0, COLLAUDO_M = 400.0;   // dell'Alfa (data/motore/scafi/alfa.toml)
inline constexpr double angolo_quota(double m) { return -135.0 + 270.0 * m / FONDO_QUOTA_M; }

// ---- al centro: i sei otsek, i tasti
inline constexpr Rettangolo PIASTRA_OTSEK{284, 244, 348, 156}, TARGA_OTSEK{378, 247, 160, 13};
inline constexpr int SQUADRE = 2, COMANDO = 2, MODULO_L = 53;        // le due squadre; il posto centrale non si isola
inline constexpr int modulo_x(int c) { return 289 + c * 57; }
inline constexpr Rettangolo nome_otsek(int c) { return {modulo_x(c), 264, MODULO_L, 13}; }
inline constexpr int LAMPADE = 8;                                    // per livello, dal basso
inline constexpr Rettangolo scala(int c) { return {modulo_x(c), 281, MODULO_L, 64}; }
inline constexpr PuntoStato lampada_livello(int c, int l, int n) { return {modulo_x(c) + 8 + l * 12, 341 - n * 8}; }
inline constexpr PuntoStato squadra(int c, int k) { return {modulo_x(c) + 18 + k * 17, 362}; }
inline constexpr int SQUADRA_R = 4;
inline constexpr Rettangolo porta(int c) { return {modulo_x(c) + 3, 373, MODULO_L - 6, 20}; }
inline constexpr Rettangolo VASCA_TASTI{284, 403, 348, 106};
inline constexpr Rettangolo tasto(int k) { return {290 + k % 5 * 68, 409 + k / 5 * 33, 64, 27}; }

// ---- a destra: il registro dei sistemi, lo schermo (al posto di quello del 688)
inline constexpr Rettangolo PIASTRA_SISTEMI{638, 220, 316, 152}, TARGA_SISTEMI{684, 223, 224, 13}, VETRO_SISTEMI{652, 241, 288, 127};
inline constexpr Rettangolo riga_sistema(int k) { return {VETRO_SISTEMI.x, VETRO_SISTEMI.y + PRIMO_SISTEMA + k * RIGA_SISTEMA, VETRO_SISTEMI.w, RIGA_SISTEMA}; }

}  // namespace m688::posti_ritm
