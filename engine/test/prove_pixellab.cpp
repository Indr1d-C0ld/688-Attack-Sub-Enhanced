// Prove della grafica di prova PixelLab (--grafica-pixellab): caricamento di pixellab.toml e delle immagini, scelta del
// volto, palette della notte, e che senza l'opzione centrale e ritratti restino quelli di sempre.
#include <doctest.h>

#include <filesystem>
#include <fstream>
#include <set>
#include <string>

#include "grafica/cerimonia.hpp"
#include "grafica/pixellab.hpp"
#include "grafica/ritratto.hpp"
#include "grafica/sale.hpp"

using namespace m688;
namespace fs = std::filesystem;

namespace {

const std::string CARTELLA = std::string(M688_DATI) + "/immagini/pixellab";

bool ci_sono_dati() { return fs::exists(CARTELLA + "/pixellab.toml"); }

// la grafica accesa per la durata di una prova, spenta all'uscita (e' uno stato globale)
struct Accesa {
    explicit Accesa(const pixellab::Grafica* g) { pixellab::attiva(g); }
    ~Accesa() { pixellab::attiva(nullptr); }
};

pixellab::RitrattoPL finto(Marina m, const char* volto, int eta, bool foglie) {
    pixellab::RitrattoPL r;
    r.marina = m;
    r.volto = volto;
    r.eta = eta;
    r.foglie = foglie;
    r.nome = std::string(volto) + std::to_string(eta) + (foglie ? "f" : "l");
    return r;
}

pixellab::Grafica serie_finta() {
    pixellab::Grafica g;
    for (const char* v : {"a", "b", "c"})
        for (const int e : {32, 52})
            for (const bool f : {false, true}) g.ritratti.push_back(finto(Marina::usn, v, e, f));
    g.ritratti.push_back(finto(Marina::vmf, "x", 40, false));
    return g;
}

const pixellab::Grafica& vera() {
    static const pixellab::Grafica g = pixellab::carica(CARTELLA);
    return g;
}

void scrivi(const fs::path& p, const std::string& s) {
    std::ofstream f(p);
    f << s;
}

}  // namespace

TEST_CASE("pixellab: la scelta del volto e' stabile, prende l'eta' piu' vicina e la visiera del grado") {
    const pixellab::Grafica g = serie_finta();
    // stesso seme, stessa serie a ogni eta' e grado
    const auto* giovane = pixellab::scegli_ritratto(g, Marina::usn, 1234, 30, 3);
    const auto* vecchio = pixellab::scegli_ritratto(g, Marina::usn, 1234, 58, 6);
    REQUIRE(giovane);
    REQUIRE(vecchio);
    CHECK(giovane->volto == vecchio->volto);
    CHECK(giovane->eta == 32);
    CHECK(vecchio->eta == 52);
    CHECK_FALSE(giovane->foglie);   // fino al grado 4 la visiera liscia
    CHECK(vecchio->foglie);         // dal 5 le foglie di quercia
    CHECK(pixellab::scegli_ritratto(g, Marina::usn, 1234, 30, 3) == giovane);
    // a meta' strada (42) la piu' giovane; a 43 la piu' vecchia
    CHECK(pixellab::scegli_ritratto(g, Marina::usn, 1234, 42, 5)->eta == 32);
    CHECK(pixellab::scegli_ritratto(g, Marina::usn, 1234, 43, 5)->eta == 52);
    // semi diversi (anche consecutivi, come quelli delle carriere) usano tutte le serie
    std::set<std::string> visti;
    for (std::uint32_t s = 1; s <= 60; ++s) visti.insert(pixellab::scegli_ritratto(g, Marina::usn, s, 40, 5)->volto);
    CHECK(visti.size() == 3);
    // la marina giusta; la variante che manca si sostituisce con l'altra
    const auto* v = pixellab::scegli_ritratto(g, Marina::vmf, 99, 30, 7);
    REQUIRE(v);
    CHECK(v->marina == Marina::vmf);
    CHECK_FALSE(v->foglie);
    pixellab::Grafica vuota;
    CHECK(pixellab::scegli_ritratto(vuota, Marina::usn, 1, 40, 5) == nullptr);
}

