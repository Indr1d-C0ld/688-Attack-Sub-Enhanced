#include <doctest.h>

#include <set>

#include "banco_periscopio.hpp"

// Il «Signal» dell'Alfa a 960x540, con la telecamera della vela sul monitor della TV-1 (app/periscopio_largo_alfa; roadmap 40)

namespace {
namespace po = posti_signal;
constexpr const po::Posti& P = po::POSTI;
int in_mezzo(const Rettangolo& r) { return r.x + r.w / 2; }
}

TEST_CASE("periscopio alfa: la consolle ha tutti i pezzi, nei suoi colori, col foro dell'oculare" * doctest::skip(!CON_DATI)) {
    const auto c = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/periscopio_alfa.con", std::vector<std::uint8_t>(po::COLORI_CONSOLLE.begin(), po::COLORI_CONSOLLE.begin() + po::N_CONSOLLE_ALFA));
    CHECK(c.larghezza() == po::LARGO);
    CHECK(c.altezza() == po::ALTO);
    std::vector<std::string> nomi{"sfondo", "testa_tv", "lampada", "lampada_tv", "avaria", "spia0", "spia1", "spia2", "guardata0", "guardata3"};
    for (int k = 0; k < po::TASTI; ++k) for (const char* s : {"_acceso", "_ambra", "_premuto"}) nomi.push_back("tasto" + std::to_string(k) + s);
    for (int k = 0; k < po::SCATTI; ++k) for (const char* s : {"manopola0_", "manopola1_", "manopola0_tv_", "manopola1_tv_"}) nomi.push_back(s + std::to_string(k));
    for (int k = 0; k < po::GIRI_VOLANTINO; ++k) nomi.push_back("volantino_" + std::to_string(k));
    for (int k = 0; k < po::GIRI_MANIGLIA; ++k) for (const char* s : {"maniglia0_", "maniglia1_"}) nomi.push_back(s + std::to_string(k));
    Tela t(po::LARGO, po::ALTO);
    for (const auto& n : nomi) { CAPTURE(n); CHECK_NOTHROW(c.posa(t, n)); }
    Tela q(po::LARGO, po::ALTO);
    c.posa(q, "sfondo");
    CHECK(q.riga(po::OCCHIO_Y)[P.occhio_x] == 0);
    std::set<int> grigi(po::GRIGI_TV.begin(), po::GRIGI_TV.end());
    for (int y = 0; y < po::ALTO; ++y) for (int x = 0; x < po::LARGO; ++x) if (grigi.count(q.riga(y)[x])) { FAIL("un grigio della TV-1 nella consolle"); }
}

TEST_CASE("periscopio alfa: ogni foglio e ogni stato, nelle due lingue, coi comandi dentro la tela" * doctest::skip(!CON_DATI)) {
    const Lingua prima = lingua();
    for (const Lingua l : {Lingua::it, Lingua::en}) {
        imposta_lingua(l);
        Torre b("alfa");
        CAPTURE(static_cast<int>(l));
        const auto controlla = [&](const std::string& dove, const std::set<std::string>& ci_sono) {
            CAPTURE(dove);
            b.disegna();
            const auto k = b.comandi();
            for (const auto& x : ci_sono) { CAPTURE(x); CHECK(k.count(x) >= 1); }
            for (const auto& a : b.ui.aree_vista()) {
                CAPTURE(a.comando);
                CHECK((a.x >= 0 && a.y >= 0 && a.x + a.w <= po::LARGO && a.y + a.h <= po::ALTO));
            }
        };
        controlla("giu", {"pulsante_2", "pulsante_3", "pulsante_4", "pulsante_5", "pulsante_6", "pulsante_7", "stadimetro", "valore_meno", "valore_piu", "antenna", "peri_scegli_0"});
        CHECK(b.comandi().count("pulsante_1") == 0);   // un periscopio solo: niente scelta
        CHECK(b.comandi().count("peri_scegli_1") == 0);
        b.alza();
        for (int k = 0; k < 4; ++k) { b.nome("peri_pagina_" + std::to_string(k)); controlla("foglio " + std::to_string(k), {"pulsante_2"}); }
        b.nome("libretto");
        b.disegna();
        if (b.comandi().count("osserva_aob")) {   // il libretto copre la destra: a sinistra si continua a manovrare
            controlla("libretto", {"conferma", "osserva_aob"});
            CHECK(b.comandi().count("peri_pagina_0") == 0);
            CHECK(b.comandi().count("peri_scegli_0") == 1);
        }
        b.nome("libretto");
    }
    imposta_lingua(prima);
}

