#include <doctest.h>

#include <set>

#include "banco_largo.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/radio.hpp"
#include "radio_alfa_posti.hpp"
#include "radio_larga.hpp"

// La Radio dell'Alfa a 960x540: il pulto unico di «Molnija» e «Bulava» con la sezione «Bukhta» (app/radio_larga_alfa,
// app/interfaccia_radio_larga; roadmap 40)

namespace {

namespace pm = posti_molnija;
using ZonaMolnija = RadioLarga::Zona;
const bool CON_MOLNIJA = CON_DATI && fs::exists(std::string(M688_DATI) + "/consolle/radio_alfa.con") && fs::exists(std::string(M688_DATI) + "/emettitori.toml");

std::string scena_molnija() {   // l'Alfa a quota periscopica e 4 nodi, due mercantili coi radar accesi, tre messaggi (uno falso), due boe
    const auto f = fs::temp_directory_path() / "m688_prova_molnija.lua";
    const std::string nave = " categoria = 'superficie', rotta = 90, velocita_kn = 8, modello = { massima_kn = 30, virata_gradi_s = 1, accel_kn_s = 0.5, integrita = 100 } },\n";
    std::ofstream(f) << "return { id = 'PROVA', teatro = 'faroe', lato = 'urss', paesaggio_sonoro = false, script = { A = function(u, p) m688.antenna(u, p[1]) m688.salva_modello(u) end }, gestori_giocatore = { antenna = 'A' },\n"
                     << "varianti = { { probabilita = 1, unita = {\n"
                     << "{ id = 0, classe = 'alfa', categoria = 'sottomarino', flag = 17, giocatore = true, posizione = { x = 0, y = 0 }, quota_m = 6, rotta = 0, velocita_kn = 4,"
                     << " modello = { massima_kn = 41, virata_gradi_s = 2, accel_kn_s = 0.8, quota_m_s = 1.5, quota_max_m = 600, integrita = 200 } },\n"
                     << "{ id = 4, classe = 'mercantile', flag = 0, posizione = { x = 0, y = 12000 }," << nave
                     << "{ id = 5, classe = 'mercantile', flag = 0, posizione = { x = 9000, y = 0 }," << nave
                     << "}, timer = {} } },\n"
                     << "radio = { ordini = { da = 'SHTAB SF', a = 'K-PROVA', oggetto = 'ORDINI DI PROVA' }, parametri = { ciclo_s = 600, fondo_ogni_s = 100000 },\n"
                     << "  stato_iniziale = { roe = { navi = 'trattenuto', mercantili = 'libero' } }, slot = { boe = 2 },\n"
                     << "  { id = 'UNO', dopo_s = 5, precedenza = 'flash', da = 'SHTAB SF', oggetto = 'NAVI', autentico = true, testo = { it = 'NAVI LIBERE.', en = 'SHIPS FREE.' }, roe = { navi = 'libero' } },\n"
                     << "  { id = 'DUE', dopo_s = 10, precedenza = 'priority', da = 'SHTAB SF', oggetto = 'INGANNO', autentico = false, testo = { it = 'MERCANTILI TRATTENUTI.', en = 'HOLD MERCHANTS.' }, roe = { mercantili = 'trattenuto' } },\n"
                     << "  { id = 'TRE', dopo_s = 15, precedenza = 'routine', da = 'METEO', oggetto = 'METEO', testo = { it = 'MARE CALMO.', en = 'CALM SEA.' } },\n"
                     << "} }\n";
    return f.string();
}

struct SalaMolnija : Banco {
    DanniSottomarini ds;
    explicit SalaMolnija(RegolaDanni regola = RegolaDanni::simulazione, bool larga = true) : Banco("alfa", regola, larga, 2, scena_molnija()), ds(classi, M688_DATI, 1) {
        if (regola == RegolaDanni::simulazione) st.usa_danni(&ds), m.radio_enhanced();
        passa(1.0);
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
    std::vector<Ordine> preme(int n) { Comandi c; c.cifre.push_back(n); return manda(c); }
    std::vector<Ordine> tocca(int x, int y) { Comandi c; c.clic.emplace_back(x, y), c.mouse = {x, y}; return manda(c); }
    std::vector<Ordine> rotella(int x, int y, int quanto) { Comandi c; c.mouse = {x, y}, c.rotella = quanto; return manda(c); }
    void antenna_su() { Comandi c; c.azioni = {Azione::antenna}; manda(c); passa(1.0); }
    std::vector<std::uint8_t> quadro(Rettangolo r) {
        disegna();
        std::vector<std::uint8_t> x;
        for (int y = r.y; y < r.y + r.h; ++y) x.insert(x.end(), t.riga(y) + r.x, t.riga(y) + r.x + r.w);
        return x;
    }
    bool offre(const std::string& comando) { disegna(); return comandi().contains(comando); }
};

const Ordine* unico(const std::vector<Ordine>& v, TipoOrdine t) {
    const Ordine* r = nullptr;
    for (const auto& o : v) if (o.tipo == t) { if (r) return nullptr; r = &o; }
    return r;
}
std::size_t diversi(const std::vector<std::uint8_t>& a, const std::vector<std::uint8_t>& b) {
    std::size_t n = 0;
    for (std::size_t k = 0; k < std::min(a.size(), b.size()); ++k) n += a[k] != b[k];
    return n;
}
Rettangolo attorno(int cx, int cy, int r) { return {cx - r, cy - r, 2 * r, 2 * r}; }

}  // namespace

TEST_CASE("radio alfa: la consolle ha tutti i pezzi, nei suoi colori" * doctest::skip(!CON_MOLNIJA)) {
    const ConsolleLarga k = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/radio_alfa.con");
    CHECK(k.larghezza() == pm::LARGO);
    CHECK(k.altezza() == pm::ALTO);
    std::vector<std::string> nomi{"sfondo", "testina", "minaccia", "boa", "onda", "guardia1", "guardia2"};
    const auto serie = [&](const std::string& p, int n, const std::string& s = "") { for (int i = 0; i < n; ++i) nomi.push_back(p + std::to_string(i) + s); };
    serie("spia", pm::SPIE), serie("banda", pm::BANDE), serie("filo", pm::LUCI_FILO), serie("telex", pm::LUCI_TELEX), serie("tipo", pm::TIPI), serie("leva", 2), serie("vuota", pm::BOE);
    for (int c = 0; c < pm::CATEGORIE; ++c) serie("roe" + std::to_string(c), pm::STATI);
    for (int c = 0; c < 3; ++c) serie("manopola" + std::to_string(c) + "_", pm::GIRI_MANOPOLA);
    for (const char* s : {"_acceso", "_ambra", "_premuto"}) serie("tasto", pm::TASTI, s);
    for (const auto& n : nomi) {
        CAPTURE(n);
        const auto* q = k.pezzo(n);
        REQUIRE(q);
        CHECK(std::all_of(q->indici.begin(), q->indici.end(), [](std::uint8_t i) { return i == 0 || i >= pm::I_CONSOLLE; }));
    }
}

TEST_CASE("radio alfa: la tela 960x540 solo nell'Enhanced con le consolle" * doctest::skip(!CON_MOLNIJA)) {
    CHECK(SalaMolnija().ui.stazione_larga());
    CHECK_FALSE(SalaMolnija(RegolaDanni::classica).ui.stazione_larga());
    CHECK_FALSE(SalaMolnija(RegolaDanni::simulazione, false).ui.stazione_larga());   // --consolle no
}

TEST_CASE("radio alfa: niente satellite, la seduta di comunicazione al suo posto" * doctest::skip(!CON_MOLNIJA)) {
    SalaMolnija b;
    REQUIRE(b.m.radio()->lato() == LatoRadio::urss);
    CHECK_FALSE(b.offre("pulsante_8"));
    CHECK(b.offre("radio_pagina_1"));
    b.di("radio_pagina_0");
    const auto traffico = b.quadro(pm::SCHERMO);
    CHECK_FALSE(unico(b.preme(8), TipoOrdine::radio_ssixs));                          // il tasto 8 non chiede lo scarico: apre il foglio
    const auto seduta = b.quadro(pm::SCHERMO);
    CHECK(diversi(traffico, seduta) > 200);
    b.di("radio_pagina_1");
    CHECK(diversi(seduta, b.quadro(pm::SCHERMO)) < 40);
}

TEST_CASE("radio alfa: le leve muovono l'antenna e il filo, lo smalto lo mostra" * doctest::skip(!CON_MOLNIJA)) {
    SalaMolnija b;
    const SalaRadio& r = *b.m.radio();
    CHECK(b.offre("pulsante_1"));
    CHECK(b.offre("pulsante_2"));
    const auto giu = b.quadro(pm::QUADRO_ANTENNE);
    b.antenna_su();
    CHECK((b.m.giocatore()->flag54 & 4) != 0);
    const auto su = b.quadro(pm::QUADRO_ANTENNE);
    CHECK(diversi(giu, su) > 60);
    REQUIRE(unico(b.preme(2), TipoOrdine::radio_filo));
    b.passa(125.0);
    CHECK(r.filo());
    CHECK(diversi(su, b.quadro(pm::QUADRO_ANTENNE)) > 120);
}

TEST_CASE("radio alfa: la carta grigia porta i messaggi e il timbro" * doctest::skip(!CON_MOLNIJA)) {
    SalaMolnija b;
    b.antenna_su();
    const SalaRadio& r = *b.m.radio();
    const auto vuota = b.quadro(pm::TESTO_CARTA);
    b.passa(420.0);
    const int n = static_cast<int>(r.ricevuti().size());
    REQUIRE(n >= 4);
    CHECK(diversi(vuota, b.quadro(pm::TESTO_CARTA)) > 500);
    int falso = -1;
    for (int k = 0; k < n; ++k) if (r.ricevuti()[static_cast<std::size_t>(n - 1 - k)].messaggio.id == "DUE") falso = k;
    REQUIRE(falso >= 0);
    b.di("radio_msg_" + std::to_string(falso));
    const auto prima = b.quadro(pm::CARTA);
    CHECK(unico(b.di("radio_verifica"), TipoOrdine::radio_verifica));
    CHECK(r.roe_ricevute().dubbio(CategoriaRoe::mercantili));
    CHECK(diversi(prima, b.quadro(pm::CARTA)) > 60);
    const auto ferma = b.quadro(pm::CARTA);
    b.rotella(pm::CARTA.x + 100, pm::CARTA.y + 100, 2);
    CHECK(diversi(ferma, b.quadro(pm::CARTA)) > 300);
}

TEST_CASE("radio alfa: «Bukhta» sente i radar solo con un albero fuori; le bande e i raggi li scelgono" * doctest::skip(!CON_MOLNIJA)) {
    SalaMolnija b;
    b.passa(20.0);
    CHECK(b.m.intercettazioni().empty());
    const Rettangolo tubo = attorno(pm::DF_X, pm::DF_Y, pm::DF_R), oscilloscopio = attorno(pm::TEMPO_X, pm::TEMPO_Y, pm::TEMPO_R);
    const Rettangolo bande{pm::colonna(0).x, pm::colonna(0).y, 9 * 16, 46};
    const auto muto = b.quadro(tubo), spente = b.quadro(bande);
    b.antenna_su();
    b.passa(60.0);
    REQUIRE(b.m.intercettazioni().size() >= 2);
    CHECK(diversi(muto, b.quadro(tubo)) > 150);
    CHECK(diversi(spente, b.quadro(bande)) > 40);
    CHECK(b.offre("radio_eco_0"));
    CHECK(b.offre("radio_eco_1"));
    std::set<int> piene;
    for (const auto& i : b.m.intercettazioni()) piene.insert(i.banda[0] - 'B');
    int vuota = 0;
    while (piene.contains(vuota)) ++vuota;
    b.di("radio_banda_" + std::to_string(vuota));
    CHECK_FALSE(b.offre("radio_eco_0"));
    b.di("radio_banda_" + std::to_string(vuota));
    CHECK(b.offre("radio_eco_0"));
    // un clic verso nord e uno verso est scelgono due navi diverse: cambia il registro
    b.tocca(pm::DF_X, pm::DF_Y - 30);
    const auto nord = b.quadro(pm::VETRO_LISTA);
    b.tocca(pm::DF_X + 30, pm::DF_Y);
    CHECK(diversi(nord, b.quadro(pm::VETRO_LISTA)) > 100);
    const auto dodici = b.quadro(oscilloscopio);
    b.rotella(pm::TEMPO_X, pm::TEMPO_Y, -2);
    CHECK(diversi(dodici, b.quadro(oscilloscopio)) > 20);
}

TEST_CASE("radio alfa: il pulsante sta nella gabbietta, i sei tasti dicono che cosa parte" * doctest::skip(!CON_MOLNIJA)) {
    SalaMolnija b;
    b.antenna_su();
    const auto chiusa = b.quadro(pm::GUARDIA);
    CHECK_FALSE(unico(b.di("radio_guardia"), TipoOrdine::radio_trasmetti));   // il primo clic alza la gabbietta
    CHECK(diversi(chiusa, b.quadro(pm::GUARDIA)) > 200);
    CHECK(unico(b.di("radio_guardia"), TipoOrdine::radio_trasmetti));
    for (int k = 0; k < pm::TIPI; ++k) {
        CAPTURE(k);
        const Rettangolo r = pm::tipo(k);
        b.tocca(r.x + r.w / 2, r.y + r.h / 2);
        const auto o = b.preme(7);
        REQUIRE(unico(o, TipoOrdine::radio_trasmetti));
        CHECK(unico(o, TipoOrdine::radio_trasmetti)->n == k);
    }
}

TEST_CASE("radio alfa: le boe col loro ritardo" * doctest::skip(!CON_MOLNIJA)) {
    SalaMolnija b;
    REQUIRE(b.m.boe_slot() == 2);
    b.rotella(pm::MANOPOLA_X, pm::MANOPOLA_Y, 1);
    b.tocca(pm::MANOPOLA_X + 5, pm::MANOPOLA_Y);
    const Rettangolo pozzetti{pm::boa(0).x - 10, pm::boa(0).y - 10, 84, 20};
    const auto due = b.quadro(pozzetti);
    const auto o = b.preme(9);
    REQUIRE(unico(o, TipoOrdine::radio_slot));
    CHECK(unico(o, TipoOrdine::radio_slot)->a == 1200.0);                     // 10 minuti e due scatti da 5
    CHECK(b.m.boe_slot() == 1);
    CHECK(diversi(due, b.quadro(pozzetti)) > 40);
}

TEST_CASE("radio alfa: i cinque fogli nelle due lingue, e la luce resta bianca di notte" * doctest::skip(!CON_MOLNIJA)) {
    SalaMolnija b;
    b.antenna_su();
    b.preme(2);
    b.passa(200.0);
    b.preme(7);
    for (const bool en : {false, true}) {
        imposta_lingua(en ? Lingua::en : Lingua::it);
        std::set<std::vector<std::uint8_t>> visti;
        for (int k = 0; k < 5; ++k) b.di("radio_pagina_" + std::to_string(k)), visti.insert(b.quadro(pm::SCHERMO));
        CHECK(visti.size() == 5);
    }
    imposta_lingua(Lingua::it);
    Palette giorno, notte;
    b.ui.palette_larga(giorno, 1.0), b.ui.palette_larga(notte, 0.0);
    for (int i = 0; i < 256; ++i) CHECK(giorno.rgb(static_cast<std::uint8_t>(i)) == notte.rgb(static_cast<std::uint8_t>(i)));
}

TEST_CASE("radio alfa: ogni zona sotto il mouse e' la sua" * doctest::skip(!CON_MOLNIJA)) {
    const auto zona = [](int x, int y) { return RadioLarga::tocco(x, y, true).zona; };
    const auto mezzo = [&](const Rettangolo& r) { return zona(r.x + r.w / 2, r.y + r.h / 2); };
    CHECK(zona(pm::DF_X, pm::DF_Y) == ZonaMolnija::mirino);
    CHECK(RadioLarga::tocco(pm::DF_X + 30, pm::DF_Y, true).valore == doctest::Approx(90.0).epsilon(0.03));
    CHECK(zona(pm::TEMPO_X, pm::TEMPO_Y) == ZonaMolnija::tempo);
    CHECK(mezzo(pm::VETRO_LISTA) == ZonaMolnija::elenco);
    CHECK(mezzo(pm::CARTA) == ZonaMolnija::carta);
    CHECK(mezzo(pm::SCHERMO) == ZonaMolnija::schermo);
    CHECK(zona(pm::MANOPOLA_ESM_X, pm::MANOPOLA_ESM_Y[0]) == ZonaMolnija::manopola);
    CHECK(RadioLarga::tocco(pm::MANOPOLA_ESM_X + 5, pm::MANOPOLA_ESM_Y[1], true).quale == 1);
    CHECK(zona(pm::CONTAMETRI_X, pm::CONTAMETRI_Y) == ZonaMolnija::contametri);
    CHECK(zona(pm::MANOPOLA_X, pm::MANOPOLA_Y) == ZonaMolnija::ritardo);
    for (int k = 0; k < pm::TIPI; ++k) {
        const Rettangolo r = pm::tipo(k);
        const auto q = RadioLarga::tocco(r.x + 4, r.y + 5, true);
        CHECK(q.zona == ZonaMolnija::selettore);
        CHECK(q.quale == k);
    }
    for (int k = 0; k < pm::TASTI; ++k) CHECK(mezzo(pm::tasto(k)) == ZonaMolnija::nessuna);   // i tasti hanno le loro aree
}
