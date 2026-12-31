#pragma once
// La postazione Manovra a 960x540, 16:9, 256 colori (roadmap 40, dopo Sonar, Carta e Periscopio), del 688 e dell'Alfa (il
// pulto di «Boksit», manovra_larga_alfa.cpp e manovra_alfa_posti.hpp). Quella del 688: il quadro delle
// casse col soffiaggio d'emergenza, il sinottico, le aperture dello scafo e gli avvisi; il pannello di governo coi
// quadranti e gli indicatori d'angolo; le due cloche; il telegrafo di macchina; lo schermo coi suoi fogli.
//
// La classe disegna uno StatoManovraLarga e dice che cosa sta sotto un clic: lo stato e gli ordini restano quelli del posto
// di comando di sempre (nucleo/comando, PostoEnhanced) e li mette insieme app/interfaccia_manovra_larga.cpp.

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "consolle_larga.hpp"
#include "larga_comune.hpp"
#include "grafica/tema_stazioni.hpp"
#include "grafica/font.hpp"
#include "manovra_larga_posti.hpp"
#include "scena_prova.hpp"

namespace m688 {

struct StatoManovraLarga {
    double ora_utc_s = 0.0, compressione = 1.0;
    double prua = 0.0, nodi = 0.0, quota_m = 0.0;    // la quota vera della chiglia, come in tutto il gioco
    int mare = -1;                                   // lo stato del mare, -1 senza bollettino
    double sotto_chiglia_m = -1.0;                   // l'ultimo sondaggio, -1 senza
    bool notte = false;                              // la luce rossa
    double tempo_s = 0.0;                            // per quello che lampeggia e si muove
    std::array<bool, posti_manovra::SPIE> spie{};    // il pilota automatico, la quota periscopica, la cavitazione
    // ---- il quadro delle casse
    double aria = 1.0;                               // l'aria delle bombole, 0-1
    bool soffio = false, sfoghi = false;             // l'esaurimento d'emergenza in corso; gli sfoghi aperti
    std::array<double, 2> zavorra{1.0, 1.0};         // l'acqua nelle casse di prua e di poppa, 0-1
    std::array<bool, 2> squarciata{};
    std::array<double, 6> allagamento{};             // l'acqua nei compartimenti, 0-1: tre sul 688, sei sull'Alfa
    std::array<double, 6> fuoco{};                   // 0-1
    double assetto_t = 0.0, assetto_ordinato_t = 0.0;   // l'acqua oltre il neutro: pesante +, leggero -
    double imbarcata_t = 0.0;                        // l'acqua entrata dalle falle
    bool pompe = false;                              // le pompe lavorano
    struct Apertura {
        std::string nome;
        bool aperta = false;
    };
    std::array<Apertura, posti_manovra::APERTURE> aperture;
    struct Avviso {
        std::string nome;
        bool acceso = false;
    };
    std::array<Avviso, posti_manovra::AVVISI> avvisi;
    // ---- il governo
    std::optional<double> rotta_ordinata, quota_ordinata;   // senza: si governa di barra, o con l'angolo
    double nodi_ordinati = 0.0, angolo_max = 15.0;
    double barra = 0.0, barra_ordinata = 0.0;        // + a dritta
    double piani_vela = 0.0, piani_poppa = 0.0;      // + a scendere (stime: la dinamica non li ha)
    double virata_gradi_s = 0.0, assetto = 0.0, sbandamento = 0.0;   // + a dritta; + prua in su; + a dritta
    double rateo_quota_m_min = 0.0;                  // + scende
    double cavitazione_kn = 99.0, collaudo_m = 450.0;   // da dove l'elica si sente; la quota di collaudo
    double strato_m = 0.0, fondo_m = 0.0;            // 0: nessuno
    int campana = posti_manovra::STOP;
    double risposta = posti_manovra::STOP;           // la campana a cui corrispondono i giri veri
    double giri = 0.0;                               // frazione della massima
    double volante = 0.0, spinta = 0.0;              // dove stanno le cloche: gradi di barra e di piani
    // ---- l'Alfa: Boksit e ПОКС
    std::array<int, 2> modo{1, 1};                   // rotta e profondita': 0 a mano, 1 in automatico, 2 a programma
    int tappa = 0, tappe = 0;                        // il punto verso cui si va, quanti ne ha il programma
    bool coperchio = false, guasto_casse = false;    // il coperchio del soffiaggio e' alzato
    // ---- i tasti e lo schermo
    enum Luce { spento, acceso, avviso };
    struct Tasto {
        std::string lettera, nome, sotto, comando;
        Luce luce = spento;
    };
    std::array<Tasto, posti_manovra::TASTI> tasti;
    std::vector<std::pair<std::string, bool>> linguette;
    std::vector<RigaSchermo> righe;
    std::string allarme;                             // l'allarme siluro, sopra il pannello di governo
    bool allarme_rosso = false, allarme_acceso = false;
    larga::Messaggi messaggi;
    const std::vector<std::pair<double, std::string>>* registro = nullptr;
};

class ManovraLarga {
public:
    explicit ManovraLarga(const std::string& dati, BattelloTema battello = BattelloTema::usa688);   // <dati>/consolle e <dati>/font; lancia std::runtime_error

