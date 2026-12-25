#include <doctest.h>

#include "banco_largo.hpp"
#include "carta.hpp"
#include "carta_larga.hpp"
#include "carta_larga_posti.hpp"
#include "nucleo/fondale.hpp"

// La stazione Navigazione a 960x540: il tavolo da carteggio (app/carta_larga, app/interfaccia_carta_larga; roadmap 40)

namespace {

namespace pc = posti_carta;

struct Tavolo : Banco {
    explicit Tavolo(const std::string& classe = "los_angeles", RegolaDanni regola = RegolaDanni::simulazione, bool larga = true, bool fondale = false) : Banco(classe, regola, larga, 6) {
        if (fondale) m.imposta_fondale(std::make_shared<const Fondale>(Fondale::carica(std::string(M688_DATI) + "/teatri/faroe.fdl")));
    }
    // gli ordini qui si consegnano soltanto: nel gioco li applica la partita
    int bersaglio() {
        ordini.consegna(m.tempo());
        for (auto it = ordini.storico().rbegin(); it != ordini.storico().rend(); ++it) if (it->tipo == TipoOrdine::designa_bersaglio) return it->n;
        return -1;
    }
    void mouse(int x, int y, bool giu, int rotella = 0) {
        Comandi c;
        c.mouse = {x, y};
        c.premuto = giu;
        c.rotella = rotella;
        ui.comandi(c, v, DT);
    }
    Vec2 punto(int x, int y) {   // il punto del mondo sotto un pixel del foglio: dove un clic metterebbe il punto di rotta
        Comandi c;
        c.punto = true;
        ui.comandi(c, v, DT);
        clic(x, y);
        ordini.consegna(m.tempo());
        for (auto it = ordini.storico().rbegin(); it != ordini.storico().rend(); ++it) if (it->tipo == TipoOrdine::punto_di_rotta) return {it->a, it->b};
        FAIL("nessun punto di rotta ordinato");
        return {};
    }
    void tab(int n = 1) {
        Comandi c;
        c.tab = n;
        ui.comandi(c, v, DT);
    }
    const AreaAttiva* area(const std::string& comando) const {
        for (const auto& a : ui.aree_vista()) if (a.comando == comando) return &a;
        return nullptr;
    }
};

}  // namespace

TEST_CASE("carta larga: le due consolle hanno tutti i pezzi, nei colori che la carta non usa" * doctest::skip(!CON_DATI)) {
    const std::set<int> suoi(pc::COLORI_CONSOLLE.begin(), pc::COLORI_CONSOLLE.end());
    CHECK(suoi.size() == pc::COLORI_CONSOLLE.size());
    const auto libero = [&](int da, int fino) { for (int i = da; i <= fino; ++i) { CAPTURE(i); CHECK(suoi.count(i) == 0); } };
    libero(0, 15);     // l'EGA dei segni e delle scritte
    libero(pc::I_FOSFORO, pc::I_FOSFORO + pc::N_FOSFORO - 1);
    libero(pc::I_ROSSO, pc::I_ROSSO + pc::N_ROSSO - 1);
    libero(48, 79);    // la terra (e il quadro del fondale)
    libero(96, 143);   // l'acqua
    libero(199, 231);  // coste, isobate, matite, sigle NTDS
    const std::vector<std::uint8_t> indici(pc::COLORI_CONSOLLE.begin(), pc::COLORI_CONSOLLE.end());
    std::vector<std::string> nomi{"sfondo"};
    for (int k = 0; k <= pc::TASTI; ++k)
        for (const char* s : {"_acceso", "_ambra", "_premuto"}) nomi.push_back("tasto" + std::to_string(k) + s);
    for (int k = 0; k < pc::SPIE; ++k) nomi.push_back("spia" + std::to_string(k));
    for (int k = 0; k < pc::ATTREZZI; ++k) if (k != pc::CRONOMETRO) nomi.push_back("via" + std::to_string(k));
    for (int k = 0; k < 4; ++k) nomi.push_back("nastro" + std::to_string(k));
    for (int k = 0; k < 2; ++k)
        for (int j = 0; j < pc::SCATTI; ++j) nomi.push_back("manopola" + std::to_string(k) + "_" + std::to_string(j));
    for (const char* n : {"giorno", "notte"}) {
        const auto c = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/carta_688_" + n + ".con", indici);
        CHECK(c.larghezza() == pc::LARGO);
        CHECK(c.altezza() == pc::ALTO);
        for (const auto& x : nomi) {
            CAPTURE(x);
            const auto* q = c.pezzo(x);
            REQUIRE(q);
            const bool nastro = x.rfind("nastro", 0) == 0;   // solo il nastro ha pixel trasparenti
            CHECK(std::all_of(q->indici.begin(), q->indici.end(), [&](std::uint8_t i) { return suoi.count(i) == 1 || (nastro && i == 0); }));
        }
    }
}