TEST_CASE("periscopio alfa: la TV-1 mostra la telecamera della vela anche col periscopio giu', e il 7 la porta in testa" * doctest::skip(!CON_DATI)) {
    Torre b("alfa");
    REQUIRE_FALSE(b.s().su);
    const auto colori = [&] {
        b.disegna();
        std::set<int> v;
        const std::set<int> grigi(po::GRIGI_TV.begin(), po::GRIGI_TV.end());
        for (int y = po::TV1.y; y < po::TV1.y + po::TV1.h; ++y) for (int x = po::TV1.x; x < po::TV1.x + po::TV1.w; ++x) if (grigi.count(b.t.at(x, y))) v.insert(b.t.at(x, y));
        return v.size();
    };
    CHECK(colori() >= 4);
    Comandi c;
    c.cifre.push_back(7);
    b.manda(c);
    CHECK(b.s().telecamera_verticale);
    CHECK(colori() == 1);   // solo la scritta: l'immagine sta sul monitor grande
    // la telecamera e' fissa: trascinare non sposta la mira, il nastro si'
    const double r = b.v.rilevamento;
    Comandi g;
    g.mouse = {P.occhio_x, 300};
    g.clic.push_back(g.mouse);
    g.premuto = true;
    b.manda(g);
    g.clic.clear();
    g.mouse = {P.occhio_x + 60, 300};
    b.manda(g);
    CHECK(b.v.rilevamento == doctest::Approx(r));
    b.manda(c);
    CHECK_FALSE(b.s().telecamera_verticale);
}

TEST_CASE("periscopio alfa: il nastro, i polari, l'elevazione e la vista trascinata dalla testa a sinistra" * doctest::skip(!CON_DATI)) {
    Torre b("alfa");
    b.alza();
    b.mira(100.0);
    b.premi(P.occhio_x + 80, P.nastro.y + 5);
    b.gira();
    CHECK(scarto(b.v.rilevamento, 100.0 + gradi(std::atan(80.5 / b.ppr()))) < 0.2);
    b.premi(P.cerchio_x + 30, P.cerchio_y);   // a dritta, di traverso
    b.gira();
    b.gira();
    CHECK(scarto(b.v.rilevamento, b.m.giocatore()->rotta + 90.0) < 2.0);
    const double a = radianti(35.0);
    b.premi(static_cast<int>(P.quadrante_x + std::cos(a) * 60.0), static_cast<int>(P.quadrante_y - std::sin(a) * 60.0));
    b.gira();
    CHECK(b.s().elevazione == doctest::Approx(35.0).epsilon(0.05));
    b.premi(P.quadrante_x + 60, P.quadrante_y);
    b.gira();
    b.mira(100.0);
    const double ppr = b.ppr();
    Comandi c;
    c.mouse = {P.occhio_x, 300};
    c.clic.push_back(c.mouse);
    c.premuto = true;
    b.manda(c);
    c.clic.clear();
    c.mouse = {P.occhio_x + 60, 300};
    b.manda(c);
    CHECK(b.v.rilevamento == doctest::Approx(100.0 - gradi(60.0 / ppr)).epsilon(0.002));
}

TEST_CASE("periscopio alfa: ingrandimento, filtri e modi con le manopole, il monitor al posto dell'oculare" * doctest::skip(!CON_DATI)) {
    Torre b("alfa");
    b.alza();
    const Rettangolo& m = P.maniglia[1];
    b.premi(m.x + m.w - 10, m.y + 17);
    CHECK(b.s().ingrandimento == 1);
    b.rotella(P.occhio_x, po::OCCHIO_Y, -1);
    CHECK(b.s().ingrandimento == 0);
    for (std::size_t k = 0; k < b.d().filtri.size(); ++k) b.premi(P.manopola_x[0] + 6, po::MANOPOLA_Y);
    CHECK(b.s().filtro == static_cast<int>(b.d().filtri.size()) - 1);
    std::set<ModoVista> modi{b.s().modo};
    for (std::size_t k = 1; k < b.d().modi.size(); ++k) b.premi(P.manopola_x[1] + 6, po::MANOPOLA_Y), modi.insert(b.s().modo);
    CHECK(modi.size() == b.d().modi.size());
    CHECK(b.s().modo == ModoVista::tv);
    CHECK_NOTHROW(b.disegna());
}

TEST_CASE("periscopio alfa: il telemetro a reticolo misura la distanza col volantino" * doctest::skip(!CON_DATI)) {
    Torre b("alfa");
    b.alza();
    for (int k = 0; k < 60 && !b.m.giocatore()->contatti.count(2); ++k) b.avanza(5.0);
    REQUIRE(b.m.giocatore()->contatti.count(2));
    b.nome("peri_punta_2");
    b.gira();
    b.premi(P.occhio_x, P.nastro.y + po::NASTRO_NUMERI + 5);
    REQUIRE(b.bersaglio() == 2);
    const double h = b.ui.altezza_albero();
    b.rotella(in_mezzo(P.display_stadimetro[0]), P.display_stadimetro[0].y + 8, 1);
    CHECK(b.ui.altezza_albero() == doctest::Approx(std::round(h) + 1.0));
    Comandi apri;                                            // il telemetro e' un comando a se', non un nome
    apri.stadimetro = true;
    b.manda(apri);
    const double a0 = b.s().sdoppiamento_gradi;
    REQUIRE(a0 > 0.0);
    b.rotella(P.stadimetro_x, P.stadimetro_y, 1);
    CHECK(b.s().sdoppiamento_gradi > a0);
    CHECK_NOTHROW(b.disegna());
}
