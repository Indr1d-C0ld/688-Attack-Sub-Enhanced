#pragma once
// La postazione Radio del 688 a 960x540, 16:9, 256 colori (roadmap 40, dopo Sonar, Carta, Periscopio e Manovra): il
// ricevitore ESM AN/WLR-8 con la panoramica delle bande, la scansione del radar scelto e il tubo dei rilevamenti; il
// sinottico delle antenne; la telescrivente con la carta che scorre; lo schermo coi fogli; l'orologio coi settori di
// silenzio, le regole d'ingaggio, il trasmettitore, il satellite e le boe SLOT. Quella dell'Alfa (radio_larga_alfa.cpp) e' il
// pulto unico di «Molnija» e «Bulava», con la sezione «Bukhta».
//
// La classe disegna uno StatoRadioLarga e dice che cosa sta sotto un clic: la sala radio, l'ESM e gli ordini restano quelli
// di sempre (nucleo/radio, nucleo/elettronica, StazioneRadio) e li mette insieme app/interfaccia_radio_larga.cpp.

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "consolle_larga.hpp"
#include "larga_comune.hpp"
#include "radio_larga_posti.hpp"
#include "scena_prova.hpp"

namespace m688 {

// Una riga stampata sulla carta della telescrivente
struct RigaCarta {
    enum Tipo : std::uint8_t { nero, forte, rosso, grigio, taglio };   // forte: battuta due volte; taglio: la riga di trattini
    std::string testo;
    Tipo tipo = nero;
    int messaggio = -1;              // il posto nell'archivio (0 il piu' recente), -1 la striscia in arrivo
    std::string timbro;              // un timbro di gomma a destra, sopra la riga
    bool timbro_rosso = false;
};

struct StatoRadioLarga {
    double ora_utc_s = 0.0, compressione = 1.0;
    double prua = 0.0, nodi = 0.0, quota_m = 0.0;
    bool notte = false;                              // la luce rossa
    double tempo_s = 0.0;                            // per quello che lampeggia e si muove
    int persi = 0;                                   // i buchi nella serie
    double finestra_s = -1.0;                        // secondi alla prossima finestra di comunicazione, -1 senza
    bool finestra_aperta = false;
    std::array<bool, posti_radio::SPIE> spie{};      // un messaggio in arrivo, la minaccia, si trasmette
    // ---- l'ESM
    struct Eco {                                     // un radar intercettato
        double posto = 0.0;                          // lungo la panoramica, 0-1
        double rilevamento = 0.0, errore = 0.0;      // gradi veri
        int ampiezza = 1;                            // 1-5
        int rischio = 0;                             // 0 sicuro, 1 attenzione, 2 minaccia
        double acceso = 1.0;                         // la traccia che svanisce dopo il passaggio del fascio
    };
    bool esm = false;                                // l'albero e' fuori e il ricevitore sente
    std::vector<Eco> echi;
    int eco_scelto = -1;
    std::array<bool, posti_radio::BANDE> bande{};
    int banda_scelta = -1;                           // il filtro dell'elenco, -1 tutte
    double scansione_s = 0.0, fase = 0.0;            // il giro del radar scelto e a che punto e' il fascio; 0: niente traccia
    double sentito_da_s = 0.0, sentito_a_s = 0.0;    // da quanto tempo lo si sente e da quanto tace: fuori di li' niente lobi
    double finestra_tempo_s = 12.0;                  // quanto tempo sta nella traccia di sotto
    std::string scritta_tempo, scritta_periodo;      // sopra e a destra della traccia
    std::vector<RigaSchermo> intercetti;
    std::array<double, 3> giri{};                    // le manopole: la traccia, la scala dei tempi, il ritardo della boa
    // ---- le antenne e i ricevitori
    double albero = 0.0, periscopio = 0.0;           // alzata, 0-1
    double filo = 0.0, filo_m = 0.0;                 // il cavo fuori, 0-1 e metri
    bool filo_rotto = false, filo_muove = false;
    int boa = 0;                                     // 0 nessuna, 1 una aspetta di trasmettere (lampeggia)
    bool satellite = false;                          // si vede dal battello
    std::array<bool, 2> leve{};                      // l'antenna, il filo
    std::array<double, posti_radio::STRUMENTI> strumenti{};   // VLF, HF, UHF, copia, potenza: 0-1
    // ---- la telescrivente
    const std::vector<RigaCarta>* carta = nullptr;   // tutto il rotolo, il piu' vecchio in alto
    int riga_alta = 0;                               // la prima riga che si vede
    int messaggio_scelto = -1;
    double carrello = 0.0;                           // la testina lungo la riga, 0-1
    bool batte = false;                              // sta scrivendo
    std::array<bool, posti_radio::LUCI_TELEX> luci_telex{};
    // ---- a destra
    double finestra_da_h = -1.0, finestra_a_h = -1.0;   // la finestra sul quadrante, ore Z; -1 senza
    std::array<int, posti_radio::CATEGORIE> roe{-1, -1, -1, -1, -1};   // 0 libero, 1 stretto, 2 trattenuto, -1 non si sa
    std::array<bool, posti_radio::CATEGORIE> roe_dubbia{};
    int tipo = 0;                                    // che cosa si trasmette
    std::string durata, via;
    int via_colore = 0;                              // 0 verde, 1 giallo, 2 rosso
    bool in_onda = false;
    int guardia = 0;                                 // 0 chiusa, 1 aperta, 2 il pulsante a fondo
    double scarico = -1.0;                           // dal satellite, 0-1
    int boe = 0;
    std::string ritardo;
    // ---- i tasti e lo schermo
    enum Luce { spento, acceso, avviso };
    struct Tasto {
        std::string lettera, nome, sotto, comando;
        Luce luce = spento;
    };
    std::array<Tasto, posti_radio::TASTI> tasti;
    std::vector<std::pair<std::string, bool>> linguette;
    std::vector<RigaSchermo> righe;
    std::string allarme;                             // l'allarme siluro, sopra la carta
    bool allarme_rosso = false, allarme_acceso = false;
    larga::Messaggi messaggi;
    const std::vector<std::pair<double, std::string>>* registro = nullptr;
};

class RadioLarga {
public:
    explicit RadioLarga(const std::string& dati, BattelloTema battello = BattelloTema::usa688);    // <dati>/consolle e <dati>/font; lancia std::runtime_error