TEST_CASE("carta larga: la tela 960x540 solo alla Carta del 688 nell'Enhanced" * doctest::skip(!CON_DATI)) {
    Tavolo b;
    b.avanza(1.0);
    CHECK(b.ui.stazione_larga());
    b.nome("aiuto_comandi");
    CHECK_FALSE(b.ui.stazione_larga());
    b.nome("aiuto_comandi");
    CHECK(b.ui.stazione_larga());
    Tavolo alfa("alfa");
    alfa.avanza(1.0);
    CHECK_FALSE(alfa.ui.stazione_larga());
    Tavolo classico("los_angeles", RegolaDanni::classica);
    classico.avanza(1.0);
    CHECK_FALSE(classico.ui.stazione_larga());
}

TEST_CASE("carta larga: la rotella tiene fermo il punto sotto il puntatore, il foglio si trascina e si ricentra" * doctest::skip(!CON_DATI)) {
    Tavolo b;
    b.avanza(1.0);
    const int cx = pc::CARTA.x + pc::CARTA.w / 2, cy = pc::CARTA.y + pc::CARTA.h / 2;
    const Vec2 nave = b.m.giocatore()->pos;
    const double mpp = 40.0 * b.ui.carta().fattore() / 3.0;   // solo per le tolleranze
    CHECK(distanza(b.punto(cx, cy), nave) < 4 * mpp);
    const Vec2 prima = b.punto(cx + 150, cy - 80);
    CHECK(prima.x > nave.x);
    CHECK(prima.y > nave.y);
    const int fattore = b.ui.carta().fattore();
    b.mouse(cx + 150, cy - 80, false, 1);
    CHECK(b.ui.carta().fattore() < fattore);
    CHECK(distanza(b.punto(cx + 150, cy - 80), prima) < 4 * mpp);
    b.mouse(cx + 150, cy - 80, false, -1);
    CHECK(b.ui.carta().fattore() == fattore);
    // trascinato di 90 e 40 pixel: il punto di prima e' sotto il puntatore alla fine
    b.nome("carta_centra");
    const Vec2 preso = b.punto(cx + 60, cy + 120);
    b.clic(cx + 60, cy + 120);
    Comandi giu;
    giu.clic.emplace_back(cx + 60, cy + 120);
    giu.mouse = {cx + 60, cy + 120};
    giu.premuto = true;
    b.ui.comandi(giu, b.v, DT);
    b.mouse(cx + 100, cy + 100, true);
    b.mouse(cx + 150, cy + 80, true);
    b.mouse(cx + 150, cy + 80, false);
    b.mouse(cx - 200, cy, false);   // lasciato: il foglio non segue piu'
    CHECK(distanza(b.punto(cx + 150, cy + 80), preso) < 3 * mpp);
    CHECK(distanza(b.punto(cx, cy), nave) > 60 * mpp);
    b.nome("carta_centra");
    CHECK(distanza(b.punto(cx, cy), nave) < 4 * mpp);
}

TEST_CASE("carta larga: le manopole, coi clic e con la rotella" * doctest::skip(!CON_DATI)) {
    Tavolo b;
    b.avanza(1.0);
    const int f = b.ui.carta().fattore(), n = b.ui.carta().minuti();
    b.clic(pc::MANOPOLA_X[0] + 6, pc::MANOPOLA_Y);
    CHECK(b.ui.carta().fattore() > f);
    b.mouse(pc::MANOPOLA_X[0], pc::MANOPOLA_Y, false, -1);
    CHECK(b.ui.carta().fattore() == f);
    b.clic(pc::MANOPOLA_X[1] + 6, pc::MANOPOLA_Y);
    CHECK(b.ui.carta().minuti() == n + 1);
    b.mouse(pc::MANOPOLA_X[1], pc::MANOPOLA_Y, false, -1);
    CHECK(b.ui.carta().minuti() == n);
}

