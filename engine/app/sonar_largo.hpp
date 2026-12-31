#pragma once
// La postazione Sonar del 688 a 960x540, 16:9, 256 colori (roadmap 40; la schermata di prova approvata dall'utente il
// 23/12/2026, docs/bozze_960). Prende tutto lo schermo, pannello compreso: l'architrave coi sensori e i display, il CRT
// dei rilevamenti (A) e quello dell'analisi del fascio (B), i dodici tasti, il plasma dei contatti, la sfera del
// cursore, le manopole, il blocco del sonarista, la striscia dei messaggi.
//
// Lo stato e i comandi sono quelli di SonarEnhanced: qui c'e' solo il disegno, e da che parte dello schermo cade un clic.
// Lo sfondo e i pezzi che cambiano vengono da data/motore/consolle (app/consolle_larga), le scritte si incidono qui.

#include <array>
#include <deque>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "consolle_larga.hpp"
#include "larga_comune.hpp"
#include "grafica/font.hpp"
#include "grafica/palette.hpp"
#include "grafica/scala_cascata.hpp"
#include "grafica/tela.hpp"
#include "nucleo/intercettazione.hpp"
#include "scena_prova.hpp"
#include "sonar_enhanced.hpp"
#include "sonar_largo_posti.hpp"

namespace m688 {

// Quello che la postazione mostra e che non sta in SonarEnhanced: lo riempie l'interfaccia a ogni fotogramma
struct StatoSonarLargo {
    double ora_utc_s = 0.0, missione_s = 0.0;   // l'ora del giorno e il tempo di missione
    bool orologio_missione = false;             // sul display: l'ora Z (falso) o il tempo di missione
    double prua = 0.0, nodi = 0.0, quota_m = 0.0, compressione = 1.0;
    std::string missione, messaggio, barra_titolo, barra_dati;
    std::string schiera, schiera_stato;         // il tasto 3: FILA o RECUPERA, e sotto la quota o la manovra
    bool schiera_fuori = false;
    bool impulso = false;                       // il sonar attivo ha appena battuto: la spia ATTIVO e il tasto 2
    Allarme allarme = Allarme::nessuno;         // del WLR-9
    double lampeggio_s = 0.0;                   // il tempo delle luci che lampeggiano
    std::array<std::string, 4> lettere{"B", "S", "T", "K"};   // i tasti veri della libreria, dello spettro e dei tracker
    std::vector<std::pair<std::string, bool>> scelte;         // la scelta del bersaglio: le lettere, e quale e' la scelta
    const std::vector<std::pair<double, std::string>>* registro = nullptr;   // Ctrl+L: i messaggi, sopra i due CRT
};

class SonarLargo {
public:
    static constexpr int LARGO = 960, ALTO = 540;

    // <dati>/consolle e <dati>/font; lancia std::runtime_error. L'Alfa ha il pulto «Okean» (app/sonar_largo_alfa)
    explicit SonarLargo(const std::string& dati, BattelloTema battello = BattelloTema::usa688);

    // Tutti e 256 i colori della postazione: vale per l'intera tela
    void palette(Palette& p, const SonarEnhanced& s) const;
    // Su una tela LARGO x ALTO. `aree`: i comandi per il mouse (nomi di nucleo/mappa_tasti e «sonar_*», comando_area)
    void disegna(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st, std::vector<AreaAttiva>* aree = nullptr) const;
    void premi(int tasto) const;   // il cappuccio 0-11 va giu' per qualche fotogramma
    static int tasto_di(const std::string& comando);   // il cappuccio di un comando (pulsante_1, sfondo...), -1 nessuno

