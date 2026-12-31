// La postazione Stato a 960x540 dentro la partita (roadmap 40): lo spaccato, i sistemi, i compartimenti e i rapporti
// (app/stato_largo) presi dal battello del giocatore (nucleo/battello, missioni/danni_sottomarini). I tasti sono quelli della
// stazione di sempre (interfaccia.cpp, pulsante_squadre); ogni comando e' un ordine, quindi entra nello storico, nel replay e
// nella ripresa.
//
// Sull'Alfa il pulto e' quello di «Ritm»: stessi fogli e stessi ordini, in piu' il sinottico dei sistemi, le finestre
// d'avaria e i canali del televisore.
//
// La quota a cui lo scafo cede davvero non si mostra: il comandante conosce quella di collaudo e i segni di deformazione.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string_view>

#include "interfaccia.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/battello.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "stato_alfa_posti.hpp"
#include "stato_largo.hpp"

namespace m688 {

namespace ps_ = posti_stato;
using LuceTasto = StatoDanniLargo::Luce;

namespace {

constexpr larga::Rampa fosf{ps_::I_FOSFORO, ps_::N_FOSFORO};
constexpr int SX = 6, DX = ps_::SCHERMO.w - 6;        // i margini dei fogli
constexpr int PAGINE_STATO = 5, RIGHE_FOGLIO = 8;
constexpr double T_M3 = 1.025;                        // tonnellate d'acqua di mare al metro cubo
constexpr double CONFERMA_S = 4.0;                    // il secondo colpo sul tasto dell'emersione
constexpr double PASSO_STORIA_S = 5.0;
constexpr double PRIMARIO_FREDDO = 270.0, PRIMARIO_CALDO = 300.0;   // °C, il piombo-bismuto a potenza zero e piena (STIMA)
constexpr std::size_t CAMPIONI_STORIA = 361;          // mezz'ora
constexpr int ROSSO = 12, GIALLO = 14, VERDE = 10, CIANO = 11;

template <typename... A>
std::string forma(const char* f, A... a) {
    char b[192];
    std::snprintf(b, sizeof b, f, a...);
    return b;
}
std::string alto(std::string s) {
    for (auto& ch : s) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return s;
}
int intero(double v) { return static_cast<int>(std::lround(v)); }
std::string ora_z(double s) {
    const int q = static_cast<int>(std::fmod(std::fmod(s, 86400.0) + 86400.0, 86400.0));
    return forma("%02d:%02d:%02dZ", q / 3600, q / 60 % 60, q % 60);
}
std::string col_segno(double v, int cifre) {
    const std::string s = forma("%+.*f", cifre, v);
    return std::strtod(s.c_str(), nullptr) == 0.0 ? s.substr(1) : s;
}
VoceSchermo voce(int x, std::string s, double forza = 0.80) { VoceSchermo v; v.x = x; v.testo = std::move(s); v.forza = forza; return v; }
VoceSchermo destra(int x, std::string s, double forza = 0.92) { auto v = voce(x, std::move(s), forza); v.destra = true; return v; }
VoceSchermo tinta(VoceSchermo v, int colore) { v.colore = colore; return v; }
RigaSchermo riga(std::vector<VoceSchermo> v, int alta = 10) { RigaSchermo r; r.voci = std::move(v); r.alta = alta; return r; }
RigaSchermo filo() { RigaSchermo r; r.filo = true; return r; }

double collaudo(bool alfa) { return alfa ? posti_ritm::COLLAUDO_M : ps_::COLLAUDO_M; }
double frazione(const CompartimentoBattello& c) { return c.volume > 0.0 && c.acqua >= 0.05 ? std::clamp(c.acqua / c.volume, 0.0, 1.0) : 0.0; }

}  // namespace

// I fogli dello schermo
struct PagineStato {
    const InterfacciaMissione& i;
    const Missione& m;
    const UnitaClassica& g;
    const BattelloDanni& b;
    const StatoDanniLargo& s;
    double ora_z_s;

    std::string nome(int c) const { return c >= 0 && c < static_cast<int>(s.squadre.porte.size()) ? s.squadre.porte[static_cast<std::size_t>(c)].nome : std::string("-"); }
    std::string sigla(int c) const { const auto n = nome(c); return n.substr(0, n.find(' ')); }
    std::string sistema(int q) const { return q >= 0 ? alto(tr(nome_sistema(static_cast<Sistema>(q)))) : std::string("-"); }
    void salta(std::vector<RigaSchermo>& v) const {   // la rotella scorre
        const int fondo = std::max(0, static_cast<int>(v.size()) - RIGHE_FOGLIO);
        v.erase(v.begin(), v.begin() + std::clamp(i.stato_vivo_.foglio, 0, fondo));
    }

