#include <doctest.h>

#include <cstring>

#include "banco_largo.hpp"
#include "grafica/oculare.hpp"
#include "nucleo/fondale.hpp"
#include "nucleo/periscopi.hpp"
#include "periscopio_largo.hpp"
#include "periscopio_largo_posti.hpp"
#include "rilievo_vista.hpp"

// La stazione Periscopio a 960x540: la testa col mare dentro (app/periscopio_largo, app/interfaccia_periscopio_largo; roadmap 40)

namespace {

namespace pp = posti_periscopio;

// Il 688 a quota periscopica verso nord, a 3 nodi; un Krivak a 4 km a nord-est che va a 090, un Charlie II a 3 km a ovest
std::string scena_periscopio(const std::string& classe) {
    const auto f = fs::temp_directory_path() / ("m688_prova_periscopio_largo_" + classe + ".lua");
    const std::string sub = "modello = { massima_kn = 32, virata_gradi_s = 1, accel_kn_s = 0.5, quota_m_s = 1, quota_max_m = 450, integrita = 200, rumore = 8, sonar = 19 }";
    const std::string nave = "modello = { massima_kn = 30, virata_gradi_s = 1, accel_kn_s = 0.5, quota_m_s = 0, quota_max_m = 0, integrita = 100, rumore = 14, sonar = 0 }";
    std::ofstream(f) << "return { id = 'PROVA', teatro = 'faroe', lato = 'usa', ora_utc = 12, paesaggio_sonoro = false, script = {}, varianti = { { probabilita = 1, unita = {\n"
                     << "{ id = 0, classe = '" << classe << "', categoria = 'sottomarino', flag = 9, giocatore = true, posizione = { x = 0, y = 0 }, quota_m = 6.096, rotta = 0, velocita_kn = 3, " << sub << " },\n"
                     << "{ id = 2, classe = 'krivak2', categoria = 'nave', flag = 18, posizione = { x = 2830, y = 2830 }, quota_m = 0, rotta = 90, velocita_kn = 12, " << nave << " },\n"
                     << "{ id = 3, classe = 'charlie2', categoria = 'sottomarino', flag = 25, posizione = { x = -3000, y = 0 }, quota_m = 100, rotta = 0, velocita_kn = 10, " << sub << " },\n"
                     << "}, timer = {} } } }\n";
    return f.string();
}

struct Torre : Banco {
    explicit Torre(const std::string& classe = "los_angeles", RegolaDanni regola = RegolaDanni::simulazione, bool larga = true)
        : Banco(classe, regola, larga, 5, scena_periscopio(classe)) {
        m.usa_meteo(Missione::ModoMeteo::semplificato);
        avanza(1.0);
    }
    const StatoPeriscopio& s() const { return m.posto_periscopi()->stato(); }
    const DatiPeriscopio& d() const { return *m.posto_periscopi()->dati(); }
    std::vector<Ordine> applica() {   // gli ordini della plancia arrivano alla partita
        const auto v_ = ordini.consegna(m.tempo());
        for (const auto& o : v_) if (!st.consegna(m, o)) m.applica(o);
        return v_;
    }
    void alza() {
        m.applica({m.tempo(), TipoOrdine::periscopio, 0, 0, 1});
        avanza(12.0);
        REQUIRE(s().su);
    }
    void manda(const Comandi& c, int volte = 1) { for (int k = 0; k < volte; ++k) { ui.comandi(c, v, DT); applica(); m.avanza(DT); } }
    void rotella(int x, int y, int quanto) { Comandi c; c.mouse = {x, y}; c.rotella = quanto; manda(c); }
    void premi(int x, int y) { Comandi c; c.clic.emplace_back(x, y); c.mouse = {x, y}; c.premuto = true; manda(c); c.clic.clear(); c.premuto = false; c.rilascio.emplace_back(x, y); manda(c); }
    void gira() { Comandi c; c.mouse = {-1, -1}; manda(c, 40); }          // il tempo che il periscopio arrivi
    int bersaglio() {
        int id = -1;
        for (const auto& o : ordini.storico()) if (o.tipo == TipoOrdine::designa_bersaglio) id = o.n;
        return id;
    }
    double ppr() const {   // la scala della vista, da sola
        ParametriOculare q = parametri_oculare(d(), s());
        q.posto = pp::posto(q.modo == ModoOculare::tv);
        return oculare::pixel_per_radiante(q);
    }
    void mira(double ril) { v.rilevamento = normalizza_360(ril); Comandi c; c.mouse = {-1, -1}; manda(c); }
    double ril_di(int id) { return rilevamento(m.giocatore()->pos, m.unita().at(id).pos); }
};

double scarto(double a, double b) { return std::fabs(normalizza_180(a - b)); }

}  // namespace

