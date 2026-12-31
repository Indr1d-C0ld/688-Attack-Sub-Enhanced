#include <doctest.h>

#include "banco_largo.hpp"
#include "sonar_alfa_posti.hpp"

// Il pulto «Okean» dell'Alfa a 960x540 (app/sonar_largo_alfa; roadmap 40)

namespace {
std::pair<int, int> sul_tondo(double rel, double rho) {
    const double a = radianti(rel);
    return {posti_okean::ENISEJ_X + static_cast<int>(std::lround(rho * std::sin(a))), posti_okean::ENISEJ_Y - static_cast<int>(std::lround(rho * std::cos(a)))};
}
}  // namespace

TEST_CASE("sonar alfa: le due consolle hanno tutti i pezzi che la stazione posa" * doctest::skip(!CON_DATI)) {
    namespace po = posti_okean;
    for (const char* n : {"moderno", "1989"}) {
        const auto c = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/sonar_alfa_" + n + ".con");
        CHECK(c.primo() == po::I_CONSOLLE);
        std::vector<std::string> nomi{"sfondo", "allarme", "lampada0", "lampada1", "lampada2"};
        for (int k = 0; k < po::TASTI; ++k) for (const char* s : {"_acceso", "_ambra", "_premuto"}) nomi.push_back("tasto" + std::to_string(k) + s);
        for (int k = 0; k < po::SPIE; ++k) nomi.push_back("spia" + std::to_string(k));
        for (int k = 0; k < po::GIRI_VOLANTE; ++k) nomi.push_back("volante" + std::to_string(k));
        for (int k = 0; k < 3; ++k) for (int j = 0; j < po::SCATTI; ++j) nomi.push_back("manopola" + std::to_string(k) + "_" + std::to_string(j));
        for (const auto& x : nomi) {
            CAPTURE(x);
            CHECK(c.ha(x));
        }
    }
}

TEST_CASE("sonar alfa: Sonar, Carta, Periscopio, Manovra e Radio prendono la tela larga; lo Stato senza danni, no" * doctest::skip(!CON_DATI)) {
    Banco b("alfa");
    b.avanza(1.0);
    CHECK(b.ui.stazione_larga());
    Comandi c;
    for (const int s : {2, 3, 4, 5, 6, 7, 9}) {
        c.stazione = s;
        b.ui.comandi(c, b.v, DT);
        CAPTURE(s);
        CHECK(b.ui.stazione_larga() == (s == 2 ? fs::exists(std::string(M688_DATI) + "/consolle/radio_alfa.con") : s >= 4 && s <= 6));   // lo Stato vuole i danni: prove_stato_alfa
    }
    Banco classico("alfa", RegolaDanni::classica);
    classico.avanza(1.0);
    CHECK_FALSE(classico.ui.stazione_larga());
}

TEST_CASE("sonar alfa: ogni pagina nei due modi e nelle due lingue, coi comandi dentro la tela" * doctest::skip(!CON_DATI)) {
    const Lingua prima = lingua();
    if (voci_catalogo() == 0) carica_catalogo(fs::path(M688_DATI) / "lingua" / "en");
    for (const bool en : {false, true})
        for (const ModoSonar modo : {ModoSonar::moderno, ModoSonar::anni_89}) {
            imposta_lingua(en ? Lingua::en : Lingua::it);
            CAPTURE(en);
            CAPTURE(static_cast<int>(modo));
            Banco b("alfa");
            b.ui.sonar().imposta_modo(modo);
            b.avanza(60.0);
            const auto controlla = [&](const char* pagina, std::vector<std::string> attesi) {
                CAPTURE(pagina);
                b.disegna();
                std::set<std::string> c;
                for (const auto& a : b.ui.aree_vista()) {
                    CAPTURE(a.comando);
                    CHECK((a.x >= 0 && a.y >= 0 && a.x + a.w <= SonarLargo::LARGO && a.y + a.h <= SonarLargo::ALTO));
                    c.insert(a.comando);
                }
                for (int k = 1; k <= 9; ++k) if (k != 5) attesi.push_back("pulsante_" + std::to_string(k));
                for (const char* x : {"sfondo", "siluro", "mate", "cancella_punto", "sonar_sensore_0", "sonar_orologio", "intercettazione", "sonar_campo_0", "sonar_campo_1"}) attesi.emplace_back(x);
                for (const auto& x : attesi) {
                    CAPTURE(x);
                    CHECK(c.count(x) == 1);
                }
                const Tela copia = b.t;
                b.disegna();
                CHECK(diversi(copia, b.t, {0, 0, SonarLargo::LARGO, SonarLargo::ALTO}) == 0);
            };
            controlla("cascate", {});
            for (int k = 0; k < 6; ++k) b.cifra(9), controlla("cursore", {});
            b.cifra(9);
            Comandi c;
            c.sfondo = true;
            b.ui.comandi(c, b.v, DT);
            controlla("libreria", {"sonar_scheda_1", "sonar_scheda_4", "sonar_voce_0"});
            b.ui.comandi(c, b.v, DT);
            b.cifra(4);
            controlla("analizzatore", {"sonar_slot_0", "sonar_slot_7"});
        }
    imposta_lingua(prima);
}

TEST_CASE("sonar alfa: il clic sul tondo punta il fascio relativo alla prua, il volantino muove il cursore" * doctest::skip(!CON_DATI)) {
    namespace po = posti_okean;
    Banco b("alfa");
    b.avanza(30.0);
    SonarEnhanced& s = b.ui.sonar();
    const double rotta = b.m.giocatore()->rotta;
    for (const double rel : {-100.0, -30.0, 0.0, 45.0, 110.0}) {
        CAPTURE(rel);
        const auto [x, y] = sul_tondo(rel, 100);
        b.clic(x, y);
        CHECK(std::fabs(normalizza_180(s.fascio_puntato() - rotta - rel)) < 1.0);
    }
    const double fascio = s.fascio_puntato();
    const auto [x, y] = sul_tondo(180, 80);   // il settore cieco di poppa: niente
    b.clic(x, y);
    CHECK(s.fascio_puntato() == doctest::Approx(fascio));
    b.clic(po::B.x + 10 + 100, po::B.y + 88 + 20);   // il LOFAR e' quello del 688
    CHECK(s.cursore_hz() == doctest::Approx(110.5));
    const double tetto = s.tetto();
    b.clic(po::MANOPOLA_X[0] + 8, po::MANOPOLA_Y);
    CHECK(s.tetto() == doctest::Approx(tetto - 1.0));
    const double hz = s.cursore_hz();
    Comandi d;
    d.clic.emplace_back(po::VOLANTE_X, po::VOLANTE_Y);
    d.mouse = {po::VOLANTE_X, po::VOLANTE_Y};
    d.premuto = true;
    b.ui.comandi(d, b.v, DT);
    d.clic.clear();
    d.mouse = {po::VOLANTE_X + 20, po::VOLANTE_Y};
    b.ui.comandi(d, b.v, DT);
    d.premuto = false;
    d.rilascio.push_back(d.mouse);
    b.ui.comandi(d, b.v, DT);
    CHECK(s.cursore_hz() > hz + 5.0);
    // con l'analizzatore aperto il tubo B non ha cascate da puntare
    b.cifra(4);
    const double fermo = s.cursore_hz();
    b.clic(po::B.x + 10 + 300, po::B.y + 70);
    CHECK(s.cursore_hz() == doctest::Approx(fermo));
}
