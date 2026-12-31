#include <doctest.h>

#include <set>

#include "banco_largo.hpp"
#include "manovra_alfa_posti.hpp"
#include "manovra_larga.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/battello.hpp"

// La Manovra dell'Alfa a 960x540: il pulto di «Boksit» coi tre modi per rotta e profondita', la leva unica, il telegrafo a
// tasti, ПОКС (app/manovra_larga_alfa, app/interfaccia_manovra_larga; roadmap 40)

namespace {

namespace pb = posti_boksit;
using ZonaBoksit = ManovraLarga::Zona;
const bool CON_BOKSIT = CON_DATI && fs::exists(std::string(M688_DATI) + "/consolle/manovra_alfa.con");

std::string scena_boksit() {   // l'Alfa a 100 m e 8 nodi verso nord, da sola
    const auto f = fs::temp_directory_path() / "m688_prova_boksit.lua";
    std::ofstream(f) << "return { id = 'PROVA', teatro = 'faroe', lato = 'urss', paesaggio_sonoro = false, gestori_giocatore = { punto_di_rotta = 'VAI', pilota_automatico_off = 'FERMA' },\n"
                     << "script = { VAI = function(u, p) m688.vai_a(u, p[1], p[2], 30, 'ARRIVA') m688.salva_modello(u) end, ARRIVA = function(u) end, FERMA = function(u) m688.ferma_navigazione(u) end }, varianti = { { probabilita = 1, unita = {\n"
                     << "{ id = 0, classe = 'alfa', categoria = 'sottomarino', flag = 9, giocatore = true, posizione = { x = 0, y = 0 }, quota_m = 100, rotta = 0, velocita_kn = 8,"
                     << " modello = { massima_kn = 41, virata_gradi_s = 2, accel_kn_s = 0.8, quota_m_s = 1.5, quota_max_m = 600, integrita = 200 } },\n"
                     << "}, timer = {} } } }\n";
    return f.string();
}

struct PultoBoksit : Banco {
    DanniSottomarini ds;
    explicit PultoBoksit(RegolaDanni regola = RegolaDanni::simulazione, bool larga = true) : Banco("alfa", regola, larga, 4, scena_boksit()), ds(classi, M688_DATI, 1) {
        if (regola == RegolaDanni::simulazione) st.usa_danni(&ds);
        ui.imposta_quota_collaudo(400.0);
        passa(1.0);
    }
    std::vector<Ordine> applica() {   // gli ordini della plancia arrivano alla partita, come in main.cpp
        const auto v_ = ordini.consegna(m.tempo());
        for (const auto& o : v_) {
            if (o.tipo == TipoOrdine::emersione_emergenza) ds.esaurisci(m, 0);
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
            st.dopo_passo(m);
            ui.dopo_passo();
        }
    }
    std::vector<Ordine> manda(const Comandi& c) { ui.comandi(c, v, DT); return applica(); }
    std::vector<Ordine> trascina(const std::vector<std::pair<int, int>>& dove, bool lascia = true) {
        Comandi c;
        c.clic.push_back(dove.front()), c.mouse = dove.front(), c.premuto = true;
        auto r = manda(c);
        c.clic.clear();
        for (std::size_t k = 1; k < dove.size(); ++k) { c.mouse = dove[k]; for (const auto& o : manda(c)) r.push_back(o); }
        if (lascia) { c.premuto = false, c.rilascio.push_back(dove.back()); for (const auto& o : manda(c)) r.push_back(o); }
        return r;
    }
    std::vector<Ordine> tocca(int x, int y) { return trascina({{x, y}}); }
    std::vector<Ordine> tocca(Rettangolo r) { return tocca(r.x + r.w / 2, r.y + r.h / 2); }
    std::vector<Ordine> rotella(int x, int y, int quanto) {   // e la mano si ferma
        Comandi c;
        c.mouse = {x, y}, c.rotella = quanto;
        auto r = manda(c);
        c = {}, c.mouse = {-1, -1};
        for (int k = 0; k < 12; ++k) for (const auto& o : manda(c)) r.push_back(o);
        return r;
    }
    bool pilota() const { return m.pilota_automatico(); }
};

std::pair<int, int> sul(double cx, double cy, double g, double r) { return {static_cast<int>(std::floor(cx + std::sin(radianti(g)) * r)), static_cast<int>(std::floor(cy - std::cos(radianti(g)) * r))}; }
const Ordine* solo(const std::vector<Ordine>& v, TipoOrdine t) {
    const Ordine* r = nullptr;
    for (const auto& o : v) if (o.tipo == t) { if (r) return nullptr; r = &o; }
    return r;
}

}  // namespace

