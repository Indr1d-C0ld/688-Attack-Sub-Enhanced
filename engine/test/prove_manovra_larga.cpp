#include <doctest.h>

#include "banco_largo.hpp"
#include "manovra_larga.hpp"
#include "manovra_larga_posti.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/battello.hpp"

// La stazione Manovra a 960x540: il governo, il telegrafo, il quadro delle casse (app/manovra_larga, app/interfaccia_manovra_larga;
// roadmap 40)

namespace {

namespace pm = posti_manovra;
const bool CON_MANOVRA = CON_DATI && fs::exists(std::string(M688_DATI) + "/consolle/manovra_688_giorno.con");

// Il 688 a 100 m e 5 nodi verso nord, da solo
std::string scena_manovra(const std::string& classe) {
    const auto f = fs::temp_directory_path() / ("m688_prova_manovra_larga_" + classe + ".lua");
    std::ofstream(f) << "return { id = 'PROVA', teatro = 'faroe', lato = 'usa', paesaggio_sonoro = false, script = {}, varianti = { { probabilita = 1, unita = {\n"
                     << "{ id = 0, classe = '" << classe << "', categoria = 'sottomarino', flag = 9, giocatore = true, posizione = { x = 0, y = 0 }, quota_m = 100, rotta = 0, velocita_kn = 5,"
                     << " modello = { massima_kn = 32, virata_gradi_s = 1, accel_kn_s = 0.5, quota_m_s = 1, quota_max_m = 450, integrita = 200 } },\n"
                     << "}, timer = {} } } }\n";
    return f.string();
}

struct Plancia : Banco {
    DanniSottomarini ds;
    explicit Plancia(const std::string& classe = "los_angeles", RegolaDanni regola = RegolaDanni::simulazione, bool larga = true)
        : Banco(classe, regola, larga, 4, scena_manovra(classe)), ds(classi, M688_DATI, 1) {
        if (regola == RegolaDanni::simulazione) st.usa_danni(&ds);
        ui.imposta_quota_collaudo(290.0);
        passa(1.0);
    }
    std::vector<Ordine> applica() {   // gli ordini della plancia arrivano alla partita, come in main.cpp
        const auto v_ = ordini.consegna(m.tempo());
        for (const auto& o : v_) {
            if (o.tipo == TipoOrdine::emersione_emergenza) ds.esaurisci(m, 0);   // la partita vera: app/partita.cpp
            if (st.rifiuto_per_guasto(m, o)) { st.consegna(m, o); continue; }
            if (!ds.consegna(m, o) && !st.consegna(m, o)) m.applica(o);
        }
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
    // un fotogramma dell'interfaccia: gli ordini che ne escono
    std::vector<Ordine> manda(const Comandi& c) { ui.comandi(c, v, DT); return applica(); }
    std::vector<Ordine> tocca(int x, int y) {
        Comandi c;
        c.clic.emplace_back(x, y), c.mouse = {x, y}, c.premuto = true;
        auto r = manda(c);
        c.clic.clear(), c.premuto = false, c.rilascio.emplace_back(x, y);
        for (const auto& o : manda(c)) r.push_back(o);
        return r;
    }
    std::vector<Ordine> trascina(std::vector<std::pair<int, int>> dove, bool lascia = true) {
        Comandi c;
        c.clic.push_back(dove.front()), c.mouse = dove.front(), c.premuto = true;
        auto r = manda(c);
        c.clic.clear();
        for (std::size_t k = 1; k < dove.size(); ++k) { c.mouse = dove[k]; for (const auto& o : manda(c)) r.push_back(o); }
        if (lascia) { c.premuto = false, c.rilascio.push_back(dove.back()); for (const auto& o : manda(c)) r.push_back(o); }
        return r;
    }
    std::vector<Ordine> rotella(int x, int y, int quanto, bool veloce = false) { Comandi c; c.mouse = {x, y}, c.rotella = quanto, c.veloce = veloce; return manda(c); }
    std::vector<Ordine> fermo(int volte) {   // la mano ferma: il tempo che un ordine in attesa parta
        std::vector<Ordine> r;
        Comandi c;
        c.mouse = {-1, -1};
        for (int k = 0; k < volte; ++k) for (const auto& o : manda(c)) r.push_back(o);
        return r;
    }
    double quota() const { return quota_a_schermo(m, *m.giocatore()); }
};

std::pair<int, int> sul(double cx, double cy, double g, double r) {   // un punto a g gradi dall'alto, orario
    return {static_cast<int>(std::floor(cx + std::sin(radianti(g)) * r)), static_cast<int>(std::floor(cy - std::cos(radianti(g)) * r))};
}
const Ordine* solo(const std::vector<Ordine>& v, TipoOrdine t) {   // l'unico ordine di quel tipo
    const Ordine* r = nullptr;
    for (const auto& o : v) if (o.tipo == t) { if (r) return nullptr; r = &o; }
    return r;
}

}  // namespace

TEST_CASE("manovra larga: le due consolle hanno tutti i pezzi, nei loro colori" * doctest::skip(!CON_MANOVRA)) {
    for (const std::string luce : {"giorno", "notte"}) {
        const ConsolleLarga k = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/manovra_688_" + luce + ".con");
        CAPTURE(luce);
        CHECK(k.larghezza() == pm::LARGO);
        CHECK(k.altezza() == pm::ALTO);
        std::vector<std::string> nomi{"sfondo", "scafo_aperto"};
        const auto serie = [&](const std::string& p, int n, const std::string& s = "") { for (int i = 0; i < n; ++i) nomi.push_back(p + std::to_string(i) + s); };
        serie("aperta", pm::APERTURE), serie("sfogo", 2), serie("soffio", 2), serie("spia", pm::SPIE), serie("avviso", pm::AVVISI);
        serie("campana", pm::CAMPANE), serie("leva", pm::CAMPANE), serie("timone_", pm::GIRI_TIMONE), serie("cloche_", pm::SPINTE);
        for (const char* s : {"_acceso", "_ambra", "_premuto"}) serie("tasto", pm::TASTI, s);
        for (int i = 0; i < pm::ORDINI; ++i) serie("manopola" + std::to_string(i) + "_", pm::GIRI_MANOPOLA);
        for (const auto& n : nomi) {
            CAPTURE(n);
            const auto* q = k.pezzo(n);
            REQUIRE(q);
            CHECK(std::all_of(q->indici.begin(), q->indici.end(), [](std::uint8_t i) { return i == 0 || i >= pm::I_CONSOLLE; }));
        }
    }
}

TEST_CASE("manovra larga: la tela 960x540 solo alla Manovra del 688 nell'Enhanced" * doctest::skip(!CON_MANOVRA)) {
    CHECK(Plancia().ui.stazione_larga());
    CHECK_FALSE(Plancia("alfa").ui.stazione_larga());                                             // l'Alfa ha il Boksit
    CHECK_FALSE(Plancia("los_angeles", RegolaDanni::classica).ui.stazione_larga());
    CHECK_FALSE(Plancia("los_angeles", RegolaDanni::simulazione, false).ui.stazione_larga());     // --consolle no
}

TEST_CASE("manovra larga: la quota a schermo si rovescia, anche vicino alla superficie" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    UnitaClassica u = *b.m.giocatore();
    double prima = -1.0;
    for (double q = 0.0; q <= 300.0; q += 0.5) {
        u.quota = q;
        const double s = quota_a_schermo(b.m, u);
        CAPTURE(q);
        CHECK(s >= prima);
        prima = s;
        UnitaClassica w = u;
        w.quota = quota_da_schermo(b.m, u, s);
        CHECK(quota_a_schermo(b.m, w) == doctest::Approx(s).epsilon(0.001));
        if (q > 7.0) CHECK(w.quota == doctest::Approx(q).epsilon(0.001));
    }
}

TEST_CASE("manovra larga: ogni quadrante ordina il valore toccato" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    // la bussola: un clic a 90 gradi dalla linea di fede accosta di 90 gradi
    auto [x, y] = sul(pm::ROTTA_X, pm::QUADRANTI_Y, 90.0, 40.0);
    auto v = b.tocca(x, y);
    const Ordine* o = solo(v, TipoOrdine::accosta_per);
    REQUIRE(o);
    CHECK(o->a == doctest::Approx(90.0).epsilon(0.02));
    // la quota: 200 m sul quadrante, arrotondati a 5
    std::tie(x, y) = sul(pm::QUOTA_X, pm::QUADRANTI_Y, pm::angolo_quota(200.0), 45.0);
    v = b.tocca(x, y);
    o = solo(v, TipoOrdine::quota_con_angolo);
    REQUIRE(o);
    CHECK(std::fmod(o->a, 5.0) == doctest::Approx(0.0));
    CHECK(o->a == doctest::Approx(200.0).epsilon(0.03));
    CHECK(o->b == doctest::Approx(15.0));
    // la velocita': i giri per 12 nodi
    std::tie(x, y) = sul(pm::VELOCITA_X, pm::QUADRANTI_Y, pm::angolo_velocita(12.0), 45.0);
    v = b.tocca(x, y);
    o = solo(v, TipoOrdine::giri);
    REQUIRE(o);
    CHECK(o->a == doctest::Approx(b.m.dinamica(0)->giri_per_velocita(12.0)).epsilon(0.05));
    // il timone: 20 a dritta e 20 a sinistra
    for (const double g : {20.0, -20.0}) {
        std::tie(x, y) = sul(pm::INDICATORE_X[1], pm::INDICATORI_Y, g * 120.0 / pm::INDICATORE_GRADI[1], 30.0);
        v = b.tocca(x, y);
        o = solo(v, TipoOrdine::barra);
        REQUIRE(o);
        CHECK(o->a == doctest::Approx(g));
    }
    // e il battello obbedisce: con la barra al centro (accostando si perde velocita') l'elica gira per 12 nodi e si scende verso i 200 m
    b.nome("timone_centro");
    b.passa(300.0);
    CHECK(b.m.dinamica(0)->giri() == doctest::Approx(b.m.dinamica(0)->giri_per_velocita(12.0)).epsilon(0.05));
    CHECK(b.m.dinamica(0)->velocita_kn() > 8.0);   // coi giri di 12 nodi si accelera piano: ci arriva dopo un quarto d'ora
    CHECK(b.quota() > 170.0);
}

TEST_CASE("manovra larga: il telegrafo ha nove campane, dal mouse e dalle cifre" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    double prima = -1.0;
    for (int c = 0; c < pm::CAMPANE; ++c) {
        CAPTURE(c);
        const auto [x, y] = sul(pm::TELEGRAFO_X, pm::TELEGRAFO_Y, pm::angolo_campana(c), 55.0);
        const auto t = ManovraLarga::tocco(x, y);
        REQUIRE(t.zona == ManovraLarga::Zona::telegrafo);
        CHECK(t.valore == doctest::Approx(c));
        const auto v = b.tocca(x, y);
        const Ordine* o = solo(v, TipoOrdine::giri);
        REQUIRE(o);
        CHECK(o->a > prima);                       // ogni campana piu' giri di quella prima
        prima = o->a;
        CHECK(b.tocca(x, y).empty());              // la stessa campana due volte: un ordine solo
    }
    CHECK(prima == doctest::Approx(1.0).epsilon(0.02));
    Comandi c;
    c.cifre = {4};                                 // la quarta e' lo STOP
    const auto v = b.manda(c);
    REQUIRE(solo(v, TipoOrdine::giri));
    CHECK(solo(v, TipoOrdine::giri)->a == doctest::Approx(0.0));
    // fra MASSIMA e INDIETRO TUTTA non c'e' niente
    const auto [x, y] = sul(pm::TELEGRAFO_X, pm::TELEGRAFO_Y, (pm::angolo_campana(8.0) + pm::angolo_campana(0.0) + 360.0) / 2.0, 55.0);
    CHECK(ManovraLarga::tocco(x, y).zona == ManovraLarga::Zona::nessuna);
}

TEST_CASE("manovra larga: la cloche di destra gira la barra, quella di sinistra spinge la prua" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    // un quarto di giro a dritta, a piccoli passi: 30 gradi di barra, a scatti di 5
    std::vector<std::pair<int, int>> giro;
    for (int g = 0; g <= 90; g += 6) giro.push_back(sul(pm::CLOCHE_X[1], pm::CLOCHE_Y, g, 45.0));
    auto v = b.trascina(giro);
    REQUIRE(!v.empty());
    double prima = 0.0;
    for (const auto& o : v) {
        CHECK(o.tipo == TipoOrdine::barra);
        CHECK(o.a == doctest::Approx(prima + 5.0));
        prima = o.a;
    }
    CHECK(prima == doctest::Approx(30.0));
    // un tocco sul mozzo: timone al centro
    v = b.tocca(pm::CLOCHE_X[1], pm::CLOCHE_Y + 2);
    REQUIRE(solo(v, TipoOrdine::barra));
    CHECK(solo(v, TipoOrdine::barra)->a == doctest::Approx(0.0));
    // avanti (in su): la prua scende; lasciandola il battello tiene la quota dov'e'
    const int x = pm::CLOCHE_X[0], y = pm::CLOCHE_Y;
    v = b.trascina({{x, y}, {x, y - 20}, {x, y - 60}}, false);
    REQUIRE(!v.empty());
    CHECK(v.back().tipo == TipoOrdine::angolo_immersione);
    CHECK(v.back().a == doctest::Approx(15.0));
    Comandi c;
    c.mouse = {x, y - 60}, c.premuto = true;
    const double q0 = b.quota();
    for (int k = 0; k < 60; ++k) { b.manda(c); b.passa(DT); }
    CHECK(b.quota() > q0);
    c.premuto = false, c.rilascio.emplace_back(x, y - 60);
    v = b.manda(c);
    REQUIRE(solo(v, TipoOrdine::quota_con_angolo));
    CHECK(solo(v, TipoOrdine::quota_con_angolo)->a == doctest::Approx(b.m.giocatore()->quota).epsilon(0.05));
    // indietro: la prua sale
    v = b.trascina({{x, y}, {x, y + 60}});
    REQUIRE(solo(v, TipoOrdine::angolo_immersione));
    CHECK(solo(v, TipoOrdine::angolo_immersione)->a == doctest::Approx(-15.0));
}

TEST_CASE("manovra larga: le manopole mandano un ordine solo, quando la mano si ferma" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    b.disegna();                                   // in finestra c'e' il tempo del disegno: qui parte subito
    const int x = pm::MANOPOLA_X + 5;
    auto v = b.rotella(x, pm::manopola_y(0), 3);
    for (const auto& o : b.fermo(12)) v.push_back(o);
    REQUIRE(solo(v, TipoOrdine::accosta_per));
    CHECK(solo(v, TipoOrdine::accosta_per)->a == doctest::Approx(3.0));
    v = b.rotella(x, pm::manopola_y(1), 2);
    for (const auto& o : b.fermo(12)) v.push_back(o);
    REQUIRE(solo(v, TipoOrdine::quota_con_angolo));
    CHECK(solo(v, TipoOrdine::quota_con_angolo)->a == doctest::Approx(b.m.giocatore()->quota + 10.0).epsilon(0.03));
    // l'angolo massimo vale per l'ordine in corso
    b.tocca(sul(pm::QUOTA_X, pm::QUADRANTI_Y, pm::angolo_quota(250.0), 45.0).first, sul(pm::QUOTA_X, pm::QUADRANTI_Y, pm::angolo_quota(250.0), 45.0).second);
    v = b.rotella(x, pm::manopola_y(2), 3);
    for (const auto& o : b.fermo(12)) v.push_back(o);
    REQUIRE(solo(v, TipoOrdine::quota_con_angolo));
    CHECK(solo(v, TipoOrdine::quota_con_angolo)->b == doctest::Approx(30.0));
    Comandi c;
    c.minuti = -1;                                 // [ lo stringe
    v = b.manda(c);
    for (const auto& o : b.fermo(12)) v.push_back(o);
    REQUIRE(solo(v, TipoOrdine::quota_con_angolo));
    CHECK(solo(v, TipoOrdine::quota_con_angolo)->b == doctest::Approx(25.0));
    // la rotella vale anche sul perno dell'ago, dove un clic non ha un valore da ordinare
    CHECK(b.tocca(pm::VELOCITA_X, pm::QUADRANTI_Y).empty());
    v = b.rotella(pm::VELOCITA_X, pm::QUADRANTI_Y, 2);
    for (const auto& o : b.fermo(12)) v.push_back(o);
    CHECK(solo(v, TipoOrdine::giri));
}

TEST_CASE("manovra larga: se le macchine rifiutano l'ordine la leva del telegrafo torna dov'era" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    const auto cifra = [&](int n) { Comandi c; c.cifre = {n}; return b.manda(c); };
    REQUIRE(solo(cifra(5), TipoOrdine::giri));                // avanti 1/3
    b.passa(2.0);
    for (int k = 0; k < 3; ++k) b.ds.esplosione_interna(b.m, 0, k, 4.0);
    b.passa(2.0);
    REQUIRE(b.ds.limiti(0).velocita < 0.9);
    REQUIRE(solo(cifra(9), TipoOrdine::giri));                // massima: oltre quello che resta
    b.passa(1.0);
    CHECK(b.st.comandi_dinamica()->giri == doctest::Approx(b.m.dinamica(0)->giri_per_velocita(5.0)).epsilon(0.01));
    const auto v = b.manda([] { Comandi c; c.azioni = {Azione::telegrafo_avanti}; return c; }());   // uno scatto da 1/3, non dalla massima rifiutata
    REQUIRE(solo(v, TipoOrdine::giri));
    CHECK(solo(v, TipoOrdine::giri)->a == doctest::Approx(b.m.dinamica(0)->giri_per_velocita(10.0)).epsilon(0.01));
}

TEST_CASE("manovra larga: la leva del soffiaggio va tirata, e dopo gli sfoghi il 688 torna sotto" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    const auto& l = pm::LEVA[0];
    const int x = l.x + l.w / 2, y = l.y + 16;
    CHECK(b.tocca(x, y).empty());                  // un tocco solo non soffia niente
    auto v = b.trascina({{x, y}, {x, y + 10}, {x, y + 26}});
    REQUIRE(solo(v, TipoOrdine::emersione_emergenza));
    b.passa(150.0);
    REQUIRE(b.ds.sottomarino(0));
    const auto aria = [&] { double n = 0.0; for (const auto& k : b.ds.sottomarino(0)->danni->casse()) n += k.aria_Nm3; return n; };
    CHECK(b.m.giocatore()->quota < 12.0);
    CHECK(aria() > 1.0);
    // in superficie, 12 nodi, 60 m ordinati: con le casse piene d'aria non scende
    b.manda([] { Comandi c; c.cifre = {7}; return c; }());
    const auto giu = sul(pm::QUOTA_X, pm::QUADRANTI_Y, pm::angolo_quota(100.0), 45.0);
    b.tocca(giu.first, giu.second);
    b.passa(120.0);
    CHECK(b.m.giocatore()->quota < 20.0);
    // gli sfoghi aperti: l'aria se ne va e il battello scende alla quota ordinata
    b.nome("sfoga");
    v = b.applica();
    CHECK(solo(v, TipoOrdine::sfoga));
    b.passa(240.0);
    CHECK(aria() < 1.0);
    CHECK(b.m.giocatore()->quota > 80.0);
}

TEST_CASE("manovra larga: l'assetto si ordina sulla scala e coi tasti" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    const auto& r = pm::SCALA_ASSETTO;
    auto v = b.tocca(r.x + r.w / 2 + 30, r.y + 8);
    REQUIRE(solo(v, TipoOrdine::compensa));
    const double chiesto = solo(v, TipoOrdine::compensa)->a;
    CHECK(chiesto > 3.0);
    REQUIRE(b.ds.sottomarino(0));
    CHECK(b.ds.sottomarino(0)->danni->assetto_obiettivo_m3() == doctest::Approx(chiesto));
    b.nome("compensa_meno");
    v = b.applica();
    REQUIRE(solo(v, TipoOrdine::compensa));
    CHECK(solo(v, TipoOrdine::compensa)->a == doctest::Approx(-0.5));
    CHECK(b.ds.sottomarino(0)->danni->assetto_obiettivo_m3() == doctest::Approx(chiesto - 0.5));
}

TEST_CASE("manovra larga: ogni foglio, il registro e gli stati, nelle due lingue, coi comandi veri e dentro la tela" * doctest::skip(!CON_MANOVRA)) {
    const Lingua prima = lingua();
    for (const Lingua l : {Lingua::it, Lingua::en}) {
        imposta_lingua(l);
        for (const double luce : {1.0, 0.0}) {
            Plancia b;
            b.p.luce = luce;
            CAPTURE(static_cast<int>(l));
            CAPTURE(luce);
            const auto controlla = [&](const std::string& dove, const std::set<std::string>& ci_sono) {
                CAPTURE(dove);
                b.disegna();
                const auto k = b.comandi();
                for (const auto& x : ci_sono) { CAPTURE(x); CHECK(k.count(x) == 1); }
                for (const auto& a : b.ui.aree_vista()) {
                    CAPTURE(a.comando);
                    CHECK(a.x >= 0);
                    CHECK(a.y >= 0);
                    CHECK(a.x + a.w <= pm::LARGO);
                    CHECK(a.y + a.h <= pm::ALTO);
                }
            };
            for (int k = 0; k < 5; ++k) {
                b.nome("manovra_pagina_" + std::to_string(k));
                controlla("foglio " + std::to_string(k), {"manovra_pagina_0", "manovra_pagina_4", "sfoga", "compensa_piu", "compensa_meno", "posati", "periscopio", "antenna", "pilota_automatico",
                                                          "quota_periscopica", "quota_150_piedi", "barra_zero", "timone_sinistra", "timone_centro", "timone_dritta", "barra_su", "barra_giu",
                                                          "immersione_emergenza", "registro_messaggi"});
            }
            Comandi giro;
            giro.tab = 1;                          // dall'ultimo si torna al primo
            b.manda(giro);
            b.nome("registro_messaggi");
            controlla("registro", {"barra_giu"});
            b.nome("registro_messaggi");
            // dopo un'emergenza, coi fogli che leggono le casse vere
            b.manda([] { Comandi c; c.azioni = {Azione::emersione_emergenza}; return c; }());
            b.passa(20.0);
            b.nome("sfoga");
            b.passa(2.0);
            for (int k = 0; k < 5; ++k) {
                b.nome("manovra_pagina_" + std::to_string(k));
                controlla("in emergenza " + std::to_string(k), {"sfoga"});
            }
        }
    }
    imposta_lingua(prima);
}

TEST_CASE("manovra larga: di notte la consolle e' rossa" * doctest::skip(!CON_MANOVRA)) {
    Plancia b;
    Palette g, n;
    b.ui.palette_larga(g, 1.0);
    b.ui.palette_larga(n, 0.0);
    CHECK(g.rgb(0) == std::array<std::uint8_t, 3>{0, 0, 0});
    const auto somma = [](const Palette& p, std::size_t canale) { long s = 0; for (int i = pm::I_CONSOLLE; i < 256; ++i) s += p.rgb(i)[canale]; return static_cast<double>(s); };
    CHECK(somma(n, 0) / somma(n, 2) > 1.3 * somma(g, 0) / somma(g, 2));
}

TEST_CASE("manovra larga: guardare e sfogliare non cambia la partita" * doctest::skip(!CON_MANOVRA)) {
    Plancia largo, stretto("los_angeles", RegolaDanni::simulazione, false);
    for (int k = 0; k < 10; ++k) {
        largo.passa(5.0);
        stretto.passa(5.0);
        largo.disegna();
        Comandi c;
        c.mouse = {pm::ROTTA_X + 20, pm::QUADRANTI_Y - 20};
        c.tab = 1;
        CHECK(largo.manda(c).empty());
        largo.nome("manovra_pagina_2");
    }
    CHECK(largo.applica().empty());
    CHECK(largo.m.giocatore()->pos.x == stretto.m.giocatore()->pos.x);
    CHECK(largo.m.giocatore()->pos.y == stretto.m.giocatore()->pos.y);
    CHECK(largo.m.giocatore()->quota == stretto.m.giocatore()->quota);
    CHECK(largo.m.impronta_contatti() == stretto.m.impronta_contatti());
    CHECK(largo.ds.sottomarino(0) == nullptr);     // nessun modello delle casse nato dal solo disegno
}
