#pragma once
// Le misure della postazione Stato del 688 a 960x540 (roadmap 40), il quadro del controllo danni: in alto il vetro
// retroilluminato con lo spaccato del battello per tutta la larghezza; sotto, a sinistra la lente che ingrandisce un locale
// e i quattro quadranti (quota, assetto, aria, batteria); al centro i tredici sistemi nell'ordine di riparazione e i tasti; a
// destra i tre compartimenti coi loro livelli, le squadre e le porte, e lo schermo coi rapporti. Le leggono il generatore
// dello sfondo (strumenti/consolle_stato_688) e la stazione (stato_largo): un posto solo, cosi' disegno e clic cadono sullo
// stesso pezzo.
#include <array>
#include <cstdint>

#include "grafica/tela.hpp"

namespace m688::posti_stato {

inline constexpr int LARGO = 960, ALTO = 540;

// I colori: 0-15 gli EGA, 16-37 gli schermi e i display; 96-143 e 199-247 lo spaccato (grafica/spaccato), sei le fiamme
// (colori::FUOCO); la consolle ha quelli che restano, sparsi
inline constexpr int I_FOSFORO = 16, N_FOSFORO = 10, I_ROSSO = 26, N_ROSSO = 6, I_VERDE = 32, N_VERDE = 6;
inline constexpr int N_CONSOLLE = 115;
inline constexpr std::array<std::uint8_t, N_CONSOLLE> COLORI_CONSOLLE = [] {
    std::array<std::uint8_t, N_CONSOLLE> v{};
    std::size_t n = 0;
    for (const auto& [da, a] : {std::array<int, 2>{38, 95}, {144, 174}, {179, 189}, {191, 191}, {193, 198}, {248, 255}})
        for (int i = da; i <= a; ++i) v[n++] = static_cast<std::uint8_t>(i);
    return v;
}();
static_assert(COLORI_CONSOLLE.back() == 255);

// l'architrave: tre spie, i display a sette segmenti, la lampada
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 132, 15};
inline constexpr int SPIE = 3;   // acqua a bordo, fuoco, reattore fermo
inline constexpr Rettangolo spia(int k) { return {152 + k * 78, 7, 74, 19}; }
enum Mostra { QUOTA, ASSETTO, NODI, ACQUA, ORA, TEMPO, MOSTRE };
inline constexpr std::array<Rettangolo, MOSTRE> DISPLAY{{{440, 7, 34, 19}, {532, 7, 34, 19}, {608, 7, 42, 19}, {708, 7, 44, 19}, {798, 7, 68, 19}, {912, 7, 18, 19}}};
inline constexpr float GEMMA_ACCESO_X = 942, GEMME_Y = 16.5f;

// ---- in alto: il vetro dello spaccato, con la fascia dei compartimenti sotto la chiglia
inline constexpr Rettangolo MOBILE_SPACCATO{6, 38, 948, 212}, VETRO{16, 46, 928, 196};
inline constexpr Rettangolo SPACCATO{16, 46, 928, 180}, FASCIA{16, 226, 928, 16};

// ---- a sinistra: la lente e i quadranti
inline constexpr Rettangolo MOBILE_LENTE{6, 254, 316, 166}, LENTE{18, 264, 292, 136};
inline constexpr Rettangolo PIASTRA_QUADRANTI{6, 424, 316, 84};
enum Quadrante { Q_QUOTA, Q_ASSETTO, Q_ARIA, Q_BATTERIA, QUADRANTI };
inline constexpr int QUADRANTE_Y = 458, QUADRANTE_R = 25;
inline constexpr int quadrante_x(int k) { return 47 + k * 78; }
inline constexpr double FONDO_QUOTA_M = 600.0, FONDO_ASSETTO = 30.0;   // il fondo scala della quota e, per parte, dell'assetto
inline constexpr double COLLAUDO_M = 290.0, COLLASSO_M = 435.0;                             // del 688: i settori del quadrante (data/motore/scafi)
inline constexpr double angolo_quota(double m) { return -135.0 + 270.0 * m / FONDO_QUOTA_M; }
inline constexpr double angolo_assetto(double g) { return 90.0 * g / FONDO_ASSETTO; }
inline constexpr double angolo_frazione(double u) { return -135.0 + 270.0 * u; }

// ---- al centro: i sistemi, i tasti
inline constexpr Rettangolo PIASTRA_SISTEMI{328, 254, 304, 152}, TARGA_SISTEMI{388, 257, 184, 13};
inline constexpr Rettangolo VETRO_SISTEMI{336, 274, 288, 127};
inline constexpr int SISTEMI_ = 13, RIGA_SISTEMA = 9, PRIMO_SISTEMA = 9;                      // le righe, dal bordo del vetro
inline constexpr Rettangolo riga_sistema(int k) { return {VETRO_SISTEMI.x, VETRO_SISTEMI.y + PRIMO_SISTEMA + k * RIGA_SISTEMA, VETRO_SISTEMI.w, RIGA_SISTEMA}; }
inline constexpr Rettangolo VASCA_TASTI{328, 410, 304, 98};
inline constexpr int TASTI = 15;
inline constexpr Rettangolo tasto(int k) { return {332 + k % 5 * 60, 415 + k / 5 * 31, 56, 27}; }
inline constexpr int MARGINE_TASTO = 2;

// ---- a destra: i compartimenti, lo schermo
inline constexpr Rettangolo PIASTRA_COMPARTIMENTI{638, 254, 316, 118}, TARGA_COMPARTIMENTI{716, 257, 160, 13};
inline constexpr int COMPARTIMENTI = 3, SQUADRE = 3, COMPITI = 3;                             // i tre del 688; le sue tre squadre
inline constexpr int modulo_x(int c) { return 645 + c * 103; }
inline constexpr int MODULO_L = 96;
inline constexpr Rettangolo nome_compartimento(int c) { return {modulo_x(c), 275, MODULO_L, 13}; }
enum Livello { L_ACQUA, L_FUOCO, L_FUMO, L_OSSIGENO, LIVELLI };
inline constexpr Rettangolo livello(int c, int k) { return {modulo_x(c) + 4 + k * 18, 294, 9, 44}; }
struct PuntoStato { int x, y; };
inline constexpr PuntoStato squadra(int c, int k) { return {modulo_x(c) + 86, 300 + k * 17}; }   // una lampada per squadra al lavoro
inline constexpr int SQUADRA_R = 5;
inline constexpr Rettangolo porta(int c) { return {modulo_x(c), 353, MODULO_L, 13}; }
inline constexpr Rettangolo MOBILE{638, 376, 316, 132}, SCHERMO{650, 385, 292, 104};

inline constexpr Rettangolo STRISCIA{14, 516, 932, 16};             // i messaggi, come nelle altre postazioni

}  // namespace m688::posti_stato