TEST_CASE("periscopio largo: le due consolle hanno tutti i pezzi, nei colori che la vista non usa" * doctest::skip(!CON_DATI)) {
    const std::set<int> suoi(pp::COLORI_CONSOLLE.begin(), pp::COLORI_CONSOLLE.end());
    CHECK(suoi.size() == pp::COLORI_CONSOLLE.size());
    const auto libero = [&](int da, int fino) { for (int i = da; i <= fino; ++i) { CAPTURE(i); CHECK(suoi.count(i) == 0); } };
    libero(0, 15);     // l'EGA dei segni e delle scritte
    libero(pp::I_FOSFORO, pp::I_FOSFORO + pp::N_FOSFORO - 1);
    libero(pp::I_ROSSO, pp::I_ROSSO + pp::N_ROSSO - 1);
    libero(96, 247);   // il cielo, il mare, la terra, le navi, i modi notte
    const std::vector<std::uint8_t> indici(pp::COLORI_CONSOLLE.begin(), pp::COLORI_CONSOLLE.end());
    std::vector<std::string> nomi{"sfondo", "testa_tv", "lampada", "lampada_tv"};
    for (int k = 0; k < pp::TASTI; ++k)
        for (const char* s : {"_acceso", "_ambra", "_premuto"}) nomi.push_back("tasto" + std::to_string(k) + s);
    for (int k = 0; k < pp::SPIE; ++k) nomi.push_back("spia" + std::to_string(k));
    for (int k = 0; k < pp::LUCI_BARRA; ++k) nomi.push_back("barra" + std::to_string(k));
    for (int k = 0; k < pp::LUCI_GUARDATA; ++k) nomi.push_back("guardata" + std::to_string(k));
    for (int k = 0; k < pp::GIRI_VOLANTINO; ++k) nomi.push_back("volantino_" + std::to_string(k));
    for (int k = 0; k < 2; ++k) {
        for (int j = 0; j < pp::SCATTI; ++j) nomi.push_back("manopola" + std::to_string(k) + "_" + std::to_string(j)), nomi.push_back("manopola" + std::to_string(k) + "_tv_" + std::to_string(j));
        for (int j = 0; j < pp::GIRI_MANIGLIA; ++j) nomi.push_back("maniglia" + std::to_string(k) + "_" + std::to_string(j));
    }
    for (const char* n : {"giorno", "notte"}) {
        const auto c = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/periscopio_688_" + n + ".con", indici);
        CHECK(c.larghezza() == pp::LARGO);
        CHECK(c.altezza() == pp::ALTO);
        for (const auto& x : nomi) {
            CAPTURE(x);
            const auto* q = c.pezzo(x);
            REQUIRE(q);
            CHECK(std::all_of(q->indici.begin(), q->indici.end(), [&](std::uint8_t i) { return i == 0 || suoi.count(i) == 1; }));
        }
    }
}