    std::vector<RigaSchermo> rapporti() const {   // dall'ultimo
        std::vector<RigaSchermo> r;
        const Font& f = i.stato_largo_->caratteri().f57;
        const auto& v = i.st_.danni()->rapporti(g.id);
        if (v.empty()) return {riga({tinta(voce(SX, tr("NESSUN DANNO SEGNALATO")), VERDE)})};
        for (std::size_t n = 0; n < std::min<std::size_t>(v.size(), 60); ++n) {
            const auto& e = v[v.size() - 1 - n];
            const auto righe = StazioneRadio::a_capo(f, e.testo_tr.empty() ? e.testo : e.testo_tr, DX - 64);
            for (std::size_t q = 0; q < righe.size(); ++q) {
                std::vector<VoceSchermo> x;
                if (q == 0) x.push_back(voce(SX, ora_z(ora_z_s - (m.tempo() - e.tempo)), 0.5));
                x.push_back(n ? voce(64, righe[q], 0.78) : tinta(voce(64, righe[q]), GIALLO));
                r.push_back(riga(std::move(x)));
            }
        }
        salta(r);
        return r;
    }

    std::vector<RigaSchermo> squadre() const {
        std::vector<RigaSchermo> r;
        using C = SquadraBattello::Compito;
        for (const auto& q : b.squadre()) {
            const auto& c = b.compartimenti()[static_cast<std::size_t>(std::clamp(q.compartimento, 0, static_cast<int>(b.compartimenti().size()) - 1))];
            std::string che, come;
            int col = -1;
            if (q.compito == C::tamponare) che = trc("squadra", "TAMPONA UNA FALLA"), come = forma("%d%%", intero(100.0 * frazione(c))), col = GIALLO;
            else if (q.compito == C::spegnere) che = trc("squadra", "SPEGNE L'INCENDIO"), come = forma("%d%%", intero(100.0 * c.fuoco)), col = ROSSO;
            else if (q.compito == C::riparare) che = trf("RIPARA {}", sistema(q.sistema)), come = q.sistema >= 0 ? forma("%d%%", intero(100.0 * b.sistema(static_cast<Sistema>(q.sistema)).efficienza)) : "";
            else che = trc("squadra", "POMPA FUORI L'ACQUA"), come = forma("%.1f T/MIN", q.portata * 60.0 * T_M3), col = CIANO;
            r.push_back(riga({voce(SX, q.numero ? std::to_string(q.numero) + "X" : std::string("-"), 0.95), voce(24, sigla(q.compartimento), 0.6), tinta(voce(44, che), col), destra(DX, come)}));
        }
        if (r.empty()) r.push_back(riga({tinta(voce(SX, trc("squadra", "NESSUN LAVORO: TUTTE PRONTE")), VERDE)}));
        r.push_back(filo());
        r.push_back(riga({voce(SX, trc("squadra", "SQUADRE IN GRADO DI LAVORARE"), 0.6), destra(DX, std::to_string(s.squadre.squadre))}));
        r.push_back(riga({voce(SX, trc("squadra", "LIBERE"), 0.6), destra(DX, std::to_string(s.squadre.libere))}));
        if (b.caduti()) r.push_back(riga({voce(SX, trc("squadra", "CADUTI"), 0.6), tinta(destra(DX, std::to_string(b.caduti())), ROSSO)}));
        salta(r);
        return r;
    }

    std::vector<RigaSchermo> scafo() const {
        std::vector<RigaSchermo> r;
        r.push_back(riga({destra(150, trc("scafo", "ACQUA"), 0.5), destra(218, trc("scafo", "AL MINUTO"), 0.5), destra(DX, trc("scafo", "FALLE"), 0.5)}));
        for (std::size_t k = 0; k < b.compartimenti().size(); ++k) {
            const auto& c = b.compartimenti()[k];
            const long falle = std::count_if(b.falle().begin(), b.falle().end(), [&](const auto& f) { return f.compartimento == static_cast<int>(k) && f.area > 0.0; });
            const double t = c.acqua * T_M3, al_minuto = i.acqua_al_minuto(k);
            r.push_back(riga({voce(SX, nome(static_cast<int>(k)), 0.7), tinta(destra(150, forma("%.1f T", t)), t > 0.5 ? CIANO : -1),
                              tinta(destra(218, col_segno(al_minuto, 1) + " T"), al_minuto > 0.05 ? ROSSO : al_minuto < -0.05 ? VERDE : -1), tinta(destra(DX, std::to_string(falle)), falle ? ROSSO : -1)}));
        }
        r.push_back(filo());
        const auto due = [&](const char* n, std::string v, int col = -1) { r.push_back(riga({voce(SX, n, 0.6), tinta(destra(DX, std::move(v)), col)})); };
        const long cedute = std::count_if(b.paratie().begin(), b.paratie().end(), [](const auto& p) { return p.ceduta; });
        const long rotte = std::count_if(b.casse().begin(), b.casse().end(), [](const auto& c) { return c.squarciata; });
        due(trc("scafo", "PARATIE"), cedute ? trf("{} CEDUTE", cedute) : std::string(trc("scafo", "TENGONO")), cedute ? ROSSO : VERDE);
        due(trc("scafo", "CASSE DI ZAVORRA"), rotte ? trf("{} SQUARCIATE", rotte) : std::string(trc("scafo", "INTEGRE")), rotte ? ROSSO : VERDE);
        const double d = b.danno_scafo();
        due(trc("scafo", "SCAFO RESISTENTE"), d < 0.01 ? trc("scafo", "INTEGRO") : d < 0.25 ? trc("scafo", "DEFORMATO") : trc("scafo", "GRAVEMENTE DEFORMATO"), d < 0.01 ? VERDE : d < 0.25 ? GIALLO : ROSSO);
        due(trc("scafo", "QUOTA DI COLLAUDO"), forma("%.0f M", collaudo(i.alfa())), s.quota_m > collaudo(i.alfa()) ? ROSSO : -1);
        salta(r);
        return r;
    }

