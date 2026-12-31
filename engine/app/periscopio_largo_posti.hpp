#pragma once
// Le misure della postazione Periscopio del 688 a 960x540 (roadmap 40): la testa del periscopio con l'oculare, il nastro
// dei rilevamenti e le due maniglie al centro; a sinistra lo schermo, il cerchio dei rilevamenti polari e il quadrante
// dell'elevazione; a destra l'esposizione, lo stadimetro e i tasti. Le leggono il generatore dello sfondo
// (strumenti/consolle_periscopio_688) e la stazione (periscopio_largo): un posto solo, cosi' disegno e clic cadono sullo
// stesso pezzo.
#include <array>
#include <cstdint>

#include "grafica/oculare.hpp"
#include "grafica/tela.hpp"

namespace m688::posti_periscopio {

inline constexpr int LARGO = 960, ALTO = 540;

// I colori. La vista tiene i suoi di sempre: 0-15 gli EGA, 96-143 il mare, 144-158 i grigi, 160-174 la rampa dei modi notte,
// 175-198 fuoco e fango, 199-247 il cielo. Gli schermi ne prendono 17 (16-32), la consolle quelli che restano
inline constexpr int I_FOSFORO = 16, N_FOSFORO = 10, I_ROSSO = 26, N_ROSSO = 7;
inline constexpr int N_CONSOLLE = 69;
inline constexpr std::array<std::uint8_t, N_CONSOLLE> COLORI_CONSOLLE = [] {
    std::array<std::uint8_t, N_CONSOLLE> v{};
    std::size_t n = 0;
    for (const auto& [da, a] : {std::array<int, 2>{33, 95}, {248, 253}})
        for (int i = da; i <= a; ++i) v[n++] = static_cast<std::uint8_t>(i);
    return v;
}();
static_assert(COLORI_CONSOLLE.back() == 253);

// l'architrave: tre spie, i display a sette segmenti (l'incasso; la scritta finisce 5 pixel prima), la lampada
inline constexpr Rettangolo TARGA_SISTEMA{12, 9, 106, 15};
inline constexpr int SPIE = 3;   // il periscopio d'attacco, quello di ricerca, l'ESM
inline constexpr Rettangolo spia(int k) { return {126 + k * 58, 7, 52, 19}; }
enum Mostra { PRUA, NODI, QUOTA, MARE, VISIBILITA, ORA, TEMPO, MOSTRE };
inline constexpr std::array<Rettangolo, MOSTRE> DISPLAY{{{338, 7, 34, 19}, {409, 7, 42, 19}, {500, 7, 34, 19}, {573, 7, 18, 19}, {682, 7, 42, 19}, {796, 7, 68, 19}, {912, 7, 18, 19}}};
inline constexpr float GEMMA_ACCESO_X = 942, GEMME_Y = 16.5f;

// al centro: la testa del periscopio. L'oculare e' un cerchio, il monitor della TV uno schermo 4:3
inline constexpr Rettangolo TESTA{234, 36, 492, 474};
inline constexpr int OCCHIO_X = 480, OCCHIO_Y = 287, OCCHIO_R = 202, GOMMA_R = 215;   // la gomma sta fra i due raggi
inline constexpr int TV_Y = 279, TV_MEZZA_L = 212, TV_MEZZA_A = 159;
inline constexpr Rettangolo VISTA_TV{OCCHIO_X - TV_MEZZA_L, TV_Y - TV_MEZZA_A, 2 * TV_MEZZA_L, 2 * TV_MEZZA_A};
// dove la grafica della vista deve disegnare (ParametriOculare::posto)
inline constexpr PostoOculare posto(bool tv) {
    return {OCCHIO_X, tv ? TV_Y : OCCHIO_Y, OCCHIO_R, TV_MEZZA_L, TV_MEZZA_A,
            tv ? VISTA_TV : Rettangolo{OCCHIO_X - OCCHIO_R, OCCHIO_Y - OCCHIO_R, 2 * OCCHIO_R, 2 * OCCHIO_R}, 8, 4, false, false};
}
inline constexpr Rettangolo NASTRO{262, 40, 436, 30};           // il nastro dei rilevamenti: i numeri, e sotto i contatti
inline constexpr int NASTRO_NUMERI = 19;                        // le righe della scala; le altre sono dei contatti
inline constexpr Rettangolo TARGA_NOME{248, 82, 62, 25};        // TYPE 18 / RICERCA
inline constexpr int LAMPADA_X = 688, LAMPADA_Y = 92, LAMPADA_R = 7;   // rossa: la testa e' fuori
inline constexpr std::array<int, 2> MANOPOLA_X{270, 690};       // 0 il filtro, 1 il modo della vista
inline constexpr int MANOPOLA_Y = 473, MANOPOLA_R = 15, SCATTI = 5;
inline constexpr std::array<int, 2> SCRITTA_MANOPOLA{MANOPOLA_X[0] + 24, MANOPOLA_X[1] - 24};   // il nome e la posizione: a destra della prima, a sinistra dell'altra
inline constexpr Rettangolo manopola(int k) { return {MANOPOLA_X[static_cast<std::size_t>(k)] - 18, MANOPOLA_Y - 18, 36, 36}; }

// le maniglie: 0 a sinistra, l'elevazione (si gira); 1 a destra, l'ingrandimento
inline constexpr int GIRI_MANIGLIA = 8;
inline constexpr std::array<Rettangolo, 2> MANIGLIA{{{122, 357, 112, 34}, {726, 357, 112, 34}}};
inline constexpr Rettangolo DISPLAY_ELEVAZIONE{66, 365, 44, 19}, DISPLAY_INGRANDIMENTO{850, 365, 44, 19};

// a sinistra: lo schermo coi suoi fogli, il cerchio polare coi due strumenti a nastro, i display della mira
inline constexpr Rettangolo MOBILE{6, 40, 222, 150}, SCHERMO{17, 51, 200, 120};
inline constexpr Rettangolo PIASTRA_CERCHIO{6, 194, 222, 158};
inline constexpr int CERCHIO_X = 85, CERCHIO_Y = 273, CERCHIO_R = 72;
inline constexpr std::array<Rettangolo, 2> STRUMENTO{{{174, 208, 17, 116}, {203, 208, 17, 116}}};   // 0 il tremolio, 1 la testa sull'acqua
inline constexpr Rettangolo PIASTRA_MIRA{6, 396, 222, 112};
inline constexpr Rettangolo DISPLAY_RILEVAMENTO{14, 412, 88, 32}, DISPLAY_RELATIVO{14, 472, 48, 19}, DISPLAY_CAMPO{72, 472, 30, 19};
inline constexpr int QUADRANTE_X = 126, QUADRANTE_Y = 485, QUADRANTE_R = 82;   // l'elevazione: lo zero a destra, in senso antiorario

// a destra: l'esposizione, lo stadimetro, i tasti
inline constexpr Rettangolo PIASTRA_ESPOSTI{732, 40, 222, 84};
inline constexpr Rettangolo DISPLAY_ESPOSTI{740, 56, 88, 32}, BARRA_ESPOSTI{740, 95, 206, 11};
inline constexpr int LUCI_BARRA = 30;                           // un secondo ognuna
inline constexpr int LUCI_GUARDATA = 4;                         // tre giri d'orizzonte e la ricerca aerea
inline constexpr Rettangolo luce_guardata(int k) { return k < 3 ? Rettangolo{911 + k * 12, 60, 9, 7} : Rettangolo{935, 74, 9, 7}; }
inline constexpr Rettangolo luce_barra(int k) { return {BARRA_ESPOSTI.x + 13 + k * 6, BARRA_ESPOSTI.y + 2, 4, 7}; }
inline constexpr Rettangolo PIASTRA_STADIMETRO{732, 128, 222, 224};
inline constexpr int STADIMETRO_X = 814, STADIMETRO_Y = 223, STADIMETRO_R = 74, DISCO_R = 50, VOLANTINO_R = 21, GIRI_VOLANTINO = 24;
inline constexpr Rettangolo VOLANTINO{STADIMETRO_X - 24, STADIMETRO_Y - 24, 48, 48};
inline constexpr std::array<Rettangolo, 3> DISPLAY_STADIMETRO{{{900, 162, 46, 19}, {900, 204, 46, 19}, {900, 246, 46, 19}}};   // altezza, angolo, distanza
inline constexpr int TASTI = 15;                                // dodici in basso, tre allo stadimetro (H, meno, piu')
inline constexpr Rettangolo tasto(int k) {
    if (k < 12) return {738 + (k % 4) * 54, 402 + (k / 4) * 36, 48, 28};
    return k == 12 ? Rettangolo{742, 316, 74, 26} : Rettangolo{828 + (k - 13) * 34, 316, 26, 26};
}
inline constexpr int MARGINE_TASTO = 3;
inline constexpr Rettangolo VASCA_TASTI{732, 396, 222, 112};
inline constexpr Rettangolo TARGA_STADIMETRO{782, 131, 122, 13};

// la pagina del libretto di riconoscimento, in mano davanti ai pannelli di sinistra
inline constexpr Rettangolo LIBRETTO{12, 38, 210, 340};

inline constexpr Rettangolo STRISCIA{14, 516, 932, 16};         // i messaggi, come al sonar e alla carta

// Quello che cambia di posto fra i due battelli: la testa del 688 al centro, il «Signal» dell'Alfa a sinistra (periscopio_alfa_posti.hpp).
// L'oculare, il monitor e il nastro hanno le stesse misure
struct Posti {
    int occhio_x;
    Rettangolo testa, vista_tv, nastro, targa_nome;
    int lampada_x;
    std::array<int, 2> manopola_x, scritta_manopola;
    std::array<Rettangolo, 2> maniglia;
    Rettangolo display_elevazione, display_ingrandimento, mobile, schermo;
    int cerchio_x, cerchio_y, cerchio_r;
    std::array<Rettangolo, 2> strumento;
    int quadrante_x, quadrante_y, quadrante_r, quadrante_min, quadrante_max;   // la corsa del dito sull'elevazione, gradi
    int stadimetro_x, stadimetro_y, stadimetro_r, disco_r;                      // disco_r 0: niente disco delle altezze
    std::array<Rettangolo, 3> display_stadimetro;
    std::array<Rettangolo, 3> tasti_stadimetro;
    Rettangolo libretto;