TEST_CASE("periscopio largo: la tela 960x540 solo al Periscopio del 688 nell'Enhanced" * doctest::skip(!CON_DATI)) {
    Torre b;
    CHECK(b.ui.stazione_larga());
    CHECK(b.ui.vista_larga());
    b.nome("aiuto_comandi");
    CHECK_FALSE(b.ui.vista_larga());
    b.nome("aiuto_comandi");
    CHECK(b.ui.vista_larga());
    Comandi c;
    c.stazione = 6;   // la Carta e' larga, ma di fuori non si vede
    b.ui.comandi(c, b.v, DT);
    CHECK(b.ui.stazione_larga());
    CHECK_FALSE(b.ui.vista_larga());
    Torre alfa("alfa");
    CHECK_FALSE(alfa.ui.stazione_larga());
    Torre classico("los_angeles", RegolaDanni::classica);
    CHECK_FALSE(classico.ui.stazione_larga());
    Torre stretto("los_angeles", RegolaDanni::simulazione, false);
    CHECK_FALSE(stretto.ui.stazione_larga());
}

TEST_CASE("periscopio largo: la consolle si posa attorno alla vista e dentro l'oculare lascia il mare" * doctest::skip(!CON_DATI)) {
    Torre b;
    b.alza();
    const auto vede = [&](int x, int y) { return b.t.at(x, y) == 100; };
    const auto riempi = [&] { for (int y = 0; y < pp::ALTO; ++y) std::memset(b.t.riga(y), 100, pp::LARGO); };
    riempi();
    b.disegna();
    CHECK(vede(pp::OCCHIO_X, pp::OCCHIO_Y));
    for (int g = 0; g < 360; g += 5) {
        CAPTURE(g);
        const double a = radianti(g);
        CHECK(vede(static_cast<int>(pp::OCCHIO_X + std::sin(a) * (pp::OCCHIO_R - 4)), static_cast<int>(pp::OCCHIO_Y - std::cos(a) * (pp::OCCHIO_R - 4))));
        CHECK_FALSE(vede(static_cast<int>(pp::OCCHIO_X + std::sin(a) * (pp::OCCHIO_R + 5)), static_cast<int>(pp::OCCHIO_Y - std::cos(a) * (pp::OCCHIO_R + 5))));
    }
    int fuori = 0;
    for (int y = 0; y < pp::ALTO; ++y)
        for (int x = 0; x < pp::LARGO; ++x) fuori += vede(x, y) && std::hypot(x + 0.5 - pp::OCCHIO_X, y + 0.5 - pp::OCCHIO_Y) > pp::OCCHIO_R + 3;
    CHECK(fuori == 0);
    // la TV del Type 18: il monitor al posto dell'oculare
    b.m.applica({b.m.tempo(), TipoOrdine::scegli_periscopio, 0, 0, 1});
    b.avanza(25.0);
    REQUIRE(b.s().su);
    b.m.vista_periscopio(0, ModoVista::tv);
    riempi();
    b.disegna();
    const Rettangolo& r = pp::VISTA_TV;
    for (const auto& [x, y] : {std::pair{r.x + 12, r.y + r.h / 2}, {r.x + r.w - 12, r.y + r.h / 2}, {r.x + r.w / 2, r.y + 6}, {r.x + r.w / 2, r.y + r.h - 6}}) CHECK(vede(x, y));
    for (const auto& [x, y] : {std::pair{r.x - 5, r.y + r.h / 2}, {r.x + r.w + 5, r.y + r.h / 2}, {r.x + r.w / 2, r.y - 5}, {r.x + r.w / 2, r.y + r.h + 5}}) CHECK_FALSE(vede(x, y));
}

