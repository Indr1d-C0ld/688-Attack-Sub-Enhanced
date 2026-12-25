// I dati veri per la schermata di prova a 960x540 (roadmap 40): gioca una missione col sonar dell'Enhanced e registra le
// ultime righe delle cascate. Il disegno (bozza_960.cpp) li rilegge, cosi' si rifinisce senza rigiocare.
// La cascata dei rilevamenti e' ricalcolata a 180 fasci da 2 gradi (la stazione di oggi ne usa 72 da 5): alla larghezza
// nuova i fasci larghi si vedrebbero a blocchi. Il LOFAR, il DEMON, i tracker e l'analisi sono quelli della stazione.
// Uso: bozza_960_dati <missione.lua> <secondi> <seme> <uscita.bin> [quota_m telegrafo quale_tracker]
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <fstream>
#include <string>

#include "missioni/danni_missione.hpp"
#include "missioni/missione.hpp"
#include "nucleo/ordini.hpp"
#include "nucleo/classi.hpp"
#include "nucleo/geometria.hpp"
#include "sonar_enhanced.hpp"

using namespace m688;

namespace {
constexpr int RIGHE = 260;
template <class T> void w(std::ofstream& o, const T& v) { o.write(reinterpret_cast<const char*>(&v), sizeof v); }
void ws(std::ofstream& o, const std::string& s) {
    w(o, static_cast<std::int32_t>(s.size()));
    o.write(s.data(), static_cast<std::streamsize>(s.size()));
}
void wv(std::ofstream& o, const std::vector<float>& v) {
    w(o, static_cast<std::int32_t>(v.size()));
    o.write(reinterpret_cast<const char*>(v.data()), static_cast<std::streamsize>(v.size() * sizeof(float)));
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 5) return 2;
    const double secondi = std::atof(argv[2]);
    auto classi = carica_classi(M688_DATI "/classi.toml");
    Missione m(argv[1], static_cast<std::uint64_t>(std::atoll(argv[3])), false);
    m.usa_traffico(true);
    DanniMissione dm(classi, M688_DATI, 1, RegolaDanni::simulazione);
    SonarEnhanced s;
    const double quota = argc > 5 ? std::atof(argv[5]) : 120.0, telegrafo = argc > 6 ? std::atof(argv[6]) : 0.2;
    const int quale = argc > 7 ? std::atoi(argv[7]) : 1;   // il LOFAR segue l'n-esimo tracker
    const int bersaglio = -1;
    m.avanza(1.0 / 9.0);
    m.applica({m.tempo(), TipoOrdine::telegrafo, telegrafo});
    m.applica({m.tempo(), TipoOrdine::quota, quota, 1.0});
    std::deque<RigaCascata> btr;
    std::deque<Spettro> lofar, demon;
    std::size_t viste = 0;
    double ultima = -1.0;
    Casuale grana{0x960u};
    std::deque<RigaCascata> misure;
    constexpr double DT = 1.0 / 9.0;
    for (double t = 0; t < secondi; t += DT) {
        m.avanza(DT);
        dm.avanza(m, DT);
        if (secondi - t > RIGHE * 2.0 + 60.0) continue;   // il sonar parte un minuto prima delle righe registrate
        s.aggiorna(m, bersaglio);
        if (s.lofar().empty() || m.tempo() - ultima < 1.95) continue;
        ultima = m.tempo();
        ++viste;
        if (viste == 20) for (int k = 0; k < quale; ++k) s.fascio_successivo();   // il fascio sul tracker, prima delle righe registrate
        if (secondi - t > RIGHE * 2.0 + 20.0) continue;
        const auto* g = m.giocatore();
        const auto sc = m.scena_acustica(g->id, s.sensore());
        misure.push_front(cascata(sc.sorgenti, sc.ricevitore, sc.ambiente, 180, 0.0, &grana, &sc.campi));
        while (misure.size() > 4) misure.pop_back();
        RigaCascata b = misure.front();
        for (std::size_t i = 0; i < b.db.size(); ++i) {   // integrazione su 4 righe, come la stazione
            float somma = 0;
            for (const auto& x : misure) somma += x.db[i];
            b.db[i] = somma / static_cast<float>(misure.size());
        }
        btr.push_front(b);
        lofar.push_front(s.lofar().front());
        demon.push_front(s.cascata_demon().righe().empty() ? Spettro{} : s.cascata_demon().righe().front());
        while (btr.size() > RIGHE) btr.pop_back(), lofar.pop_back(), demon.pop_back();
    }
    s.analizza(m);
    const auto* g = m.giocatore();
    std::printf("t %.0f s, %zu righe, sensore %s, rotta %.0f, %.1f nodi, quota %.0f m, fascio %.0f, contatti %zu\n", m.tempo(), viste, s.sensore().c_str(), g->rotta,
                g->velocita, g->quota, s.fascio(), g->contatti.size());
    for (const auto& [id, c] : g->contatti) std::printf("  contatto %d ril %.0f\n", id, c.rilevamento);
    for (const auto& tr : s.tracker())
        std::printf("  S%d ril %.0f %+.1f dB rateo %+.1f passo %s classe %s perso %d\n", tr.numero, tr.rilevamento, tr.livello_db, tr.rateo(), nome_passo(tr.passo), tr.classe.c_str(), tr.perso);
    for (const auto& x : s.cascata_demon().serie()) std::printf("  serie DEMON asse %.2f pala %.2f pale %d\n", x.asse_hz, x.pala_hz, x.pale);
    if (const auto l = s.lettura_demon()) std::printf("  DEMON asse %.2f pala %.2f pale %d\n", l->asse_hz, l->pala_hz, l->pale);
    for (std::size_t i = 0; i < std::min<std::size_t>(4, s.confronti().size()); ++i)
        std::printf("  confronto %s %.2f righe %zu vr %.1f\n", s.confronti()[i].id.c_str(), s.confronti()[i].confidenza, s.confronti()[i].concordi.size(), s.confronti()[i].velocita_radiale_kn);
    for (const auto& r : s.righe_proprie_nel_fascio()) std::printf("  propria %.1f %s\n", r.hz, r.macchina.c_str());

