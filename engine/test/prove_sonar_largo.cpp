#include <doctest.h>

#include "banco_largo.hpp"

// La stazione Sonar a 960x540 (app/sonar_largo, app/consolle_larga; roadmap 40)

TEST_CASE("consolle larga: gli sfondi del sonar si leggono, un file rovinato lancia" * doctest::skip(!CON_DATI)) {
    for (const char* n : {"moderno", "1989"}) {
        const auto c = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/sonar_688_" + n + ".con");
        CHECK(c.larghezza() == 960);
        CHECK(c.altezza() == 540);
        CHECK(c.primo() == posti_sonar::I_CONSOLLE);
        CHECK(c.primo() + c.colori() <= 256);
        // ogni pezzo che la stazione posa c'e', e i suoi indici sono quelli della consolle
        std::vector<std::string> nomi{"sfondo", "allarme"};
        for (int k = 0; k < posti_sonar::TASTI; ++k)
            for (const char* s : {"_acceso", "_ambra", "_premuto"}) nomi.push_back("tasto" + std::to_string(k) + s);
        for (int k = 0; k < posti_sonar::SPIE; ++k) nomi.push_back("spia" + std::to_string(k));
        for (int k = 0; k < posti_sonar::GIRI_SFERA; ++k) nomi.push_back("sfera" + std::to_string(k));
        for (int k = 0; k < 3; ++k)
            for (int j = 0; j < posti_sonar::SCATTI; ++j) nomi.push_back("manopola" + std::to_string(k) + "_" + std::to_string(j));
        for (const auto& x : nomi) {
            CAPTURE(x);
            const auto* q = c.pezzo(x);
            REQUIRE(q);
            CHECK(std::all_of(q->indici.begin(), q->indici.end(), [&](std::uint8_t i) { return i >= c.primo() && i < c.primo() + c.colori(); }));
        }
    }
    const auto f = fs::temp_directory_path() / "m688_prova_rotta.con";
    std::ofstream(f, std::ios::binary) << "CON1" << std::string(40, '\1');
    CHECK_THROWS_AS(ConsolleLarga::carica(f.string()), std::runtime_error);
    std::ofstream(f, std::ios::binary) << "XXXX";
    CHECK_THROWS_AS(ConsolleLarga::carica(f.string()), std::runtime_error);
    CHECK_THROWS_AS(ConsolleLarga::carica("/non/ci/sono.con"), std::runtime_error);
}

TEST_CASE("sonar largo: le stazioni del 688 che prendono la tela 960x540" * doctest::skip(!CON_DATI)) {
    Banco b;
    b.avanza(1.0);
    CHECK(b.ui.stazione_larga());
    Comandi c;
    for (const int s : {2, 4, 5, 6}) {   // lo Stato vuole i danni e lo spaccato: prove_stato_largo; la Radio, la Manovra, il Periscopio e la Carta: prove_radio_larga, prove_manovra_larga, prove_periscopio_largo, prove_carta_larga
        c.stazione = s;
        b.ui.comandi(c, b.v, DT);
        CAPTURE(s);
        CHECK(b.ui.stazione_larga());
    }
    for (const int s : {7, 9}) {
        c.stazione = s;
        b.ui.comandi(c, b.v, DT);
        CAPTURE(s);
        CHECK_FALSE(b.ui.stazione_larga());
    }
    c.stazione = 8;
    b.ui.comandi(c, b.v, DT);
    CHECK(b.ui.stazione_larga());
    b.nome("intercettazione");   // la pagina del WLR-9 e la schermata dei comandi restano a 640x480
    CHECK_FALSE(b.ui.stazione_larga());
    b.nome("intercettazione");
    CHECK(b.ui.stazione_larga());
    b.nome("aiuto_comandi");
    CHECK_FALSE(b.ui.stazione_larga());
    b.nome("aiuto_comandi");
    CHECK(b.ui.stazione_larga());

    Banco alfa("alfa");
    alfa.avanza(1.0);
    CHECK(alfa.ui.stazione_larga());   // dal 26/12/2026 il pulto Okean: prove_sonar_alfa
    Banco classico("los_angeles", RegolaDanni::classica);
    classico.avanza(1.0);
    CHECK_FALSE(classico.ui.stazione_larga());
}