    std::vector<RigaSchermo> impianti() const {
        const LimitiBattello l = b.limiti();
        std::vector<RigaSchermo> r;
        const int meta = DX / 2 + 3;
        std::vector<VoceSchermo> prima;
        const auto uno = [&](const char* n, std::string v, int col) {   // due per riga
            const int x = prima.empty() ? SX : meta + 6, fine = prima.empty() ? meta - 6 : DX;
            const bool chiude = !prima.empty();
            prima.push_back(voce(x, n, 0.6)), prima.push_back(tinta(destra(fine, std::move(v)), col));
            if (chiude) r.push_back(riga(std::move(prima))), prima.clear();
        };
        const auto va = [&](const char* n, bool si) { uno(n, si ? trc("impianto", "PRONTO") : trc("impianto", "FUORI USO"), si ? VERDE : ROSSO); };
        const auto quanto = [](double v) { return v < 0.5 ? ROSSO : v < 0.995 ? GIALLO : VERDE; };
        uno(trc("impianto", "REATTORE"), l.scram ? trc("impianto", "FERMO") : trc("impianto", "CRITICO"), l.scram ? ROSSO : VERDE);
        uno(trc("impianto", "CORRENTE"), l.energia ? (l.scram ? trc("impianto", "BATTERIA") : trc("impianto", "TURBINE")) : trc("impianto", "MANCA"), l.energia ? (l.scram ? GIALLO : VERDE) : ROSSO);
        uno(trc("impianto", "VELOCITÀ"), forma("%d%%", intero(l.velocita * 100.0)), quanto(l.velocita));
        uno(trc("impianto", "BATTERIA"), forma("%d%%", intero(b.batteria() * 100.0)), quanto(b.batteria()));
        va(trc("impianto", "TIMONE"), l.timone), va(trc("impianto", "PIANI"), l.idroplani);
        va(trc("impianto", "PERISCOPIO"), l.periscopio), va(trc("impianto", "ANTENNA"), l.antenna);
        va(trc("impianto", "SONAR"), l.sonar), va(trc("impianto", "SCHIERA"), l.schiera);
        va(trc("impianto", "INERZIALE"), l.inerziale);
        uno(trc("impianto", "ARIA HP"), forma("%d%%", intero(s.aria * 100.0)), quanto(s.aria));
        r.push_back(filo());
        r.push_back(riga({voce(SX, trc("impianto", "CASSE DI ZAVORRA"), 0.6), destra(DX, b.esaurimento() ? trc("impianto", "SOFFIANO") : b.sfogo() ? trc("impianto", "SFOGHI APERTI") : trc("impianto", "CHIUSE"))}));
        return r;
    }

