#pragma once
// Grafica generata con PixelLab (17/11/2026): gli sfondi delle centrali (F9) e i ritratti dei comandanti. Di base
// nell'Enhanced dal 18/11/2026 (scelta dell'utente); mai nel classico; --grafica-procedurale o [schermo] grafica =
// "procedurale" in preferenze.toml tornano alla grafica disegnata dal codice. Spenta (attiva() nullo), tutto come prima.
//
// Asset in data/motore/immagini/pixellab (CREDITI.md): immagini .img (IMG1, indici locali) e pixellab.toml con i colori,
// le targhette, le spie, gli schermi, le aree cliccabili e, per ogni ritratto, dove il gioco disegna i gradi e i
// distintivi (coordinate di riferimento 176 x 232, come disegna_ritratto).
//
// Palette: lo sfondo della centrale va negli indici 96-143 (il mare della vista, che la centrale copre tutta); la notte
// del 688 e' lo stesso sfondo ricolorato in rosso morbido, spie e schermi verdi restano accesi. I ritratti condividono
// una palette sola, negli indici delle rampe che usa solo il ritratto procedurale (pelle, capelli, occhi, fondale,
// kaki, labbra, iride, guance): oro, argento, smalti, nastrini e nero restano al gioco per gradi e decorazioni.

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "grafica/riscala.hpp"   // ImmagineIndicizzata
#include "grafica/sale.hpp"      // Pulto, BattelloTema
#include "nucleo/fascicolo.hpp"  // Marina

namespace m688::pixellab {

using Rgb = std::array<std::uint8_t, 3>;

// --- centrali ---
inline constexpr int PRIMO_SFONDO = 96, N_SFONDO = 48;   // indici 96-143

struct Targhetta {
    std::string testo;
    Rettangolo r;
    bool piastra = false;   // false: scritta sulla piastra vuota dell'immagine; true: il gioco disegna anche la piastra
};
struct Spia {
    Rettangolo r;
    ColoreLampada colore = ColoreLampada::verde;
    double periodo_s = 0.0;   // 0: sempre accesa; < 0: sempre spenta; altrimenti lampeggia (accesa per 3/4 del periodo)
    double fase = 0.0;        // 0-1
};
struct SchermoTondo {
    int cx = 0, cy = 0, r = 0;
    double giro_s = 4.0;      // il pennello del radar: un giro ogni giro_s secondi
};
struct AreaCentrale {
    Pulto pulto = Pulto::governo;
    Rettangolo r;
    std::string comando;
};
struct Centrale {
    ImmagineIndicizzata sfondo;   // indici 0..colori.size()-1
    std::vector<Rgb> colori;      // di giorno
    std::vector<Targhetta> targhette;
    std::vector<Spia> spie;
    std::vector<SchermoTondo> tondi;
    std::vector<Rettangolo> schermi;   // CRT rettangolari: righe di testo che scorrono
    std::vector<AreaCentrale> aree;
};

// --- ritratti ---
struct Spallina {   // l'asse della controspallina VMF, dal bottone (a, verso il collo) alla spalla (b)
    double ax = 0, ay = 0, bx = 0, by = 0, mezza = 6.0;
};
struct Ancore {   // coordinate di riferimento 176 x 232
    double barretta_x = 122, barretta_y = 204;   // centro e fondo della barretta (petto sinistro); i dolphins sopra
    double destro_x = 44, destro_y = 190;        // petto destro: Command at Sea (USN), rombo e distintivo (VMF)
    Spallina spalla_sx, spalla_dx;               // VMF: a sinistra e a destra nell'immagine
};
struct RitrattoPL {
    std::string nome;
    Marina marina = Marina::usn;
    std::string volto;    // la serie: lo stesso uomo a eta' diverse
    int eta = 40;
    bool foglie = false;  // foglie di quercia sulla visiera (ufficiali superiori, dal grado 5)
    ImmagineIndicizzata im;   // 176 x 232, indici nella palette dei ritratti
    Ancore a;
};

struct Grafica {
    Centrale centrale_688, centrale_alfa;
    std::vector<Rgb> colori_ritratti;   // palette condivisa, al piu' slot_ritratti().size()
    std::vector<RitrattoPL> ritratti;
    const Centrale& centrale(BattelloTema b) const { return b == BattelloTema::alfa ? centrale_alfa : centrale_688; }
};

// Carica cartella/pixellab.toml e le immagini; std::runtime_error se manca qualcosa o i numeri non tornano
Grafica carica(const std::string& cartella);
// Come carica, ma senza eccezioni: vuoto se i file mancano o non vanno (il gioco ripiega sulla grafica del codice);
// `errore`, se c'e', riceve il motivo
std::optional<Grafica> carica_se_c_e(const std::string& cartella, std::string* errore = nullptr);
// La grafica di prova accesa (nullptr: spenta, il predefinito)
const Grafica* attiva();
void attiva(const Grafica* g);

// Gli indici della palette dove vanno i colori dei ritratti, in ordine
const std::vector<int>& slot_ritratti();
// Il colore di notte di uno sfondo: luce rossa del 688; l'Alfa attenuata, piu' scura e un po' piu' fredda. I colori accesi
// (fosfori e spie verdi, spie rosse e ambra sature) restano come di giorno
Rgb notte(Rgb c);
Rgb notte_alfa(Rgb c);
// Scrive i colori dello sfondo della centrale negli indici 96-143, di notte ricolorati (notte o notte_alfa)
void applica_centrale(Palette& p, const Grafica& g, BattelloTema b, bool di_notte);
// La luce della vista dell'ultimo fotogramma (0 notte, 1 giorno), che la scrive chi la calcola (main, componi): la
// centrale la usa per la notte. 1 se nessuno l'ha scritta
void luce_vista(double l);
double luce_vista();
// Scrive la palette condivisa dei ritratti
void applica_ritratti(Palette& p, const Grafica& g);

// Il ritratto per marina, seme ed eta': la serie (volto) dal seme, l'eta' piu' vicina, la visiera del grado
// (foglie dal grado 5); nullptr se la marina non ne ha
const RitrattoPL* scegli_ritratto(const Grafica& g, Marina m, std::uint32_t seme, int eta, int grado);

}  // namespace m688::pixellab
