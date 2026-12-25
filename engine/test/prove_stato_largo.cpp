#include <doctest.h>

#include "banco_largo.hpp"
#include "grafica/modello.hpp"
#include "grafica/spaccato.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/battello.hpp"
#include "nucleo/scafo.hpp"
#include "stato_largo.hpp"
#include "stato_largo_posti.hpp"

// La stazione Stato a 960x540: lo spaccato, la lente, i sistemi, i compartimenti, i fogli dei rapporti
// (app/stato_largo, app/interfaccia_stato_largo; roadmap 40)

namespace {

namespace ps = posti_stato;
const bool CON_STATO = CON_DATI && fs::exists(std::string(M688_DATI) + "/consolle/stato_688_giorno.con") && fs::exists(std::string(M688_DATI) + "/scafi/los_angeles.toml");

struct QuadroProva : Banco {
    DanniSottomarini ds;
    explicit QuadroProva(const std::string& classe = "los_angeles", RegolaDanni regola = RegolaDanni::simulazione, bool larga = true)
        : Banco(classe, regola, larga, 3), ds(classi, M688_DATI, 1) {
        if (regola == RegolaDanni::simulazione) {
            ds.prepara(m, 0);
            st.usa_danni(&ds);
            ui.imposta_spaccato(std::make_unique<Spaccato>(classe, Modello::carica(std::string(M688_DATI) + "/modelli/" + classe + ".mdl"), DatiScafo::carica(std::string(M688_DATI) + "/scafi/" + classe + ".toml")));
        }
        passa(1.0);
    }
    BattelloDanni& b() {
        for (const auto& s : ds.sottomarini()) if (s->unita == 0) return *s->danni;
        throw std::runtime_error("il battello del giocatore non ha danni da simulare");
    }
    std::vector<Ordine> applica() {   // gli ordini arrivano alla partita, come in main.cpp
        const auto v_ = ordini.consegna(m.tempo());
        for (const auto& o : v_) if (!ds.consegna(m, o) && !st.consegna(m, o)) m.applica(o);
        return v_;
    }
    void passa(double sec) {
        for (double k = 0; k < sec; k += DT) {
            applica();
            m.avanza(DT);
            ds.avanza(m, DT);
            dm.avanza(m, DT);
            ui.dopo_passo();
        }
    }
    std::vector<Ordine> manda(const Comandi& c) { ui.comandi(c, v, DT); return applica(); }
    std::vector<Ordine> di(const std::string& k) { Comandi c; c.nominati.push_back(k); return manda(c); }
    std::vector<Ordine> preme(int n) { Comandi c; c.cifre.push_back(n); return manda(c); }
    void tab(int verso) { Comandi c; c.tab = verso; manda(c); }
    void rotella(std::pair<int, int> q, int quanto) { Comandi c; c.mouse = q, c.rotella = quanto; manda(c); }
    std::vector<std::uint8_t> quadro(Rettangolo r) {
        disegna();
        std::vector<std::uint8_t> x;
        for (int y = r.y; y < r.y + r.h; ++y) x.insert(x.end(), t.riga(y) + r.x, t.riga(y) + r.x + r.w);
        return x;
    }
    bool offre(const std::string& comando) { disegna(); return comandi().contains(comando); }
};

std::pair<int, int> mezzo(const Rettangolo& r) { return {r.x + r.w / 2, r.y + r.h / 2}; }
const Ordine* solo(const std::vector<Ordine>& v, TipoOrdine t) {   // l'unico ordine di quel tipo
    const Ordine* r = nullptr;
    for (const auto& o : v) if (o.tipo == t) { if (r) return nullptr; r = &o; }
    return r;
}
std::size_t cambiati(const std::vector<std::uint8_t>& a, const std::vector<std::uint8_t>& b) {
    std::size_t n = 0;
    for (std::size_t k = 0; k < std::min(a.size(), b.size()); ++k) n += a[k] != b[k];
    return n;
}

}  // namespace