TEST_CASE("periscopio largo: la penombra scurisce solo il bordo, coi colori della vista") {
    Palette p;
    for (int i = 0; i < 256; ++i) p.imposta(i, static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(i));
    for (const bool tv : {false, true}) {
        CAPTURE(tv);
        const int c = tv ? 170 : 230;   // coi modi notte tutto sta nella rampa 160-174
        Tela t(pp::LARGO, pp::ALTO);
        for (int y = 0; y < pp::ALTO; ++y) std::memset(t.riga(y), c, pp::LARGO);
        PeriscopioLargo::rifinisci_vista(t, p, tv, 0.0);
        const Rettangolo r = pp::posto(tv).tela;
        const int my = r.y + r.h / 2, mx = r.x + r.w / 2;
        CHECK(t.at(mx, my) == c);
        CHECK(t.at(r.x + 40, my) == c);
        CHECK(t.at(r.x, r.y) == 0);                 // l'angolo e' fuori dal campo
        CHECK(t.at(r.x - 1, my) == c);              // fuori dalla vista non si tocca
        const auto media = [&](int x) { double s = 0; for (int y = my - 20; y < my + 20; ++y) s += t.at(x, y); return s / 40.0; };
        CHECK(media(r.x + 3) < media(r.x + 12));
        CHECK(media(r.x + 12) <= c);
        for (int y = r.y; y < r.y + r.h; ++y)
            for (int x = r.x; x < r.x + r.w; ++x) {
                const int i = t.at(x, y);
                if (tv ? (i != 0 && (i < 160 || i > 174)) : (i != 0 && (i < 96 || i > 247))) FAIL("colore " << i << " fuori dalla vista");
            }
    }
    // il rollio gira la vista attorno al centro: un orizzonte s'inclina
    Tela t(pp::LARGO, pp::ALTO);
    for (int y = 0; y < pp::ALTO; ++y) std::memset(t.riga(y), y < pp::OCCHIO_Y ? 200 : 120, pp::LARGO);
    PeriscopioLargo::rifinisci_vista(t, p, false, 5.0);
    const auto orizzonte = [&](int x) { int y = pp::OCCHIO_Y - 60; while (t.at(x, y) == 200) ++y; return y; };
    CHECK(std::abs(orizzonte(pp::OCCHIO_X) - pp::OCCHIO_Y) <= 1);
    CHECK(std::abs(std::abs(orizzonte(pp::OCCHIO_X + 100) - orizzonte(pp::OCCHIO_X - 100)) - 200 * std::tan(radianti(5.0))) < 2.5);
}

TEST_CASE("periscopio largo: il nastro ha la scala della vista e un clic ci porta la mira" * doctest::skip(!CON_DATI)) {
    Torre b;
    b.alza();
    b.mira(20.0);
    for (const double d : {-12.0, -3.0, 0.0, 7.5}) {   // dove cade sul nastro, un clic porta li'
        b.mira(20.0);
        const int x = static_cast<int>(PeriscopioLargo::x_nastro(d, b.ppr()));
        b.premi(x, pp::NASTRO.y + 6);
        b.gira();
        CAPTURE(d);
        CHECK(scarto(b.v.rilevamento, 20.0 + d) < 0.15);
    }
    // le frecce riprendono la mano a meta' strada
    b.mira(20.0);
    Comandi via;
    via.clic.emplace_back(pp::CERCHIO_X, pp::CERCHIO_Y + 60);   // la poppa
    via.mouse = {pp::CERCHIO_X, pp::CERCHIO_Y + 60};
    b.manda(via);
    const double prima = b.v.rilevamento;
    CHECK(scarto(prima, 20.0) > 3.0);
    Comandi freccia;
    freccia.ruota = 1;
    b.manda(freccia);
    b.gira();
    CHECK(scarto(b.v.rilevamento, prima) < 5.0);
}