TEST_CASE("boksit: la consolle ha tutti i pezzi, nei suoi colori" * doctest::skip(!CON_BOKSIT)) {
    const ConsolleLarga k = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/manovra_alfa.con");
    CHECK(k.larghezza() == pb::LARGO);
    CHECK(k.altezza() == pb::ALTO);
    std::vector<std::string> nomi{"sfondo", "coperchio", "soffio"};
    const auto serie = [&](const std::string& p, int n, const std::string& s = "") { for (int i = 0; i < n; ++i) nomi.push_back(p + std::to_string(i) + s); };
    serie("spia", pb::SPIE), serie("tappa", pb::TAPPE), serie("aperta", pb::APERTURE), serie("avviso", pb::AVVISI), serie("campana", pb::CAMPANE);
    for (const char* s : {"_acceso", "_ambra", "_premuto"}) serie("tasto", pb::TASTI, s);
    for (int i = 0; i < pb::ORDINI; ++i) serie("manopola" + std::to_string(i) + "_", pb::GIRI_MANOPOLA);
    for (int a = 0; a < 2; ++a) serie("modo" + std::to_string(a) + "_", pb::MODI);
    for (int i = 0; i < pb::LEVE_X; ++i) serie("leva_" + std::to_string(i) + "_", pb::LEVE_Y);
    for (const auto& n : nomi) {
        CAPTURE(n);
        const auto* q = k.pezzo(n);
        REQUIRE(q);
        CHECK(std::all_of(q->indici.begin(), q->indici.end(), [](std::uint8_t i) { return i == 0 || i >= pb::I_CONSOLLE; }));
    }
}

TEST_CASE("boksit: la tela 960x540 alla Manovra dell'Alfa, con la luce bianca anche di notte" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    CHECK(b.ui.stazione_larga());
    CHECK_FALSE(PultoBoksit(RegolaDanni::simulazione, false).ui.stazione_larga());
    CHECK_FALSE(PultoBoksit(RegolaDanni::classica).ui.stazione_larga());
    Palette g, n;
    b.ui.palette_larga(g, 1.0);
    b.ui.palette_larga(n, 0.0);
    for (int i = 0; i < 256; ++i) CHECK(g.rgb(i) == n.rgb(i));
}

TEST_CASE("boksit: i pezzi che si toccano non si coprono e stanno nella tela" * doctest::skip(!CON_BOKSIT)) {
    std::vector<Rettangolo> r;
    for (int k = 0; k < pb::TASTI; ++k) r.push_back(pb::tasto(k));
    for (int c = 0; c < pb::CAMPANE; ++c) r.push_back(pb::campana(c));
    for (int a = 0; a < 2; ++a) for (int m = 0; m < pb::MODI; ++m) r.push_back(pb::modo(a, m));
    for (int k = 0; k < pb::AVVISI; ++k) r.push_back(pb::avviso(k));
    for (int k = 0; k < pb::APERTURE; ++k) r.push_back(pb::apertura(k));
    for (const auto& x : {pb::SOFFIO, pb::LEVA, pb::SCHERMO, pb::RISPOSTA, pb::SCALA_ASSETTO, pb::RATEO}) r.push_back(x);
    for (std::size_t i = 0; i < r.size(); ++i) {
        CAPTURE(i);
        CHECK((r[i].x >= 0 && r[i].y >= 0 && r[i].x + r[i].w <= pb::LARGO && r[i].y + r[i].h <= pb::STRISCIA.y));
        for (std::size_t j = i + 1; j < r.size(); ++j) {
            CAPTURE(j);
            CHECK_FALSE((r[i].x < r[j].x + r[j].w && r[j].x < r[i].x + r[i].w && r[i].y < r[j].y + r[j].h && r[j].y < r[i].y + r[i].h));
        }
    }
}