TEST_CASE("pixellab: la notte del 688 arrossa lo sfondo e lascia accese spie e schermi") {
    const pixellab::Rgb grigio{120, 128, 120}, verde{71, 219, 70}, rossa{200, 40, 40}, scuro{26, 22, 42};
    const auto g = pixellab::notte(grigio);
    CHECK(g[0] > 2 * g[1]);   // rosso
    CHECK(g[0] > g[2]);
    CHECK(pixellab::notte(verde) == verde);
    CHECK(pixellab::notte(rossa) == rossa);
    const auto s = pixellab::notte(scuro);
    CHECK(s[0] < 60);   // gli scuri restano scuri
    Palette p;
    pixellab::Grafica gr;
    gr.centrale_688.colori = {grigio, verde};
    pixellab::applica_centrale(p, gr, BattelloTema::usa688, false);
    CHECK(p.rgb(pixellab::PRIMO_SFONDO) == grigio);
    pixellab::applica_centrale(p, gr, BattelloTema::usa688, true);
    CHECK(p.rgb(pixellab::PRIMO_SFONDO) == pixellab::notte(grigio));
    CHECK(p.rgb(pixellab::PRIMO_SFONDO + 1) == verde);
}

TEST_CASE("pixellab: la notte dell'Alfa attenua lo sfondo, piu' freddo, senza luce rossa, e lascia accesi spie e schermi") {
    const pixellab::Rgb crema{230, 210, 170}, verde{139, 188, 82}, fosforo{60, 113, 46}, rossa{194, 53, 46}, pelle{190, 126, 81};
    const auto c = pixellab::notte_alfa(crema);
    CHECK(c[0] + c[1] + c[2] < (crema[0] + crema[1] + crema[2]) / 2);   // piu' scuro di meta'
    CHECK(c[2] * crema[0] > c[0] * crema[2]);                          // piu' freddo: il blu pesa di piu' del rosso
    CHECK(c[0] < 2 * c[2]);                                            // non rosso
    CHECK(pixellab::notte_alfa(verde) == verde);
    CHECK(pixellab::notte_alfa(fosforo) == fosforo);
    CHECK(pixellab::notte_alfa(rossa) == rossa);
    CHECK(pixellab::notte_alfa(pelle) != pelle);   // la pelle prende la notte
    Palette p;
    pixellab::Grafica gr;
    gr.centrale_alfa.colori = {crema, verde};
    pixellab::applica_centrale(p, gr, BattelloTema::alfa, false);
    CHECK(p.rgb(pixellab::PRIMO_SFONDO) == crema);
    pixellab::applica_centrale(p, gr, BattelloTema::alfa, true);
    CHECK(p.rgb(pixellab::PRIMO_SFONDO) == pixellab::notte_alfa(crema));
    CHECK(p.rgb(pixellab::PRIMO_SFONDO + 1) == verde);
    // la luce della vista: 1 finche' nessuno la scrive, poi quella scritta
    const double prima = pixellab::luce_vista();
    pixellab::luce_vista(0.05);
    CHECK(pixellab::luce_vista() == doctest::Approx(0.05));
    pixellab::luce_vista(prima);
}

TEST_CASE("pixellab: i colori dei ritratti stanno solo nelle rampe del ritratto procedurale") {
    const auto& s = pixellab::slot_ritratti();
    CHECK(s.size() == 46);
    std::set<int> u(s.begin(), s.end());
    CHECK(u.size() == s.size());
    using namespace cerimonia;
    for (const int i : s) {
        // mai oro, argento, bronzo, smalti, nastrini, nero e bianco, che servono ai gradi e alle decorazioni del gioco
        CHECK_FALSE((i >= ORO && i < ORO + N_ORO));
        CHECK_FALSE((i >= ARGENTO && i < ARGENTO + N_ARGENTO));
        CHECK_FALSE((i >= NERO && i < NERO + N_NERO));
        CHECK_FALSE((i >= BIANCO && i < BIANCO + N_BIANCO));
        CHECK_FALSE((i >= NASTRO && i <= BIANCO_N));
        CHECK_FALSE((i >= SMALTO && i < SMALTO + N_SMALTO));
        CHECK_FALSE((i >= SMALTO_BLU && i < SMALTO_BLU + N_SMALTO_BLU));
    }
}