TEST_CASE("stato largo: le due consolle hanno tutti i pezzi, nei loro colori" * doctest::skip(!CON_STATO)) {
    const std::vector<std::uint8_t> sparsi(ps::COLORI_CONSOLLE.begin(), ps::COLORI_CONSOLLE.end());
    const std::set<std::uint8_t> loro(sparsi.begin(), sparsi.end());
    // i posti dello spaccato, delle fiamme, dei fosfori e gli EGA restano liberi
    for (int i = 0; i < 38; ++i) CHECK_FALSE(loro.contains(static_cast<std::uint8_t>(i)));
    for (int i = 96; i < 144; ++i) CHECK_FALSE(loro.contains(static_cast<std::uint8_t>(i)));
    for (int i = 199; i < 248; ++i) CHECK_FALSE(loro.contains(static_cast<std::uint8_t>(i)));
    for (const int i : colori::FUOCO) CHECK_FALSE(loro.contains(static_cast<std::uint8_t>(i)));
    for (const std::string luce : {"giorno", "notte"}) {
        const ConsolleLarga k = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/stato_688_" + luce + ".con", sparsi);
        CAPTURE(luce);
        CHECK(k.larghezza() == ps::LARGO);
        CHECK(k.altezza() == ps::ALTO);
        std::vector<std::string> nomi{"sfondo"};
        for (int i = 0; i < ps::SPIE; ++i) nomi.push_back("spia" + std::to_string(i));
        for (int c = 0; c < ps::COMPARTIMENTI; ++c)
            for (int q = 0; q < 3; ++q) {
                const std::string s = std::to_string(c), z = "_" + std::to_string(q);
                if (q < 2) nomi.push_back("nome" + s + z);
                nomi.push_back("porta" + s + z);
                for (int j = 0; j < ps::SQUADRE; ++j) nomi.push_back("squadra" + s + std::to_string(j) + z);
            }
        for (const char* s : {"_acceso", "_ambra", "_premuto"}) for (int i = 0; i < ps::TASTI; ++i) nomi.push_back("tasto" + std::to_string(i) + s);
        for (const auto& n : nomi) {
            CAPTURE(n);
            const auto* q = k.pezzo(n);
            REQUIRE(q);
            CHECK(std::all_of(q->indici.begin(), q->indici.end(), [&](std::uint8_t i) { return i == 0 || loro.contains(i); }));
        }
    }
}

TEST_CASE("stato largo: la tela 960x540 solo allo Stato del 688 nell'Enhanced" * doctest::skip(!CON_STATO)) {
    CHECK(QuadroProva().ui.stazione_larga());
    CHECK_FALSE(QuadroProva("alfa").ui.stazione_larga());                                            // l'Alfa ha il suo pult
    CHECK_FALSE(QuadroProva("los_angeles", RegolaDanni::classica).ui.stazione_larga());
    CHECK_FALSE(QuadroProva("los_angeles", RegolaDanni::simulazione, false).ui.stazione_larga());    // --consolle no
}

TEST_CASE("stato largo: Tab, i clic e la rotella scelgono il locale della lente" * doctest::skip(!CON_STATO)) {
    QuadroProva b;
    REQUIRE(b.offre("stato_comp_0"));
    CHECK(b.offre("stato_comp_2"));
    const auto prua = b.quadro(ps::LENTE);
    b.di("stato_comp_2");
    const auto macchine = b.quadro(ps::LENTE);
    CHECK(cambiati(prua, macchine) > 4000);
    b.di("stato_comp_2");                                                                             // di nuovo: torna al piu' colpito
    CHECK(cambiati(prua, b.quadro(ps::LENTE)) == 0);
    b.tab(1), b.tab(1), b.tab(1);
    CHECK(cambiati(macchine, b.quadro(ps::LENTE)) == 0);
    b.tab(1);                                                                                         // dopo l'ultimo, l'automatico
    CHECK(cambiati(prua, b.quadro(ps::LENTE)) == 0);
    b.rotella(mezzo(ps::LENTE), -1);
    CHECK(cambiati(prua, b.quadro(ps::LENTE)) > 4000);
    // il battello allagato a poppa: l'automatico ci va da solo
    QuadroProva a;
    a.b().imbarca(2, 120.0);
    a.passa(0.5);
    CHECK(cambiati(a.quadro(ps::LENTE), prua) > 4000);
}