TEST_CASE("sonar largo: la cascata fine non tocca niente di quello che il gioco misura" * doctest::skip(!CON_DATI)) {
    Banco largo, stretto("los_angeles", RegolaDanni::simulazione, false);
    largo.avanza(90.0);
    stretto.avanza(90.0);
    CHECK(largo.m.impronta_contatti() == stretto.m.impronta_contatti());
    const SonarEnhanced &a = largo.ui.sonar(), &b = stretto.ui.sonar();
    CHECK(b.btr_fine(1).empty());
    REQUIRE(a.btr_fine(1).size() == a.btr().size());
    REQUIRE(a.btr().size() == b.btr().size());
    for (std::size_t i = 0; i < a.btr().size(); ++i) CHECK(a.btr()[i].db == b.btr()[i].db);
    for (std::size_t i = 0; i < a.lofar().size(); ++i) CHECK(a.lofar()[i].snr_db == b.lofar()[i].snr_db);
    REQUIRE(a.tracker().size() == b.tracker().size());
    for (std::size_t i = 0; i < a.tracker().size(); ++i) CHECK(a.tracker()[i].rilevamento == b.tracker()[i].rilevamento);
    // e il Charlie a nord si vede: il massimo della riga fine e' li'
    const auto& r = a.btr_fine(1).front();
    const auto it = std::max_element(r.db.begin(), r.db.end());
    CHECK(std::fabs(normalizza_180(static_cast<double>(it - r.db.begin()) + 0.5)) < 12.0);
    CHECK(*it > 3.0f);
    CHECK(std::count(r.cieco.begin(), r.cieco.end(), true) > 20);   // il cono di poppa della sfera
    CHECK(std::is_sorted(a.btr_fine(1).begin(), a.btr_fine(1).end(), [](const auto& x, const auto& y) { return x.numero > y.numero; }));
}

TEST_CASE("sonar largo: ogni pagina nei due modi e nelle due lingue, coi comandi dentro la tela" * doctest::skip(!CON_DATI)) {
    const Lingua prima = lingua();
    if (voci_catalogo() == 0) carica_catalogo(fs::path(M688_DATI) / "lingua" / "en");
    for (const bool en : {false, true})
        for (const ModoSonar modo : {ModoSonar::moderno, ModoSonar::anni_89}) {
            imposta_lingua(en ? Lingua::en : Lingua::it);
            CAPTURE(en);
            CAPTURE(static_cast<int>(modo));
            Banco b;
            b.ui.sonar().imposta_modo(modo);
            b.avanza(60.0);
            const auto controlla = [&](const char* pagina, std::vector<std::string> attesi) {
                CAPTURE(pagina);
                b.disegna();
                std::set<std::string> c;
                for (const auto& a : b.ui.aree_vista()) {
                    CAPTURE(a.comando);
                    CHECK(a.x >= 0);
                    CHECK(a.y >= 0);
                    CHECK(a.x + a.w <= SonarLargo::LARGO);
                    CHECK(a.y + a.h <= SonarLargo::ALTO);
                    c.insert(a.comando);
                }
                for (int k = 1; k <= 9; ++k)
                    if (k != 5) attesi.push_back("pulsante_" + std::to_string(k));   // il 5, il sensore, sono le spie
                for (const char* x : {"sfondo", "siluro", "mate", "cancella_punto", "sonar_sensore_0", "sonar_orologio", "intercettazione"}) attesi.emplace_back(x);
                for (const auto& x : attesi) {
                    CAPTURE(x);
                    CHECK(c.count(x) == 1);
                }
                // il disegno e' una funzione dello stato: lo stesso fotogramma due volte
                const Tela copia = b.t;
                b.disegna();
                CHECK(diversi(copia, b.t, {0, 0, SonarLargo::LARGO, SonarLargo::ALTO}) == 0);
            };
            controlla("cascate", {"sonar_campo_0", "sonar_campo_1"});
            for (int k = 0; k < 6; ++k) {   // i modi del cursore
                b.cifra(9);
                controlla("cursore", {});
            }
            b.cifra(9);
            Comandi c;
            c.sfondo = true;
            b.ui.comandi(c, b.v, DT);
            controlla("libreria", {"sonar_scheda_0", "sonar_scheda_4", "sonar_voce_0"});
            b.ui.comandi(c, b.v, DT);
            b.cifra(4);
            controlla("analizzatore", {"sonar_slot_0", "sonar_slot_7"});
        }
    imposta_lingua(prima);
}