TEST_CASE("periscopio largo: un contatto si designa dal nastro e si punta dal cerchio e dalla tabella" * doctest::skip(!CON_DATI)) {
    Torre b;
    b.alza();
    for (int k = 0; k < 60 && !b.m.giocatore()->contatti.count(2); ++k) b.avanza(5.0);
    REQUIRE(b.m.giocatore()->contatti.count(2));
    b.nome("peri_pagina_1");
    b.disegna();
    REQUIRE(b.comandi().count("peri_punta_2") == 1);
    b.mira(200.0);
    b.nome("peri_punta_2");
    b.gira();
    CHECK(scarto(b.v.rilevamento, b.ril_di(2)) < 4.0);   // il rilevamento e' quello del sonar, col suo errore
    const double ril = b.v.rilevamento;
    // sotto il tamburo, al centro, c'e' adesso la sua lettera
    b.premi(pp::OCCHIO_X, pp::NASTRO.y + pp::NASTRO_NUMERI + 5);
    CHECK(b.bersaglio() == 2);
    // sul cerchio, la lettera al suo rilevamento polare
    b.mira(200.0);
    const double a = radianti(ril - b.m.giocatore()->rotta);
    b.premi(static_cast<int>(pp::CERCHIO_X + std::sin(a) * 43.0), static_cast<int>(pp::CERCHIO_Y - std::cos(a) * 43.0));
    b.gira();
    CHECK(scarto(b.v.rilevamento, ril) < 1.5);
    // la scelta del bersaglio coi tasti prende anche chi sta fuori dal nastro
    b.mira(normalizza_360(ril + 180.0));
    Comandi g;
    g.bersaglio = true;
    b.manda(g);
    b.disegna();
    Comandi t;
    t.tab = 1;
    b.manda(t);
    Comandi i;
    i.invio = true;
    b.manda(i);
    CHECK(b.bersaglio() >= 0);
}

TEST_CASE("periscopio largo: le lettere sul cerchio non si coprono") {
    const auto v = PeriscopioLargo::posti_cerchio({10.0, 12.0, 14.0, 200.0});
    REQUIRE(v.size() == 4);
    for (std::size_t i = 0; i < v.size(); ++i)
        for (std::size_t j = 0; j < i; ++j) CHECK((std::fabs(v[i].x - v[j].x) >= 7.0 || std::fabs(v[i].y - v[j].y) >= 9.0));
    CHECK(std::hypot(v[0].x - pp::CERCHIO_X, v[0].y - pp::CERCHIO_Y) == doctest::Approx(43.0));
    CHECK(std::hypot(v[1].x - pp::CERCHIO_X, v[1].y - pp::CERCHIO_Y) < 40.0);
}

TEST_CASE("periscopio largo: l'elevazione con le frecce, la maniglia, il quadrante e la vista trascinata" * doctest::skip(!CON_DATI)) {
    Torre b;
    b.alza();
    CHECK(b.s().elevazione == doctest::Approx(0.0));
    Comandi su;
    su.su_giu = 1;   // la freccia su alza la mira, com'e' scritto sul manuale (fino al 24/12/2026 l'abbassava)
    b.manda(su, 4);
    CHECK(b.s().elevazione > 4.0);
    su.su_giu = -1;
    b.manda(su, 8);
    CHECK(b.s().elevazione < 0.0);
    const Rettangolo& m = pp::MANIGLIA[0];
    const auto tieni = [&](int y, int passi) {
        Comandi c;
        c.mouse = {m.x + 50, y};
        c.clic.push_back(c.mouse);
        c.premuto = true;
        b.manda(c);
        c.clic.clear();
        b.manda(c, passi);
        c.premuto = false;
        b.manda(c, 5);
    };
    double prima = b.s().elevazione;
    tieni(m.y + 5, 5);
    CHECK(b.s().elevazione > prima + 5.0);
    prima = b.s().elevazione;
    b.gira();                                        // lasciata, sta ferma
    CHECK(b.s().elevazione == doctest::Approx(prima));
    tieni(m.y + m.h - 5, 5);
    CHECK(b.s().elevazione < prima - 5.0);
    const double a = radianti(35.0);
    b.premi(static_cast<int>(pp::QUADRANTE_X + std::cos(a) * 60.0), static_cast<int>(pp::QUADRANTE_Y - std::sin(a) * 60.0));
    b.gira();
    CHECK(b.s().elevazione == doctest::Approx(35.0).epsilon(0.05));
    // la scena segue la mano: a destra si guarda piu' a sinistra, in giu' si guarda piu' in alto
    b.mira(100.0);
    const double e = b.s().elevazione, ppr = b.ppr();
    Comandi c;
    c.mouse = {480, 300};
    c.clic.push_back(c.mouse);
    c.premuto = true;
    b.manda(c);
    c.clic.clear();
    c.mouse = {540, 330};
    b.manda(c);
    CHECK(b.v.rilevamento == doctest::Approx(100.0 - gradi(60.0 / ppr)).epsilon(0.002));
    c.premuto = false;
    b.manda(c, 5);
    CHECK(b.s().elevazione == doctest::Approx(e + gradi(30.0 / ppr)).epsilon(0.02));
    c.mouse = {600, 330};                            // lasciato il tasto, la vista non segue piu'
    const double r = b.v.rilevamento;
    b.manda(c);
    CHECK(b.v.rilevamento == doctest::Approx(r));
}