TEST_CASE("boksit: i quadranti ordinano il valore toccato, sulle scale dell'Alfa" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    auto [x, y] = sul(pb::ROTTA_X, pb::QUADRANTI_Y, 90.0, 40.0);
    auto v = b.tocca(x, y);
    REQUIRE(solo(v, TipoOrdine::accosta_per));
    CHECK(solo(v, TipoOrdine::accosta_per)->a == doctest::Approx(90.0).epsilon(0.02));
    std::tie(x, y) = sul(pb::QUOTA_X, pb::QUADRANTI_Y, pb::angolo_quota(300.0), 50.0);
    v = b.tocca(x, y);
    REQUIRE(solo(v, TipoOrdine::quota_con_angolo));
    CHECK(solo(v, TipoOrdine::quota_con_angolo)->a == doctest::Approx(300.0).epsilon(0.03));
    std::tie(x, y) = sul(pb::VELOCITA_X, pb::VELOCITA_Y, pb::angolo_velocita(38.0), 45.0);   // oltre il fondo scala del 688
    v = b.tocca(x, y);
    REQUIRE(solo(v, TipoOrdine::giri));
    CHECK(solo(v, TipoOrdine::giri)->a == doctest::Approx(b.m.dinamica(0)->giri_per_velocita(38.0)).epsilon(0.05));
    std::tie(x, y) = sul(pb::INDICATORE_X[1], pb::INDICATORE_Y[1], 20.0 * 120.0 / pb::INDICATORE_GRADI[1], 24.0);
    v = b.tocca(x, y);
    REQUIRE(solo(v, TipoOrdine::barra));
    CHECK(solo(v, TipoOrdine::barra)->a == doctest::Approx(20.0));
    // i contatori a rulli con la rotella
    b.nome("timone_centro");
    b.applica();
    v = b.rotella(pb::CONTATORE[1].manopola + 5, pb::MANOPOLE_Y, 2);
    REQUIRE(solo(v, TipoOrdine::quota_con_angolo));
    CHECK(solo(v, TipoOrdine::quota_con_angolo)->a == doctest::Approx(310.0).epsilon(0.03));
}

TEST_CASE("boksit: il telegrafo a tasti da' le nove campane" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    double prima = -1.0;
    for (int c = 0; c < pb::CAMPANE; ++c) {
        CAPTURE(c);
        const Rettangolo r = pb::campana(c);
        const auto t = ManovraLarga::tocco(r.x + r.w / 2, r.y + r.h / 2, true);
        CHECK(t.zona == ZonaBoksit::telegrafo);
        CHECK(t.valore == doctest::Approx(c));
        const auto v = b.tocca(r);
        REQUIRE(solo(v, TipoOrdine::giri));
        CHECK(solo(v, TipoOrdine::giri)->a > prima);
        prima = solo(v, TipoOrdine::giri)->a;
        CHECK(b.tocca(r).empty());
    }
}