    std::ofstream o(argv[4], std::ios::binary);
    w(o, m.tempo()); w(o, g->rotta); w(o, g->velocita); w(o, g->quota); w(o, s.fascio());
    ws(o, s.sensore());
    w(o, static_cast<std::int32_t>(btr.size()));
    for (std::size_t r = 0; r < btr.size(); ++r) {
        w(o, btr[r].rilevamento0); w(o, btr[r].passo);
        wv(o, btr[r].db);
        std::vector<float> c(btr[r].cieco.size());
        for (std::size_t i = 0; i < c.size(); ++i) c[i] = btr[r].cieco[i] ? 1.0f : 0.0f;
        wv(o, c);
        w(o, lofar[r].f0_hz); w(o, lofar[r].df_hz); wv(o, lofar[r].snr_db);
        w(o, demon[r].f0_hz); w(o, demon[r].df_hz); wv(o, demon[r].snr_db);
    }
    w(o, static_cast<std::int32_t>(s.tracker().size()));
    for (const auto& tr : s.tracker()) {
        w(o, static_cast<std::int32_t>(tr.numero)); w(o, tr.rilevamento); w(o, tr.livello_db); w(o, tr.rateo());
        ws(o, nome_passo(tr.passo)); ws(o, tr.classe); w(o, static_cast<std::int32_t>(tr.perso));
        std::vector<float> st(tr.storia.begin(), tr.storia.end());
        wv(o, st);
    }
    const auto serie = s.cascata_demon().serie();
    const std::optional<LetturaDemon> l = serie.empty() ? s.lettura_demon() : std::optional<LetturaDemon>(serie.front());
    w(o, l ? l->asse_hz : 0.0); w(o, l ? l->pala_hz : 0.0); w(o, static_cast<std::int32_t>(l ? l->pale : 0));
    w(o, static_cast<std::int32_t>(s.confronti().size()));
    for (const auto& c : s.confronti()) {
        ws(o, c.id); w(o, c.confidenza); w(o, c.velocita_radiale_kn);
        std::vector<float> fr;
        for (const auto& [oss, lib] : c.concordi) fr.push_back(static_cast<float>(oss.hz));
        wv(o, fr);
    }
    std::vector<float> pr;
    for (const auto& r : s.righe_proprie_nel_fascio()) pr.push_back(static_cast<float>(r.hz));
    wv(o, pr);
    return 0;
}