    constexpr PostoOculare posto(bool tv) const {
        PostoOculare q = posti_periscopio::posto(tv);
        q.cx += occhio_x - OCCHIO_X;
        q.tela.x += occhio_x - OCCHIO_X;
        return q;
    }
    constexpr Rettangolo manopola(int k) const { return {manopola_x[static_cast<std::size_t>(k)] - 18, MANOPOLA_Y - 18, 36, 36}; }
    constexpr Rettangolo tasto(int k) const { return k < 12 ? posti_periscopio::tasto(k) : tasti_stadimetro[static_cast<std::size_t>(k - 12)]; }
};
inline constexpr Posti DEL_688{OCCHIO_X, TESTA, VISTA_TV, NASTRO, TARGA_NOME, LAMPADA_X, MANOPOLA_X, SCRITTA_MANOPOLA, MANIGLIA, DISPLAY_ELEVAZIONE, DISPLAY_INGRANDIMENTO, MOBILE, SCHERMO,
                               CERCHIO_X, CERCHIO_Y, CERCHIO_R, STRUMENTO, QUADRANTE_X, QUADRANTE_Y, QUADRANTE_R, -12, 78, STADIMETRO_X, STADIMETRO_Y, STADIMETRO_R, DISCO_R, DISPLAY_STADIMETRO,
                               {tasto(12), tasto(13), tasto(14)}, LIBRETTO};

}  // namespace m688::posti_periscopio
