#pragma once
// Le misure della postazione Carta del 688 a 960x540 (roadmap 40): il tavolo da carteggio con la carta e il vassoio degli
// strumenti, lo schermo del plottaggio, i tasti, l'ecoscandaglio, le manopole. Le leggono il generatore dello sfondo
// (strumenti/consolle_carta_688) e la stazione (carta_larga): un posto solo, cosi' disegno e clic cadono sullo stesso pezzo.
#include <array>
#include <cstdint>

#include "grafica/tela.hpp"

namespace m688::posti_carta {

inline constexpr int LARGO = 960, ALTO = 540;

// I colori. La carta tiene i suoi di sempre: 0-15 gli EGA, 48-79 la terra, 96-143 l'acqua, 199-231 i simboli. Gli schermi
// ne prendono 20 (16-35), la consolle quelli che restano, sparsi
inline constexpr int I_FOSFORO = 16, N_FOSFORO = 12, I_ROSSO = 28, N_ROSSO = 8;
inline constexpr int N_CONSOLLE = 107;
inline constexpr std::array<std::uint8_t, N_CONSOLLE> COLORI_CONSOLLE = [] {
    std::array<std::uint8_t, N_CONSOLLE> v{};
    std::size_t n = 0;
    for (const auto& [da, a] : {std::array<int, 2>{36, 47}, {80, 95}, {144, 198}, {232, 255}})
        for (int i = da; i <= a; ++i) v[n++] = static_cast<std::uint8_t>(i);
    return v;
}();
static_assert(COLORI_CONSOLLE.back() == 255);

// il tavolo: il bordo di legno, la carta, il vassoio con le targhette sotto
inline constexpr Rettangolo TAVOLO{5, 38, 714, 471}, CARTA{18, 50, 688, 392};
inline constexpr Rettangolo VASSOIO{18, 450, 688, 37}, TARGHETTE{18, 488, 688, 12};
// gli attrezzi del vassoio, ognuno nel suo scomparto: chi e' in mano non e' nel vassoio
enum Attrezzo { RIGHELLO, MATITE, COMPASSO, CRONOMETRO, REGOLO, GOMMA, ATTREZZI };
inline constexpr std::array<int, ATTREZZI + 1> SCOMPARTI{18, 188, 296, 400, 462, 624, 706};
inline constexpr Rettangolo scomparto(int k) {
    const auto i = static_cast<std::size_t>(k);
    return {SCOMPARTI[i] + 1, VASSOIO.y, SCOMPARTI[i + 1] - SCOMPARTI[i] - 2, VASSOIO.h};
}
inline constexpr int CRONO_X = 431, CRONO_Y = 470, CRONO_R = 13;   // il quadrante: le lancette le mette il gioco

// l'architrave: tre spie, i display a sette segmenti (l'incasso; la scritta finisce 5 pixel prima)
inline constexpr int SPIE = 3;
inline constexpr Rettangolo spia(int k) { return {126 + k * 58, 7, 52, 19}; }
enum Mostra { PRUA, NODI, QUOTA, LATITUDINE, LONGITUDINE, ORA, TEMPO, MOSTRE };
inline constexpr std::array<Rettangolo, MOSTRE> DISPLAY{{{338, 7, 34, 19}, {409, 7, 42, 19}, {500, 7, 34, 19}, {566, 7, 74, 19}, {672, 7, 80, 19}, {796, 7, 68, 19}, {912, 7, 18, 19}}};
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 106, 15};
inline constexpr float GEMMA_ACCESO_X = 942, GEMME_Y = 16.5f;

// a destra: lo schermo del plottaggio, i tasti, l'ecoscandaglio, le due manopole coi loro display, il tasto CENTRA
inline constexpr Rettangolo MOBILE{726, 41, 228, 220}, SCHERMO{738, 53, 204, 188};
inline constexpr int TASTI = 12;
inline constexpr Rettangolo tasto(int k) { return {731 + (k % 3) * 74, 270 + (k / 3) * 31, 70, 26}; }
inline constexpr int MARGINE_TASTO = 3;
inline constexpr Rettangolo VASCA_TASTI{726, 264, 228, 130};
inline constexpr Rettangolo ECO{726, 398, 124, 110}, CARTA_ECO{734, 406, 108, 70}, DISPLAY_ECO{802, 483, 40, 19};
inline constexpr Rettangolo POMELLI{854, 398, 100, 110};
inline constexpr std::array<int, 2> MANOPOLA_X{880, 928};   // 0 la scala, 1 i minuti della proiezione
inline constexpr int MANOPOLA_Y = 421, MANOPOLA_R = 13, SCATTI = 29;
inline constexpr Rettangolo manopola(int k) { return {MANOPOLA_X[static_cast<std::size_t>(k)] - 16, MANOPOLA_Y - 16, 32, 32}; }
inline constexpr std::array<Rettangolo, 2> DISPLAY_POMELLI{{{867, 455, 26, 18}, {915, 455, 26, 18}}};
inline constexpr Rettangolo CENTRA{863, 480, 82, 20};

inline constexpr Rettangolo STRISCIA{14, 516, 932, 16};   // i messaggi, come al sonar

// Quello che cambia di posto fra i due battelli: il tavolo del 688 e il plottatore «Sozh» dell'Alfa (carta_alfa_posti.hpp).
// Il foglio e lo schermo hanno le stesse misure: le pagine e la carta non sanno su quale battello stanno
struct Posti {
    Rettangolo carta, schermo, mobile, vasca, eco, carta_eco, display_eco, centra;
    std::array<int, ATTREZZI + 1> scomparti;
    int crono_x, crono_y;
    Rettangolo primo_tasto;                 // gli altri ogni 74 e 31 pixel
    std::array<int, 2> manopola_x;
    int manopola_y;
    std::array<Rettangolo, 2> display_pomelli;

    constexpr Rettangolo tasto(int k) const { return {primo_tasto.x + (k % 3) * 74, primo_tasto.y + (k / 3) * 31, primo_tasto.w, primo_tasto.h}; }
    constexpr Rettangolo scomparto(int k) const {
        const auto i = static_cast<std::size_t>(k);
        return {scomparti[i] + 1, VASSOIO.y, scomparti[i + 1] - scomparti[i] - 2, VASSOIO.h};
    }
    constexpr Rettangolo manopola(int k) const { return {manopola_x[static_cast<std::size_t>(k)] - 16, manopola_y - 16, 32, 32}; }
};
inline constexpr Posti DEL_688{CARTA, SCHERMO, MOBILE, VASCA_TASTI, ECO, CARTA_ECO, DISPLAY_ECO, CENTRA, SCOMPARTI, CRONO_X, CRONO_Y, posti_carta::tasto(0), MANOPOLA_X, MANOPOLA_Y, DISPLAY_POMELLI};

}  // namespace m688::posti_carta
