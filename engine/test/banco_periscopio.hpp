#pragma once
// La scena e i gesti delle prove del Periscopio a 960x540, per il 688 e per l'Alfa (prove_periscopio_largo, prove_periscopio_alfa)
#include <doctest.h>

#include "banco_largo.hpp"
#include "grafica/oculare.hpp"
#include "nucleo/periscopi.hpp"
#include "periscopio_alfa_posti.hpp"
#include "periscopio_largo.hpp"

namespace {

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
        : Banco(classe, regola, larga, 5, scena_periscopio(classe)), classe_(classe) {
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
        q.posto = (classe_ == "alfa" ? posti_signal::POSTI : posti_periscopio::DEL_688).posto(q.modo == ModoOculare::tv);
        return oculare::pixel_per_radiante(q);
    }
    void mira(double ril) { v.rilevamento = normalizza_360(ril); Comandi c; c.mouse = {-1, -1}; manda(c); }
    std::string classe_;
    double ril_di(int id) { return rilevamento(m.giocatore()->pos, m.unita().at(id).pos); }
};

[[maybe_unused]] double scarto(double a, double b) { return std::fabs(normalizza_180(a - b)); }

}  // namespace