    void palette(Palette& p, bool notte) const;
    void disegna(Tela& t, const StatoManovraLarga& s, std::vector<AreaAttiva>* aree = nullptr) const;
    const larga::Caratteri& caratteri() const { return c_; }
    void premi(int tasto) const;                     // il cappuccio va giu' per qualche fotogramma

    enum class Zona : std::uint8_t { nessuna, rotta, velocita, quota, timone, telegrafo, cloche, leva, manopola, assetto, schermo, modo };
    struct Tocco {
        Zona zona = Zona::nessuna;
        int quale = 0, verso = 0;   // cloche (2: la leva unica dell'Alfa), leva, manopola: quale; la meta' toccata della manopola,
                                    // -1 o +1. Modo: l'asse (0 rotta, 1 profondita') e il modo
        double valore = 0.0;        // rotta: gradi dalla prua; velocita: nodi; quota: metri; timone: gradi di barra; telegrafo:
                                    // la campana; assetto: tonnellate
    };
    static Tocco tocco(int x, int y, bool alfa = false);
    bool alfa() const { return alfa_; }

private:
    using Rgb = ConsolleLarga::Rgb;
    void base(Tela& t, const StatoManovraLarga& s) const;
    void architrave(Tela& t, const StatoManovraLarga& s) const;
    void casse(Tela& t, const StatoManovraLarga& s) const;
    void quadranti(Tela& t, const StatoManovraLarga& s) const;
    void bussola(Tela& t, const StatoManovraLarga& s) const;
    void indicatori(Tela& t, const StatoManovraLarga& s) const;
    void cloche(Tela& t, const StatoManovraLarga& s) const;
    void telegrafo(Tela& t, const StatoManovraLarga& s) const;
    void tasti(Tela& t, const StatoManovraLarga& s) const;
    void ago(Tela& t, const ConsolleLarga& k, double cx, double cy, double gradi, double da, double a, Rgb col, double mezza, double mozzo) const;
    void area(Rettangolo r, std::string comando) const;
    // il pulto dell'Alfa (manovra_larga_alfa.cpp)
    static Tocco tocco_alfa(int x, int y);
    void base_alfa(Tela& t, const StatoManovraLarga& s) const;
    void architrave_alfa(Tela& t, const StatoManovraLarga& s) const;
    void macchina_alfa(Tela& t, const StatoManovraLarga& s) const;
    void canali_alfa(Tela& t, const StatoManovraLarga& s) const;
    void rosa_alfa(Tela& t, const StatoManovraLarga& s) const;
    void leva_alfa(Tela& t, const StatoManovraLarga& s) const;
    void poks_alfa(Tela& t, const StatoManovraLarga& s) const;
    const ConsolleLarga& consolle(bool notte) const { return notte ? *notte_ : *giorno_; }

    std::shared_ptr<const ConsolleLarga> giorno_, notte_;
    larga::Caratteri c_;
    bool alfa_ = false;
    std::optional<Font> stampino_;                   // le scritte dei pulti sovietici
    mutable std::vector<AreaAttiva>* aree_ = nullptr;
    mutable std::optional<Tela> base_;               // lo sfondo con le scritte ferme
    mutable std::string base_chiave_;
    mutable int premuto_ = -1, premuto_ancora_ = 0;
};

}  // namespace m688