TEST_CASE("stato largo: l'1 e la porta isolano, il posto di comando no" * doctest::skip(!CON_STATO)) {
    QuadroProva b;
    const int comando = b.b().compartimento_di(Sistema::inerziale);
    CHECK_FALSE(b.offre("stato_porta_" + std::to_string(comando)));
    CHECK(b.di("stato_porta_" + std::to_string(comando)).empty());
    b.di("stato_comp_" + std::to_string(comando));
    CHECK_FALSE(b.offre("pulsante_1"));
    REQUIRE(comando != 2);
    auto o = b.di("stato_porta_2");
    REQUIRE(solo(o, TipoOrdine::isola_compartimento));
    CHECK(solo(o, TipoOrdine::isola_compartimento)->n == 2);
    CHECK(b.b().compartimenti()[2].porte_s >= 0.0);
    CHECK(b.offre("pulsante_1"));
    o = b.preme(1);                                                                                   // durante lo sgombero: subito
    REQUIRE(solo(o, TipoOrdine::isola_compartimento));
    CHECK(solo(o, TipoOrdine::isola_compartimento)->a == 1.0);
    CHECK(b.b().compartimenti()[2].isolato);
    o = b.di("stato_porta_2");
    REQUIRE(solo(o, TipoOrdine::isola_compartimento));
    CHECK(solo(o, TipoOrdine::isola_compartimento)->a == 2.0);
    CHECK_FALSE(b.b().compartimenti()[2].isolato);
}

TEST_CASE("stato largo: i sistemi si scelgono e vanno in cima, senza aprire una pagina" * doctest::skip(!CON_STATO)) {
    QuadroProva b;
    const auto ordine = b.b().ordine_riparazioni();
    REQUIRE(static_cast<int>(ordine.size()) == ps::SISTEMI_);
    b.preme(3), b.preme(3), b.preme(3), b.preme(2);
    auto o = b.preme(4);
    REQUIRE(solo(o, TipoOrdine::priorita_sistema));
    CHECK(solo(o, TipoOrdine::priorita_sistema)->n == static_cast<int>(ordine[2]));
    CHECK(b.b().ordine_riparazioni()[0] == ordine[2]);
    CHECK_FALSE(b.offre("pulsante_4"));                                                               // il primo e' gia' in cima
    // col mouse: il primo clic sceglie, il secondo porta in cima
    const Sistema ultimo = b.b().ordine_riparazioni().back();
    CHECK(b.di("stato_sistema_12").empty());
    o = b.di("stato_sistema_12");
    REQUIRE(solo(o, TipoOrdine::priorita_sistema));
    CHECK(b.b().ordine_riparazioni()[0] == ultimo);
    const auto prima = b.quadro(ps::VETRO_SISTEMI);
    b.rotella(mezzo(ps::VETRO_SISTEMI), -4);
    CHECK(cambiati(prima, b.quadro(ps::VETRO_SISTEMI)) > 200);
}

TEST_CASE("stato largo: acqua, fuoco e guasti si vedono al loro posto" * doctest::skip(!CON_STATO)) {
    QuadroProva b;
    const auto acqua = b.quadro(ps::livello(2, ps::L_ACQUA)), fuoco = b.quadro(ps::livello(0, ps::L_FUOCO)), sistemi = b.quadro(ps::VETRO_SISTEMI), vetro = b.quadro(ps::SPACCATO);
    b.b().imbarca(2, 400.0);
    b.b().incendio(0, 0.6);
    b.b().guasto_sistema(Sistema::pompe, 0.7, "pompe d'assetto in avaria");
    b.passa(2.0);
    CHECK(cambiati(acqua, b.quadro(ps::livello(2, ps::L_ACQUA))) > 20);
    CHECK(cambiati(fuoco, b.quadro(ps::livello(0, ps::L_FUOCO))) > 60);
    CHECK(cambiati(sistemi, b.quadro(ps::VETRO_SISTEMI)) > 100);
    CHECK(cambiati(vetro, b.quadro(ps::SPACCATO)) > 1500);
    // le spie portano la lente dove serve
    b.di("stato_in_fiamme");
    const auto fiamme = b.quadro(ps::LENTE);
    b.di("stato_allagato");
    CHECK(cambiati(fiamme, b.quadro(ps::LENTE)) > 4000);
    CHECK(b.ds.rapporti(0).size() >= 1);
}

