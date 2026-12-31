#include <doctest.h>

#include "banco_largo.hpp"
#include "grafica/modello.hpp"
#include "grafica/spaccato.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/battello.hpp"
#include "nucleo/scafo.hpp"
#include "stato_largo.hpp"

// Gli altri posti (app/interfaccia_posti, docs/33): lo Stato su un secondo schermo mentre il PC sta a un'altra stazione

namespace {

const bool CON_POSTO = CON_DATI && fs::exists(std::string(M688_DATI) + "/consolle/stato_688_giorno.con") && fs::exists(std::string(M688_DATI) + "/scafi/los_angeles.toml");

struct DuePosti : Banco {
    DanniSottomarini ds;
    AltroPosto altro;
    Tela t2{SonarLargo::LARGO, SonarLargo::ALTO};
    explicit DuePosti(int stazione = 8, const std::string& classe = "los_angeles", RegolaDanni regola = RegolaDanni::simulazione, bool larga = true)
        : Banco(classe, regola, larga, stazione), ds(classi, M688_DATI, 1) {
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
    std::vector<Ordine> applica_ordini() {
        const auto v_ = ordini.consegna(m.tempo());
        for (const auto& o : v_) if (!ds.consegna(m, o) && !st.consegna(m, o)) m.applica(o);
        return v_;
    }
    void passa(double sec) {
        for (double k = 0; k < sec; k += DT) {
            applica_ordini();
            m.avanza(DT);
            ds.avanza(m, DT);
            dm.avanza(m, DT);
            ui.dopo_passo();
        }
    }
    bool disegna_altro() {
        p.compressione = 4.0;
        ui.pannello(p);
        Palette pal;
        return ui.disegna_posto(altro, t2, p, pal);
    }
    std::vector<Ordine> manda(const Comandi& c) { ui.comandi_posto(altro, c, DT); return applica_ordini(); }
    // il dito sull'area di un comando, come farebbe il tablet
    std::vector<Ordine> tocca(const std::string& comando) {
        REQUIRE(disegna_altro());
        for (const auto& a : altro.aree)
            if (a.comando == comando) {
                Comandi c;
                c.mouse = {a.x + a.w / 2, a.y + a.h / 2};
                c.clic.push_back(c.mouse);
                return manda(c);
            }
        FAIL("nessuna area per " << comando);
        return {};
    }
};

std::vector<std::uint8_t> punti(const Tela& t) { return {t.dati(), t.dati() + static_cast<std::size_t>(t.larghezza()) * static_cast<std::size_t>(t.altezza())}; }

}  // namespace

TEST_CASE("altro posto: lo Stato accanto al Sonar, ognuno con la sua stazione" * doctest::skip(!CON_POSTO)) {
    DuePosti q;
    q.disegna();
    const auto prima = punti(q.t);
    const auto aree = q.comandi();
    REQUIRE(q.disegna_altro());
    CHECK(q.ui.stazione() == 8);
    CHECK(q.altro.stazione == 3);
    CHECK(q.comandi() == aree);                       // le aree del PC sono ancora le sue
    CHECK_FALSE(q.altro.aree.empty());
    q.disegna();
    CHECK(punti(q.t) == prima);                       // il disegno dell'altro non sposta niente
    CHECK(punti(q.t2) != prima);

    DuePosti solo(3);                                 // la stessa stazione aperta al PC: gli stessi punti
    solo.disegna();
    CHECK(punti(solo.t) == punti(q.t2));
}

TEST_CASE("altro posto: i tocchi danno gli stessi ordini del mouse, e il PC resta dov'era" * doctest::skip(!CON_POSTO)) {
    DuePosti q;
    q.tocca("stato_pagina_2");
    q.tocca("stato_sistema_4");
    const auto v = q.tocca("pulsante_4");             // il quinto sistema in cima
    REQUIRE(v.size() == 1);
    CHECK(v[0].tipo == TipoOrdine::priorita_sistema);
    CHECK(q.ui.stazione() == 8);

    int isola = 0;
    for (const auto& o : q.tocca("stato_porta_2")) isola += o.tipo == TipoOrdine::isola_compartimento && o.n == 2;
    CHECK(isola == 1);

    CHECK(q.tocca("stato_emersione").empty());        // il primo tocco chiede conferma
    int emersione = 0;
    for (const auto& o : q.tocca("stato_emersione")) emersione += o.tipo == TipoOrdine::emersione_emergenza;
    CHECK(emersione == 1);
}

TEST_CASE("altro posto: uscita, pausa, tempo e stazione del PC non si toccano da li'" * doctest::skip(!CON_POSTO)) {
    DuePosti q;
    Comandi c;
    c.esci = c.esc = c.pausa = c.invio = c.lancia = c.bersaglio = c.punto = true;
    c.stazione = 6;
    c.compressione = 1;
    c.tubi = {1};
    CHECK(q.manda(c).empty());
    CHECK_FALSE(q.ui.in_pausa());
    CHECK(q.ui.stazione() == 8);
    CHECK(q.altro.stazione == 3);
    q.tocca("stato_manovra");                         // F4: qui la Manovra non c'e' ancora
    CHECK(q.altro.stazione == 3);
    CHECK(q.ui.stazione() == 8);
    q.altro.stazione = 42;
    CHECK_FALSE(q.disegna_altro());
    CHECK_FALSE(q.ui.comandi_posto(q.altro, Comandi{}, DT));
}

TEST_CASE("altro posto: il registro e' del suo schermo, la scheda F11 del PC non lo copre" * doctest::skip(!CON_POSTO)) {
    DuePosti q;
    q.tocca("registro_messaggi");
    CHECK(q.altro.registro);
    CHECK_FALSE(q.ui.registro_aperto());
    Comandi f11;
    f11.nominati.push_back("aiuto_comandi");
    q.ui.comandi(f11, q.v, DT);
    REQUIRE(q.ui.schermata_comandi_aperta());
    CHECK(q.disegna_altro());
    CHECK(q.ui.schermata_comandi_aperta());
    CHECK_FALSE(q.ui.comandi_posto(q.altro, Comandi{}, DT));   // a tempo fermo si guarda, non si comanda
}

TEST_CASE("altro posto: la stessa stazione sui due schermi, un conto alla rovescia solo" * doctest::skip(!CON_POSTO)) {
    const auto passi_di_conferma = [](int stazione_pc) {
        DuePosti q(stazione_pc);
        q.tocca("stato_emersione");
        const auto acceso = [&] {   // il secondo colpo manda l'ordine finche' la conferma dura
            REQUIRE(q.disegna_altro());
            return punti(q.t2);
        };
        int n = 0;
        const auto fermo = [&] { DuePosti f(stazione_pc); REQUIRE(f.disegna_altro()); return punti(f.t2); }();
        while (n < 400 && acceso() != fermo) {
            q.ui.comandi(Comandi{}, q.v, DT);
            q.manda(Comandi{});
            ++n;
        }
        return n;
    };
    const int separati = passi_di_conferma(8), insieme = passi_di_conferma(3);
    CHECK(separati > 5);
    CHECK(std::abs(separati - insieme) <= 1);
}

TEST_CASE("altro posto: guardarlo non cambia la partita" * doctest::skip(!CON_POSTO)) {
    const auto gioca = [](bool con) {
        DuePosti q;
        for (int k = 0; k < 120; ++k) {
            q.passa(DT);
            q.disegna();
            if (con) {
                REQUIRE(q.disegna_altro());
                Comandi c;
                c.mouse = {k * 7 % 960, k * 5 % 540};
                CHECK(q.manda(c).empty());
            }
        }
        return std::pair{q.m.impronta_contatti(), q.m.tempo()};
    };
    CHECK(gioca(true) == gioca(false));
}

TEST_CASE("altro posto: anche per l'Alfa se ha il suo Stato largo, niente per il classico e le stazioni a 640x480" * doctest::skip(!CON_POSTO)) {
    DuePosti alfa(8, "alfa"), classico(8, "los_angeles", RegolaDanni::classica), stretta(8, "los_angeles", RegolaDanni::simulazione, false);
    CHECK(alfa.disegna_altro() == fs::exists(std::string(M688_DATI) + "/consolle/stato_alfa.con"));
    CHECK_FALSE(classico.disegna_altro());
    CHECK_FALSE(stretta.disegna_altro());
}
