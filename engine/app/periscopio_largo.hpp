#pragma once
// La postazione Periscopio a 960x540, 16:9, 256 colori (roadmap 40, dopo Sonar e Carta). Quella del 688: la testa del periscopio
// con l'oculare di gomma (o il monitor della TV), il nastro dei rilevamenti coi contatti, le due maniglie, lo stadimetro
// coi suoi dischi, il contatore dell'esposizione, il cerchio dei rilevamenti polari, lo schermo coi suoi fogli. L'Alfa ha
// il «Signal» e il monitor della TV-1 (app/periscopio_largo_alfa): lo stesso stato e gli stessi comandi, un'altra stazione attorno.
//
// Il mare lo disegna grafica/periscopio sulla stessa tela, dentro posti().posto(tv); qui ci si posa sopra la
// consolle, che dentro l'oculare e' trasparente. Lo stato e i comandi restano quelli della stazione di sempre
// (PostoPeriscopi, InterfacciaMissione): la classe disegna uno StatoPeriscopioLargo e dice che cosa sta sotto un clic.

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "consolle_larga.hpp"
#include "larga_comune.hpp"
#include "periscopio_largo_posti.hpp"
#include "scena_prova.hpp"

namespace m688 {

struct StatoPeriscopioLargo {
    double ora_utc_s = 0.0, prua = 0.0, nodi = 0.0, quota_m = 0.0, compressione = 1.0;
    int mare = -1;                                   // lo stato del mare, -1 senza bollettino
    double visibilita_m = -1.0;
    bool notte = false;                              // la luce rossa
    bool tv = false;                                 // il monitor al posto dell'oculare
    // il periscopio in uso
    std::array<std::string, 2> nomi;                 // TYPE 2, TYPE 18: le due spie
    std::string nome, ruolo;                         // la targa sulla testa
    std::array<bool, posti_periscopio::SPIE> spie{};
    bool testa_fuori = false, avaria = false;
    double rilevamento = 0.0, elevazione = 0.0, campo_gradi = 32.0, ingrandimento = 1.5;
    double pixel_per_radiante = 700.0;               // della vista: il nastro ha la sua stessa scala
    int filtro = 0, modo = 0;                        // la posizione delle manopole
    std::string nome_filtro, nome_modo;
    double tremolio = 0.0, altezza_testa_m = 0.0, onda_m = 0.0;   // la cresta media sopra l'acqua calma
    // la guardata
    double esposto_s = 0.0;
    int giri = 0;
    bool aria = false;
    // la telecamera della vela sul monitor della TV-1 (Alfa)
    struct Telecamera { double quota_m = 0.0, luce = 1.0, ghiaccio = 0.0, tempo_s = 0.0; };
    std::optional<Telecamera> telecamera;
    bool telecamera_in_testa = false;                // la sua immagine sul monitor grande, al posto del periscopio
    // i contatti sul nastro e sul cerchio
    struct Segno {
        double rilevamento = 0.0;
        std::string lettera;                         // «X» senza traccia
        std::uint8_t colore = 14;
        bool bersaglio = false, specchio = false;    // specchio: l'altro rilevamento della schiera
        Vec2 sul_cerchio{};                          // da posti_cerchio
    };
    std::vector<Segno> contatti;
    // lo stadimetro
    double altezza_m = 30.0, angolo_gradi = 0.0;     // l'angolo dell'immagine sdoppiata, 0 chiuso
    double distanza_m = -1.0;                        // quella che i dischi danno adesso, o l'ultima misura
    double distanza_min_m = 300.0, distanza_max_m = 20000.0, altezza_min_m = 5.0, altezza_max_m = 40.0;
    enum class Fonte : std::uint8_t { presunta, a_mano, tavola } fonte = Fonte::presunta;
    // i tasti
    enum Luce { spento, acceso, avviso };
    struct Tasto {
        std::string lettera, nome, sotto, comando;
        Luce luce = spento;
    };
    std::array<Tasto, posti_periscopio::TASTI> tasti;
    // lo schermo
    std::vector<std::pair<std::string, bool>> linguette;
    std::vector<RigaSchermo> righe;
    // gli avvisi sopra la testa: l'allarme siluro, il periscopio in avaria
    std::string allarme;
    bool allarme_rosso = false, allarme_acceso = false;
    larga::Messaggi messaggi;
    const std::vector<std::pair<double, std::string>>* registro = nullptr;
};

class PeriscopioLargo {
public:
    using Posti = posti_periscopio::Posti;
    // <dati>/consolle e <dati>/font; lancia std::runtime_error
    explicit PeriscopioLargo(const std::string& dati, BattelloTema battello = BattelloTema::usa688);
    const Posti& posti() const { return po_; }