    // L'acqua, il fuoco piu' forte e l'aria che resta: l'ultima mezz'ora, o quella che c'e'
    std::vector<RigaSchermo> storico() const {
        constexpr int H = 62, X0 = 32, X1 = DX - 26;
        const auto& v = i.storia_danni_;
        if (v.size() < 2) return {riga({voce(SX, trc("stato", "IL GRAFICO SI RIEMPIE COL TEMPO"), 0.62)})};
        const double adesso = v.back().tempo, lungo = std::clamp(adesso - v.front().tempo, 300.0, 1800.0);
        double massima = 10.0;
        for (const auto& q : v) massima = std::max(massima, q.acqua_t);
        massima = std::ceil(massima / 10.0) * 10.0;
        GraficoSchermo k;
        const auto x_di = [&](double t) { return X1 - (adesso - t) / lungo * (X1 - X0); };
        const auto y_di = [&](double u) { return 3.0 + (1.0 - std::clamp(u, 0.0, 1.0)) * (H - 4); };
        for (int q = 0; q <= 4; ++q) for (int x = X0; x <= X1; x += 4) k.punti.push_back({x, intero(y_di(q / 4.0)), 1, fosf(0.25)});
        k.linee.push_back({X0 * 1.0, 2.0, X0 * 1.0, H - 1.0, fosf(0.45)}), k.linee.push_back({X0 * 1.0, H - 1.0, X1 * 1.0, H - 1.0, fosf(0.45)});
        for (std::size_t q = 1; q < v.size(); ++q) {
            const auto &a = v[q - 1], &c = v[q];
            const auto linea = [&](double da, double al, int col) { k.linee.push_back({x_di(a.tempo), y_di(da), x_di(c.tempo), y_di(al), static_cast<std::uint8_t>(col)}); };
            linea(a.aria, c.aria, VERDE), linea(a.fuoco, c.fuoco, ROSSO), linea(a.acqua_t / massima, c.acqua_t / massima, CIANO);
        }
        k.scritte.push_back({4, 0, forma("%.0fT", massima), 0.6}), k.scritte.push_back({4, H - 7, "0", 0.6});
        k.scritte.push_back({X1 + 4, 0, "100", 0.6}), k.scritte.push_back({X1 + 4, H - 7, "0%", 0.6});
        RigaSchermo g_;
        g_.alta = H + 3;
        g_.grafico = std::move(k);
        std::vector<RigaSchermo> r;
        r.push_back(std::move(g_));
        r.push_back(riga({tinta(voce(SX, trc("stato", "ACQUA")), CIANO), tinta(voce(58, trc("stato", "FUOCO")), ROSSO), tinta(voce(110, trc("stato", "ARIA HP")), VERDE), destra(DX, trf("ULTIMI {} MINUTI", intero(lungo / 60.0)), 0.6)}));
        return r;
    }
};

void InterfacciaMissione::annota_danni() {
    if (!stato_largo_ || !st_.danni() || !m_.giocatore()) return;
    const double t = m_.tempo();
    if (!storia_danni_.empty() && t < storia_danni_.back().tempo) storia_danni_.clear();   // una ripresa da prima
    if (!storia_danni_.empty() && t - storia_danni_.back().tempo < PASSO_STORIA_S - 1e-6) return;
    const SottomarinoColpito* sc = st_.danni()->sottomarino(m_.giocatore()->id);
    if (!sc || !sc->danni) return;
    CampioneDanni c;
    c.tempo = t;
    c.acqua_t = sc->danni->acqua_imbarcata_m3() * T_M3;
    c.aria = sc->danni->aria_piena_Nm3() > 0.0 ? sc->danni->aria_bombole_Nm3() / sc->danni->aria_piena_Nm3() : 1.0;
    for (std::size_t k = 0; k < sc->danni->compartimenti().size(); ++k) {
        const auto& q = sc->danni->compartimenti()[k];
        c.fuoco = std::max(c.fuoco, q.fuoco);
        if (k < c.acqua_m3.size()) c.acqua_m3[k] = q.acqua;
    }
    storia_danni_.push_back(c);
    while (storia_danni_.size() > CAMPIONI_STORIA) storia_danni_.pop_front();
}

double InterfacciaMissione::acqua_al_minuto(std::size_t compartimento) const {   // tonnellate, sull'ultimo mezzo minuto
    if (storia_danni_.size() < 2 || compartimento >= storia_danni_.back().acqua_m3.size()) return 0.0;
    const auto& b = storia_danni_.back();
    const auto& a = storia_danni_[storia_danni_.size() - 1 - std::min<std::size_t>(storia_danni_.size() - 1, 6)];
    return b.tempo > a.tempo ? (b.acqua_m3[compartimento] - a.acqua_m3[compartimento]) * T_M3 / (b.tempo - a.tempo) * 60.0 : 0.0;
}

void InterfacciaMissione::disegna_stato_largo(Tela& t, const StatoPannello& p) const {
    const auto* g = m_.giocatore();
    const BattelloDanni& b = *st_.danni()->sottomarino(g->id)->danni;
    const DinamicaSottomarino* d = m_.con_dinamica() ? m_.dinamica(g->id) : nullptr;
    const double ora = tempo_disegno_ >= 0.0 ? tempo_disegno_ : m_.tempo();
    const LimitiBattello l = b.limiti();
    const int scelto = compartimento_danni();
    const bool su_alfa = alfa();
    StatoDanniLargo s;
    s.ora_utc_s = p.tempo_s;
    s.compressione = in_pausa() ? 0.0 : p.compressione;
    s.tempo_s = ora;
    s.notte = !su_alfa && tema_consolle(BattelloTema::usa688, p.luce).luce == LuceSala::rossa;
    s.quota_m = d ? quota_a_schermo(m_, *g) : g->quota;
    s.assetto = d ? d->assetto_deg() : 0.0;
    s.nodi = d ? d->velocita_kn() : g->velocita;
    s.acqua_t = b.acqua_imbarcata_m3() * T_M3;
    s.disegno = spaccato_.get();
    s.danni = stato_spaccato();
    s.automatico = dettaglio_danni_ < 0;
    s.squadre = dati_squadre(b, scelto, sistema_scelto_, su_alfa);
    s.aria = b.aria_piena_Nm3() > 0.0 ? b.aria_bombole_Nm3() / b.aria_piena_Nm3() : 1.0;
    s.batteria = b.batteria();
    bool fuoco = false;
    for (std::size_t k = 0; k < b.compartimenti().size(); ++k) {
        const auto& c = b.compartimenti()[k];
        fuoco = fuoco || c.fuoco > 0.02 || c.fumo > 0.3;
        if (k < s.squadre.porte.size()) s.squadre.porte[k].acqua = frazione(c);   // il velo d'acqua che le pompe lasciano non conta
        if (k < s.fumo.size()) s.fumo[k] = c.fumo;
    }
    for (const auto& q : b.squadre())
        if (q.compartimento >= 0 && q.compartimento < static_cast<int>(s.al_lavoro.size()))
            for (int n = 0; n < q.numero; ++n)
                s.al_lavoro[static_cast<std::size_t>(q.compartimento)].push_back(q.compito == SquadraBattello::Compito::riparare ? StatoDanniLargo::ripara
                                                                                : q.compito == SquadraBattello::Compito::pompare ? StatoDanniLargo::pompa : StatoDanniLargo::tampona);
    s.spie = {s.acqua_t > 0.5, fuoco, l.scram};
    for (std::size_t k = 0; k < s.impianti.size(); ++k) s.impianti[k] = b.sistema(static_cast<Sistema>(k)).efficienza;
    s.potenza = l.scram ? 0.0 : std::clamp(p.manovra ? std::fabs(p.manovra->giri) : 0.0, 0.0, 1.0);   // la potenza segue i giri (STIMA)
    s.temperatura = PRIMARIO_FREDDO + (PRIMARIO_CALDO - PRIMARIO_FREDDO) * s.potenza;
    for (const auto& c : b.compartimenti()) {
        s.avarie[StatoDanniLargo::calore] |= c.fuoco > 0.02;         // un locale che brucia passa i 60 gradi
        s.avarie[StatoDanniLargo::fumo_nei_locali] |= c.fumo > 0.3;
        s.avarie[StatoDanniLargo::ossigeno] |= c.ossigeno < 0.17;
    }
    s.avarie[StatoDanniLargo::aria_bassa] = s.aria < 0.25;
    s.avarie[StatoDanniLargo::batteria_bassa] = s.batteria < 0.25;
    s.avarie[StatoDanniLargo::scafo] = b.danno_scafo() >= 0.01 || std::any_of(b.paratie().begin(), b.paratie().end(), [](const auto& q) { return q.ceduta; });

    // ---- i cappucci
    const auto luce = [](bool si) { return si ? LuceTasto::acceso : LuceTasto::spento; };
    const auto corto = [&](const char* k0) {   // Ctrl+G si scrive ^G
        std::string k = tasto_vero(k0);
        if (k.rfind("CTRL+", 0) == 0) k = "^" + k.substr(5);
        return k.size() > 6 ? std::string() : k;
    };
    const PagineStato pagine{*this, m_, *g, b, s, p.tempo_s};
    using S = PortaOtsek::Stato;
    const PortaOtsek* porta = scelto >= 0 && scelto < static_cast<int>(s.squadre.porte.size()) ? &s.squadre.porte[static_cast<std::size_t>(scelto)] : nullptr;
    const bool isolabile = porta && (porta->stato != S::aperto || b.isolabile(scelto)) && porta->stato != S::comando;
    const std::string locale = porta ? pagine.sigla(scelto) : "-";
    const double imbarca = b.assetto_obiettivo_m3() - b.acqua_assetto_m3();
    const double periscopica = [&] { UnitaClassica u = *g; u.quota = PostoEnhanced::QUOTA_PERISCOPICA_M; return quota_a_schermo(m_, u); }();
    const bool ricarica = st_.armi().ricarica_realistica(), conferma = stato_vivo_.conferma_s > 0.0;
    s.tasti = {{{"1", !porta || porta->stato == S::aperto || porta->stato == S::comando ? trc("tasto", "ISOLA") : porta->stato == S::in_chiusura ? trc("tasto", "CHIUDI ORA") : trc("tasto", "RIAPRI"),
                 porta && porta->stato == S::comando ? std::string(trc("tasto", "NO, COMANDO")) : locale, isolabile ? "pulsante_1" : "", porta && porta->stato == S::in_chiusura ? LuceTasto::avviso : luce(porta && porta->stato == S::chiuso)},
                {"2", trc("tasto", "SISTEMA"), trc("tasto", "SU"), "pulsante_2", LuceTasto::spento},
                {"3", trc("tasto", "SISTEMA"), trc("tasto", "GIÙ"), "pulsante_3", LuceTasto::spento},
                {"4", trc("tasto", "IN CIMA"), trc("tasto", "PER PRIMO"), sistema_scelto_ > 0 ? "pulsante_4" : "", LuceTasto::spento},
                {"5", trc("tasto", "FOGLIO"), trc("tasto", "IL PROSSIMO"), "pulsante_5", LuceTasto::spento},
                {"TAB", trc("tasto", "LOCALE"), s.automatico ? std::string(trc("tasto", "AUTOMATICO")) : locale, "stato_locale", luce(!s.automatico)},
                {corto("emersione_emergenza"), trc("tasto", "EMERSIONE"), b.esaurimento() ? trc("tasto", "SOFFIA") : conferma ? trc("tasto", "CONFERMA") : trc("emersione", "EMERGENZA"), "stato_emersione", b.esaurimento() || conferma ? LuceTasto::avviso : LuceTasto::spento},
                {corto("sfoga"), trc("tasto", "SFOGHI"), b.sfogo() ? trc("tasto", "APERTI") : trc("tasto", "CHIUSI"), "sfoga", b.sfogo() ? LuceTasto::avviso : LuceTasto::spento},
                {corto("compensa_piu"), trc("tasto", "IMBARCA"), forma("+%.1f T", 0.5 * T_M3), "compensa_piu", imbarca > 0.02 ? LuceTasto::avviso : LuceTasto::spento},
                {corto("compensa_meno"), trc("tasto", "ESPELLI"), forma("-%.1f T", 0.5 * T_M3), "compensa_meno", imbarca < -0.02 ? LuceTasto::avviso : LuceTasto::spento},
                {corto("quota_periscopica"), trc("tasto", "Q. PERISC."), forma("%.0f M", periscopica), "quota_periscopica", luce(p.manovra && p.manovra->quota_periscopica == 1)},
                {corto("posati"), trc("tasto", "POSATI"), trc("tasto", "SUL FONDO"), "posati", luce(g->sul_fondo)},
                {corto("silenzio_a_bordo"), trc("tasto", "SILENZIO"), st_.armi().silenzio() ? trc("tasto", "A BORDO") : trc("tasto", "NORMALE"), ricarica ? "silenzio_a_bordo" : "", luce(st_.armi().silenzio())},
                {"F4", trc("tasto", "MANOVRA"), trc("tasto", "AL GOVERNO"), "stato_manovra", LuceTasto::spento},
                {corto("registro_messaggi"), trc("tasto", "REGISTRO"), trc("tasto", "MESSAGGI"), "registro_messaggi", luce(registro_aperto_)}}};

    // ---- lo schermo
    static constexpr const char* PAGINE[PAGINE_STATO] = {N_("RAPPORTI"), N_("SQUADRE"), N_("SCAFO"), N_("IMPIANTI"), N_("STORICO")};
    for (int k = 0; k < PAGINE_STATO; ++k) s.linguette.emplace_back(trc("linguetta", PAGINE[k]), stato_vivo_.pagina == k);
    s.righe = stato_vivo_.pagina == 0 ? pagine.rapporti() : stato_vivo_.pagina == 1 ? pagine.squadre() : stato_vivo_.pagina == 2 ? pagine.scafo() : stato_vivo_.pagina == 3 ? pagine.impianti() : pagine.storico();

    // ---- la striscia: a destra che cosa fa il punto sotto il mouse
    s.messaggi = {alto(p.missione), p.messaggio, p.barra_titolo, p.barra_dati, tr("1-5 I COMANDI   TAB IL LOCALE   CLICCA SPACCATO, SISTEMI E PORTE   F11 COMANDI"), tr("F11 COMANDI"), {}};
    if (scelta_ == Scelta::nessuna && mouse_stato_.first >= 0) {
        using Sotto = StatoLargo::Zona;   // che cosa sta sotto il puntatore
        const auto [x, y] = mouse_stato_;
        const auto q = StatoLargo::tocco(x, y, su_alfa);
        std::string dove;
        switch (q.zona) {
            case Sotto::spaccato:
                if (const int c = StatoLargo::compartimento_a(*spaccato_, x, su_alfa); c >= 0) dove = c == dettaglio_danni_ ? std::string(tr("CLICCA: LA LENTE TORNA AL PIÙ COLPITO")) : trf("{}: CLICCA PER INGRANDIRLO", pagine.nome(c));
                break;
            case Sotto::lente: dove = s.automatico ? tr("CLICCA: LA LENTE RESTA QUI   ROTELLA: IL PROSSIMO") : tr("CLICCA: LA LENTE TORNA AL PIÙ COLPITO"); break;
            case Sotto::quadrante:
                dove = q.quale == ps_::Q_QUOTA ? trf("QUOTA {} M, COLLAUDO {} M", intero(s.quota_m), intero(collaudo(su_alfa)))
                     : q.quale == ps_::Q_ASSETTO ? trf("ASSETTO {}°, PRUA IN SU POSITIVO", col_segno(s.assetto, 1))
                     : q.quale == ps_::Q_ARIA ? trf("ARIA DELLE BOMBOLE {}%", intero(s.aria * 100.0)) : trf("BATTERIA DI RISERVA {}%", intero(s.batteria * 100.0));
                break;
            case Sotto::sistemi:
                if (q.quale < 0) dove = trc("stato", "PIENA: RENDE   TRATTEGGIO: RIPARABILE");
                else if (q.quale < static_cast<int>(s.squadre.righe.size())) {
                    const auto& r = s.squadre.righe[static_cast<std::size_t>(q.quale)];
                    dove = q.quale == sistema_scelto_ && q.quale > 0 ? trf("{}: CLICCA, SI RIPARA PER PRIMO", alto(r.nome)) : trf("{} {}%, RIPARABILE FINO AL {}%", alto(r.nome), intero(r.efficienza * 100.0), intero(r.massimo * 100.0));
                }
                break;
            case Sotto::compartimento:
                if (static_cast<std::size_t>(q.quale) < b.compartimenti().size()) {
                    const auto k = static_cast<std::size_t>(q.quale);
                    const auto& c = b.compartimenti()[k];
                    const std::string n = pagine.sigla(q.quale);
                    dove = q.livello == ps_::L_ACQUA ? trf("{}: ACQUA {} T, {} T AL MINUTO", n, forma("%.1f", c.acqua * T_M3), col_segno(acqua_al_minuto(k), 1))
                         : q.livello == ps_::L_FUOCO ? trf("{}: FUOCO {}%", n, intero(c.fuoco * 100.0)) : q.livello == ps_::L_FUMO ? trf("{}: FUMO {}%", n, intero(c.fumo * 100.0))
                         : q.livello == ps_::L_OSSIGENO ? trf("{}: OSSIGENO {}%, SOTTO IL 12% IL FUOCO SI SPEGNE", n, forma("%.1f", c.ossigeno * 100.0))
                         : s.squadre.porte[k].stato == S::comando ? trf("{}: IL POSTO DI COMANDO NON SI ISOLA", n) : trf("{}: CLICCA LA PORTA PER ISOLARLO", n);
                }
                break;
            case Sotto::impianto: {
                const auto k = static_cast<Sistema>(q.quale);
                dove = trf("{} {}%, RIPARABILE FINO AL {}%", pagine.sistema(q.quale), intero(b.sistema(k).efficienza * 100.0), intero(b.sistema(k).massimo * 100.0));
                break;
            }
            case Sotto::strumento: dove = q.quale == 0 ? trf("POTENZA DEL REATTORE {}%", intero(s.potenza * 100.0)) : trf("METALLO LIQUIDO DEL PRIMARIO {} GRADI", intero(s.temperatura)); break;
            case Sotto::avaria: dove = tr("CLICCA UNA FINESTRA ACCESA: MOSTRA DOVE"); break;
            case Sotto::schermo: dove = tr("ROTELLA: SCORRI IL FOGLIO   5: IL PROSSIMO"); break;
            default: break;
        }
        if (!dove.empty()) s.messaggi.aiuto = s.messaggi.breve = dove;
    }
    if (scelta_ == Scelta::bersaglio)
        for (std::size_t k = 0; k < candidati_.size(); ++k)
            s.messaggi.scelte.emplace_back(std::string(1, candidati_[k].first ? candidati_[k].first : 'X'), static_cast<int>(k) == zona_);
    if (registro_aperto_) s.registro = &registro_;
    if (const RicevitoreIntercettazione* a = m_.con_acustica() ? m_.intercettatore_giocatore() : nullptr; a && a->allarme() != Allarme::nessuno) {
        s.allarme_rosso = a->allarme() == Allarme::siluro_in_acquisizione;
        s.allarme = alto(nome_allarme(a->allarme())) + "   " + tasto_vero("intercettazione");
        s.allarme_acceso = static_cast<long>(ora * (s.allarme_rosso ? 4.0 : 2.0)) % 2 == 0;
    }
    stato_largo_->disegna(t, s, &aree_vista_);
}

// I clic e la rotella sulla postazione: i tasti 1-5 e Tab passano per la strada di sempre (pulsante_squadre)
void InterfacciaMissione::comandi_stato_largo(const Comandi& c, double dt) {
    using Sotto = StatoLargo::Zona;   // che cosa sta sotto il puntatore
    const BattelloDanni& b = *st_.danni()->sottomarino(m_.giocatore()->id)->danni;
    const double t = m_.tempo();
    auto& viva = stato_vivo_;
    mouse_stato_ = c.mouse;
    if (tempo_disegno_ >= 0.0) {   // in finestra il cappuccio va giu'
        for (const int n : c.cifre) if (n >= 1 && n <= 5) stato_largo_->premi(n - 1);
        if (c.tab) stato_largo_->premi(5);
        for (const Azione a : c.azioni) stato_largo_->premi(a == Azione::emersione_emergenza ? 6 : a == Azione::quota_periscopica ? 10 : a == Azione::posati ? 11 : -1);
        if (c.silenzio) stato_largo_->premi(12);
        for (const auto& k : c.nominati) stato_largo_->premi(k == "stato_locale" ? 5 : k == "stato_emersione" ? 6 : k == "sfoga" ? 7 : k == "compensa_piu" ? 8 : k == "compensa_meno" ? 9 : k == "registro_messaggi" ? 14 : -1);
    }
    const int n_comp = spaccato_->compartimenti(), n_sis = static_cast<int>(b.ordine_riparazioni().size());
    const auto prossimo = [&](int verso) {   // dal compartimento che si vede
        const int k = compartimento_danni();
        dettaglio_danni_ = ((k < 0 ? 0 : k + verso) % n_comp + n_comp) % n_comp;
    };
    const auto peggiore = [&](auto quanto) {
        int n = -1;
        double q = 0.0;
        for (std::size_t k = 0; k < b.compartimenti().size(); ++k) if (const double v = quanto(b.compartimenti()[k]); v > q) q = v, n = static_cast<int>(k);
        if (n >= 0) dettaglio_danni_ = n;
    };
    if (viva.conferma_s > 0.0) viva.conferma_s -= dt;
    for (const auto& k : c.nominati) {
        const auto numero = [&](std::string_view q) -> std::optional<int> {
            return k.rfind(q, 0) == 0 && k.size() > q.size() ? std::optional<int>(std::atoi(k.c_str() + q.size())) : std::nullopt;
        };
        if (const auto n = numero("stato_pagina_")) viva.pagina = std::clamp(*n, 0, PAGINE_STATO - 1), viva.foglio = 0;
        if (const auto n = numero("stato_comp_"); n && *n >= 0 && *n < n_comp) dettaglio_danni_ = *n == dettaglio_danni_ ? -1 : *n;
        if (const auto n = numero("stato_porta_"); n && *n >= 0 && *n < n_comp) {
            const auto& q = b.compartimenti()[static_cast<std::size_t>(*n)];
            dettaglio_danni_ = *n;
            if (q.isolato || q.porte_s >= 0.0 || b.isolabile(*n)) pulsante_squadre(1, t);
        }
        if (const auto n = numero("stato_sistema_"); n && *n >= 0 && *n < n_sis) {   // il primo clic lo sceglie, il secondo lo porta in cima
            if (*n == sistema_scelto_ && *n > 0) pulsante_squadre(4, t);
            else sistema_scelto_ = *n;
        }
        if (const auto n = numero("stato_canale_"); n && *n >= 0 && *n < n_comp) dettaglio_danni_ = *n;
        if (const auto n = numero("stato_impianto_"); n && *n >= 0 && *n < n_sis) {   // la lampada del sinottico: come la sua riga
            const auto& ordine = b.ordine_riparazioni();
            const int posto = static_cast<int>(std::find(ordine.begin(), ordine.end(), static_cast<Sistema>(*n)) - ordine.begin());
            if (posto == sistema_scelto_ && posto > 0) pulsante_squadre(4, t);
            else sistema_scelto_ = std::min(posto, n_sis - 1);
        }
        if (k == "stato_locale") dettaglio_danni_ = dettaglio_danni_ + 1 >= n_comp ? -1 : dettaglio_danni_ + 1;
        if (k == "stato_lente") dettaglio_danni_ = dettaglio_danni_ < 0 ? compartimento_danni() : -1;
        if (k == "stato_allagato") peggiore([](const auto& q) { return frazione(q); });
        if (k == "stato_in_fiamme") peggiore([](const auto& q) { return q.fuoco + 0.5 * q.fumo; });
        if (k == "stato_senz_aria") peggiore([](const auto& q) { return 0.21 - q.ossigeno; });
        if (k == "stato_emersione") {   // col mouse serve un secondo colpo; Ctrl+E resta immediato
            if (viva.conferma_s > 0.0) viva.conferma_s = 0.0, azione_posto(Azione::emersione_emergenza);
            else viva.conferma_s = CONFERMA_S;
        }
        if (k == "stato_manovra") stazione_ = 4;
    }
    if (c.rotella && c.mouse.first >= 0) {
        const int verso = c.rotella > 0 ? -1 : 1;
        switch (StatoLargo::tocco(c.mouse.first, c.mouse.second, alfa()).zona) {
            case Sotto::spaccato: case Sotto::lente: case Sotto::compartimento: prossimo(verso); break;
            case Sotto::sistemi: sistema_scelto_ = std::clamp(sistema_scelto_ + verso, 0, std::max(n_sis - 1, 0)); break;
            case Sotto::schermo: viva.foglio = std::clamp(viva.foglio + verso, 0, 200); break;
            default: break;
        }
    }
}

void InterfacciaMissione::pagina_stato_larga() {   // il pulsante 5
    stato_vivo_.pagina = (stato_vivo_.pagina + 1) % PAGINE_STATO;
    stato_vivo_.foglio = 0;
}

}  // namespace m688
