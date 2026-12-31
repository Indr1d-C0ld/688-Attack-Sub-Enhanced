#pragma once
// La postazione Carta a 960x540, 16:9, 256 colori (roadmap 40, dopo il Sonar). Quella del 688: il tavolo da carteggio con la carta
// fissata col nastro, il vassoio degli strumenti (chi e' in mano non e' nel vassoio), lo schermo del plottaggio con le sue
// pagine, i dodici tasti, l'ecoscandaglio a carta, le due manopole. Prende tutto lo schermo, pannello compreso. L'Alfa ha
// il plottatore «Sozh» (app/carta_larga_alfa): lo stesso stato e gli stessi comandi, un'altra stazione attorno.
//
// Lo stato e i comandi restano quelli della stazione Navigazione (CartaGiocatore, InterfacciaMissione): qui c'e' il disegno
// del tavolo e di quello che gli sta attorno; il foglio lo disegna chi chiama, con app/carta, dentro posti().carta.

#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "carta_larga_posti.hpp"
#include "consolle_larga.hpp"
#include "larga_comune.hpp"
#include "nucleo/carta_giocatore.hpp"
#include "scena_prova.hpp"

namespace m688 {

struct StatoCartaLarga {
    double ora_utc_s = 0.0, prua = 0.0, nodi = 0.0, quota_m = 0.0, compressione = 1.0;
    std::optional<std::pair<double, double>> dove;   // latitudine e longitudine, dove il battello crede di essere
    std::array<bool, posti_carta::SPIE> spie{};      // il pilota, un punto nave in corso, l'ecoscandaglio che ha appena battuto
    bool notte = false;                              // la luce rossa
    std::optional<std::pair<int, int>> battello;     // dove cade sul foglio, in pixel della tela: ci va il pennino del Sozh
    bool deriva = false;                             // la posizione e' incerta piu' di un miglio: la spia del Sozh
    StileCarta stile = StileCarta::vga;
    bool pagina_fondale = false;                     // sul foglio c'e' il quadro del fondale: la palette lo segue
    enum Luce { spento, acceso, avviso };
    struct Tasto {
        std::string lettera, nome, sotto, comando;   // senza nome il cappuccio e' muto
        Luce luce = spento;
    };
    std::array<Tasto, posti_carta::TASTI> tasti;
    std::array<Tasto, posti_carta::ATTREZZI> attrezzi;   // `luce` accesa: in mano
    double cronometro_s = 0.0;                       // dall'ultimo evento segnato
    int fattore = 3, minuti = 10;
    bool spostata = false;                           // il foglio non e' piu' centrato sul battello: CENTRA si accende
    // l'ecoscandaglio: gli ultimi sondaggi (secondi fa, metri sotto la chiglia; negativo: nessun eco)
    std::vector<std::pair<double, double>> sondaggi;
    double eco_finestra_s = 1800.0;
    // lo schermo del plottaggio
    std::vector<std::pair<std::string, bool>> linguette;   // l'ultima e' lo strumento aperto, se c'e'
    std::vector<RigaSchermo> righe;
    larga::Messaggi messaggi;
    const std::vector<std::pair<double, std::string>>* registro = nullptr;
};

class CartaLarga {
public:
    // <dati>/consolle e <dati>/font; lancia std::runtime_error
    explicit CartaLarga(const std::string& dati, BattelloTema battello = BattelloTema::usa688);
    const posti_carta::Posti& posti() const { return po_; }

    void palette(Palette& p, StileCarta stile, bool notte, bool pagina_fondale) const;
    // Su una tela LARGO x ALTO: il tavolo, `foglio` che disegna in posti().carta, e quello che sta sopra il foglio
    void disegna(Tela& t, const StatoCartaLarga& s, const std::function<void(Tela&)>& foglio, std::vector<AreaAttiva>* aree = nullptr) const;
    const larga::Caratteri& caratteri() const { return c_; }
    void premi(int tasto) const;                    // il cappuccio 0-11 (12: CENTRA) va giu' per qualche fotogramma

    enum class Zona : std::uint8_t { nessuna, carta, manopola, schermo };
    struct Tocco {
        Zona zona = Zona::nessuna;
        int quale = 0, verso = 0;                   // manopola: 0 la scala, 1 i minuti; la meta' sinistra -1, la destra +1
    };
    Tocco tocco(int x, int y) const;

private:
    void base(Tela& t, const StatoCartaLarga& s) const;
    // il plottatore dell'Alfa: le scritte ferme, le spie e le lampade a cifre, i contatori a tamburo, il carrello col pennino
    void base_alfa(const ConsolleLarga& k) const;
    void architrave_alfa(Tela& t, const StatoCartaLarga& s) const;
    void contatori_alfa(Tela& t, const StatoCartaLarga& s) const;
    void carrello_alfa(Tela& t, const StatoCartaLarga& s) const;
    void cifre(Tela& t, Rettangolo r, const std::string& valore) const;   // a sette segmenti, o le lampade dell'Alfa
    void architrave(Tela& t, const StatoCartaLarga& s) const;
    void vassoio(Tela& t, const StatoCartaLarga& s) const;
    void tasti(Tela& t, const StatoCartaLarga& s) const;
    void ecoscandaglio(Tela& t, const StatoCartaLarga& s) const;
    void manopole(Tela& t, const StatoCartaLarga& s) const;
    void schermo(Tela& t, const StatoCartaLarga& s) const;
    void ombra_del_bordo(Tela& t, const StatoCartaLarga& s) const;
    void area(Rettangolo r, std::string comando) const;
    const ConsolleLarga& consolle(bool notte) const { return notte ? *notte_ : *giorno_; }

    const bool alfa_;
    const posti_carta::Posti& po_;
    std::shared_ptr<const ConsolleLarga> giorno_, notte_;   // sull'Alfa la stessa: il posto centrale non passa al rosso
    std::optional<Font> stampino_;                  // le scritte dei pulti sovietici
    larga::Caratteri c_;
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;              // lo sfondo con le scritte ferme
    mutable std::string base_chiave_;
    mutable std::string ombra_chiave_;
    mutable std::array<std::array<std::uint8_t, 256>, 2> ombre_{};   // ogni colore del foglio in penombra e in ombra
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