TEST_CASE("pixellab: pixellab.toml e le immagini si caricano e le coordinate tornano") {
    if (!ci_sono_dati()) return;
    const pixellab::Grafica& g = vera();
    for (const BattelloTema b : {BattelloTema::usa688, BattelloTema::alfa}) {
        const auto& c = g.centrale(b);
        CHECK(c.sfondo.w == 640);
        CHECK(c.sfondo.h == 360);
        CHECK(c.colori.size() <= 48u);
        CHECK_FALSE(c.targhette.empty());
        // ogni area dentro la vista; ogni stazione raggiungibile dalla centrale
        std::set<std::string> comandi;
        for (const auto& a : c.aree) {
            CHECK(a.r.x >= 0);
            CHECK(a.r.y >= 0);
            CHECK(a.r.x + a.r.w <= 640);
            CHECK(a.r.y + a.r.h <= 360);
            comandi.insert(a.comando);
        }
        for (const char* k : {"stazione_manovra", "stazione_armi", "stazione_periscopio", "stazione_sonar", "stazione_radio",
                              "stazione_navigazione", "stazione_stato"})
            CHECK_MESSAGE(comandi.count(k) == 1, k);
        for (const auto& q : c.tondi) {
            CHECK(q.r > 4);
            CHECK(q.cx - q.r >= 0);
        }
    }
    // la prima targhetta del 688 come nel file
    const auto& t = g.centrale_688.targhette.front();
    CHECK(t.testo == "FLOOD CONTROL");
    CHECK(t.r.x == 27);
    CHECK(t.r.y == 41);
    CHECK(t.r.w == 71);
    CHECK(t.r.h == 10);
    // ritratti: almeno 4 serie per marina, ognuna in almeno due eta' e con le due visiere
    for (const Marina m : {Marina::usn, Marina::vmf}) {
        std::set<std::string> serie;
        for (const auto& r : g.ritratti)
            if (r.marina == m) serie.insert(r.volto);
        CHECK(serie.size() >= 4);
        for (const auto& v : serie) {
            std::set<int> eta;
            int foglie = 0, lisce = 0;
            for (const auto& r : g.ritratti)
                if (r.marina == m && r.volto == v) eta.insert(r.eta), (r.foglie ? foglie : lisce)++;
            CHECK(eta.size() >= 2);
            CHECK(foglie == static_cast<int>(eta.size()));   // ogni eta' con le due visiere
            CHECK(lisce == static_cast<int>(eta.size()));
        }
    }
    CHECK(g.colori_ritratti.size() <= pixellab::slot_ritratti().size());
    for (const auto& r : g.ritratti)
        if (r.marina == Marina::vmf) {   // l'asse delle controspalline: dal collo verso la spalla
            CHECK(std::abs(r.a.spalla_sx.ax - 88) < std::abs(r.a.spalla_sx.bx - 88));
            CHECK(std::abs(r.a.spalla_dx.ax - 88) < std::abs(r.a.spalla_dx.bx - 88));
        }
}