    // I colori della consolle e degli schermi sopra quelli della vista, che restano (la luce, i filtri, i modi notte)
    void palette(Palette& p, bool notte) const;
    // La vista appena disegnata: s'inclina col rollio (gradi) e si scurisce verso il bordo del campo. `colori`: la palette
    // con cui si vede
    static void rifinisci_vista(Tela& t, const Palette& colori, bool tv, double rollio_gradi, const Posti& po = posti_periscopio::DEL_688);
    // Sulla tela LARGO x ALTO che ha gia' la vista: la consolle attorno, e tutto quello che si muove
    void disegna(Tela& t, const StatoPeriscopioLargo& s, std::vector<AreaAttiva>* aree = nullptr) const;
    const larga::Caratteri& caratteri() const { return c_; }
    void premi(int tasto) const;                         // il cappuccio va giu' per qualche fotogramma

    enum class Zona : std::uint8_t { nessuna, vista, nastro, cerchio, maniglia, manopola, stadimetro, altezza, schermo, quadrante };
    struct Tocco {
        Zona zona = Zona::nessuna;
        int quale = 0, verso = 0;   // maniglia e manopola: 0 a sinistra, 1 a destra; il verso della meta' toccata, -1 o +1
        double gradi = 0.0;         // cerchio: il rilevamento polare; quadrante: l'elevazione
    };
    Tocco tocco(int x, int y, bool tv) const;
    static std::vector<Vec2> posti_cerchio(const std::vector<double>& polari, const Posti& po = posti_periscopio::DEL_688);   // le lettere, senza metterle una sull'altra
    static double x_nastro(double scarto_gradi, double pixel_per_radiante, const Posti& po = posti_periscopio::DEL_688);   // dove cade sul nastro

private:
    void base(Tela& t, const StatoPeriscopioLargo& s) const;
    void architrave(Tela& t, const StatoPeriscopioLargo& s) const;
    void nastro(Tela& t, const StatoPeriscopioLargo& s) const;
    void testa(Tela& t, const StatoPeriscopioLargo& s) const;
    void cerchio(Tela& t, const StatoPeriscopioLargo& s) const;
    void mira(Tela& t, const StatoPeriscopioLargo& s) const;
    void esposizione(Tela& t, const StatoPeriscopioLargo& s) const;
    void stadimetro(Tela& t, const StatoPeriscopioLargo& s) const;
    void tasti(Tela& t, const StatoPeriscopioLargo& s) const;
    void lancetta(Tela& t, const StatoPeriscopioLargo& s, double cx, double cy, double gradi, double da, double a, ConsolleLarga::Rgb col, double mezza) const;
    void area(Rettangolo r, std::string comando) const;
    void cifre(Tela& t, Rettangolo r, const std::string& valore) const;   // a sette segmenti, o le lampade dell'Alfa
    // l'Alfa: le scritte ferme, l'architrave, l'orologio dell'esposizione, la mira, il telemetro, il monitor della TV-1
    void base_alfa(const ConsolleLarga& k, const StatoPeriscopioLargo& s) const;
    void architrave_alfa(Tela& t, const StatoPeriscopioLargo& s) const;
    void orologio_alfa(Tela& t, const StatoPeriscopioLargo& s) const;
    void mira_alfa(Tela& t, const StatoPeriscopioLargo& s) const;
    void telemetro_alfa(Tela& t, const StatoPeriscopioLargo& s) const;
    void tv1_alfa(Tela& t, const StatoPeriscopioLargo& s) const;
    void palette_alfa(Palette& p) const;
    const ConsolleLarga& consolle(bool notte) const { return notte ? *notte_ : *giorno_; }

    const bool alfa_;
    const Posti& po_;
    std::shared_ptr<const ConsolleLarga> giorno_, notte_;   // sull'Alfa la stessa: il posto centrale non passa al rosso
    std::optional<Font> stampino_;                       // le scritte dei pulti sovietici
    larga::Caratteri c_;
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;                   // lo sfondo con le scritte ferme; 0 dove si vede il mare
    mutable std::string base_chiave_;
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