TEST_CASE("periscopio largo: ingrandimento, filtro e modo della vista dalla testa" * doctest::skip(!CON_DATI)) {
    Torre b;
    b.alza();
    const Rettangolo& m = pp::MANIGLIA[1];
    CHECK(b.s().ingrandimento == 0);
    b.rotella(pp::OCCHIO_X, pp::OCCHIO_Y, 1);
    CHECK(b.s().ingrandimento == 1);
    b.rotella(pp::OCCHIO_X, pp::OCCHIO_Y, 1);        // in fondo alla corsa ci si ferma: niente giro come col tasto 3
    CHECK(b.s().ingrandimento == 1);
    b.premi(m.x + 10, m.y + 17);
    CHECK(b.s().ingrandimento == 0);
    b.premi(m.x + m.w - 10, m.y + 17);
    CHECK(b.s().ingrandimento == 1);
    CHECK(b.s().filtro == -1);
    for (std::size_t k = 0; k < b.d().filtri.size(); ++k) b.premi(pp::MANOPOLA_X[0] + 6, pp::MANOPOLA_Y);
    CHECK(b.s().filtro == static_cast<int>(b.d().filtri.size()) - 1);
    CHECK(b.d().filtri.size() + 1 <= static_cast<std::size_t>(pp::SCATTI));
    b.premi(pp::MANOPOLA_X[0] + 6, pp::MANOPOLA_Y);
    CHECK(b.s().filtro == static_cast<int>(b.d().filtri.size()) - 1);
    b.rotella(pp::MANOPOLA_X[0], pp::MANOPOLA_Y, -1);
    CHECK(b.s().filtro == static_cast<int>(b.d().filtri.size()) - 2);
    b.premi(pp::MANOPOLA_X[1] + 6, pp::MANOPOLA_Y);   // il Type 2 ha solo il giorno
    CHECK(b.s().modo == ModoVista::giorno);
    b.nome("peri_scegli_1");
    b.applica();
    b.avanza(25.0);
    CHECK(b.s().scelto == "type18");
    std::set<ModoVista> modi{b.s().modo};
    for (std::size_t k = 1; k < b.d().modi.size(); ++k) b.premi(pp::MANOPOLA_X[1] + 6, pp::MANOPOLA_Y), modi.insert(b.s().modo);
    CHECK(modi.size() == b.d().modi.size());
    CHECK(b.s().modo == ModoVista::tv);
    CHECK(static_cast<int>(ModoVista::termico) < pp::SCATTI);
}

