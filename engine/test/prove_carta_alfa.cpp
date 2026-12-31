#include <doctest.h>

#include "banco_largo.hpp"
#include "carta.hpp"
#include "carta_alfa_posti.hpp"
#include "carta_larga.hpp"
#include "nucleo/fondale.hpp"

// La Carta dell'Alfa a 960x540: il plottatore automatico «Sozh» (app/carta_larga_alfa; roadmap 40)

namespace {

namespace pc = posti_carta;
namespace pz = posti_sozh;

struct Sozh : Banco {
    explicit Sozh(bool larga = true) : Banco("alfa", RegolaDanni::simulazione, larga, 6) {
        m.imposta_fondale(std::make_shared<const Fondale>(Fondale::carica(std::string(M688_DATI) + "/teatri/faroe.fdl")));
    }
    void mouse(int x, int y, bool giu, int rotella = 0) {
        Comandi c;
        c.mouse = {x, y};
        c.premuto = giu;
        c.rotella = rotella;
        ui.comandi(c, v, DT);
    }
    void trascina(int x, int y, int dx, int dy) {
        Comandi c;
        c.clic.emplace_back(x, y);
        c.mouse = {x, y};
        c.premuto = true;
        ui.comandi(c, v, DT);
        mouse(x + dx / 2, y + dy / 2, true);
        mouse(x + dx, y + dy, true);
        mouse(x + dx, y + dy, false);
        mouse(5, 200, false);
    }
};
// quanti pixel del pezzo, spostato di dx e dy, stanno davvero sulla tela
double posato(const Tela& t, const ConsolleLarga& k, const std::string& nome, int dx, int dy) {
    const auto* q = k.pezzo(nome);
    REQUIRE(q);
    int pieni = 0, uguali = 0;
    for (int y = 0; y < q->h; ++y)
        for (int x = 0; x < q->w; ++x)
            if (const auto i = q->indici[static_cast<std::size_t>(y * q->w + x)]) ++pieni, uguali += t.at(q->x + dx + x, q->y + dy + y) == i;
    REQUIRE(pieni > 0);
    return static_cast<double>(uguali) / pieni;
}
ConsolleLarga la_consolle() { return ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/carta_alfa.con", {pc::COLORI_CONSOLLE.begin(), pc::COLORI_CONSOLLE.end()}); }

}  // namespace

TEST_CASE("carta alfa: la consolle ha tutti i pezzi, nei colori che la carta non usa" * doctest::skip(!CON_DATI)) {
    const auto c = la_consolle();
    CHECK(c.larghezza() == pc::LARGO);
    CHECK(c.altezza() == pc::ALTO);
    const std::set<int> suoi(pc::COLORI_CONSOLLE.begin(), pc::COLORI_CONSOLLE.end());
    const std::set<std::string> forati{"aste", "pennino", "carrello_su", "carrello_giu"};
    std::vector<std::string> nomi{"sfondo", "deriva", "aste", "pennino", "carrello_su", "carrello_giu"};
    for (int k = 0; k <= pc::TASTI; ++k) for (const char* s : {"_acceso", "_ambra", "_premuto"}) nomi.push_back("tasto" + std::to_string(k) + s);
    for (int k = 0; k < pc::SPIE; ++k) nomi.push_back("spia" + std::to_string(k));
    for (int k = 0; k < pc::ATTREZZI; ++k) if (k != pc::CRONOMETRO) nomi.push_back("via" + std::to_string(k));
    for (int k = 0; k < 2; ++k) for (int j = 0; j < pc::SCATTI; ++j) nomi.push_back("manopola" + std::to_string(k) + "_" + std::to_string(j));
    for (const auto& x : nomi) {
        CAPTURE(x);
        const auto* q = c.pezzo(x);
        REQUIRE(q);
        CHECK(std::all_of(q->indici.begin(), q->indici.end(), [&](std::uint8_t i) { return suoi.count(i) == 1 || (i == 0 && forati.count(x)); }));
    }
    // il foglio e lo schermo hanno le misure del 688: le pagine sono le stesse
    CHECK(pz::POSTI.carta.w == pc::CARTA.w);
    CHECK(pz::POSTI.carta.h == pc::CARTA.h);
    CHECK(pz::POSTI.schermo.w == pc::SCHERMO.w);
    CHECK(pz::POSTI.schermo.h == pc::SCHERMO.h);
}

TEST_CASE("carta alfa: il carrello porta il pennino sul battello, e aspetta al bordo se il battello esce dal foglio" * doctest::skip(!CON_DATI)) {
    Sozh b;
    b.avanza(10.0);
    CHECK(b.ui.stazione_larga());
    b.disegna();
    const auto c = la_consolle();
    CHECK(posato(b.t, c, "carrello_su", 0, 0) == doctest::Approx(1.0));   // il foglio nasce centrato sul battello
    CHECK(posato(b.t, c, "pennino", 0, 0) > 0.98);
    // trascinato il foglio di 120 a destra e 60 in giu', il pennino lo segue
    const Rettangolo r = pz::POSTI.carta;
    const int x = r.x + 80, y = r.y + 90;
    b.trascina(x, y, 120, 60);
    b.disegna();
    CHECK(posato(b.t, c, "carrello_su", 120, 0) == doctest::Approx(1.0));
    CHECK(posato(b.t, c, "carrello_giu", 120, 0) == doctest::Approx(1.0));
    CHECK(posato(b.t, c, "pennino", 120, 60) > 0.98);
    for (int k = 0; k < 2; ++k) b.trascina(x, y, 200, 0);   // fuori dal foglio, a destra
    b.disegna();
    CHECK(posato(b.t, c, "carrello_su", r.w / 2 - 2 - pz::PENNINO_R, 0) == doctest::Approx(1.0));
    CHECK(posato(b.t, c, "aste", r.w / 2 - 2 - pz::PENNINO_R, 0) < 0.5);
    b.nome("carta_centra");
    b.disegna();
    CHECK(posato(b.t, c, "carrello_su", 0, 0) == doctest::Approx(1.0));
}

TEST_CASE("carta alfa: ogni pagina e ogni strumento, nelle due lingue, coi comandi veri e dentro la tela" * doctest::skip(!CON_DATI)) {
    const Lingua prima = lingua();
    if (voci_catalogo() == 0) carica_catalogo(fs::path(M688_DATI) / "lingua" / "en");
    const MappaTasti mappa = MappaTasti::predefinita();
    for (const bool en : {false, true}) {
        imposta_lingua(en ? Lingua::en : Lingua::it);
        CAPTURE(en);
        Sozh b;
        b.avanza(30.0);
        const auto controlla = [&](const char* pagina, std::vector<std::string> attesi) {
            CAPTURE(pagina);
            b.disegna();
            for (const auto& a : b.ui.aree_vista()) {
                CAPTURE(a.comando);
                CHECK((a.x >= 0 && a.y >= 0 && a.x + a.w <= pc::LARGO && a.y + a.h <= pc::ALTO));
                const bool suo = a.comando.rfind("carta_", 0) == 0 || a.comando.rfind("pulsante_", 0) == 0;
                CHECK((suo || !mappa.tasti(a.comando).empty()));
            }
            const auto c = b.comandi();
            for (const char* x : {"mate", "punto_di_rotta", "cancella_punto", "sfondo", "quadro_fondale", "carta_centra", "carta_eco", "carta_pagina_0", "carta_pagina_3", "pilota_automatico"}) attesi.emplace_back(x);
            for (const auto& x : attesi) {
                CAPTURE(x);
                CHECK(c.count(x) == 1);
            }
            const Tela copia = b.t;
            b.disegna();
            CHECK(diversi(copia, b.t, {0, 0, pc::LARGO, pc::ALTO}) == 0);
        };
        controlla("contatti", {"pulsante_1", "pulsante_4", "pulsante_9", "carta_evento", "carta_ekelund", "carta_pulisci"});
        for (int k = 1; k < 4; ++k) {
            Comandi c;
            c.tab = 1;
            b.ui.comandi(c, b.v, DT);
            controlla("pagina", {"pulsante_1"});
        }
        b.cifra(4);
        controlla("righello", {"carta_pagina_4", "conferma"});
        b.cifra(4);
        b.cifra(7);
        controlla("segni", {"carta_segno_0", "carta_affiliazione_3"});
        b.cifra(7);
        b.nome("quadro_fondale");
        controlla("fondale", {"pulsante_1", "pulsante_4", "carta_pagina_4"});
        b.nome("quadro_fondale");
    }
    imposta_lingua(prima);
}

TEST_CASE("carta alfa: le manopole e i contatti stanno dove si vedono, e il posto centrale resta bianco di notte" * doctest::skip(!CON_DATI)) {
    Sozh b;
    b.avanza(30.0);
    const int minuti = b.ui.carta().minuti(), fattore = b.ui.carta().fattore();
    b.clic(pz::POSTI.manopola_x[1] + 6, pz::POSTI.manopola_y);
    CHECK(b.ui.carta().minuti() > minuti);
    b.clic(pz::POSTI.manopola_x[0] + 6, pz::POSTI.manopola_y);
    CHECK(b.ui.carta().fattore() > fattore);
    b.mouse(pz::POSTI.carta.x + 200, pz::POSTI.carta.y + 100, false, 1);
    CHECK(b.ui.carta().fattore() == fattore);
    Palette g, n;
    b.ui.palette_larga(g, 1.0);
    b.ui.palette_larga(n, 0.0);
    for (int i = 0; i < 256; ++i) {
        CAPTURE(i);
        CHECK(g.rgb(i) == n.rgb(i));
    }
}

TEST_CASE("carta alfa: guardare, zoomare e trascinare non cambia la partita" * doctest::skip(!CON_DATI)) {
    Sozh largo, stretto(false);
    for (int k = 0; k < 8; ++k) {
        largo.avanza(5.0);
        stretto.avanza(5.0);
        largo.disegna();
        largo.mouse(500, 200, false, k % 2 ? 1 : -1);
        largo.clic(700, 380);
    }
    REQUIRE(largo.m.unita().size() == stretto.m.unita().size());
    for (auto a = largo.m.unita().begin(), z = stretto.m.unita().begin(); a != largo.m.unita().end(); ++a, ++z) {
        CHECK(a->second.pos.x == z->second.pos.x);
        CHECK(a->second.pos.y == z->second.pos.y);
    }
    CHECK(largo.m.impronta_contatti() == stretto.m.impronta_contatti());
}