TEST_CASE("sonar largo: la palette ha i colori della consolle, delle cascate e dell'interfaccia" * doctest::skip(!CON_DATI)) {
    Banco b;
    b.avanza(4.0);
    Palette p, q;
    b.ui.palette_larga(p, 1.0);
    CHECK(p.rgb(0) == std::array<std::uint8_t, 3>{0, 0, 0});
    b.ui.sonar().imposta_modo(ModoSonar::anni_89);
    b.ui.palette_larga(q, 1.0);
    for (int i = 1; i < 16; ++i) {   // il fosforo del 1989: ogni segno sullo schermo e' verde
        CAPTURE(i);
        CHECK(q.rgb(i)[1] >= q.rgb(i)[0]);
        CHECK(q.rgb(i)[1] >= q.rgb(i)[2]);
    }
    CHECK(p.rgb(posti_sonar::I_CASCATA + 40) != q.rgb(posti_sonar::I_CASCATA + 40));
}

TEST_CASE("sonar largo: il mouse punta il fascio, il cursore, l'asse; la rotella e la sfera" * doctest::skip(!CON_DATI)) {
    using namespace posti_sonar;
    Banco b;
    b.avanza(30.0);
    SonarEnhanced& s = b.ui.sonar();
    b.clic(A.x + 32 + 200, A.y + 100);   // la cascata dei rilevamenti: un punto per grado
    CHECK(s.fascio_puntato() == doctest::Approx(200.5));
    CHECK(s.cursore() == SonarEnhanced::Cursore::spento);
    b.clic(B.x + 10 + 100, B.y + 88 + 20);   // il LOFAR: 10-410 Hz su 400 punti
    CHECK(s.cursore() == SonarEnhanced::Cursore::lettura);
    CHECK(s.cursore_hz() == doctest::Approx(110.5));
    b.clic(B.x + 10 + 50, B.y + 230);   // il DEMON: 10 punti per Hz
    CHECK(s.cascata_demon().asse_hz() == doctest::Approx(5.1).epsilon(0.02));
    Comandi c;
    c.mouse = {B.x + 200, B.y + 120};
    c.rotella = 1;
    b.ui.comandi(c, b.v, DT);
    CHECK(s.zoom() == 2);
    c.mouse = {A.x + 100, A.y + 100};
    b.ui.comandi(c, b.v, DT);
    CHECK(s.fascio_puntato() == doctest::Approx(205.5));
    // la manopola del guadagno: a destra il tetto scende, e il valore scelto con Tab non cambia
    const double tetto = s.tetto();
    b.clic(MANOPOLA_X[0] + 8, MANOPOLA_Y);
    CHECK(s.tetto() == doctest::Approx(tetto - 1.0));
    CHECK(s.campo() == SonarEnhanced::Campo::pavimento);
    // la sfera: un colpo cambia il modo del cursore, trascinata lo sposta
    b.clic(SFERA_X, SFERA_Y);
    CHECK(s.cursore() == SonarEnhanced::Cursore::delta);
    const double hz = s.cursore_hz();
    Comandi d;
    d.clic.emplace_back(SFERA_X, SFERA_Y);
    d.mouse = {SFERA_X, SFERA_Y};
    d.premuto = true;
    b.ui.comandi(d, b.v, DT);
    d.clic.clear();
    d.mouse = {SFERA_X + 20, SFERA_Y};
    b.ui.comandi(d, b.v, DT);
    d.premuto = false;
    d.rilascio.push_back(d.mouse);
    b.ui.comandi(d, b.v, DT);
    CHECK(s.cursore() == SonarEnhanced::Cursore::delta);
    CHECK(s.cursore_hz() > hz + 5.0);
    // le spie dei sensori e l'orologio
    b.disegna();
    const Tela prima = b.t;
    b.nome("sonar_orologio");
    b.disegna();
    CHECK(diversi(prima, b.t, DISPLAY[3]) > 0);
    b.nome("sonar_sensore_1");
    CHECK(s.sensore() == s.sensori()[1]);
    CHECK(s.btr_fine(1).empty());   // un altro sensore, un'altra cascata
}