TEST_CASE("pixellab: un pixellab.toml sbagliato si ferma con un messaggio") {
    if (!ci_sono_dati()) return;
    const fs::path d = fs::current_path() / "prova_pixellab_toml";
    fs::create_directories(d);
    CHECK_THROWS(pixellab::carica((d / "manca").string()));
    // il file vero con un posto sconosciuto: errore che lo nomina
    std::ifstream f(CARTELLA + "/pixellab.toml");
    std::string s((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    for (const auto& n : fs::directory_iterator(CARTELLA))
        if (n.path().extension() == ".img") fs::copy_file(n.path(), d / n.path().filename(), fs::copy_options::overwrite_existing);
    scrivi(d / "pixellab.toml", s);
    CHECK_NOTHROW(pixellab::carica(d.string()));
    std::string rotto = s;
    rotto.replace(rotto.find("pulto = \"bcp\""), 13, "pulto = \"bar\"");
    scrivi(d / "pixellab.toml", rotto);
    try {
        pixellab::carica(d.string());
        FAIL("doveva fermarsi");
    } catch (const std::runtime_error& e) {
        CHECK(std::string(e.what()).find("bar") != std::string::npos);
    }
    rotto = s;
    rotto.replace(rotto.find("eta = "), 6, "età = ");
    scrivi(d / "pixellab.toml", rotto);
    CHECK_THROWS(pixellab::carica(d.string()));
    fs::remove_all(d);
}

TEST_CASE("pixellab: senza l'opzione ritratto e centrale non cambiano; con l'opzione si vede l'immagine") {
    if (!ci_sono_dati()) return;
    ParametriRitratto p;
    p.marina = Marina::vmf;
    p.grado = 6;
    p.comando = true;
    p.volto.seme = 77;
    p.volto.eta = 44;
    const Rettangolo r{0, 0, 176, 232};
    Tela a, b, c;
    disegna_ritratto(a, r, p, nullptr);
    {
        Accesa on(&vera());
        disegna_ritratto(b, r, p, nullptr);
        Palette pal;
        prepara_palette_ritratto(pal, p, nullptr);
        const auto& s = pixellab::slot_ritratti();
        CHECK(pal.rgb(s[0]) == vera().colori_ritratti[0]);
        // l'immagine (indici della palette condivisa) e sopra il gioco: le stelle d'argento e le strisce
        int nei_posti = 0, argento = 0;
        const std::set<int> posti(s.begin(), s.end());
        for (int y = 0; y < 232; ++y)
            for (int x = 0; x < 176; ++x) {
                nei_posti += posti.count(b.at(x, y)) ? 1 : 0;
                argento += b.at(x, y) >= cerimonia::ARGENTO && b.at(x, y) < cerimonia::ARGENTO + cerimonia::N_ARGENTO;
            }
        CHECK(nei_posti > 176 * 232 * 8 / 10);
        CHECK(argento > 10);
        // in piccolo (l'albo) senza errori: tutti i pixel del riquadro scritti
        Tela q;
        disegna_ritratto(q, {10, 10, 80, 105}, p, nullptr);
        CHECK(posti.count(q.at(50, 60)) == 1);
    }
    disegna_ritratto(c, r, p, nullptr);
    bool uguali = true;
    for (int y = 0; y < 232 && uguali; ++y)
        for (int x = 0; x < 176; ++x)
            if (a.at(x, y) != c.at(x, y)) { uguali = false; break; }
    CHECK(uguali);   // spenta di nuovo: lo stesso ritratto procedurale
    // il kaki del briefing resta procedurale anche con l'opzione
    p.marina = Marina::usn;
    p.uniforme = Uniforme::kaki;
    Tela k1, k2;
    disegna_ritratto(k1, r, p, nullptr);
    {
        Accesa on(&vera());
        disegna_ritratto(k2, r, p, nullptr);
    }
    bool kaki_uguali = true;
    for (int y = 0; y < 232 && kaki_uguali; ++y)
        for (int x = 0; x < 176; ++x)
            if (k1.at(x, y) != k2.at(x, y)) { kaki_uguali = false; break; }
    CHECK(kaki_uguali);
}

TEST_CASE("pixellab: la centrale con l'opzione usa lo sfondo e le aree del file") {
    if (!ci_sono_dati()) return;
    for (const BattelloTema bt : {BattelloTema::usa688, BattelloTema::alfa}) {
        const FontConsolle f = FontConsolle::carica(M688_DATI, bt);
        TemaStazione tema;
        tema.battello = bt;
        Tela t;
        std::vector<AreaPulto> aree;
        {
            Accesa on(&vera());
            vista_centrale(t, tema, f, 10.0, &aree);
        }
        const auto& c = vera().centrale(bt);
        CHECK(aree.size() == c.aree.size());
        CHECK(t.at(639, 359) == pixellab::PRIMO_SFONDO + c.sfondo.pix.back());
        // spenta: la centrale disegnata dal codice, con le sue aree
        Tela t2;
        std::vector<AreaPulto> aree2;
        vista_centrale(t2, tema, f, 10.0, &aree2);
        CHECK_FALSE(aree2.empty());
        int nello_sfondo = 0;
        for (int y = 0; y < 360; ++y)
            for (int x = 0; x < 640; ++x) nello_sfondo += t2.at(x, y) >= 96 && t2.at(x, y) < 144;
        CHECK(nello_sfondo == 0);
    }
}

TEST_CASE("pixellab: senza i file la grafica ripiega su quella del codice, senza errori") {
    std::string errore;
    // la cartella non c'e'
    CHECK_FALSE(pixellab::carica_se_c_e(std::string(M688_DATI) + "/immagini/non_c_e", &errore).has_value());
    CHECK_FALSE(errore.empty());
    // c'e' il file dati ma mancano le immagini
    if (ci_sono_dati()) {
        const fs::path d = fs::current_path() / "prova_pixellab_senza_immagini";
        fs::create_directories(d);
        fs::copy_file(CARTELLA + "/pixellab.toml", d / "pixellab.toml", fs::copy_options::overwrite_existing);
        errore.clear();
        CHECK_NOTHROW(pixellab::carica_se_c_e(d.string(), &errore));
        CHECK_FALSE(pixellab::carica_se_c_e(d.string(), &errore).has_value());
        CHECK_FALSE(errore.empty());
        fs::remove_all(d);
        CHECK(pixellab::carica_se_c_e(CARTELLA).has_value());   // con i file, la grafica c'e'
    }
    // senza grafica accesa il ritratto e' quello del codice (nessun indice dei posti PixelLab fuori dalle rampe di sempre)
    pixellab::attiva(nullptr);
    Tela a, b;
    ParametriRitratto p;
    disegna_ritratto(a, {0, 0, 176, 232}, p, nullptr);
    disegna_ritratto(b, {0, 0, 176, 232}, p, nullptr);
    bool uguali = true;
    for (int y = 0; y < 232 && uguali; ++y)
        for (int x = 0; x < 176; ++x)
            if (a.at(x, y) != b.at(x, y)) { uguali = false; break; }
    CHECK(uguali);
}