TEST_CASE("stato largo: l'emersione col mouse vuole due colpi, da tastiera uno" * doctest::skip(!CON_STATO)) {
    QuadroProva b;
    CHECK_FALSE(solo(b.di("stato_emersione"), TipoOrdine::emersione_emergenza));
    for (int k = 0; k < 60; ++k) b.manda({});                                                         // la conferma scade
    CHECK_FALSE(solo(b.di("stato_emersione"), TipoOrdine::emersione_emergenza));
    CHECK(solo(b.di("stato_emersione"), TipoOrdine::emersione_emergenza));
    QuadroProva a;
    Comandi c;
    c.azioni = {Azione::emersione_emergenza};
    CHECK(solo(a.manda(c), TipoOrdine::emersione_emergenza));
}

TEST_CASE("stato largo: i cinque fogli nelle due lingue, di giorno e di notte" * doctest::skip(!CON_STATO)) {
    QuadroProva b;
    b.b().incendio(0, 0.5);
    b.b().imbarca(2, 200.0);
    b.passa(40.0);
    for (const bool en : {false, true}) {
        imposta_lingua(en ? Lingua::en : Lingua::it);
        std::set<std::vector<std::uint8_t>> visti;
        for (int k = 0; k < 5; ++k) {
            b.di("stato_pagina_" + std::to_string(k));
            visti.insert(b.quadro(ps::SCHERMO));
        }
        CHECK(visti.size() == 5);
    }
    imposta_lingua(Lingua::it);
    const auto quinto = b.quadro(ps::SCHERMO);
    b.preme(5);                                                                                       // il 5 gira i fogli: dal quinto al primo
    CHECK(cambiati(quinto, b.quadro(ps::SCHERMO)) > 200);
    b.p.luce = 0.0;
    CHECK(b.offre("pulsante_5"));
}

TEST_CASE("stato largo: ogni zona sotto il mouse e' la sua" * doctest::skip(!CON_STATO)) {
    using Z = StatoLargo::Zona;
    const auto tocco = [](std::pair<int, int> q) { return StatoLargo::tocco(q.first, q.second); };
    CHECK(tocco(mezzo(ps::VETRO)).zona == Z::spaccato);
    CHECK(tocco(mezzo(ps::LENTE)).zona == Z::lente);
    CHECK(tocco(mezzo(ps::SCHERMO)).zona == Z::schermo);
    for (int k = 0; k < ps::QUADRANTI; ++k) {
        CHECK(tocco({ps::quadrante_x(k), ps::QUADRANTE_Y}).zona == Z::quadrante);
        CHECK(tocco({ps::quadrante_x(k), ps::QUADRANTE_Y}).quale == k);
    }
    for (int k = 0; k < ps::SISTEMI_; ++k) CHECK(tocco(mezzo(ps::riga_sistema(k))).quale == k);
    CHECK(tocco({ps::VETRO_SISTEMI.x + 40, ps::VETRO_SISTEMI.y + 3}).quale == -1);
    for (int c = 0; c < ps::COMPARTIMENTI; ++c)
        for (int l = 0; l < ps::LIVELLI; ++l) {
            const auto q = tocco(mezzo(ps::livello(c, l)));
            CHECK(q.zona == Z::compartimento);
            CHECK(q.quale == c);
            CHECK(q.livello == l);
        }
    for (int k = 0; k < ps::TASTI; ++k) CHECK(tocco(mezzo(ps::tasto(k))).zona == Z::nessuna);         // i tasti hanno le loro aree
}