TEST_CASE("sonar largo: nel modo RIGHE la lista sta sotto la cascata dei rilevamenti e si clicca" * doctest::skip(!CON_DATI)) {
    using namespace posti_sonar;
    Banco b;
    b.avanza(200.0);
    SonarEnhanced& s = b.ui.sonar();
    b.disegna();
    const Tela prima = b.t;
    for (int k = 0; k < 9 && s.cursore() != SonarEnhanced::Cursore::righe; ++k) b.cifra(9);
    REQUIRE(s.cursore() == SonarEnhanced::Cursore::righe);
    b.disegna();
    const auto v = VistaRigheAutomatiche::in_ordine(s.rilevatore().confermate());
    REQUIRE(v.size() >= 2);
    const auto comandi = b.comandi();
    CHECK(comandi.count("riga_auto_0") == 1);
    CHECK(comandi.count("riga_auto_1") == 1);
    CHECK(diversi(prima, b.t, {A.x + 32, A.y + 44, 360, 100}) == 0);   // le righe recenti restano in vista
    CHECK(diversi(prima, b.t, {A.x + 32, A.y + 160, 360, 80}) > 1000);
    b.nome("riga_auto_1");
    CHECK(s.riga_scelta() == v[1].id);
    b.nome("riga_auto_marca_" + std::to_string(v[0].id));
    CHECK(s.riga_scelta() == v[0].id);
    b.nome("riga_auto_999");   // oltre la fine: niente
    CHECK(s.riga_scelta() == v[0].id);
    const double fascio = s.fascio_puntato();
    b.clic(A.x + 32 + 200, A.y + 230);   // un clic sulla lista fra le voci non sposta il fascio
    CHECK(s.fascio_puntato() == doctest::Approx(fascio));
}

TEST_CASE("sonar largo: la spia ATTIVO dopo il ping, il registro sopra i CRT" * doctest::skip(!CON_DATI)) {
    using namespace posti_sonar;
    Banco b;
    b.avanza(10.0);
    b.disegna();
    const Tela prima = b.t;
    b.ui.osserva({b.m.tempo(), TipoOrdine::impulso_sonar});
    b.disegna();
    CHECK(diversi(prima, b.t, spia(3)) > 200);
    b.avanza(4.0);
    b.disegna();
    CHECK(diversi(prima, b.t, spia(3)) == 0);
    b.ui.registro({{5.0, "PROVA"}, {8.0, "ATTENZIONE!"}});
    b.nome("registro_messaggi");
    REQUIRE(b.ui.registro_aperto());
    const Tela senza = b.t;
    b.disegna();
    CHECK(diversi(senza, b.t, {60, 52, 840, 286}) > 20000);
}