TEST_CASE("carta larga: un contatto si designa dalla tabella e dal foglio" * doctest::skip(!CON_DATI)) {
    Tavolo b;
    b.avanza(60.0);
    b.disegna();
    std::string riga;
    for (const auto& a : b.ui.aree_vista()) if (a.comando.rfind("carta_contatto_", 0) == 0) riga = a.comando;
    REQUIRE(!riga.empty());
    const int id = std::atoi(riga.c_str() + 15);
    REQUIRE(b.bersaglio() < 0);
    b.nome(riga);
    CHECK(b.bersaglio() == id);
    b.nome("carta_contatto_4711");   // chi non c'e' non si designa
    CHECK(b.bersaglio() == id);
    // sul foglio: il Charlie sta a nord; il primo clic che lo prende e' su quella colonna
    Tavolo q;
    q.avanza(60.0);
    int trovato = -1;
    for (int y = pc::CARTA.y + pc::CARTA.h / 2; y > pc::CARTA.y && trovato < 0; y -= 6)
        for (int x = pc::CARTA.x + pc::CARTA.w / 2 - 60; x <= pc::CARTA.x + pc::CARTA.w / 2 + 60 && trovato < 0; x += 6) {
            q.clic(x, y);
            trovato = q.bersaglio();
        }
    CHECK(trovato == id);
}

TEST_CASE("carta larga: ogni pagina e ogni strumento, nelle due lingue, coi comandi veri e dentro la tela" * doctest::skip(!CON_DATI)) {
    const Lingua prima = lingua();
    if (voci_catalogo() == 0) carica_catalogo(fs::path(M688_DATI) / "lingua" / "en");
    const MappaTasti mappa = MappaTasti::predefinita();
    for (const bool en : {false, true})
        for (const double luce : {1.0, 0.0}) {
            imposta_lingua(en ? Lingua::en : Lingua::it);
            CAPTURE(en);
            CAPTURE(luce);
            Tavolo b("los_angeles", RegolaDanni::simulazione, true, true);
            b.p.luce = luce;
            b.avanza(30.0);
            const auto controlla = [&](const char* pagina, const std::vector<std::string>& attesi) {
                CAPTURE(pagina);
                b.disegna();
                for (const auto& a : b.ui.aree_vista()) {
                    CAPTURE(a.comando);
                    CHECK(a.x >= 0);
                    CHECK(a.y >= 0);
                    CHECK(a.x + a.w <= pc::LARGO);
                    CHECK(a.y + a.h <= pc::ALTO);
                    const bool suo = a.comando.rfind("carta_", 0) == 0 || a.comando.rfind("pulsante_", 0) == 0;
                    CHECK((suo || !mappa.tasti(a.comando).empty()));   // un comando che il gioco conosce
                }
                const auto c = b.comandi();
                for (const auto& x : attesi) {
                    CAPTURE(x);
                    CHECK(c.count(x) == 1);
                }
                const Tela copia = b.t;   // il disegno e' una funzione dello stato
                b.disegna();
                CHECK(diversi(copia, b.t, {0, 0, pc::LARGO, pc::ALTO}) == 0);
            };
            const std::vector<std::string> sempre{"pulsante_1", "pulsante_2", "pulsante_3", "pulsante_4", "pulsante_5", "pulsante_6", "pulsante_7", "pulsante_8", "pulsante_9",
                                                  "mate", "punto_di_rotta", "cancella_punto", "sfondo", "quadro_fondale", "carta_evento", "carta_ekelund", "carta_pulisci",
                                                  "carta_centra", "carta_eco", "carta_pagina_0", "carta_pagina_3", "pilota_automatico"};
            controlla("contatti", sempre);
            CHECK(b.comandi().count("carta_pagina_4") == 0);
            b.tab();
            controlla("rotta", sempre);
            b.tab();
            controlla("nave", sempre);
            b.tab();
            controlla("meteo", sempre);
            b.tab();   // dopo l'ultima si torna alla prima
            b.disegna();
            CHECK(std::any_of(b.ui.aree_vista().begin(), b.ui.aree_vista().end(), [](const auto& a) { return a.comando.rfind("carta_contatto_", 0) == 0; }));
            b.cifra(5);
            b.avanza(20.0);
            b.cifra(9);
            controlla("tempo-rilevamento", {"carta_pagina_4"});
            b.cifra(9);
            b.disegna();
            CHECK(b.comandi().count("carta_pagina_4") == 0);
            b.cifra(4);
            controlla("righello", {"carta_pagina_4", "conferma", "carta_aggancia", "zona_avanti"});
            b.cifra(4);
            b.cifra(7);
            controlla("segni", {"carta_segno_0", "carta_segno_5", "carta_affiliazione_3", "conferma"});
            b.nome("carta_segno_5");
            CHECK(b.ui.carta().segni.tipo == 5);
            controlla("zona", {"carta_segno_5"});
            b.cifra(7);
            Comandi e;
            e.ekelund = true;
            b.ui.comandi(e, b.v, DT);
            controlla("ekelund", {"carta_pagina_4"});
            b.ui.comandi(e, b.v, DT);
            b.nome("quadro_fondale");
            controlla("fondale", {"pulsante_1", "pulsante_2", "pulsante_3", "pulsante_4", "carta_pagina_4"});
            CHECK(b.comandi().count("pulsante_5") == 0);   // le cifre sono della pagina del fondale
            b.nome("quadro_fondale");
            Comandi t;
            t.tma = true;
            b.ui.comandi(t, b.v, DT);
            controlla("mate", {"carta_pagina_4"});
            b.ui.comandi(t, b.v, DT);
            Palette p;
            b.ui.palette_larga(p, luce);
            CHECK(p.rgb(0) == std::array<std::uint8_t, 3>{0, 0, 0});
        }
    imposta_lingua(prima);
}