TEST_CASE("boksit: a mano e in automatico, il tasto acceso dice chi governa" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    auto v = b.tocca(pb::modo(0, 0));                                    // la rotta a mano: il modo e la barra al centro
    CHECK(solo(v, TipoOrdine::modo_boksit));
    REQUIRE(solo(v, TipoOrdine::barra));
    CHECK(solo(v, TipoOrdine::barra)->a == doctest::Approx(0.0));
    CHECK(b.st.modo_boksit(0) == ModoBoksit::manuale);
    v = b.tocca(pb::modo(0, 1));                                         // in automatico: la rotta di adesso
    REQUIRE(solo(v, TipoOrdine::accosta_per));
    CHECK(solo(v, TipoOrdine::accosta_per)->a == doctest::Approx(std::round(b.m.dinamica(0)->rotta())));
    CHECK(b.st.modo_boksit(0) == ModoBoksit::automatico);
    v = b.tocca(pb::modo(1, 0));                                         // la profondita' a mano: in piano
    REQUIRE(solo(v, TipoOrdine::angolo_immersione));
    CHECK_FALSE(b.st.comandi_dinamica()->quota_m);
    v = b.tocca(pb::modo(1, 1));                                         // in automatico: la quota di adesso
    REQUIRE(solo(v, TipoOrdine::quota_con_angolo));
    CHECK(solo(v, TipoOrdine::quota_con_angolo)->a == doctest::Approx(b.m.giocatore()->quota).epsilon(0.05));
    // Ctrl+B gira fra i due finche' non c'e' un programma
    b.nome("boksit_rotta");
    v = b.applica();
    REQUIRE(solo(v, TipoOrdine::barra));
    b.nome("boksit_rotta");
    v = b.applica();
    CHECK(solo(v, TipoOrdine::accosta_per));
}

TEST_CASE("boksit: il programma prende i punti di rotta della carta" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    b.tocca(pb::modo(0, 2));                                             // senza punti non parte
    CHECK_FALSE(b.pilota());
    b.m.applica({b.m.tempo(), TipoOrdine::punto_di_rotta, 0.0, 3000.0});
    b.m.applica({b.m.tempo(), TipoOrdine::punto_di_rotta, 3000.0, 3000.0});
    b.tocca(pb::modo(0, 2));
    b.passa(1.0);
    CHECK(b.pilota());
    CHECK(b.st.modo_boksit(0) == ModoBoksit::programma);
    CHECK(b.st.tappe_boksit() == 2);
    b.tocca(pb::modo(0, 0));                                             // a mano si lascia
    CHECK_FALSE(b.pilota());
    CHECK(b.st.modo_boksit(0) == ModoBoksit::manuale);
}

TEST_CASE("boksit: una leva sola per la barra e la profondita', e lasciandola torna al centro" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    const int x = pb::LEVA_X, y = pb::LEVA_Y;
    auto v = b.trascina({{x, y}, {x + 20, y}, {x + 45, y}}, false);       // di lato: solo la barra
    REQUIRE(!v.empty());
    for (const auto& o : v) CHECK(o.tipo == TipoOrdine::barra);
    CHECK(v.back().a == doctest::Approx(30.0));
    Comandi c;
    c.mouse = {x + 45, y}, c.rilascio.emplace_back(x + 45, y);
    v = b.manda(c);
    REQUIRE(solo(v, TipoOrdine::barra));
    CHECK(solo(v, TipoOrdine::barra)->a == doctest::Approx(0.0));
    CHECK_FALSE(solo(v, TipoOrdine::quota_con_angolo));
    // in avanti e a sinistra insieme: scende e accosta; lasciata, la quota di li'
    v = b.trascina({{x, y}, {x - 20, y - 20}, {x - 45, y - 60}});
    double angolo = 0.0, barra = 0.0;
    for (const auto& o : v) {
        if (o.tipo == TipoOrdine::angolo_immersione) angolo = std::max(angolo, o.a);
        if (o.tipo == TipoOrdine::barra) barra = std::min(barra, o.a);
    }
    CHECK(angolo == doctest::Approx(15.0));
    CHECK(barra == doctest::Approx(-30.0));
    CHECK(solo(v, TipoOrdine::quota_con_angolo));
    // un tocco solo: uno scatto da quella parte
    v = b.tocca(x + 40, y);
    REQUIRE(solo(v, TipoOrdine::barra));
    CHECK(solo(v, TipoOrdine::barra)->a > 0.0);
    CHECK(solo(b.tocca(x, y - 40), TipoOrdine::quota_con_angolo));
}