    // Dove cade un punto dello schermo, per i clic e la rotella che portano un valore
    enum class Zona : std::uint8_t { nessuna, rilevamenti, lofar, demon, sfera, manopola };
    struct Tocco {
        Zona zona = Zona::nessuna;
        double valore = 0.0;     // gradi veri, o Hz
        int riga = 0;            // LOFAR e rilevamenti: la riga della cascata; manopola: quale (0 guadagno, 1 fascio, 2 cuffia)
        int verso = 0;           // manopola: la meta' sinistra -1, la destra +1
        double istante = 0.0;    // nel modo storia, il tempo di missione della riga
    };
    Tocco tocco(const SonarEnhanced& s, int x, int y) const;

private:
    // il fosforo del 688 o quello dell'Alfa, sugli stessi indici
    struct Schermo : larga::Schermo {
        Schermo(Tela& tela, const larga::Caratteri& car, Rettangolo r) : larga::Schermo(tela, car, r, {posti_sonar::I_FOSFORO, posti_sonar::N_FOSFORO}) {}
    };
    using Caratteri = larga::Caratteri;
    struct Tono { std::uint8_t chiaro, scuro; };
    // la cascata del LOFAR gia' portata sui pixel, riga per riga: si rifa' solo quello che e' nuovo
    struct Memoria {
        double f0 = -1.0, f1 = -1.0;
        std::map<long, std::vector<float>> righe;
        const std::vector<float>& riga(const Spettro& s, long numero, double a, double b);
        void tieni(long dal) { righe.erase(righe.begin(), righe.lower_bound(dal)); }
    };
    // uno strato gia' colorato: si ridisegna quando cambia la sua chiave
    struct Strato {
        std::vector<double> chiave;
        std::vector<std::uint8_t> indici;
    };

    const ConsolleLarga& consolle(const SonarEnhanced& s) const { return s.modo() == ModoSonar::anni_89 ? *anni_89_ : *moderna_; }
    void base(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void architrave(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void tasti(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void sfera_e_manopole(Tela& t, const SonarEnhanced& s) const;
    void blocco(Tela& t, const SonarEnhanced& s) const;
    void rilevamenti(Schermo& q, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void presentazione(Schermo& q, const SonarEnhanced& s) const;
    void analisi_fascio(Schermo& q, const SonarEnhanced& s) const;
    void ascan(Schermo& q, const SonarEnhanced& s, double f0, double f1) const;
    void segni_lofar(Schermo& q, const SonarEnhanced& s, double f0, double f1) const;
    void demon(Schermo& q, const SonarEnhanced& s) const;
    void pagina_analizzatore(Schermo& q, const SonarEnhanced& s) const;
    void libreria_elenco(Schermo& q, const SonarEnhanced& s) const;
    void libreria_scheda(Schermo& q, const SonarEnhanced& s) const;
    void contatti(Schermo& q, const SonarEnhanced& s) const;
    void messaggi(Tela& t, const StatoSonarLargo& st) const;
    void sopra(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const;   // l'allarme, il registro
    static Tono tono(const TrackerSonar& tr, ModoSonar modo);
    static std::string testo_cursore(const SonarEnhanced& s);
    void area(int x, int y, int w, int h, std::string comando) const;
    static bool lista_righe(const SonarEnhanced& s);   // il modo RIGHE: la lista copre il fondo della cascata dei rilevamenti

    // il pulto dell'Alfa: la cascata polare di Enisej, gli strumenti, il tabellino dei valori
    void disegna_alfa(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void base_alfa(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void strumenti_alfa(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void valori_alfa(Schermo& q, const SonarEnhanced& s) const;
    void enisej(Schermo& q, const SonarEnhanced& s, const StatoSonarLargo& st) const;
    void libreria_alfa(Schermo& q, const SonarEnhanced& s) const;
    Tocco tocco_alfa(const SonarEnhanced& s, int x, int y) const;

    const bool alfa_;
    std::shared_ptr<const ConsolleLarga> moderna_, anni_89_;
    std::optional<Font> stampino_;              // le scritte del pulto sovietico
    Caratteri c_;
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;          // lo sfondo con le scritte ferme
    mutable std::string base_chiave_;
    mutable Memoria lofar_, spettro_;           // la cascata (alla sua scala) e l'A-scan (sempre le righe misurate)
    mutable Strato strato_btr_, strato_lofar_, strato_demon_;
    mutable std::optional<cascate::Fosforo> traccia_;   // 1989: la traccia dell'A-scan che si spegne piano
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
