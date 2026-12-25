#include <doctest.h>

#include "banco_largo.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/radio.hpp"
#include "radio_larga.hpp"
#include "radio_larga_posti.hpp"

// La stazione Radio a 960x540: la telescrivente, l'ESM, le antenne, le regole d'ingaggio, il trasmettitore e le boe SLOT
// (app/radio_larga, app/interfaccia_radio_larga; roadmap 40)

namespace {

namespace pr = posti_radio;
const bool CON_RADIO = CON_DATI && fs::exists(std::string(M688_DATI) + "/consolle/radio_688_giorno.con") && fs::exists(std::string(M688_DATI) + "/emettitori.toml");

// Il 688 a quota periscopica e 4 nodi, due mercantili coi radar accesi; ordini, regole d'ingaggio, tre messaggi (uno falso) e
// due boe SLOT
std::string scena_radio(const std::string& classe) {
    const auto f = fs::temp_directory_path() / ("m688_prova_radio_larga_" + classe + ".lua");
    const std::string nave = " categoria = 'superficie', rotta = 90, velocita_kn = 8, modello = { massima_kn = 30, virata_gradi_s = 1, accel_kn_s = 0.5, integrita = 100 } },\n";
    std::ofstream(f) << "return { id = 'PROVA', teatro = 'faroe', lato = 'usa', paesaggio_sonoro = false, script = { A = function(u, p) m688.antenna(u, p[1]) m688.salva_modello(u) end }, gestori_giocatore = { antenna = 'A' }, varianti = { { probabilita = 1, unita = {\n"
                     << "{ id = 0, classe = '" << classe << "', categoria = 'sottomarino', flag = 9, giocatore = true, posizione = { x = 0, y = 0 }, quota_m = 6, rotta = 0, velocita_kn = 4,"
                     << " modello = { massima_kn = 32, virata_gradi_s = 1, accel_kn_s = 0.5, quota_m_s = 1, quota_max_m = 450, integrita = 200 } },\n"
                     << "{ id = 4, classe = 'mercantile', flag = 0, posizione = { x = 0, y = 12000 }," << nave
                     << "{ id = 5, classe = 'mercantile', flag = 0, posizione = { x = 9000, y = 0 }," << nave
                     << "}, timer = {} } },\n"
                     << "radio = { ordini = { da = 'COMSUBLANT', a = 'USS PROVA', oggetto = 'ORDINI DI PROVA' }, parametri = { ciclo_s = 600, fondo_ogni_s = 100000 },\n"
                     << "  stato_iniziale = { roe = { navi = 'trattenuto', mercantili = 'libero' } }, slot = { boe = 2 },\n"
                     << "  { id = 'UNO', dopo_s = 5, precedenza = 'flash', da = 'CTF 69', oggetto = 'KRIVAK', autentico = true, testo = { it = 'NAVI LIBERE.', en = 'SHIPS FREE.' }, roe = { navi = 'libero' } },\n"
                     << "  { id = 'DUE', dopo_s = 10, precedenza = 'priority', da = 'CTF 69', oggetto = 'INGANNO', autentico = false, testo = { it = 'MERCANTILI TRATTENUTI.', en = 'HOLD MERCHANTS.' }, roe = { mercantili = 'trattenuto' } },\n"
                     << "  { id = 'TRE', dopo_s = 15, precedenza = 'routine', da = 'NAVOCEANCOM', oggetto = 'METEO', testo = { it = 'MARE CALMO.', en = 'CALM SEA.' } },\n"
                     << "} }\n";
    return f.string();
}

struct SalaProva : Banco {
    DanniSottomarini ds;
    explicit SalaProva(const std::string& classe = "los_angeles", RegolaDanni regola = RegolaDanni::simulazione, bool larga = true)
        : Banco(classe, regola, larga, 2, scena_radio(classe)), ds(classi, M688_DATI, 1) {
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
    void antenna_su() {
        Comandi c;
        c.azioni = {Azione::antenna};
        manda(c);
        passa(1.0);
    }
    std::vector<std::uint8_t> quadro(Rettangolo r) {   // i pixel di un pezzo della postazione, disegnata adesso
        disegna();
        std::vector<std::uint8_t> x;
        for (int y = r.y; y < r.y + r.h; ++y) x.insert(x.end(), t.riga(y) + r.x, t.riga(y) + r.x + r.w);
        return x;
    }
    bool offre(const std::string& comando) { disegna(); return comandi().contains(comando); }
};

std::pair<int, int> mezzo(const Rettangolo& r) { return {r.x + r.w / 2, r.y + r.h / 2}; }
const Ordine* solo(const std::vector<Ordine>& v, TipoOrdine t) {   // l'unico ordine di quel tipo
    const Ordine* r = nullptr;
    for (const auto& o : v) if (o.tipo == t) { if (r) return nullptr; r = &o; }
    return r;
}
std::size_t acceso(const std::vector<std::uint8_t>& a, const std::vector<std::uint8_t>& b) {   // quanti pixel cambiano
    std::size_t n = 0;
    for (std::size_t k = 0; k < std::min(a.size(), b.size()); ++k) n += a[k] != b[k];
    return n;
}

}  // namespace

TEST_CASE("radio larga: le due consolle hanno tutti i pezzi, nei loro colori" * doctest::skip(!CON_RADIO)) {
    for (const std::string luce : {"giorno", "notte"}) {
        const ConsolleLarga k = ConsolleLarga::carica(std::string(M688_DATI) + "/consolle/radio_688_" + luce + ".con");
        CAPTURE(luce);
        CHECK(k.larghezza() == pr::LARGO);
        CHECK(k.altezza() == pr::ALTO);
        std::vector<std::string> nomi{"sfondo", "testina", "minaccia", "boa", "satellite", "onda", "copertura", "guardia1", "guardia2"};
        const auto serie = [&](const std::string& p, int n, const std::string& s = "") { for (int i = 0; i < n; ++i) nomi.push_back(p + std::to_string(i) + s); };
        serie("spia", pr::SPIE), serie("banda", pr::BANDE), serie("filo", pr::LUCI_FILO), serie("telex", pr::LUCI_TELEX), serie("tipo", pr::TIPI), serie("selettore", pr::TIPI), serie("leva", 2), serie("vuota", pr::BOE);
        for (int c = 0; c < pr::CATEGORIE; ++c) serie("roe" + std::to_string(c), pr::STATI);
        for (int c = 0; c < 3; ++c) serie("manopola" + std::to_string(c) + "_", pr::GIRI_MANOPOLA);
        for (const char* s : {"_acceso", "_ambra", "_premuto"}) serie("tasto", pr::TASTI, s);
        for (const auto& n : nomi) {
            CAPTURE(n);
            const auto* q = k.pezzo(n);
            REQUIRE(q);
            CHECK(std::all_of(q->indici.begin(), q->indici.end(), [](std::uint8_t i) { return i == 0 || i >= pr::I_CONSOLLE; }));
        }
    }
}

TEST_CASE("radio larga: la tela 960x540 solo alla Radio del 688 nell'Enhanced" * doctest::skip(!CON_RADIO)) {
    CHECK(SalaProva().ui.stazione_larga());
    CHECK_FALSE(SalaProva("alfa").ui.stazione_larga());                                             // l'Alfa ha la sua radiorubka
    CHECK_FALSE(SalaProva("los_angeles", RegolaDanni::classica).ui.stazione_larga());
    CHECK_FALSE(SalaProva("los_angeles", RegolaDanni::simulazione, false).ui.stazione_larga());     // --consolle no
}

TEST_CASE("radio larga: trasmettere non cambia con le funzioni che dicono come" * doctest::skip(!CON_RADIO)) {
    // SalaRadio::via dice prima quello che trasmetti fa poi: la banda e la durata
    for (const LatoRadio lato : {LatoRadio::usa, LatoRadio::urss})
        for (const double lat : {40.0, 71.9, 72.1, -80.0})
            for (int k = 0; k < 6; ++k) {
                SalaRadio r(lato, 3);
                StatoAntenne s;
                s.quota_m = 6.0, s.albero = true, s.latitudine = lat;
                r.avanza(1.0, 1.0, s);
                const auto tipo = static_cast<TipoTrasmissione>(k);
                const auto via = r.via(tipo, lat);
                const auto e = r.trasmetti(tipo, 1.0, s, {});
                CAPTURE(lat);
                CAPTURE(k);
                REQUIRE(e.fatta);
                CHECK(e.banda == via.banda);
                CHECK(e.durata_s == doctest::Approx(via.durata_s));
            }
}

TEST_CASE("radio larga: le leve muovono l'antenna e il filo, e le lampade lo dicono" * doctest::skip(!CON_RADIO)) {
    SalaProva b;
    const SalaRadio& r = *b.m.radio();
    CHECK((b.m.giocatore()->flag54 & 4) == 0);
    CHECK(b.offre("pulsante_1"));
    CHECK(b.offre("pulsante_2"));
    b.antenna_su();
    CHECK((b.m.giocatore()->flag54 & 4) != 0);
    const auto giu = b.quadro(pr::QUADRO_ANTENNE);
    const auto o = b.preme(2);
    REQUIRE(solo(o, TipoOrdine::radio_filo));
    CHECK(solo(o, TipoOrdine::radio_filo)->n == 1);
    CHECK(r.filo_in_filata());
    b.passa(60.0);
    CHECK(r.filo_fuori(b.m.tempo()) == doctest::Approx(0.5).epsilon(0.05));   // due minuti a filarlo
    const auto meta = b.quadro(pr::QUADRO_ANTENNE);
    CHECK(acceso(giu, meta) > 80);
    b.passa(65.0);
    CHECK(r.filo());
    CHECK(r.filo_fuori(b.m.tempo()) == 1.0);
    CHECK(acceso(meta, b.quadro(pr::QUADRO_ANTENNE)) > 80);
}

TEST_CASE("radio larga: la telescrivente porta i messaggi, il clic e la rotella li scelgono" * doctest::skip(!CON_RADIO)) {
    SalaProva b;
    b.antenna_su();
    const SalaRadio& r = *b.m.radio();
    const auto vuota = b.quadro(pr::TESTO_CARTA);
    b.passa(420.0);
    REQUIRE(r.ricevuti().size() >= 4);
    CHECK(acceso(vuota, b.quadro(pr::TESTO_CARTA)) > 500);
    CHECK(b.offre("radio_msg_0"));
    // INVIO verifica solo cio' che ha un gruppo, e il falso si scopre: la regola che ha portato diventa dubbia
    int falso = -1;
    const int n = static_cast<int>(r.ricevuti().size());
    for (int k = 0; k < n; ++k) if (r.ricevuti()[static_cast<std::size_t>(n - 1 - k)].messaggio.id == "DUE") falso = k;
    REQUIRE(falso >= 0);
    CHECK_FALSE(r.roe_ricevute().dubbio(CategoriaRoe::mercantili));
    b.di("radio_msg_" + std::to_string(falso));
    const auto prima = b.quadro(pr::CARTA);
    const auto o = b.di("radio_verifica");
    REQUIRE(solo(o, TipoOrdine::radio_verifica));
    CHECK(solo(o, TipoOrdine::radio_verifica)->n == r.ricevuti()[static_cast<std::size_t>(n - 1 - falso)].messaggio.serie);
    CHECK(r.roe_ricevute().dubbio(CategoriaRoe::mercantili));
    CHECK(acceso(prima, b.quadro(pr::CARTA)) > 60);                                                  // il timbro
    // la carta si scorre con la rotella; scegliere un messaggio la riporta su di lui
    const auto [x, y] = mezzo(pr::CARTA);
    const auto ferma = b.quadro(pr::CARTA);
    b.rotella(x, y, 2);
    CHECK(acceso(ferma, b.quadro(pr::CARTA)) > 300);
    b.di("radio_msg_" + std::to_string(falso == 0 ? 1 : 0));
    b.di("radio_msg_" + std::to_string(falso));
    CHECK(acceso(ferma, b.quadro(pr::CARTA)) == 0);
    // la regola delle navi viene dal FLASH: un clic sulla sua riga lo apre
    b.di("radio_roe_1");
    b.disegna();
    CHECK(b.comandi().contains("radio_roe_1"));
}

TEST_CASE("radio larga: un messaggio che arriva non sposta quello che si legge" * doctest::skip(!CON_RADIO)) {
    SalaProva b;
    b.antenna_su();
    const SalaRadio& r = *b.m.radio();
    while (r.ricevuti().size() < 3 && b.m.tempo() < 600.0) b.passa(1.0);
    REQUIRE(r.ricevuti().size() == 3);
    b.manda({});
    b.di("radio_msg_1");                                                                          // il secondo dal piu' recente
    const int serie = r.ricevuti()[1].messaggio.serie;
    const auto o = [&] { for (const auto& q : b.di("radio_verifica")) if (q.tipo == TipoOrdine::radio_verifica) return q.n; return -1; };
    CHECK(o() == serie);
    while (r.ricevuti().size() < 4 && b.m.tempo() < 900.0) b.passa(1.0);
    REQUIRE(r.ricevuti().size() == 4);
    b.manda({});
    CHECK(o() == serie);
}

TEST_CASE("radio larga: l'ESM sente i radar solo con un albero fuori; bande, picchi e rilevamenti li scelgono" * doctest::skip(!CON_RADIO)) {
    SalaProva b;
    b.passa(20.0);
    CHECK(b.m.intercettazioni().empty());
    const auto muto = b.quadro(pr::SCHERMO_ESM);
    b.antenna_su();
    b.passa(60.0);
    REQUIRE(b.m.intercettazioni().size() >= 2);
    CHECK(acceso(muto, b.quadro(pr::SCHERMO_ESM)) > 400);
    CHECK(b.offre("radio_eco_0"));
    CHECK(b.offre("radio_eco_1"));
    // il filtro di una banda vuota lascia il registro vuoto; di nuovo, si toglie
    std::set<int> bande;
    for (const auto& i : b.m.intercettazioni()) bande.insert(i.banda[0] - 'B');
    int vuota = 0;
    while (bande.contains(vuota)) ++vuota;
    b.di("radio_banda_" + std::to_string(vuota));
    CHECK_FALSE(b.offre("radio_eco_0"));
    b.di("radio_banda_" + std::to_string(vuota));
    CHECK(b.offre("radio_eco_0"));
    // il tubo tondo: un clic verso la nave a est sceglie lei, e PUNTA gira il periscopio di la'
    b.tocca(pr::DF_X + 25, pr::DF_Y);
    REQUIRE(b.offre("radio_punta") == (b.m.con_periscopi() && b.m.posto_periscopi() != nullptr));
    // la scala dei tempi
    const auto dodici = b.quadro({pr::SCHERMO_ESM.x, pr::SCHERMO_ESM.y + pr::TEMPO_Y - 28, pr::SCHERMO_ESM.w, 42});
    b.rotella(pr::SCHERMO_ESM.x + 60, pr::SCHERMO_ESM.y + pr::TEMPO_Y, -2);
    CHECK(acceso(dodici, b.quadro({pr::SCHERMO_ESM.x, pr::SCHERMO_ESM.y + pr::TEMPO_Y - 28, pr::SCHERMO_ESM.w, 42})) > 40);
}

TEST_CASE("radio larga: il pulsante sta sotto la guardia, il selettore dice che cosa parte" * doctest::skip(!CON_RADIO)) {
    SalaProva b;
    b.antenna_su();
    b.di("radio_tipo_2");
    CHECK_FALSE(solo(b.di("radio_guardia"), TipoOrdine::radio_trasmetti));                          // il primo clic apre
    const auto o = b.di("radio_guardia");                                                            // il secondo preme
    REQUIRE(solo(o, TipoOrdine::radio_trasmetti));
    CHECK(solo(o, TipoOrdine::radio_trasmetti)->n == static_cast<int>(TipoTrasmissione::situazione));
    CHECK_FALSE(solo(b.di("radio_guardia"), TipoOrdine::radio_trasmetti));                          // premuto: aspetta che si richiuda
    for (int k = 0; k < 120; ++k) b.manda({});
    CHECK_FALSE(solo(b.di("radio_guardia"), TipoOrdine::radio_trasmetti));                          // richiusa: si riapre
    for (int k = 0; k < 120; ++k) b.manda({});                                                       // aperta e lasciata li': si richiude da sola
    CHECK_FALSE(solo(b.di("radio_guardia"), TipoOrdine::radio_trasmetti));
    CHECK(solo(b.preme(7), TipoOrdine::radio_trasmetti));                                            // il tasto 7 trasmette subito, come sempre
    // il selettore a rotella e a clic, sul numero e sul mozzo
    b.rotella(pr::SELETTORE_X, pr::SELETTORE_Y, 1);
    CHECK(solo(b.preme(7), TipoOrdine::radio_trasmetti)->n == static_cast<int>(TipoTrasmissione::conferma));
    const double g = radianti(pr::angolo_tipo(5));
    b.tocca(static_cast<int>(pr::SELETTORE_X + std::sin(g) * (pr::SELETTORE_R + 8)), static_cast<int>(pr::SELETTORE_Y - std::cos(g) * (pr::SELETTORE_R + 8)));
    CHECK(solo(b.preme(7), TipoOrdine::radio_trasmetti)->n == static_cast<int>(TipoTrasmissione::previsione));
    b.tocca(pr::SELETTORE_X + 5, pr::SELETTORE_Y);
    CHECK(solo(b.preme(7), TipoOrdine::radio_trasmetti)->n == static_cast<int>(TipoTrasmissione::contatto));
}

TEST_CASE("radio larga: le boe SLOT col loro ritardo" * doctest::skip(!CON_RADIO)) {
    SalaProva b;
    REQUIRE(b.m.boe_slot() == 2);
    b.rotella(pr::MANOPOLA_X, pr::MANOPOLA_Y, 1);
    b.tocca(pr::MANOPOLA_X + 6, pr::MANOPOLA_Y);
    const auto due = b.quadro(pr::PIASTRA_BASSA);
    const auto o = b.preme(9);
    REQUIRE(solo(o, TipoOrdine::radio_slot));
    CHECK(solo(o, TipoOrdine::radio_slot)->a == 1200.0);                                             // 10 minuti e due scatti da 5
    CHECK(b.m.boe_slot() == 1);
    CHECK(b.m.slot_in_attesa().has_value());
    CHECK(acceso(due, b.quadro(pr::PIASTRA_BASSA)) > 40);                                            // un tubo vuoto
}

TEST_CASE("radio larga: i cinque fogli si disegnano nelle due lingue, di giorno e di notte" * doctest::skip(!CON_RADIO)) {
    SalaProva b;
    b.antenna_su();
    b.preme(2);
    b.passa(200.0);
    b.preme(7);
    for (const bool en : {false, true}) {
        imposta_lingua(en ? Lingua::en : Lingua::it);
        std::set<std::vector<std::uint8_t>> visti;
        for (int k = 0; k < 5; ++k) {
            b.di("radio_pagina_" + std::to_string(k));
            visti.insert(b.quadro(pr::SCHERMO));
        }
        CHECK(visti.size() == 5);
    }
    imposta_lingua(Lingua::it);
    b.di("radio_pagina_4");
    const auto quinto = b.quadro(pr::SCHERMO);
    Comandi c;
    c.tab = 1;
    b.manda(c);                                                                                      // Tab: dal quinto al primo
    CHECK(acceso(quinto, b.quadro(pr::SCHERMO)) > 200);
    b.p.luce = 0.0;
    b.disegna();
    CHECK(b.comandi().contains("pulsante_7"));
}

TEST_CASE("radio larga: ogni zona sotto il mouse e' la sua" * doctest::skip(!CON_RADIO)) {
    using Z = RadioLarga::Zona;
    const auto zona = [](std::pair<int, int> q) { return RadioLarga::tocco(q.first, q.second).zona; };
    CHECK(zona({pr::SCHERMO_ESM.x + 80, pr::SCHERMO_ESM.y + 30}) == Z::panoramica);
    CHECK(zona({pr::SCHERMO_ESM.x + 80, pr::SCHERMO_ESM.y + 90}) == Z::tempo);
    CHECK(zona({pr::DF_X, pr::DF_Y}) == Z::mirino);
    CHECK(RadioLarga::tocco(pr::DF_X + 20, pr::DF_Y).valore == doctest::Approx(90.0).epsilon(0.03));
    CHECK(zona(mezzo(pr::VETRO_LISTA)) == Z::elenco);
    CHECK(zona(mezzo(pr::CARTA)) == Z::carta);
    CHECK(zona(mezzo(pr::SCHERMO)) == Z::schermo);
    CHECK(zona({pr::MANOPOLA_ESM_X[0], pr::MANOPOLA_ESM_Y}) == Z::manopola);
    CHECK(RadioLarga::tocco(pr::MANOPOLA_ESM_X[1] + 5, pr::MANOPOLA_ESM_Y).quale == 1);
    CHECK(zona({pr::CONTAMETRI_X, pr::CONTAMETRI_Y}) == Z::contametri);
    CHECK(zona({pr::MANOPOLA_X, pr::MANOPOLA_Y}) == Z::ritardo);
    for (int k = 0; k < pr::TIPI; ++k) {
        const double g = radianti(pr::angolo_tipo(k));
        const auto q = RadioLarga::tocco(static_cast<int>(std::floor(pr::SELETTORE_X + std::sin(g) * (pr::SELETTORE_R + 9))), static_cast<int>(std::floor(pr::SELETTORE_Y - std::cos(g) * (pr::SELETTORE_R + 9))));
        CHECK(q.zona == Z::selettore);
        CHECK(q.quale == k);
    }
    for (int k = 0; k < pr::TASTI; ++k) CHECK(zona(mezzo(pr::tasto(k))) == Z::nessuna);              // i tasti hanno le loro aree
}