    void palette(Palette& p, bool notte) const;
    void disegna(Tela& t, const StatoRadioLarga& s, std::vector<AreaAttiva>* aree = nullptr) const;
    const larga::Caratteri& caratteri() const { return c_; }
    void premi(int tasto) const;                     // il cappuccio va giu' per qualche fotogramma

    enum class Zona : std::uint8_t { nessuna, panoramica, tempo, mirino, manopola, elenco, carta, schermo, selettore, contametri, ritardo };
    struct Tocco {
        Zona zona = Zona::nessuna;
        int quale = 0, verso = 0;   // manopola: quale, e la meta' toccata -1 o +1; selettore: il tipo
        double valore = 0.0;        // panoramica: 0-1; mirino: gradi dalla prua
    };
    static Tocco tocco(int x, int y, bool alfa = false);

private:
    using Rgb = ConsolleLarga::Rgb;
    static Tocco tocco_alfa(int x, int y);
    void base(Tela& t, const StatoRadioLarga& s) const;
    void architrave(Tela& t, const StatoRadioLarga& s) const;
    void esm(Tela& t, const StatoRadioLarga& s) const;
    void antenne(Tela& t, const StatoRadioLarga& s) const;
    void carta(Tela& t, const StatoRadioLarga& s) const;
    void orologio(Tela& t, const StatoRadioLarga& s) const;
    void regole(Tela& t, const StatoRadioLarga& s) const;
    void trasmettitore(Tela& t, const StatoRadioLarga& s) const;
    void basso(Tela& t, const StatoRadioLarga& s) const;
    void tasti(Tela& t, const StatoRadioLarga& s) const;
    // l'Alfa (radio_larga_alfa.cpp)
    void base_alfa(Tela& t, const StatoRadioLarga& s) const;
    void architrave_alfa(Tela& t, const StatoRadioLarga& s) const;
    void bukhta(Tela& t, const StatoRadioLarga& s) const;
    void antenne_alfa(Tela& t, const StatoRadioLarga& s) const;
    void orologio_alfa(Tela& t, const StatoRadioLarga& s) const;
    void trasmettitore_alfa(Tela& t, const StatoRadioLarga& s) const;
    void area(Rettangolo r, std::string comando) const;
    void manopola(Tela& t, const StatoRadioLarga& s, int quale) const;
    void luce(Tela& t, const StatoRadioLarga& s, const std::string& pezzo, Rettangolo r, const std::string& nome) const;   // accesa, con la sua scritta
    const Font& sceglie(const std::string& x, int w) const { return larga::largo(c_.i7, x) <= w ? c_.i7 : c_.i5; }
    const ConsolleLarga& consolle(bool notte) const { return notte ? *notte_ : *giorno_; }

    std::shared_ptr<const ConsolleLarga> giorno_, notte_;
    larga::Caratteri c_;
    std::optional<Font> stampino_;                   // le scritte a stampino dell'Alfa
    bool alfa_ = false;
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;               // lo sfondo con le scritte ferme
    mutable std::string base_chiave_;
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
