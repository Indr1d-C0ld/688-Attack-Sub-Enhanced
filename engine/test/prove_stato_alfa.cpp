#include <doctest.h>

#include <cmath>
#include <set>

#include "banco_largo.hpp"
#include "grafica/modello.hpp"
#include "grafica/spaccato.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/battello.hpp"
#include "nucleo/scafo.hpp"
#include "stato_alfa_posti.hpp"
#include "stato_largo.hpp"

// Lo Stato dell'Alfa a 960x540: il pulto di «Ritm» (app/stato_largo_alfa, app/interfaccia_stato_largo; roadmap 40)

namespace {

namespace pr = posti_ritm;
const bool CON_RITM = CON_DATI && fs::exists(std::string(M688_DATI) + "/consolle/stato_alfa.con") && fs::exists(std::string(M688_DATI) + "/scafi/alfa.toml");

struct PultoRitm : Banco {
    DanniSottomarini ds;
    explicit PultoRitm(RegolaDanni regola = RegolaDanni::simulazione, bool larga = true) : Banco("alfa", regola, larga, 3), ds(classi, M688_DATI, 1) {
        if (regola == RegolaDanni::simulazione) {
            ds.prepara(m, 0);
            st.usa_danni(&ds);
            ui.imposta_spaccato(std::make_unique<Spaccato>("alfa", Modello::carica(std::string(M688_DATI) + "/modelli/alfa.mdl"), DatiScafo::carica(std::string(M688_DATI) + "/scafi/alfa.toml")));
        }
        passa(1.0);
    }
    BattelloDanni& b() {
        for (const auto& s : ds.sottomarini()) if (s->unita == 0) return *s->danni;
        throw std::runtime_error("il battello del giocatore non ha danni da simulare");
    }
    std::vector<Ordine> applica() {   // gli ordini arrivano alla partita, come in main.cpp
        const auto v_ = ordini.consegna(m.tempo());
        for (const auto& o : v_) if (!ds.consegna(m, o) && !st.consegna(m, o)) m.applica(o);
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
    std::vector<Ordine> manda(const Comandi& c) { ui.comandi(c, v, DT); return applica(); }
    std::vector<Ordine> di(const std::string& k) { Comandi c; c.nominati.push_back(k); return manda(c); }
    std::vector<Ordine> tocca(int x, int y) {   // come main.cpp: il clic vale il comando dell'area che ha sotto
        disegna();
        for (const auto& a : ui.aree_vista()) if (a.contiene(x, y)) return di(a.comando);
        FAIL("nessuna area sotto " << x << "," << y);
        return {};
    }
    std::vector<std::uint8_t> quadro(Rettangolo r) {
        disegna();
        std::vector<std::uint8_t> x;
        for (int y = r.y; y < r.y + r.h; ++y) x.insert(x.end(), t.riga(y) + r.x, t.riga(y) + r.x + r.w);
        return x;
    }
    bool offre(const std::string& comando) { disegna(); return comandi().contains(comando); }
};

std::pair<int, int> centro(const Rettangolo& r) { return {r.x + r.w / 2, r.y + r.h / 2}; }
std::size_t differenze(const std::vector<std::uint8_t>& a, const std::vector<std::uint8_t>& b) {
    std::size_t n = 0;
    for (std::size_t k = 0; k < std::min(a.size(), b.size()); ++k) n += a[k] != b[k];
    return n;
}
const Ordine* il_solo(const std::vector<Ordine>& v, TipoOrdine t) {
    const Ordine* r = nullptr;
    for (const auto& o : v) if (o.tipo == t) { if (r) return nullptr; r = &o; }
    return r;
}
Rettangolo intorno(pr::PuntoStato p, int r) { return {p.x - r, p.y - r, 2 * r, 2 * r}; }

}  // namespace

TEST_CASE("stato alfa: la consolle ha tutti i pezzi, e lascia liberi i colori dello spaccato e i grigi del televisore" * doctest::skip(!CON_RITM)) {
    const std::vector<std::uint8_t> sparsi(posti_stato::COLORI_CONSOLLE.begin() + pr::N_TV, posti_stato::COLORI_CONSOLLE.end());
    const std::set<std::uint8_t> suoi(sparsi.begin(), sparsi.end());
    REQUIRE(static_cast<int>(sparsi.size()) == pr::N_CONSOLLE);
    for (int i = 0; i < pr::N_TV; ++i) {
        CHECK_FALSE(suoi.contains(pr::tv(i)));
        CHECK(pr::tv(i) == pr::tv(0) + i);                                                            // di fila: il televisore ci conta sopra
    }
    const ConsolleLarga k = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/stato_alfa.con", sparsi);
    CHECK(k.larghezza() == pr::LARGO);
    CHECK(k.altezza() == pr::ALTO);
    std::vector<std::string> nomi{"sfondo", "livello_31", "livello_32"};
    const auto serie = [&](const std::string& p, int n, const std::string& s = "") { for (int i = 0; i < n; ++i) nomi.push_back(p + std::to_string(i) + s); };
    serie("spia", pr::SPIE), serie("avaria", pr::AVARIE), serie("canale", pr::CANALI), serie("impianto_", 3), serie("squadra_", 3), serie("livello_", pr::LIVELLI), serie("nome", pr::OTSEK, "_0"), serie("nome", pr::OTSEK, "_1");
    for (int c = 0; c < pr::OTSEK; ++c) if (c != pr::COMANDO) nomi.push_back("porta" + std::to_string(c) + "_1"), nomi.push_back("porta" + std::to_string(c) + "_2");
    for (const char* s : {"_acceso", "_ambra", "_premuto"}) serie("tasto", pr::TASTI, s);
    for (const auto& n : nomi) {
        CAPTURE(n);
        const auto* q = k.pezzo(n);
        REQUIRE(q);
        CHECK(std::all_of(q->indici.begin(), q->indici.end(), [&](std::uint8_t i) { return i == 0 || suoi.contains(i); }));
    }
}

TEST_CASE("stato alfa: la tela 960x540 solo nell'Enhanced con le consolle, e le misure del battello vero" * doctest::skip(!CON_RITM)) {
    PultoRitm b;
    CHECK(b.ui.stazione_larga());
    CHECK_FALSE(PultoRitm(RegolaDanni::classica).ui.stazione_larga());
    CHECK_FALSE(PultoRitm(RegolaDanni::simulazione, false).ui.stazione_larga());                     // --consolle no
    CHECK(static_cast<int>(b.b().compartimenti().size()) == pr::OTSEK);
    CHECK(b.b().compartimento_di(Sistema::inerziale) == pr::COMANDO);
    CHECK(b.b().squadre_disponibili() == pr::SQUADRE);
    CHECK(static_cast<int>(b.b().ordine_riparazioni().size()) == pr::SISTEMI_);
    const DatiScafo sc = DatiScafo::carica(std::string(M688_DATI) + "/scafi/alfa.toml");
    CHECK(sc.sottomarino.quota_collaudo_m == doctest::Approx(pr::COLLAUDO_M));
}

TEST_CASE("stato alfa: i sette canali del televisore, in bianco e nero" * doctest::skip(!CON_RITM)) {
    PultoRitm b;
    std::set<std::vector<std::uint8_t>> visti;
    for (int c = 0; c < pr::OTSEK; ++c) {
        REQUIRE(b.offre("stato_canale_" + std::to_string(c)));
        const auto [x, y] = centro(pr::canale(c));
        b.tocca(x, y);
        const auto q = b.quadro(pr::LENTE);
        visti.insert(q);
        CHECK(std::all_of(q.begin(), q.end(), [](std::uint8_t i) { return i == 0 || (i >= pr::tv(0) && i <= pr::tv(pr::N_TV - 1)); }));
        CHECK(b.quadro(pr::LENTE) == q);                                                              // lo stesso canale due volte resta li'
    }
    CHECK(visti.size() == pr::OTSEK);
    // il locale pieno d'acqua: la telecamera e' persa, e resta un'immagine
    b.di("stato_canale_4");
    const auto prima = b.quadro(pr::LENTE);
    b.b().imbarca(4, 5000.0);
    b.passa(0.5);
    CHECK(differenze(prima, b.quadro(pr::LENTE)) > 8000);
}

TEST_CASE("stato alfa: ogni guasto accende la sua lampada, il clic la porta in cima" * doctest::skip(!CON_RITM)) {
    for (int k = 0; k < pr::SISTEMI_; ++k) {
        CAPTURE(k);
        PultoRitm b;
        const auto sana = b.quadro(intorno(pr::lampada(k), 4));
        b.b().guasto_sistema(static_cast<Sistema>(k), 0.35, "prova");
        CHECK(differenze(sana, b.quadro(intorno(pr::lampada(k), 4))) > 20);
        const auto [x, y] = std::pair{pr::lampada(k).x, pr::lampada(k).y};
        CHECK(StatoLargo::tocco(x, y, true).zona == StatoLargo::Zona::impianto);
        CHECK(StatoLargo::tocco(x, y, true).quale == k);
        b.tocca(x, y);                                                                                // il primo clic lo sceglie
        const auto o = b.tocca(x, y);                                                                 // il secondo lo porta in cima
        if (o.empty()) CHECK(b.b().ordine_riparazioni().front() == static_cast<Sistema>(k));
        else {
            REQUIRE(il_solo(o, TipoOrdine::priorita_sistema));
            CHECK(il_solo(o, TipoOrdine::priorita_sistema)->n == k);
            CHECK(b.b().ordine_riparazioni().front() == static_cast<Sistema>(k));
        }
    }
}

TEST_CASE("stato alfa: le porte isolano, il posto centrale no" * doctest::skip(!CON_RITM)) {
    PultoRitm b;
    CHECK_FALSE(b.offre("stato_porta_" + std::to_string(pr::COMANDO)));
    CHECK(b.di("stato_porta_" + std::to_string(pr::COMANDO)).empty());
    int provate = 0;
    for (int c = 0; c < pr::OTSEK; ++c) {
        if (c == pr::COMANDO || !b.b().isolabile(c)) continue;
        CAPTURE(c);
        const auto [x, y] = centro(pr::porta(c));
        const auto aperta = b.quadro(pr::porta(c));
        const auto o = b.tocca(x, y);
        REQUIRE(il_solo(o, TipoOrdine::isola_compartimento));
        CHECK(il_solo(o, TipoOrdine::isola_compartimento)->n == c);
        CHECK(b.b().compartimenti()[static_cast<std::size_t>(c)].isolato);                             // senza personale nei locali non c'e' sgombero: subito
        CHECK(differenze(aperta, b.quadro(pr::porta(c))) > 200);
        b.tocca(x, y);
        CHECK_FALSE(b.b().compartimenti()[static_cast<std::size_t>(c)].isolato);
        ++provate;
    }
    CHECK(provate >= 3);
}

TEST_CASE("stato alfa: acqua e fuoco accendono le scale di lampade e le finestre d'avaria" * doctest::skip(!CON_RITM)) {
    PultoRitm b;
    const auto acqua = b.quadro(intorno(pr::lampada_livello(4, posti_stato::L_ACQUA, 0), 3)), fuoco = b.quadro(intorno(pr::lampada_livello(1, posti_stato::L_FUOCO, 0), 3));
    const auto spenta = b.quadro(intorno(pr::lampada_livello(4, posti_stato::L_ACQUA, 7), 3));
    const auto quiete = b.quadro({646, 179, 300, 31});
    b.b().imbarca(4, 60.0);
    b.b().incendio(1, 0.6);
    std::size_t piu = 0;
    for (int k = 0; k < 4; ++k) {   // le finestre lampeggiano, la cima della fiamma tremola
        b.passa(0.3);
        piu = std::max(piu, differenze(quiete, b.quadro({646, 179, 300, 31})));
    }
    CHECK(piu > 800);
    CHECK(differenze(acqua, b.quadro(intorno(pr::lampada_livello(4, posti_stato::L_ACQUA, 0), 3))) > 12);
    CHECK(differenze(fuoco, b.quadro(intorno(pr::lampada_livello(1, posti_stato::L_FUOCO, 0), 3))) > 12);
    CHECK(differenze(spenta, b.quadro(intorno(pr::lampada_livello(4, posti_stato::L_ACQUA, 7), 3))) == 0);
    b.di("stato_in_fiamme");                                                                          // la spia porta il televisore sul fuoco
    const auto fiamme = b.quadro(pr::LENTE);
    b.di("stato_allagato");
    CHECK(differenze(fiamme, b.quadro(pr::LENTE)) > 2000);
}

TEST_CASE("stato alfa: i cinque fogli nelle due lingue" * doctest::skip(!CON_RITM)) {
    PultoRitm b;
    b.b().incendio(0, 0.5);
    b.b().imbarca(5, 40.0);
    b.passa(40.0);
    for (const bool en : {false, true}) {
        imposta_lingua(en ? Lingua::en : Lingua::it);
        std::set<std::vector<std::uint8_t>> visti;
        for (int k = 0; k < 5; ++k) {
            b.di("stato_pagina_" + std::to_string(k));
            visti.insert(b.quadro(pr::SCHERMO));
        }
        CHECK(visti.size() == 5);
    }
    imposta_lingua(Lingua::it);
}

TEST_CASE("stato alfa: ogni zona sotto il mouse e' la sua, i pezzi non si accavallano" * doctest::skip(!CON_RITM)) {
    using Z = StatoLargo::Zona;
    const auto tocco = [](std::pair<int, int> q) { return StatoLargo::tocco(q.first, q.second, true); };
    CHECK(tocco(centro(pr::VETRO)).zona == Z::spaccato);
    CHECK(tocco(centro(pr::LENTE)).zona == Z::lente);
    CHECK(tocco(centro(pr::SCHERMO)).zona == Z::schermo);
    for (int k = 0; k < pr::QUADRANTI; ++k) CHECK(tocco({pr::quadrante_x(k), pr::QUADRANTE_Y}).quale == k);
    for (int k = 0; k < pr::STRUMENTI; ++k) {
        CHECK(tocco({pr::strumento_x(k), pr::STRUMENTO_Y}).zona == Z::strumento);
        CHECK(tocco({pr::strumento_x(k), pr::STRUMENTO_Y}).quale == k);
    }
    for (int k = 0; k < pr::AVARIE; ++k) CHECK(tocco(centro(pr::avaria(k))).zona == Z::avaria);
    for (int k = 0; k < pr::SISTEMI_; ++k) CHECK(tocco(centro(pr::riga_sistema(k))).quale == k);
    for (int c = 0; c < pr::OTSEK; ++c)
        for (int l = 0; l < pr::LIVELLI; ++l) {
            const auto p = pr::lampada_livello(c, l, 3);
            const auto q = tocco({p.x, p.y});
            CHECK(q.zona == Z::compartimento);
            CHECK(q.quale == c);
            CHECK(q.livello == l);
        }
    const std::vector<Rettangolo> pezzi{pr::MOBILE_SPACCATO, pr::PIASTRA_SINOTTICO, pr::MOBILE_TV, pr::PIASTRA_QUADRANTI, pr::PIASTRA_OTSEK, pr::VASCA_TASTI, pr::PIASTRA_SISTEMI, pr::MOBILE};
    for (std::size_t i = 0; i < pezzi.size(); ++i)
        for (std::size_t j = i + 1; j < pezzi.size(); ++j) {
            const auto &a = pezzi[i], &c = pezzi[j];
            CAPTURE(i);
            CAPTURE(j);
            CHECK((a.x + a.w <= c.x || c.x + c.w <= a.x || a.y + a.h <= c.y || c.y + c.h <= a.y));
        }
    for (int k = 0; k < pr::TASTI; ++k) CHECK(tocco(centro(pr::tasto(k))).zona == Z::nessuna);        // i tasti hanno le loro aree
}
