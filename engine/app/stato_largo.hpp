#pragma once
// La postazione Stato a 960x540, 16:9, 256 colori (roadmap 40, dopo Sonar, Carta, Periscopio, Manovra e Radio): il
// quadro del controllo danni. Lo spaccato del battello (grafica/spaccato) per tutta la larghezza, dietro un vetro; la lente su
// un locale; i sistemi nell'ordine di riparazione; i tre compartimenti coi livelli, le squadre e le porte; lo schermo coi
// rapporti dell'equipaggio.
//
// Sull'Alfa il pulto e' quello di «Ritm» (app/stato_largo_alfa.cpp, misure in stato_alfa_posti.hpp): in piu' il sinottico dei
// tredici sistemi, le finestre d'avaria, il televisore in bianco e nero al posto della lente.
//
// La classe disegna uno StatoDanniLargo e dice che cosa sta sotto un clic: i danni restano quelli di sempre
// (nucleo/battello, missioni/danni_sottomarini) e li mette insieme app/interfaccia_stato_largo.cpp.

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "consolle_larga.hpp"
#include "grafica/font.hpp"
#include "grafica/pagina_squadre.hpp"
#include "grafica/spaccato.hpp"
#include "larga_comune.hpp"
#include "scena_prova.hpp"
#include "stato_largo_posti.hpp"

namespace m688 {

// I sistemi nell'ordine di riparazione e le porte dei compartimenti, dallo stato del battello (app/interfaccia.cpp)
DatiPaginaSquadre dati_squadre(const BattelloDanni& b, int scelto, int cursore, bool alfa);

struct StatoDanniLargo {
    static constexpr std::size_t LOCALI = 6;         // i compartimenti: tre sul 688, sei sull'Alfa
    double ora_utc_s = 0.0, compressione = 1.0;
    double quota_m = 0.0, assetto = 0.0, nodi = 0.0, acqua_t = 0.0;   // la quota di chi legge, gradi con la prua in su positivi
    bool notte = false;                              // la luce rossa
    double tempo_s = 0.0;                            // per quello che lampeggia
    std::array<bool, posti_stato::SPIE> spie{};      // acqua a bordo, fuoco, reattore fermo
    // ---- lo spaccato
    const Spaccato* disegno = nullptr;
    StatoSpaccato danni;
    bool automatico = true;                          // la lente segue il locale piu' colpito
    // ---- i sistemi e i compartimenti: `squadre.scelto` e' il compartimento della lente
    DatiPaginaSquadre squadre;
    std::array<double, LOCALI> fumo{};
    enum Compito : std::uint8_t { ripara, tampona, pompa };   // tampona: anche chi spegne
    std::array<std::vector<Compito>, LOCALI> al_lavoro;   // una voce per squadra
    double aria = 1.0, batteria = 1.0;               // 0-1
    // ---- il sinottico dell'Alfa: quanto rende ogni sistema, nell'ordine di Sistema
    std::array<double, posti_stato::SISTEMI_> impianti{};
    double potenza = 0.0, temperatura = 0.0;         // 0-1, gradi del primario
    enum Avaria : std::uint8_t { calore, fumo_nei_locali, ossigeno, aria_bassa, batteria_bassa, scafo, AVARIE };
    std::array<bool, AVARIE> avarie{};
    // ---- i tasti e lo schermo
    enum Luce { spento, acceso, avviso };
    struct Tasto {
        std::string lettera, nome, sotto, comando;
        Luce luce = spento;
    };
    std::array<Tasto, posti_stato::TASTI> tasti;
    std::vector<std::pair<std::string, bool>> linguette;
    std::vector<RigaSchermo> righe;
    std::string allarme;                             // l'allarme siluro, sopra lo spaccato
    bool allarme_rosso = false, allarme_acceso = false;
    larga::Messaggi messaggi;
    const std::vector<std::pair<double, std::string>>* registro = nullptr;
};

class StatoLargo {
public:
    explicit StatoLargo(const std::string& dati, BattelloTema battello = BattelloTema::usa688);   // <dati>/consolle e <dati>/font; lancia std::runtime_error

    void palette(Palette& p, bool notte) const;
    void disegna(Tela& t, const StatoDanniLargo& s, std::vector<AreaAttiva>* aree = nullptr) const;
    const larga::Caratteri& caratteri() const { return c_; }
    void premi(int tasto) const;                     // il cappuccio va giu' per qualche fotogramma

    enum class Zona : std::uint8_t { nessuna, spaccato, lente, quadrante, sistemi, compartimento, schermo, impianto, strumento, avaria };
    struct Tocco {
        Zona zona = Zona::nessuna;
        int quale = 0;          // quadrante, riga dei sistemi (-1 l'intestazione), compartimento; sull'Alfa anche impianto (Sistema), strumento, avaria
        int livello = -1;       // compartimento: il tubo toccato
    };
    static Tocco tocco(int x, int y, bool alfa = false);
    // Il compartimento dello spaccato grande sotto la x della tela, -1 fuori (le casse, l'elica)
    static int compartimento_a(const Spaccato& d, int x, bool alfa = false);

private:
    using Rgb = ConsolleLarga::Rgb;
    void base(Tela& t, const StatoDanniLargo& s) const;
    void architrave(Tela& t, const StatoDanniLargo& s) const;
    void spaccato(Tela& t, const StatoDanniLargo& s) const;
    void lente(Tela& t, const StatoDanniLargo& s) const;
    void quadranti(Tela& t, const StatoDanniLargo& s) const;
    void sistemi(Tela& t, const StatoDanniLargo& s) const;
    void compartimenti(Tela& t, const StatoDanniLargo& s) const;
    void tasti(Tela& t, const StatoDanniLargo& s) const;
    // ---- l'Alfa (stato_largo_alfa.cpp)
    static Tocco tocco_alfa(int x, int y);
    void palette_alfa(Palette& p) const;
    void disegna_alfa(Tela& t, const StatoDanniLargo& s) const;
    void base_alfa(Tela& t) const;
    void architrave_alfa(Tela& t, const StatoDanniLargo& s) const;
    void spaccato_alfa(Tela& t, const StatoDanniLargo& s) const;
    void sinottico(Tela& t, const StatoDanniLargo& s) const;
    void televisore(Tela& t, const StatoDanniLargo& s) const;
    void quadranti_alfa(Tela& t, const StatoDanniLargo& s) const;
    void otsek(Tela& t, const StatoDanniLargo& s) const;
    void registro_sistemi(Tela& t, const StatoDanniLargo& s) const;
    void finale(Tela& t, const StatoDanniLargo& s, Rettangolo vetro) const;   // l'allarme siluro, la striscia, il registro
    void area(Rettangolo r, std::string comando) const;
    void luce(Tela& t, const StatoDanniLargo& s, const std::string& pezzo, Rettangolo r, const std::string& nome) const;   // accesa, con la sua scritta
    const Font& sceglie(const std::string& x, int w) const { return larga::largo(c_.i7, x) <= w ? c_.i7 : c_.i5; }
    const ConsolleLarga& consolle(bool notte) const { return notte ? *notte_ : *giorno_; }

    std::shared_ptr<const ConsolleLarga> giorno_, notte_;
    larga::Caratteri c_;
    bool alfa_ = false;
    std::optional<Font> stampino_;                   // le scritte dell'Alfa
    std::array<std::uint8_t, 256> grigi_{};          // per ogni colore dello spaccato, il grigio del televisore
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;               // lo sfondo con le scritte ferme
    mutable std::string base_chiave_;
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