TEST_CASE("boksit: il soffiaggio sta sotto il coperchio" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    CHECK(b.tocca(pb::SOFFIO).empty());                                  // il primo tocco lo alza soltanto
    Comandi fermo;
    fermo.mouse = {-1, -1};
    for (int k = 0; k < 60; ++k) b.manda(fermo);                          // e dopo un po' ricade
    CHECK(b.tocca(pb::SOFFIO).empty());
    const auto v = b.tocca(pb::SOFFIO);
    CHECK(solo(v, TipoOrdine::emersione_emergenza));
    b.passa(100.0);
    CHECK(b.m.giocatore()->quota < 30.0);
}

TEST_CASE("boksit: col Tan inserito l'assetto a mano non si tocca" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit b;
    b.disegna();
    CHECK(b.comandi().count("compensa_piu") == 1);
    b.nome("tan");
    CHECK(solo(b.applica(), TipoOrdine::tan));
    CHECK(b.ds.tan(0));
    b.disegna();
    CHECK(b.comandi().count("tan") == 1);
    CHECK(b.comandi().count("compensa_piu") == 0);
    b.nome("tan");
    b.applica();
    CHECK_FALSE(b.ds.tan(0));
}

TEST_CASE("boksit: ogni foglio e gli stati, nelle due lingue, coi comandi veri e dentro la tela" * doctest::skip(!CON_BOKSIT)) {
    const Lingua prima = lingua();
    for (const Lingua l : {Lingua::it, Lingua::en}) {
        imposta_lingua(l);
        CAPTURE(static_cast<int>(l));
        PultoBoksit b;
        const auto controlla = [&](const std::string& dove) {
            CAPTURE(dove);
            b.disegna();
            const auto k = b.comandi();
            for (const char* x : {"manovra_pagina_0", "manovra_pagina_4", "sfoga", "tan", "posati", "periscopio", "antenna", "quota_periscopica", "quota_150_piedi", "barra_zero", "timone_sinistra",
                                  "timone_centro", "timone_dritta", "barra_su", "barra_giu", "immersione_emergenza", "registro_messaggi", "boksit_tappa"}) { CAPTURE(x); CHECK(k.count(x) == 1); }
            for (const auto& a : b.ui.aree_vista()) { CAPTURE(a.comando); CHECK((a.x >= 0 && a.y >= 0 && a.x + a.w <= pb::LARGO && a.y + a.h <= pb::ALTO)); }
        };
        for (int k = 0; k < 5; ++k) { b.nome("manovra_pagina_" + std::to_string(k)); controlla("foglio " + std::to_string(k)); }
        b.manda([] { Comandi c; c.azioni = {Azione::emersione_emergenza}; return c; }());
        b.passa(20.0);
        for (int k = 0; k < 5; ++k) { b.nome("manovra_pagina_" + std::to_string(k)); controlla("in emergenza " + std::to_string(k)); }
    }
    imposta_lingua(prima);
}

TEST_CASE("boksit: guardare e sfogliare non cambia la partita" * doctest::skip(!CON_BOKSIT)) {
    PultoBoksit largo, stretto(RegolaDanni::simulazione, false);
    for (int k = 0; k < 8; ++k) {
        largo.passa(5.0), stretto.passa(5.0);
        largo.disegna();
        Comandi c;
        c.mouse = {pb::ROTTA_X + 20, pb::QUADRANTI_Y - 20}, c.tab = 1;
        CHECK(largo.manda(c).empty());
    }
    CHECK(largo.m.giocatore()->pos.x == stretto.m.giocatore()->pos.x);
    CHECK(largo.m.giocatore()->pos.y == stretto.m.giocatore()->pos.y);
    CHECK(largo.m.giocatore()->quota == stretto.m.giocatore()->quota);
    CHECK(largo.m.impronta_contatti() == stretto.m.impronta_contatti());
}
