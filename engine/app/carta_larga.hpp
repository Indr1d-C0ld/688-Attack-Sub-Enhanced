#pragma once
// La postazione Carta del 688 a 960x540, 16:9, 256 colori (roadmap 40, dopo il Sonar): il tavolo da carteggio con la carta
// fissata col nastro, il vassoio degli strumenti (chi e' in mano non e' nel vassoio), lo schermo del plottaggio con le sue
// pagine, i dodici tasti, l'ecoscandaglio a carta, le due manopole. Prende tutto lo schermo, pannello compreso.
//
// Lo stato e i comandi restano quelli della stazione Navigazione (CartaGiocatore, InterfacciaMissione): qui c'e' il disegno
// del tavolo e di quello che gli sta attorno; il foglio lo disegna chi chiama, con app/carta, dentro posti_carta::CARTA.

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
    explicit CartaLarga(const std::string& dati);   // <dati>/consolle e <dati>/font; lancia std::runtime_error

    void palette(Palette& p, StileCarta stile, bool notte, bool pagina_fondale) const;
    // Su una tela LARGO x ALTO: il tavolo, `foglio` che disegna in posti_carta::CARTA, e quello che sta sopra il foglio
    void disegna(Tela& t, const StatoCartaLarga& s, const std::function<void(Tela&)>& foglio, std::vector<AreaAttiva>* aree = nullptr) const;
    const larga::Caratteri& caratteri() const { return c_; }
    void premi(int tasto) const;                    // il cappuccio 0-11 (12: CENTRA) va giu' per qualche fotogramma
    static int larghezza_schermo() { return posti_carta::SCHERMO.w; }

    enum class Zona : std::uint8_t { nessuna, carta, manopola, schermo };
    struct Tocco {
        Zona zona = Zona::nessuna;
        int quale = 0, verso = 0;                   // manopola: 0 la scala, 1 i minuti; la meta' sinistra -1, la destra +1
    };
    static Tocco tocco(int x, int y);

private:
    void base(Tela& t, const StatoCartaLarga& s) const;
    void architrave(Tela& t, const StatoCartaLarga& s) const;
    void vassoio(Tela& t, const StatoCartaLarga& s) const;
    void tasti(Tela& t, const StatoCartaLarga& s) const;
    void ecoscandaglio(Tela& t, const StatoCartaLarga& s) const;
    void manopole(Tela& t, const StatoCartaLarga& s) const;
    void schermo(Tela& t, const StatoCartaLarga& s) const;
    void ombra_del_bordo(Tela& t, const StatoCartaLarga& s) const;
    void area(Rettangolo r, std::string comando) const;
    const ConsolleLarga& consolle(bool notte) const { return notte ? *notte_ : *giorno_; }

    std::shared_ptr<const ConsolleLarga> giorno_, notte_;
    larga::Caratteri c_;
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;              // lo sfondo con le scritte ferme
    mutable std::string base_chiave_;
    mutable std::string ombra_chiave_;
    mutable std::array<std::array<std::uint8_t, 256>, 2> ombre_{};   // ogni colore del foglio in penombra e in ombra
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