TEST_CASE("periscopio largo: lo stadimetro coi dischi e le parentesi" * doctest::skip(!CON_DATI)) {
    Torre b;
    b.alza();
    for (int k = 0; k < 60 && !b.m.giocatore()->contatti.count(2); ++k) b.avanza(5.0);
    REQUIRE(b.m.giocatore()->contatti.count(2));
    b.nome("peri_punta_2");
    b.gira();
    b.premi(pp::OCCHIO_X, pp::NASTRO.y + pp::NASTRO_NUMERI + 5);
    REQUIRE(b.bersaglio() == 2);
    const double h = b.ui.altezza_albero();
    REQUIRE(h > 0.0);
    b.rotella(pp::STADIMETRO_X + 35, pp::STADIMETRO_Y, 1);   // il disco d'avorio
    CHECK(b.ui.altezza_albero() == doctest::Approx(std::round(h) + 1.0));
    Comandi c;
    c.minuti = -1;
    c.veloce = true;
    b.manda(c);                                              // «[» col Maiuscolo, senza libretto aperto
    CHECK(b.ui.altezza_albero() == doctest::Approx(std::round(h) - 4.0));
    b.rotella(pp::STADIMETRO_X, pp::STADIMETRO_Y, 1);        // chiuso, il volantino non fa niente
    CHECK(b.s().sdoppiamento_gradi == 0.0);
    Comandi st_;
    st_.stadimetro = true;
    b.manda(st_);
    const double a0 = b.s().sdoppiamento_gradi;
    REQUIRE(a0 > 0.0);
    b.rotella(pp::STADIMETRO_X, pp::STADIMETRO_Y, 1);
    const double a1 = b.s().sdoppiamento_gradi;
    CHECK(a1 > a0);
    c.veloce = false;
    b.manda(c);
    CHECK(b.s().sdoppiamento_gradi < a1);
    const double a2 = b.s().sdoppiamento_gradi;              // il volantino trascinato in senso orario di un quarto di giro
    Comandi g;
    g.mouse = {pp::STADIMETRO_X, pp::STADIMETRO_Y - 14};
    g.clic.push_back(g.mouse);
    g.premuto = true;
    b.manda(g);
    g.clic.clear();
    g.mouse = {pp::STADIMETRO_X + 14, pp::STADIMETRO_Y};
    b.manda(g);
    CHECK(b.s().sdoppiamento_gradi > a2 * 1.05);
}

TEST_CASE("periscopio largo: ogni foglio, il libretto e gli stati, nelle due lingue, coi comandi veri e dentro la tela" * doctest::skip(!CON_DATI)) {
    const Lingua prima = lingua();
    const std::set<std::string> noti{"bersaglio", "libretto", "conferma", "osserva_aob", "antenna", "intercettazione", "stadimetro", "valore_meno", "valore_piu"};
    for (const Lingua l : {Lingua::it, Lingua::en}) {
        imposta_lingua(l);
        for (const double luce : {1.0, 0.0}) {
            Torre b;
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
                    CHECK(a.x + a.w <= pp::LARGO);
                    CHECK(a.y + a.h <= pp::ALTO);
                    CHECK((noti.count(a.comando) || a.comando.rfind("peri_", 0) == 0 || a.comando.rfind("pulsante_", 0) == 0));
                }
            };
            controlla("giu", {"pulsante_1", "pulsante_2", "pulsante_3", "pulsante_4", "pulsante_6", "bersaglio", "stadimetro", "valore_meno", "valore_piu", "antenna", "peri_pagina_3", "peri_scegli_0", "peri_scegli_1"});
            CHECK(b.comandi().count("pulsante_5") == 0);   // il Type 2 non fotografa
            b.alza();
            for (int k = 0; k < 40 && !b.m.giocatore()->contatti.count(2); ++k) b.avanza(5.0);
            for (int k = 0; k < 4; ++k) {
                b.nome("peri_pagina_" + std::to_string(k));
                controlla("foglio " + std::to_string(k), {"peri_pagina_0", "pulsante_2"});
            }
            Comandi giro;
            giro.tab = 1;                                  // dall'ultimo si torna al primo
            b.manda(giro);
            controlla("dopo il giro", {"peri_pagina_1"});
            if (b.ui.aree_vista().empty()) FAIL("nessuna area");
            b.nome("registro_messaggi");
            controlla("registro", {"pulsante_1"});
            b.nome("registro_messaggi");
            b.nome("libretto");
            b.disegna();
            if (b.comandi().count("osserva_aob")) {        // col libretto davanti, i pannelli sotto non rispondono
                controlla("libretto", {"conferma", "osserva_aob", "libretto"});
                CHECK(b.comandi().count("peri_pagina_0") == 0);
                const double e = b.s().elevazione;
                b.premi(pp::MANIGLIA[0].x + 50, pp::MANIGLIA[0].y + 5);
                b.gira();
                CHECK(b.s().elevazione == doctest::Approx(e));
            }
            b.nome("libretto");
            Comandi t;
            t.bersaglio = true;
            b.manda(t);
            controlla("scelta", {});   // la scelta aperta ferma i comandi, come nelle altre stazioni
            Palette p;
            b.ui.palette_larga(p, luce);
            CHECK(p.rgb(0) == std::array<std::uint8_t, 3>{0, 0, 0});
        }
    }
    imposta_lingua(prima);
}

