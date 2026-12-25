#pragma once
// Il banco di prova delle postazioni a 960x540 (roadmap 40): una partita vera col battello del giocatore e un Charlie II, la
// tela larga, clic e comandi. Si include dai file delle prove, uno per postazione (tutto sta in un namespace senza nome).
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "consolle_larga.hpp"
#include "grafica/font.hpp"
#include "grafica/palette.hpp"
#include "grafica/tela.hpp"
#include "interfaccia.hpp"
#include "missioni/danni_missione.hpp"
#include "missioni/missione.hpp"
#include "missioni/stazioni_missione.hpp"
#include "nucleo/classi.hpp"
#include "nucleo/comando.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "nucleo/ordini.hpp"
#include "piattaforma/finestra.hpp"
#include "sonar_enhanced.hpp"
#include "sonar_largo.hpp"
#include "sonar_largo_posti.hpp"

using namespace m688;
namespace fs = std::filesystem;

namespace {

constexpr double DT = 1.0 / 9.0;
const bool CON_DATI = fs::exists(std::string(M688_DATI) + "/acustica.toml") && fs::exists(std::string(M688_DATI) + "/consolle/sonar_688_moderno.con") &&
                      fs::exists(std::string(M688_DATI) + "/consolle/carta_688_giorno.con") && fs::exists(std::string(M688_DATI) + "/consolle/periscopio_688_giorno.con");

// il battello del giocatore a 150 m e 5 nodi, verso est; un Charlie II a 3 km a nord che va a est a 8 nodi
std::string scena(const std::string& classe) {
    const auto f = fs::temp_directory_path() / ("m688_prova_sonar_largo_" + classe + ".lua");
    const std::string modello = "modello = { massima_kn = 32, virata_gradi_s = 1, accel_kn_s = 0.5, quota_m_s = 1, quota_max_m = 450, integrita = 200 }";
    std::ofstream(f) << "return { id = 'PROVA', teatro = 'faroe', script = {}, varianti = { { probabilita = 1, unita = {\n"
                     << "{ id = 0, classe = '" << classe << "', categoria = 'sottomarino', flag = 9, giocatore = true,"
                     << "  posizione = { x = 0, y = 0 }, quota_m = 150, rotta = 90, velocita_kn = 5, " << modello << " },"
                     << "{ id = 2, classe = 'charlie2', categoria = 'sottomarino', flag = 25, posizione = { x = 0, y = 3000 },"
                     << "  quota_m = 150, rotta = 90, velocita_kn = 8, " << modello << " },"
                     << "\n}, timer = {} } } }\n";
    return f.string();
}

struct Banco {
    std::map<std::string, ClasseNave> classi = carica_classi(std::string(M688_DATI) + "/classi.toml");
    Missione m;
    StazioniMissione st;
    DanniMissione dm;
    PostoDiComando posto;
    RegistroOrdini ordini;
    std::vector<Messaggio> equipaggio;
    InterfacciaMissione ui;
    VistaPeriscopio v;
    Tela t{SonarLargo::LARGO, SonarLargo::ALTO};
    StatoPannello p;

    explicit Banco(const std::string& classe = "los_angeles", RegolaDanni regola = RegolaDanni::simulazione, bool larga = true, int stazione = 8, const std::string& missione = "")
        : m(missione.empty() ? scena(classe) : missione, 1, false), st(m, 1u), dm(classi, M688_DATI, 1, regola), ui(m, st, posto, ordini, equipaggio, classi, stazione) {
        m.usa_paesaggio(false);
        m.usa_variazioni_acustiche(false);
        const bool enhanced = regola == RegolaDanni::simulazione;
        ui.imposta_enhanced(enhanced);
        if (enhanced) ui.imposta_consolle(M688_DATI);
        if (enhanced && larga) ui.imposta_larga(M688_DATI);
        ui.imposta_comandi(M688_DATI, MappaTasti::predefinita(), false);
    }
    void avanza(double sec) {
        for (double k = 0; k < sec; k += DT) {
            m.avanza(DT);
            dm.avanza(m, DT);
            ui.dopo_passo();
        }
    }
    void disegna() {
        p.compressione = 4.0;
        ui.pannello(p);
        ui.disegna_larga(t, p);
    }
    void clic(int x, int y) {
        Comandi c;
        c.clic.emplace_back(x, y);
        c.mouse = {x, y};
        ui.comandi(c, v, DT);
    }
    void nome(const std::string& k) {
        Comandi c;
        c.nominati.push_back(k);
        ui.comandi(c, v, DT);
    }
    void cifra(int n) {
        Comandi c;
        c.cifre.push_back(n);
        ui.comandi(c, v, DT);
    }
    std::set<std::string> comandi() const {   // le aree dell'ultimo disegno
        std::set<std::string> r;
        for (const auto& a : ui.aree_vista()) r.insert(a.comando);
        return r;
    }
};

[[maybe_unused]] int diversi(const Tela& a, const Tela& b, Rettangolo r) {
    int n = 0;
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) n += a.at(x, y) != b.at(x, y);
    return n;
}

}  // namespace