TEST_CASE("carta larga: di notte il tavolo e il foglio sono rossi" * doctest::skip(!CON_DATI)) {
    Tavolo b;
    b.avanza(1.0);
    Palette g, n;
    b.ui.palette_larga(g, 1.0);
    b.ui.palette_larga(n, 0.0);
    const auto somma = [](const Palette& p, int da, int fino, std::size_t canale) { long s = 0; for (int i = da; i <= fino; ++i) s += p.rgb(i)[canale]; return s; };
    CHECK(somma(n, 96, 143, 2) < somma(g, 96, 143, 2) * 0.7);              // il mare perde il blu
    // la consolle vira al rosso: fra i suoi colori ci sono anche il vetro e i segni verdi, che restano
    const double di_notte = static_cast<double>(somma(n, 144, 198, 0)) / somma(n, 144, 198, 2), di_giorno = static_cast<double>(somma(g, 144, 198, 0)) / somma(g, 144, 198, 2);
    CAPTURE(di_giorno);
    CHECK(di_notte > 1.7);
    CHECK(di_notte > di_giorno * 1.4);
}

TEST_CASE("carta larga: guardare, zoomare e trascinare non cambia la partita" * doctest::skip(!CON_DATI)) {
    Tavolo largo, stretto("los_angeles", RegolaDanni::simulazione, false);
    for (int k = 0; k < 12; ++k) {
        largo.avanza(5.0);
        stretto.avanza(5.0);
        largo.disegna();
        largo.mouse(300, 200, false, k % 2 ? 1 : -1);
        largo.clic(620, 380);
        largo.tab();
    }
    REQUIRE(largo.m.unita().size() == stretto.m.unita().size());
    for (auto a = largo.m.unita().begin(), b = stretto.m.unita().begin(); a != largo.m.unita().end(); ++a, ++b) {
        CHECK(a->second.pos.x == b->second.pos.x);
        CHECK(a->second.pos.y == b->second.pos.y);
        CHECK(a->second.rotta == b->second.rotta);
    }
    CHECK(largo.m.impronta_contatti() == stretto.m.impronta_contatti());
}