TEST_CASE("periscopio largo: di notte la consolle e' rossa, i colori della vista restano" * doctest::skip(!CON_DATI)) {
    Torre b;
    Palette g, n;
    for (int i = 0; i < 256; ++i) g.imposta(i, 11, 22, 33), n.imposta(i, 11, 22, 33);
    b.ui.palette_larga(g, 1.0);
    b.ui.palette_larga(n, 0.0);
    for (int i = 96; i < 248; ++i) { CAPTURE(i); CHECK(g.rgb(i) == std::array<std::uint8_t, 3>{11, 22, 33}); CHECK(n.rgb(i) == g.rgb(i)); }
    const auto somma = [](const Palette& p, std::size_t canale) { long s = 0; for (const auto i : pp::COLORI_CONSOLLE) s += p.rgb(i)[canale]; return static_cast<double>(s); };
    CHECK(somma(n, 0) / somma(n, 2) > 1.3 * somma(g, 0) / somma(g, 2));
}

TEST_CASE("periscopio largo: la terraferma della vista e' liscia e sta dove la mette il fondale" * doctest::skip(!CON_DATI)) {
    const Fondale f = Fondale::carica(std::string(M688_DATI) + "/teatri/faroe.fdl");
    const RilievoVista rilievo(f);
    const double cella = f.cella_m(), lato = f.larghezza() * cella / 2.0;
    int terra = 0;
    double massima = 0.0, vista = 0.0;
    for (double y = -lato * 0.9; y < lato * 0.9; y += cella * 3.7)
        for (double x = -lato * 0.9; x < lato * 0.9; x += cella * 3.7) {
            const double q = f.quota({x, y}), w = rilievo.quota({x, y});
            if (!(q > 0.0)) { CHECK(w == q); continue; }
            ++terra;
            CHECK(w > 0.0);
            massima = std::max(massima, q), vista = std::max(vista, w);
            // un passo di dieci metri non fa un gradino
            if (f.quota({x + 10.0, y}) > 0.0 && std::fabs(rilievo.quota({x + 10.0, y}) - w) > 25.0) FAIL_CHECK("gradino a " << x << " " << y);
        }
    CHECK(terra > 50);
    CHECK(vista > massima * 0.5);
    CHECK(vista <= rilievo.massima_m());
}

TEST_CASE("periscopio largo: guardare, brandeggiare e sfogliare non cambia la partita" * doctest::skip(!CON_DATI)) {
    Torre largo, stretto("los_angeles", RegolaDanni::simulazione, false);
    largo.alza();
    stretto.alza();
    for (int k = 0; k < 12; ++k) {
        largo.avanza(5.0);
        stretto.avanza(5.0);
        largo.disegna();
        const auto senza_tempo = [&](const Comandi& c) { largo.ui.comandi(c, largo.v, DT); };
        Comandi c;
        c.mouse = {pp::CERCHIO_X + 30, pp::CERCHIO_Y - 20};
        c.clic.push_back(c.mouse);
        senza_tempo(c);
        Comandi t;
        t.tab = 1;
        senza_tempo(t);
        largo.nome("peri_punta_2");
    }
    CHECK(largo.applica().empty());
    REQUIRE(largo.m.unita().size() == stretto.m.unita().size());
    for (auto a = largo.m.unita().begin(), b = stretto.m.unita().begin(); a != largo.m.unita().end(); ++a, ++b) {
        CHECK(a->second.pos.x == b->second.pos.x);
        CHECK(a->second.pos.y == b->second.pos.y);
        CHECK(a->second.rotta == b->second.rotta);
    }
    CHECK(largo.m.impronta_contatti() == stretto.m.impronta_contatti());
}
