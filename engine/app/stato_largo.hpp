#pragma once
// La postazione Stato del 688 a 960x540, 16:9, 256 colori (roadmap 40, dopo Sonar, Carta, Periscopio, Manovra e Radio): il
// quadro del controllo danni. Lo spaccato del battello (grafica/spaccato) per tutta la larghezza, dietro un vetro; la lente su
// un locale; i sistemi nell'ordine di riparazione; i tre compartimenti coi livelli, le squadre e le porte; lo schermo coi
// rapporti dell'equipaggio.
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
#include "grafica/pagina_squadre.hpp"
#include "grafica/spaccato.hpp"
#include "larga_comune.hpp"
#include "scena_prova.hpp"
#include "stato_largo_posti.hpp"

namespace m688 {

// I sistemi nell'ordine di riparazione e le porte dei compartimenti, dallo stato del battello (app/interfaccia.cpp)
DatiPaginaSquadre dati_squadre(const BattelloDanni& b, int scelto, int cursore, bool alfa);

struct StatoDanniLargo {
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
    std::array<double, posti_stato::COMPARTIMENTI> fumo{};
    enum Compito : std::uint8_t { ripara, tampona, pompa };   // tampona: anche chi spegne
    std::array<std::vector<Compito>, posti_stato::COMPARTIMENTI> al_lavoro;   // una voce per squadra
    double aria = 1.0, batteria = 1.0;               // 0-1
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
    explicit StatoLargo(const std::string& dati);    // <dati>/consolle e <dati>/font; lancia std::runtime_error

    void palette(Palette& p, bool notte) const;
    void disegna(Tela& t, const StatoDanniLargo& s, std::vector<AreaAttiva>* aree = nullptr) const;
    const larga::Caratteri& caratteri() const { return c_; }
    void premi(int tasto) const;                     // il cappuccio va giu' per qualche fotogramma

    enum class Zona : std::uint8_t { nessuna, spaccato, lente, quadrante, sistemi, compartimento, schermo };
    struct Tocco {
        Zona zona = Zona::nessuna;
        int quale = 0;          // quadrante, riga dei sistemi (-1 l'intestazione), compartimento
        int livello = -1;       // compartimento: il tubo toccato
    };
    static Tocco tocco(int x, int y);
    // Il compartimento dello spaccato grande sotto la x della tela, -1 fuori (le casse, l'elica)
    static int compartimento_a(const Spaccato& d, int x);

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
    void area(Rettangolo r, std::string comando) const;
    void luce(Tela& t, const StatoDanniLargo& s, const std::string& pezzo, Rettangolo r, const std::string& nome) const;   // accesa, con la sua scritta
    const Font& sceglie(const std::string& x, int w) const { return larga::largo(c_.i7, x) <= w ? c_.i7 : c_.i5; }
    const ConsolleLarga& consolle(bool notte) const { return notte ? *notte_ : *giorno_; }

    std::shared_ptr<const ConsolleLarga> giorno_, notte_;
    larga::Caratteri c_;
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;               // lo sfondo con le scritte ferme
    mutable std::string base_chiave_;
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
