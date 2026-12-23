// I testi delle schermate di contorno, per intero e in due lingue (roadmap 21; difetti trovati il 22/12/2026): la scheda del
// briefing perdeva il meteo in italiano e il codice in inglese, la bacheca e il Museo le ultime lettere
#include <doctest.h>

#include <filesystem>
#include <memory>
#include <string>

#include "../app/bacheca.hpp"
#include "../app/briefing.hpp"
#include "../app/partita.hpp"
#include "../app/risorse.hpp"
#include "../app/schermata_siluri.hpp"
#include "grafica/effetti.hpp"
#include "grafica/tela.hpp"
#include "missioni/missione.hpp"
#include "nucleo/lingua.hpp"

using namespace m688;
namespace fs = std::filesystem;

namespace {

bool c_e() { return fs::exists(M688_MISSIONI "/SCENE1A.lua") && fs::exists(M688_DATI "/classi.toml"); }

struct InLingua {
    Lingua prima = lingua();
    explicit InLingua(Lingua l) {
        if (voci_catalogo() == 0) carica_catalogo(fs::path(M688_DATI) / "lingua" / "en");
        imposta_lingua(l);
    }
    ~InLingua() { imposta_lingua(prima); }
};

const Risorse& risorse() {
    static const Risorse r = carica_risorse(M688_DATI);
    return r;
}

}  // namespace

TEST_CASE("font: dove un testo non ci sta si usa lo stretto, e solo dopo si taglia") {
    const Font& f = risorse().font;
    REQUIRE(&f.stretto() != &f);
    const std::string nome = "UGM-109C TOMAHAWK TLAM-C";
    const int largo = f.larghezza(nome, 1), stretto = f.stretto().larghezza(nome, 1);
    REQUIRE(stretto < largo);
    CHECK(&f.adatto(nome, largo) == &f);
    CHECK(&f.adatto(nome, largo - 1) == &f.stretto());
    CHECK(f.taglia(nome, stretto) == nome);
    const std::string corto = f.taglia(nome, stretto - 1);
    CHECK(corto.substr(corto.size() - 2) == "..");
    CHECK(f.stretto().larghezza(corto, 1) <= stretto - 1);
    // ogni segno si vede: la virgola e l'apostrofo erano solo toni di raccordo, che scrivi() salta
    for (const char* segno : {",", ".", ";", ":", "'", "\"", "-", "+", "/", "(", ")", "°"}) {
        CAPTURE(segno);
        Tela t;
        t.riempi(0);
        f.stretto().scrivi(t, 20, 20, segno, 15, 1);
        int accesi = 0;
        for (int y = 0; y < 60; ++y)
            for (int x = 0; x < 60; ++x) accesi += t.at(x, y) == 15;
        CHECK(accesi > 0);
    }
    const std::string accenti = f.taglia("ÀÀÀÀÀÀÀÀ", 20);   // mai mezza lettera
    CHECK((accenti.size() - 2) % 2 == 0);
}

TEST_CASE("briefing: la scheda della missione ha tutti i campi, meteo e codice compresi, in italiano e in inglese" * doctest::skip(!c_e())) {
    int viste = 0;
    for (const auto& e : fs::directory_iterator(M688_MISSIONI)) {
        const std::string id = e.path().stem().string();
        if (e.path().extension() != ".lua" || id.rfind("SCENE", 0) != 0) continue;
        CAPTURE(id);
        Effetti effetti{1};
        ImpostazioniPartita o;
        o.dati = M688_DATI;
        o.cartella_missioni = M688_MISSIONI;
        o.missione = id;
        o.regola = RegolaDanni::simulazione;
        Partita p(risorse(), o, effetti);
        Missione& m = p.missione();
        m.usa_meteo(Missione::ModoMeteo::realistico);   // le righe piu' lunghe
        m.meteo_enhanced(M688_DATI);
        REQUIRE(m.meteo());
        REQUIRE(m.radio());
        for (const Lingua l : {Lingua::it, Lingua::en}) {
            const InLingua qui(l);
            CAPTURE(l == Lingua::en);
            SchermataBriefing b(m, m.giocatore()->classe == "alfa", false, StileCarta::vga, M688_DATI);
            b.imposta_codice("8XGQT4-8R0000-04K3GX");
            Tela t;
            b.disegna(t, risorse().font, m);
            CHECK(b.campi_fuori() == 0);
        }
        ++viste;
    }
    CHECK(viste >= 10);
}

TEST_CASE("bacheca: il nome di ogni riconoscimento per intero, in italiano e in inglese" * doctest::skip(!c_e())) {
    const CatalogoAchievement cat = carica_achievement(M688_DATI "/achievement.toml");
    const auto regole = carica_carriera(M688_DATI "/carriera.toml");
    const TavolaDecorazioni tav = TavolaDecorazioni::carica(regole, M688_DATI "/decorazioni_grafica.toml");
    for (const Lingua l : {Lingua::it, Lingua::en}) {
        const InLingua qui(l);
        SchermataBacheca b(cat, tav, std::nullopt);
        for (int k = 0; k < 7; ++k) {
            CAPTURE(k);
            b.scegli(k, 0);
            Tela t;
            b.disegna(t, risorse().font);
            CHECK(b.nomi_tagliati() == 0);
        }
    }
}

TEST_CASE("sala siluri: fonte e note di ogni arma per intero, in italiano e in inglese") {
    const CatalogoCarico cat = carica_carico(M688_DATI "/carico.toml");
    for (const std::string battello : {"los_angeles", "alfa"})
        for (const Lingua l : {Lingua::it, Lingua::en}) {
            const InLingua qui(l);
            LimitiMissione lim;
            lim.deposito = {{"mk48", 25}, {"harpoon", 10}, {"tomahawk", 12}, {"mina", 12}, {"mk60", 12}, {"tlam_c", 8}, {"esca", 6}};
            SalaSiluri sala(cat, battello, lim);
            SchermataSiluri s(sala, battello, 1989, "antisom");
            int viste = 0;
            for (int prima = -1; s.scelta() != prima;) {   // l'elenco si ferma in fondo
                prima = s.scelta();
                ++viste;
                CAPTURE(battello);
                CAPTURE(prima);
                CAPTURE(l == Lingua::en);
                Tela t;
                s.disegna(t, risorse().font);
                CHECK(s.testi_fuori() == 0);
                Comandi giu;
                giu.su_giu = -1;
                s.comandi(giu, 0.1);
                s.comandi(Comandi{}, 0.1);
            }
            CHECK(viste >= 4);
        }
}
