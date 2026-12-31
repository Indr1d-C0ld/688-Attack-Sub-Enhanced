// La postazione Manovra a 960x540 dentro la partita (roadmap 40): quello che il pannello di governo e il quadro delle casse
// mostrano (app/manovra_larga) preso dalla missione, i fogli dello schermo, i comandi del mouse. I tasti sono quelli della
// stazione di sempre (interfaccia.cpp); ogni comando e' un ordine del posto di comando (nucleo/comando), quindi entra nello
// storico, nel replay e nella ripresa.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string_view>

#include "interfaccia.hpp"
#include "manovra_alfa_posti.hpp"
#include "manovra_larga.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "missioni/periscopi_missione.hpp"
#include "nucleo/battello.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

namespace pm_ = posti_manovra;
using Luce = StatoManovraLarga::Luce;

namespace {

constexpr larga::Rampa fosf{pm_::I_FOSFORO, pm_::N_FOSFORO};
constexpr int SX = 6, DX = pm_::SCHERMO.w - 6;        // i margini dei fogli
constexpr int PAGINE_MANOVRA = 5;
constexpr double ATTESA_S = 0.5;                      // la mano ferma sulla manopola: l'ordine parte
constexpr double VOLANTE_GRADI_S = 45.0, PIANI_GRADI_S = 14.0;   // quanto in fretta girano la cloche e i piani a schermo
constexpr double T_M3 = 1.025;                        // tonnellate d'acqua di mare al metro cubo
constexpr double SPINTA_MAX = pm_::PIANI_MAX;
constexpr double LEVA_BARRA = posti_boksit::LEVA_BARRA, COPERCHIO_S = 4.0;   // la leva unica dell'Alfa; il coperchio del soffiaggio resta alzato
constexpr std::size_t DIARIO = 200;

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
int sensato(double g) { return intero(normalizza_360(g)) % 360; }
std::string ora_z(double s) {
    const int q = static_cast<int>(std::fmod(std::fmod(s, 86400.0) + 86400.0, 86400.0));
    return forma("%02d:%02d:%02dZ", q / 3600, q / 60 % 60, q % 60);
}
std::string col_segno(double v, int cifre = 0) {   // +3, -12, 0
    const std::string s = forma("%+.*f", cifre, v);
    return std::strtod(s.c_str(), nullptr) == 0.0 ? s.substr(1) : s;
}

VoceSchermo voce(int x, std::string s, double forza = 0.80) { VoceSchermo v; v.x = x; v.testo = std::move(s); v.forza = forza; return v; }
VoceSchermo destra(int x, std::string s, double forza = 0.92) { auto v = voce(x, std::move(s), forza); v.destra = true; return v; }
VoceSchermo tinta(VoceSchermo v, int colore) { v.colore = colore; return v; }
RigaSchermo riga(std::vector<VoceSchermo> v, int alta = 11) { RigaSchermo r; r.voci = std::move(v); r.alta = alta; return r; }
RigaSchermo filo() { RigaSchermo r; r.filo = true; return r; }

// La stima dei piani (la dinamica li tiene per se'): per la quota ordinata l'assetto voluto dal pianista, poi quanto manca
struct Piani { double vela = 0.0, poppa = 0.0; };
Piani stima_piani(const DinamicaSottomarino& d, const std::optional<ComandiSottomarino>& c) {
    const double massimo = c ? c->angolo_max_deg : 15.0;
    double voluto = 0.0;                              // prua in su
    if (c && c->quota_m) voluto = std::clamp((d.quota_m() - *c->quota_m) * 0.5, -massimo, massimo);
    else if (c) voluto = -c->angolo_deg;
    if (std::fabs(voluto) < 0.25 && std::fabs(d.assetto_deg()) < 0.25) return {};
    return {std::clamp(-voluto, -pm_::PIANI_MAX, pm_::PIANI_MAX), std::clamp((d.assetto_deg() - voluto) * 2.5, -25.0, 25.0)};
}

}  // namespace

// I fogli dello schermo: il profilo della quota, gli ordini contro lo stato, le casse, la cavitazione, il diario
struct PagineManovra {
    const InterfacciaMissione& i;
    const Missione& m;
    const UnitaClassica& g;
    const DinamicaSottomarino& d;
    const BattelloDanni* b;      // nullptr finche' il battello non ha preso danni ne' mosso le casse
    const StatoManovraLarga& s;
    double ora_z_s;

    double a_schermo(double quota) const { UnitaClassica u = g; u.quota = quota; return quota_a_schermo(m, u); }

    std::vector<RigaSchermo> profilo() const {
        const quadro::ProfiloQuota p = i.profilo_della_quota(s.quota_m);
        constexpr int H = 97, X0 = 28, X1 = DX;
        GraficoSchermo k;
        double scala = p.scala_m;
        if (s.quota_ordinata && *s.quota_ordinata * 1.15 > scala) scala = std::ceil(*s.quota_ordinata * 1.15 / 50.0) * 50.0;
        const auto y_di = [&](double q) { return std::clamp(q / scala, 0.0, 1.0) * (H - 5) + 2.0; };
        const auto x_di = [&](std::size_t n, std::size_t quanti) { return X0 + (X1 - X0) * static_cast<double>(n) / static_cast<double>(std::max<std::size_t>(quanti - 1, 1)); };
        const double passo = scala <= 100.0 ? 25.0 : scala <= 250.0 ? 50.0 : 100.0;
        for (double q = 0.0; q <= scala + 0.1; q += passo) {
            for (int x = X0; x < X1; x += 4) k.punti.push_back({x, intero(y_di(q)), 1, fosf(0.24)});
            k.scritte.push_back({q < 10.0 ? 18 : q < 100.0 ? 12 : 6, std::clamp(intero(y_di(q)) - 3, 0, H - 8), forma("%.0f", q), 0.45});
        }
        const auto orizzonte = [&](double q, std::uint8_t col, int salto) { for (int x = X0; x < X1; ++x) if (x / salto % 2 == 0) k.punti.push_back({x, intero(y_di(q)), 1, col}); };
        if (p.strato_m > 0.0 && p.strato_m < scala) {
            orizzonte(p.strato_m, 11, 5);
            k.scritte.push_back({X0 + 4, std::max(0, intero(y_di(p.strato_m)) - 8), tr("STRATO"), 0.55});
        }
        if (p.periscopica_m > 0.0) orizzonte(p.periscopica_m, fosf(0.55), 2);
        if (s.quota_ordinata) orizzonte(*s.quota_ordinata, 14, 3);
        for (std::size_t n = 0; n < p.fondo_m.size(); ++n)   // il fondo misurato: pieno sotto
            if (const double q = p.fondo_m[n]; q > 0.0 && q < scala) {
                const double x0 = x_di(n, p.fondo_m.size()), x1 = n + 1 < p.fondo_m.size() ? x_di(n + 1, p.fondo_m.size()) : x0 + 1.0;
                for (double x = x0; x < std::max(x1, x0 + 1.0); x += 1.0) {
                    k.linee.push_back({x, y_di(q) + 1.0, x, H - 1.0, 6});
                    k.punti.push_back({intero(x), intero(y_di(q)), 1, 14});
                }
            }
        for (std::size_t n = 1; n < p.quota_m.size(); ++n)
            k.linee.push_back({x_di(n - 1, p.quota_m.size()), y_di(p.quota_m[n - 1]), x_di(n, p.quota_m.size()), y_di(p.quota_m[n]), fosf(1.0)});
        k.punti.push_back({X1, intero(y_di(s.quota_m)), 3, fosf(1.0)});
        RigaSchermo r;
        r.alta = H + 2;
        r.grafico = std::move(k);
        std::vector<RigaSchermo> v;
        v.push_back(std::move(r));
        v.push_back(riga({voce(SX, trf("ULTIMI {} MIN", std::max(1, intero(p.durata_s / 60.0))), 0.55),
                          destra(DX, s.quota_ordinata && std::fabs(*s.quota_ordinata - s.quota_m) > 1.0 && std::fabs(s.rateo_quota_m_min) > 3.0 && (*s.quota_ordinata > s.quota_m) == (s.rateo_quota_m_min > 0.0)
                                         ? trf("ALLA QUOTA IN {} S", intero(std::fabs(*s.quota_ordinata - s.quota_m) / std::fabs(s.rateo_quota_m_min) * 60.0))
                                         : trf("QUOTA {} M", intero(s.quota_m)), 0.8)}));
        return v;
    }

    std::vector<RigaSchermo> ordini() const {
        std::vector<RigaSchermo> r;
        constexpr int A = 158;
        const auto& c = i.st_.comandi_dinamica();
        r.push_back(riga({destra(A, trc("manovra", "ORDINATA"), 0.55), destra(DX, trc("manovra", "ADESSO"), 0.55)}));
        const auto due = [&](const char* nome, std::string ordinata, std::string adesso, bool lontana = false) {
            r.push_back(riga({voce(SX, nome, 0.6), tinta(destra(A, std::move(ordinata)), lontana ? 14 : -1), destra(DX, std::move(adesso))}, 10));
        };
        due(tr("ROTTA"), s.rotta_ordinata ? forma("%03d", sensato(*s.rotta_ordinata)) : "-", forma("%03d", sensato(s.prua)), s.rotta_ordinata && std::fabs(normalizza_180(*s.rotta_ordinata - s.prua)) > 1.0);
        due(tr("VELOCITA'"), forma("%.0f KN", s.nodi_ordinati), forma("%.1f KN", s.nodi), std::fabs(s.nodi_ordinati - s.nodi) > 1.0);
        due(tr("QUOTA"), s.quota_ordinata ? forma("%.0f M", *s.quota_ordinata) : "-", forma("%.0f M", s.quota_m), s.quota_ordinata && std::fabs(*s.quota_ordinata - s.quota_m) > 2.0);
        due(tr("TIMONE"), c && c->rotta ? std::string(tr("ROTTA")) : col_segno(s.barra_ordinata) + "°", col_segno(s.barra) + "°");
        due(trc("manovra", "ASSETTO"), forma("%.0f° MAX", s.angolo_max), col_segno(s.assetto, 1) + "°");
        due(tr("MACCHINA"), tr(PostoEnhanced::nome_campana(s.campana)), forma("%d%%", intero(s.giri * 100.0)));
        r.push_back(filo());
        due(trc("manovra", "VIRATA"), "", col_segno(s.virata_gradi_s, 1) + "°/S");
        const double raggio = std::fabs(s.virata_gradi_s) > 0.05 ? std::fabs(d.velocita_m_s()) / radianti(std::fabs(s.virata_gradi_s)) : 0.0;
        due(trc("manovra", "RAGGIO DELL'ACCOSTATA"), "", raggio > 0.0 && raggio < 9999.0 ? forma("%.0f M", raggio) : "-");
        due(trc("manovra", "RATEO DELLA QUOTA"), "", col_segno(s.rateo_quota_m_min) + " M/MIN");
        return r;
    }

    std::vector<RigaSchermo> casse() const {
        std::vector<RigaSchermo> r;
        const auto uno = [&](const char* nome, std::string v, int col = -1) { r.push_back(riga({voce(SX, nome, 0.6), tinta(destra(DX, std::move(v)), col)}, 10)); };
        uno(trc("manovra", "ARIA DELLE BOMBOLE"), forma("%d%%   %d BAR", intero(s.aria * 100.0), intero(s.aria * pm_::ARIA_BAR)), s.aria < 0.33 ? 12 : -1);
        uno(trc("manovra", "ACQUA NELLE CASSE, PRUA"), forma("%d%%", intero(s.zavorra[0] * 100.0)), s.squarciata[0] ? 12 : -1);
        uno(trc("manovra", "ACQUA NELLE CASSE, POPPA"), forma("%d%%", intero(s.zavorra[1] * 100.0)), s.squarciata[1] ? 12 : -1);
        r.push_back(filo());
        uno(trc("manovra", "ASSETTO, OLTRE IL NEUTRO"), col_segno(s.assetto_t, 1) + " T");
        uno(trc("manovra", "ASSETTO ORDINATO"), col_segno(s.assetto_ordinato_t, 1) + " T", std::fabs(s.assetto_ordinato_t - s.assetto_t) > 0.05 ? 14 : -1);
        uno(trc("manovra", "ACQUA IMBARCATA"), forma("%.1f T", s.imbarcata_t), s.imbarcata_t > 0.5 ? 12 : -1);
        const double peso = b ? b->forze(d.quota_m()).peso_netto_N / 9810.0 : 0.0;
        uno(trc("manovra", "PESO NETTO"), col_segno(peso, 1) + " T", std::fabs(peso) > 5.0 ? 14 : -1);
        r.push_back(filo());
        const auto sistema = [&](Sistema x) { return b ? intero(b->sistema(x).efficienza * 100.0) : 100; };
        const int pompe = sistema(Sistema::pompe), aria = sistema(Sistema::aria);
        r.push_back(riga({voce(SX, trc("manovra", "POMPE"), 0.6), tinta(destra(104, forma("%d%%", pompe)), pompe < 50 ? 12 : pompe < 100 ? 14 : -1), voce(122, trc("manovra", "COMPRESSORI"), 0.6),
                          tinta(destra(DX, forma("%d%%", aria)), aria < 50 ? 12 : aria < 100 ? 14 : -1)}, 10));
        return r;
    }

    // Quanto si puo' correre senza che l'elica si senta: la curva scende con la quota
    std::vector<RigaSchermo> cavitazione() const {
        constexpr int H = 97, X0 = 28, X1 = DX;
        const double KN = i.alfa() ? posti_boksit::VELOCITA_MAX : pm_::VELOCITA_MAX;   // il fondo del quadrante
        const double scala = s.quota_m > 200.0 ? 500.0 : 250.0;
        GraficoSchermo k;
        const auto x_di = [&](double kn) { return X0 + std::clamp(kn / KN, 0.0, 1.0) * (X1 - X0); };
        const auto y_di = [&](double q) { return std::clamp(q / scala, 0.0, 1.0) * (H - 14) + 2.0; };
        for (int y = 0; y <= H - 14; ++y) {   // a ogni quota la velocita' da cui cavita; oltre, il rumore
            const double q = static_cast<double>(y) / (H - 14) * scala, da = x_di(d.velocita_cavitazione_kn(quota_da_schermo(m, g, q)));
            for (int x = static_cast<int>(da) + 1 + y % 3; x < X1; x += 3) k.punti.push_back({x, y + 2, 1, 4});
            if (da < X1) k.punti.push_back({static_cast<int>(da), y + 2, 1, 12});
        }
        for (double q = 0.0; q <= scala + 0.1; q += scala / 5.0) k.scritte.push_back({q < 10.0 ? 18 : q < 100.0 ? 12 : 6, std::max(0, intero(y_di(q)) - 3), forma("%.0f", q), 0.45});
        for (double v = 0.0; v <= KN; v += 5.0) {
            k.linee.push_back({x_di(v), H - 12.0, x_di(v), H - 10.0, fosf(0.5)});
            if (std::fmod(v, 10.0) < 0.1) k.scritte.push_back({intero(x_di(v)) - (v < 10.0 ? 2 : 5), H - 8, forma("%.0f", v), 0.45});
        }
        k.linee.push_back({X0 - 0.0, 2.0, X0 - 0.0, H - 12.0, fosf(0.4)}), k.linee.push_back({X0 - 0.0, H - 12.0, X1 - 0.0, H - 12.0, fosf(0.4)});
        // l'elica cavita coi giri, non col cammino: chi accelera e' piu' a destra del suo battello (dinamica_sottomarino)
        const double elica = std::fabs(d.giri()) * d.parametri().velocita_max_kn;
        const double x = x_di(elica), y = y_di(s.quota_m), xo = x_di(std::fabs(s.nodi_ordinati)), xv = x_di(std::fabs(s.nodi));
        const bool forte = elica > s.cavitazione_kn;
        for (int q = X0; q < X1; q += 3) k.punti.push_back({q, intero(y), 1, fosf(0.35)});
        k.linee.push_back({xo, y - 4.0, xo, y + 4.0, 14});
        k.linee.push_back({xv - 3.0, y + 4.0, xv, y + 1.0, fosf(0.9)}), k.linee.push_back({xv, y + 1.0, xv + 3.0, y + 4.0, fosf(0.9)});   // il battello
        k.punti.push_back({intero(x), intero(y), 5, static_cast<std::uint8_t>(forte ? 12 : 10)});
        RigaSchermo r;
        r.alta = H + 2;
        r.grafico = std::move(k);
        std::vector<RigaSchermo> v;
        v.push_back(std::move(r));
        const double margine = s.cavitazione_kn - elica;
        v.push_back(riga({voce(SX, trc("manovra", "NODI, METRI"), 0.5), tinta(destra(DX, margine >= 0.0 ? trf("MARGINE {} KN", forma("%.1f", margine)) : trf("CAVITA DI {} KN", forma("%.1f", -margine))), margine < 0.0 ? 12 : margine < 1.5 ? 14 : 10)}));
        return v;
    }

    std::string testo(const Ordine& o) const {
        const auto t_quota = [&](double q) { return intero(a_schermo(q)); };
        switch (o.tipo) {
            case TipoOrdine::barra:
                return intero(o.a) == 0 ? std::string(tr("TIMONE AL CENTRO")) : o.a > 0.0 ? trf("BARRA {}° A DRITTA", intero(o.a)) : trf("BARRA {}° A SINISTRA", intero(-o.a));
            case TipoOrdine::accosta_per: return trf("ACCOSTARE PER {}", forma("%03d", sensato(o.a)));
            case TipoOrdine::giri: {
                const double c = i.campana_dei_giri(o.a);
                if (std::fabs(c - std::round(c)) < 0.02) return trf("MACCHINE: {}", tr(PostoEnhanced::nome_campana(intero(c))));
                return trf("GIRI AL {}%", intero(o.a * 100.0));
            }
            case TipoOrdine::quota_con_angolo: return o.b < 0.0 ? std::string(tr("SCENDERE A POSARSI")) : trf("QUOTA {} M, ANGOLO {}°", t_quota(o.a), intero(o.b));
            case TipoOrdine::angolo_immersione: return intero(o.a) == 0 ? std::string(tr("IN PIANO")) : o.a > 0.0 ? trf("{}° A SCENDERE", intero(o.a)) : trf("{}° A SALIRE", intero(-o.a));
            case TipoOrdine::emersione_emergenza: return tr("EMERSIONE D'EMERGENZA");
            case TipoOrdine::immersione_emergenza: return tr("IMMERSIONE D'EMERGENZA");
            case TipoOrdine::sfoga: return tr("APRIRE GLI SFOGHI");
            case TipoOrdine::compensa: return o.a > 0.0 ? trf("IMBARCARE {} T", forma("%.1f", o.a * T_M3)) : trf("ESPELLERE {} T", forma("%.1f", -o.a * T_M3));
            case TipoOrdine::pilota_automatico: return o.n ? tr("PILOTA AUTOMATICO INSERITO") : tr("PILOTA AUTOMATICO DISINSERITO");
            default: return std::string(nome_ordine(o.tipo));
        }
    }
    std::vector<RigaSchermo> diario() const {
        std::vector<RigaSchermo> r;
        const auto& v = i.ordini_manovra_;
        if (v.empty()) { r.push_back(riga({voce(SX, tr("NESSUN ORDINE ANCORA"), 0.62)})); return r; }
        const std::size_t quanti = std::min<std::size_t>(v.size(), 11);
        for (std::size_t n = 0; n < quanti; ++n) {   // dall'ultimo
            const Ordine& o = v[v.size() - 1 - n];
            r.push_back(riga({voce(SX, ora_z(ora_z_s - (m.tempo() - o.tempo)), 0.5), voce(66, larga::entro(i.manovra_larga_->caratteri().f57, testo(o), DX - 66), n ? 0.75 : 1.0)}, 10));
        }
        return r;
    }
};

void InterfacciaMissione::annota_manovra(const Ordine& o) {
    switch (o.tipo) {
        case TipoOrdine::barra: case TipoOrdine::accosta_per: case TipoOrdine::giri: case TipoOrdine::quota_con_angolo: case TipoOrdine::angolo_immersione:
        case TipoOrdine::emersione_emergenza: case TipoOrdine::immersione_emergenza: case TipoOrdine::sfoga: case TipoOrdine::compensa: case TipoOrdine::pilota_automatico: break;
        default: return;
    }
    // mezza tonnellata per volta, o la barra che gira: una riga sola
    if (!ordini_manovra_.empty() && ordini_manovra_.back().tipo == o.tipo && o.tempo - ordini_manovra_.back().tempo < 3.0) {
        Ordine& u = ordini_manovra_.back();
        if (o.tipo == TipoOrdine::compensa && (u.a > 0.0) == (o.a > 0.0)) { u.a += o.a, u.tempo = o.tempo; return; }
        if (o.tipo == TipoOrdine::barra || o.tipo == TipoOrdine::angolo_immersione) { u = o; return; }
    }
    ordini_manovra_.push_back(o);
    while (ordini_manovra_.size() > DIARIO) ordini_manovra_.pop_front();
}

double InterfacciaMissione::campana_dei_giri(double giri) const {
    if (giri <= 0.0) return PostoEnhanced::STOP * (1.0 + std::max(giri, -0.5) / 0.5);
    const DinamicaSottomarino* d = m_.dinamica(m_.giocatore()->id);
    double prima = 0.0;
    for (int c = PostoEnhanced::STOP + 1; c < PostoEnhanced::CAMPANE; ++c) {
        const double g = std::clamp(d->giri_per_velocita(posto_enh_->nodi_campana(c)), 0.0, 1.0);
        if (giri <= g && g > prima) return c - 1 + (giri - prima) / (g - prima);
        prima = g;
    }
    return PostoEnhanced::CAMPANE - 1;
}

InterfacciaMissione::Cloche InterfacciaMissione::cloche_volute() const {
    const DinamicaSottomarino* d = m_.dinamica(m_.giocatore()->id);
    const auto& c = st_.comandi_dinamica();
    const Piani p = stima_piani(*d, c);
    // accostando per una rotta la cloche segue la barra che il timoniere da'; di barra, l'ordine
    return {c && !c->rotta && !m_.pilota_automatico() ? c->barra_deg : d->barra_deg(), p.vela, p.poppa};
}

void InterfacciaMissione::disegna_manovra_larga(Tela& t, const StatoPannello& p) const {
    const auto* g = m_.giocatore();
    const DinamicaSottomarino& d = *m_.dinamica(g->id);
    const auto& c = st_.comandi_dinamica();
    const double ora = tempo_disegno_ >= 0.0 ? tempo_disegno_ : m_.tempo();
    const auto* colpito = st_.danni() ? st_.danni()->sottomarino(g->id) : nullptr;
    const BattelloDanni* b = colpito ? colpito->danni.get() : nullptr;
    StatoManovra sm;
    manovra_enhanced(sm);
    StatoManovraLarga s;
    s.ora_utc_s = p.tempo_s;
    s.compressione = in_pausa() ? 0.0 : p.compressione;
    s.tempo_s = ora;
    s.prua = sm.rotta;
    s.nodi = sm.velocita_kn;
    s.quota_m = sm.quota_m;
    s.mare = m_.meteo_qui().stato_mare();
    s.notte = !alfa() && tema_consolle(BattelloTema::usa688, p.luce).luce == LuceSala::rossa;
    const auto eco = m_.ecoscandaglio(g->id);
    const bool misurato = eco && eco->ultimo && eco->ultimo->eco;
    if (misurato) {   // il fondo dell'ultimo eco, l'acqua sotto la chiglia alla quota di adesso
        s.fondo_m = eco->ultimo->fondo_m;
        s.sotto_chiglia_m = std::max(0.0, eco->ultimo->sotto_chiglia_m + eco->ultimo->quota_m - s.quota_m);
    }
    s.strato_m = misurato && strato_m_ >= s.fondo_m ? 0.0 : strato_m_;
    s.spie = {m_.pilota_automatico(), sm.quota_periscopica == 1, sm.cavita};

    // il quadro delle casse: finche' il battello e' intero e nessuno ha toccato le valvole, tutto pieno e neutro
    if (b) {
        const double mare = 1.0 + std::max(0.0, d.quota_m()) / 10.06;   // atmosfere alla quota
        s.aria = b->aria_piena_Nm3() > 0.0 ? b->aria_bombole_Nm3() / b->aria_piena_Nm3() : 1.0;
        s.soffio = b->esaurimento();
        s.sfoghi = b->sfogo();
        std::array<double, 2> volume{}, aria{};
        for (const auto& x : b->casse()) {
            const std::size_t k = x.xc > 0.0 ? 0 : 1;
            volume[k] += x.volume, aria[k] += x.aria_Nm3 / mare;
            s.squarciata[k] = s.squarciata[k] || x.squarciata;
        }
        for (std::size_t k = 0; k < 2; ++k) s.zavorra[k] = volume[k] > 0.0 ? std::clamp(1.0 - aria[k] / volume[k], 0.0, 1.0) : 1.0;
        const auto& comp = b->compartimenti();
        for (std::size_t k = 0; k < std::min<std::size_t>(comp.size(), alfa() ? posti_boksit::LOCALI : 3); ++k) {
            s.allagamento[k] = comp[k].volume > 0.0 ? std::clamp(comp[k].acqua / comp[k].volume, 0.0, 1.0) : 0.0;
            if (comp[k].acqua < 0.05) s.allagamento[k] = 0.0;
            s.fuoco[k] = comp[k].fuoco;
        }
        s.assetto_t = b->acqua_assetto_m3() * T_M3;
        s.assetto_ordinato_t = b->assetto_obiettivo_m3() * T_M3;
        s.imbarcata_t = b->acqua_imbarcata_m3() * T_M3;
        for (const auto& q : b->squadre()) s.pompe = s.pompe || q.compito == SquadraBattello::Compito::pompare;
    }
    const LimitiBattello l = b ? b->limiti() : LimitiBattello{};
    const auto efficienza = [&](Sistema x) { return b ? b->sistema(x).efficienza : 1.0; };
    const bool fuoco = b && std::any_of(b->compartimenti().begin(), b->compartimenti().end(), [](const auto& x) { return x.fuoco > 0.02 || x.fumo > 0.3; });
    s.avvisi = {{{trc("avviso", "ALLAGAM."), s.imbarcata_t > 0.5},
                 {trc("avviso", "INCENDIO"), fuoco},
                 {trc("avviso", "TIMONE"), !l.timone},
                 {trc("avviso", "PIANI"), !l.idroplani},
                 {trc("avviso", "ARIA"), efficienza(Sistema::aria) < 0.5 || s.aria < 0.02 || s.squarciata[0] || s.squarciata[1]},
                 {trc("avviso", "POMPE"), efficienza(Sistema::pompe) < 0.5},
                 {trc("avviso", "PROPULS."), l.scram || l.velocita < 0.999},
                 {trc("avviso", "SCHIERA"), sm.schiera > 0}}};   // l'antenna rimorchiata tocca il fondo, e' danneggiata o persa
    // le aperture dello scafo: i portelli dei tubi armati, gli sfoghi, gli alberi; le altre in mare restano chiuse
    const PostoPeriscopi* pp = m_.con_periscopi() ? m_.posto_periscopi() : nullptr;
    const auto tubo = [&](int n) { return n <= st_.armi().numero_tubi() && st_.armi().stato(n) == StatoTubo::armato; };
    const auto periscopio = [&](int n) { return pp ? pp->indice() == n && pp->stato().alzata > 0.0 : n == 0 && (g->flag54 & 2) != 0; };
    const bool antenna = (g->flag54 & 4) != 0, radar = m_.con_acustica() && m_.radar_giocatore_acceso();
    s.aperture = {{{trc("apertura", "TUBO 1"), tubo(1)}, {trc("apertura", "TUBO 2"), tubo(2)}, {trc("apertura", "TUBO 3"), tubo(3)}, {trc("apertura", "TUBO 4"), tubo(4)},
                   {trc("apertura", "SFOGO PRUA"), s.sfoghi}, {trc("apertura", "SFOGO POPPA"), s.sfoghi},
                   {trc("apertura", "PERISC. 1"), periscopio(0)}, {trc("apertura", "PERISC. 2"), periscopio(1)}, {trc("apertura", "ANTENNA"), antenna}, {trc("apertura", "RADAR"), radar},
                   {trc("apertura", "PRESA ARIA"), false}, {trc("apertura", "DIESEL"), false},
                   {trc("apertura", "PORT. PRUA"), false}, {trc("apertura", "PORT. VELA"), false}, {trc("apertura", "PORT. POPPA"), false},
                   {trc("apertura", "SCARICHI"), false}, {trc("apertura", "RIFIUTI"), false}, {trc("apertura", "SEGNALI"), false}}};

    // il governo
    const auto& attesa = attesa_manovra_;
    if (m_.pilota_automatico()) s.rotta_ordinata = c && c->rotta ? c->rotta : std::optional<double>(g->rotta_ordinata);
    else if (c && c->rotta) s.rotta_ordinata = *c->rotta;
    if (c && c->quota_m) s.quota_ordinata = sm.quota_ordinata_m;
    if (!c) s.quota_ordinata = s.quota_m;
    if (alfa()) {   // «Boksit»: i modi, il programma, le finestrelle e le aperture sue
        s.modo = {modo_boksit_mostrato(0), modo_boksit_mostrato(1)};
        s.tappa = sm.tappa, s.tappe = sm.tappe;
        s.coperchio = coperchio_poks_s_ > 0.0;
        s.spie[1] = g->quota > 1.0 && g->quota <= PostoDiComando::QUOTA_PERISCOPICA + 0.5;
        s.avvisi[7] = {trc("avviso", "CASSE"), sm.guasto_casse || s.squarciata[0] || s.squarciata[1]};
        const bool signal = periscopio(0) || periscopio(1);
        const std::array<StatoManovraLarga::Apertura, posti_boksit::APERTURE> sue{{{trc("apertura", "TUBO 1"), tubo(1)}, {trc("apertura", "TUBO 2"), tubo(2)}, {trc("apertura", "TUBO 3"), tubo(3)}, {trc("apertura", "TUBO 4"), tubo(4)},
            {trc("apertura", "TUBO 5"), tubo(5)}, {trc("apertura", "TUBO 6"), tubo(6)}, {trc("apertura", "SFOGO PR."), s.sfoghi}, {trc("apertura", "SFOGO PP."), s.sfoghi},
            {"SIGNAL", signal}, {trc("apertura", "ANTENNA"), antenna}, {trc("apertura", "RADAR"), radar}, {trc("apertura", "CAPSULA"), false}}};   // la camera di salvataggio nella vela
        s.aperture = {};
        std::copy(sue.begin(), sue.end(), s.aperture.begin());
    }
    const double giri_ordinati = c ? c->giri : d.giri();
    s.nodi_ordinati = giri_ordinati >= 0.0 ? giri_ordinati * d.parametri().velocita_max_kn : giri_ordinati * d.parametri().velocita_max_kn * 0.5;
    if (attesa.rotta) s.rotta_ordinata = *attesa.rotta;
    if (attesa.quota_m) s.quota_ordinata = *attesa.quota_m;
    if (attesa.nodi) s.nodi_ordinati = *attesa.nodi;
    s.angolo_max = posto_enh_->angolo();
    s.barra = d.barra_deg();
    s.barra_ordinata = c && !c->rotta ? c->barra_deg : s.barra;
    const Cloche mano = cloche_.value_or(cloche_volute());
    s.volante = mano.volante, s.piani_vela = mano.vela, s.piani_poppa = mano.poppa, s.spinta = mano.vela;
    if (presa_manovra_.cosa == PresaManovra::Cosa::timone) s.volante = presa_manovra_.valore;
    if (presa_manovra_.cosa == PresaManovra::Cosa::piani) s.spinta = presa_manovra_.valore;
    if (presa_manovra_.cosa == PresaManovra::Cosa::leva_unica) s.volante = presa_manovra_.valore, s.spinta = presa_manovra_.piani;
    s.virata_gradi_s = d.rateo_virata_deg_s();
    s.assetto = d.assetto_deg();
    // virando il battello s'inclina verso l'interno (la vela fa da ala): STIMA, 6 gradi a 25 nodi con 2,4 gradi al secondo
    s.sbandamento = rollio_attuale() + std::clamp(0.1 * d.velocita_kn() * d.rateo_virata_deg_s(), -12.0, 12.0);
    s.rateo_quota_m_min = d.rateo_quota_m_s() * 60.0;
    s.cavitazione_kn = sm.velocita_cavitazione_kn;
    s.collaudo_m = sm.quota_max_m;
    s.campana = sm.campana;
    s.risposta = campana_dei_giri(d.giri());
    s.giri = d.giri();

    // i cappucci
    const auto luce = [](bool si) { return si ? Luce::acceso : Luce::spento; };
    const auto corto = [&](const char* k0) {   // Ctrl+G si scrive ^G; i tasti del tastierino col solo numero
        std::string k = tasto_vero(k0);
        if (k.rfind("CTRL+", 0) == 0) k = "^" + k.substr(5);
        constexpr std::string_view TASTIERINO = "TASTIERINO ";   // il nome della mappa, che non cambia con la lingua
        if (k.rfind(TASTIERINO, 0) == 0) k = k.substr(TASTIERINO.size());
        return k.size() > 6 ? std::string() : k;
    };
    const auto albero = [](bool su) { return su ? trc("albero", "SU") : trc("albero", "GIÙ"); };
    const std::string corsa = !pp ? std::string(albero((g->flag54 & 2) != 0)) : pp->stato().danneggiato ? tr("AVARIA") : pp->stato().su ? trc("albero", "SU")
                            : pp->stato().alzata > 0.0 ? forma("%d%%", static_cast<int>(pp->stato().alzata * 100.0)) : std::string(trc("albero", "GIÙ"));
    const bool danni = st_.danni() != nullptr, imbarca = s.assetto_ordinato_t > s.assetto_t + 0.02, espelle = s.assetto_ordinato_t < s.assetto_t - 0.02;
    const int punti = static_cast<int>(m_.punti_di_rotta().size());
    const double periscopica = [&] { UnitaClassica u = *g; u.quota = PostoEnhanced::QUOTA_PERISCOPICA_M; return quota_a_schermo(m_, u); }();
    s.tasti = {{{corto("sfoga"), trc("tasto", "SFOGHI"), s.sfoghi ? trc("tasto", "APERTI") : trc("tasto", "CHIUSI"), danni ? "sfoga" : "", s.sfoghi ? Luce::avviso : s.zavorra[0] < 0.97 || s.zavorra[1] < 0.97 ? Luce::acceso : Luce::spento},
                {corto("compensa_piu"), trc("tasto", "IMBARCA"), forma("+%.1f T", 0.5 * T_M3), danni ? "compensa_piu" : "", imbarca ? Luce::avviso : Luce::spento},
                {corto("compensa_meno"), trc("tasto", "ESPELLI"), forma("-%.1f T", 0.5 * T_M3), danni ? "compensa_meno" : "", espelle ? Luce::avviso : Luce::spento},
                {corto("posati"), trc("tasto", "POSATI"), trc("tasto", "SUL FONDO"), "posati", luce(g->sul_fondo)},
                {corto("periscopio"), trc("tasto", "PERISC."), corsa, "periscopio", pp && pp->stato().danneggiato ? Luce::avviso : luce(periscopio(0) || periscopio(1))},
                {corto("antenna"), trc("tasto", "ANTENNA"), albero(antenna), "antenna", luce(antenna)},
                {corto("radar_giocatore"), trc("tasto", "RADAR"), radar ? trc("tasto", "ACCESO") : trc("tasto", "SPENTO"), m_.con_acustica() ? "radar_giocatore" : "", radar ? Luce::avviso : Luce::spento},
                {corto("silenzio_a_bordo"), trc("tasto", "SILENZIO"), st_.armi().silenzio() ? trc("tasto", "A BORDO") : trc("tasto", "NORMALE"), st_.armi().ricarica_realistica() ? "silenzio_a_bordo" : "", luce(st_.armi().silenzio())},
                {corto("pilota_automatico"), trc("tasto", "PILOTA"), punti == 1 ? std::string(tr("1 PUNTO")) : trf("{} PUNTI", punti), "pilota_automatico", luce(s.spie[0])},
                {corto("quota_periscopica"), trc("tasto", "Q. PERISC."), forma("%.0f M", periscopica), "quota_periscopica", luce(s.spie[1])},
                {corto("quota_150_piedi"), trc("tasto", "150 PIEDI"), forma("%.0f M", PostoEnhanced::QUOTA_150_PIEDI_M), "quota_150_piedi", Luce::spento},
                {corto("barra_zero"), trc("tasto", "TIENI QUI"), trc("tasto", "LA QUOTA"), "barra_zero", Luce::spento},
                {corto("timone_sinistra"), trc("tasto", "BARRA SX"), trc("tasto", "5 GRADI"), "timone_sinistra", luce(s.barra_ordinata < -0.5)},
                {corto("timone_centro"), trc("tasto", "CENTRO"), col_segno(s.barra) + "°", "timone_centro", Luce::spento},
                {corto("timone_dritta"), trc("tasto", "BARRA DR"), trc("tasto", "5 GRADI"), "timone_dritta", luce(s.barra_ordinata > 0.5)},
                {"", trc("tasto", "SCANDAGLIO"), s.sotto_chiglia_m >= 0.0 ? forma("%.0f M", s.sotto_chiglia_m) : std::string(trc("tasto", "UN COLPO")), eco ? "manovra_scandaglio" : "", Luce::spento},
                {corto("barra_su"), trc("tasto", "SALI"), "15 M", "barra_su", Luce::spento},
                {corto("barra_giu"), trc("tasto", "SCENDI"), "15 M", "barra_giu", Luce::spento},
                {corto("immersione_emergenza"), trc("tasto", "IMMERSIONE"), trc("tasto", "EMERGENZA"), "immersione_emergenza", Luce::spento},
                {corto("registro_messaggi"), trc("tasto", "REGISTRO"), trc("tasto", "MESSAGGI"), "registro_messaggi", luce(registro_aperto_)}}};

    if (alfa()) {
        s.tasti[4].nome = "SIGNAL";
        s.tasti[8] = {corto("tan"), "TAN", sm.tan ? trc("tasto", "ATTIVO") : trc("tasto", "SPENTO"), danni ? "tan" : "", luce(sm.tan)};
        s.tasti[10].nome = trc("tasto", "Q. MEDIA");
        if (sm.tan) for (const std::size_t k : {1u, 2u}) s.tasti[k].sotto = trc("tasto", "FA IL TAN"), s.tasti[k].comando.clear();   // con l'assetto automatico a mano non si tocca
    }

    // lo schermo
    const PagineManovra pagine{*this, m_, *g, d, b, s, p.tempo_s};
    static constexpr const char* PAGINE[PAGINE_MANOVRA] = {N_("PROFILO"), N_("ORDINI"), N_("CASSE"), N_("ELICA"), N_("DIARIO")};
    for (int k = 0; k < PAGINE_MANOVRA; ++k) s.linguette.emplace_back(trc("linguetta", PAGINE[k]), pagina_manovra_ == k);
    s.righe = pagina_manovra_ == 0 ? pagine.profilo() : pagina_manovra_ == 1 ? pagine.ordini() : pagina_manovra_ == 2 ? pagine.casse() : pagina_manovra_ == 3 ? pagine.cavitazione() : pagine.diario();

    // la striscia: a destra che cosa fa il punto sotto il mouse
    s.messaggi = {alto(p.missione), p.messaggio, p.barra_titolo, p.barra_dati, alfa() ? tr("CLICCA I QUADRANTI, TRASCINA LA LEVA   1-9 CAMPANE   F11 COMANDI") : tr("CLICCA I QUADRANTI, GIRA LE CLOCHE   1-9 CAMPANE   F11 COMANDI"), tr("F11 COMANDI"), {}};
    if (scelta_ == Scelta::nessuna && mouse_manovra_.first >= 0) {
        using Sotto = ManovraLarga::Zona;   // che cosa sta sotto il puntatore
        const auto q = ManovraLarga::tocco(mouse_manovra_.first, mouse_manovra_.second, alfa());
        std::string dove;
        switch (q.zona) {
            case Sotto::rotta: dove = trf("ACCOSTA PER {}", forma("%03d", sensato(s.prua + q.valore))); break;
            case Sotto::velocita: dove = trf("GIRI PER {} NODI", intero(q.valore)); break;
            case Sotto::quota: dove = trf("PRENDI {} METRI", intero(q.valore / 5.0) * 5); break;
            case Sotto::timone: dove = trf("BARRA A {}°", col_segno(intero(q.valore / 5.0) * 5)); break;
            case Sotto::telegrafo: dove = trf("MACCHINE: {}", tr(PostoEnhanced::nome_campana(intero(q.valore)))); break;
            case Sotto::cloche: dove = q.quale == 2 ? tr("AVANTI SCENDE, INDIETRO SALE, DI LATO ACCOSTA. LASCIA: TIENE LA QUOTA") : q.quale ? tr("TRASCINA IN TONDO: LA BARRA") : tr("SU: PRUA GIÙ   GIÙ: PRUA SU   LASCIA: TIENE LA QUOTA"); break;
            case Sotto::leva: dove = alfa() ? (coperchio_poks_s_ > 0.0 ? tr("PREMI: SOFFIA TUTTE LE CASSE") : tr("ALZA IL COPERCHIO DEL SOFFIAGGIO D'EMERGENZA")) : tr("TIRA LA LEVA IN GIÙ: SOFFIA TUTTE LE CASSE"); break;
            case Sotto::manopola: dove = q.quale == 0 ? tr("ROTELLA: LA ROTTA ORDINATA") : q.quale == 1 ? tr("ROTELLA: LA QUOTA ORDINATA") : tr("ROTELLA: L'ANGOLO MASSIMO"); break;
            case Sotto::assetto: dove = trf("ASSETTO A {} TONNELLATE", col_segno(q.valore, 1)); break;
            case Sotto::modo:
                dove = q.verso == 0 ? (q.quale ? tr("PROFONDITA' A MANO: IN PIANO, POI LA LEVA") : tr("ROTTA A MANO: TIMONE AL CENTRO, POI LA LEVA"))
                     : q.verso == 1 ? (q.quale ? tr("IN AUTOMATICO: TIENE LA QUOTA DI ADESSO") : tr("IN AUTOMATICO: TIENE LA ROTTA DI ADESSO"))
                     : q.quale ? tr("LA QUOTA DI OGNI TAPPA DEL PROGRAMMA") : tr("IL PROGRAMMA DAI PUNTI DI ROTTA DELLA CARTA");
                break;
            default: break;
        }
        if (!dove.empty()) s.messaggi.aiuto = s.messaggi.breve = dove;
    }
    if (scelta_ == Scelta::bersaglio)
        for (std::size_t k = 0; k < candidati_.size(); ++k)
            s.messaggi.scelte.emplace_back(std::string(1, candidati_[k].first ? candidati_[k].first : 'X'), static_cast<int>(k) == zona_);
    if (registro_aperto_) s.registro = &registro_;
    if (const RicevitoreIntercettazione* r = m_.con_acustica() ? m_.intercettatore_giocatore() : nullptr; r && r->allarme() != Allarme::nessuno) {
        s.allarme_rosso = r->allarme() == Allarme::siluro_in_acquisizione;
        s.allarme = alto(nome_allarme(r->allarme())) + "   " + tasto_vero("intercettazione");
        s.allarme_acceso = static_cast<long>(ora * (s.allarme_rosso ? 4.0 : 2.0)) % 2 == 0;
    }
    manovra_larga_->disegna(t, s, &aree_vista_);
}

void InterfacciaMissione::manda_attesa_manovra() {
    AttesaManovra a = std::move(attesa_manovra_);
    attesa_manovra_ = {};
    if (!posto_enh_ || !m_.giocatore()) return;
    const double t = m_.tempo();
    if (a.rotta) ordina({t, TipoOrdine::accosta_per, sensato(*a.rotta) * 1.0, 15.0, 0});
    if (a.quota_m) ordina(posto_enh_->quota_diretta(quota_da_schermo(m_, *m_.giocatore(), *a.quota_m), t));
    if (a.nodi) ordina(posto_enh_->giri_diretti(*a.nodi, t));
}

void InterfacciaMissione::lascia_manovra_larga() {
    if (attesa_manovra_.rotta || attesa_manovra_.quota_m || attesa_manovra_.nodi) manda_attesa_manovra();
    if ((presa_manovra_.cosa == PresaManovra::Cosa::piani && presa_manovra_.mossa) || presa_manovra_.in_lungo) azione_posto(Azione::barra_zero);   // nessuno spinge piu'
    coperchio_poks_s_ = 0.0;
    presa_manovra_ = {};
    cloche_.reset();
}

// Il modo che vale davvero: chi da' barra o angolo governa a mano, chi chiede una rotta o una quota e' in automatico
int InterfacciaMissione::modo_boksit_mostrato(int asse) const {
    const auto& c = st_.comandi_dinamica();
    const bool programma = st_.modo_boksit(asse) == ModoBoksit::programma;
    if (asse == 0) return m_.pilota_automatico() ? 2 : c ? (c->rotta ? 1 : 0) : 1;
    return c && !c->quota_m ? 0 : programma ? 2 : 1;
}

// I tasti dei modi: oltre al modo danno l'ordine che lo rende vero (a mano la barra al centro o in piano, in automatico la rotta
// o la quota di adesso)
void InterfacciaMissione::imposta_modo_boksit(int asse, int modo) {
    const DinamicaSottomarino& d = *m_.dinamica(m_.giocatore()->id);
    const double t = m_.tempo();
    if (asse == 0) attesa_manovra_.rotta.reset();
    else attesa_manovra_.quota_m.reset();
    if (asse == 0 && modo == 2) { comando_alfa("boksit_tappa"); if (m_.punti_di_rotta().empty()) ordina({t, TipoOrdine::modo_boksit, 2.0, 0.0, 0}); return; }   // senza punti lo dice la stazione
    ordina({t, TipoOrdine::modo_boksit, static_cast<double>(modo), 0.0, asse});
    if (asse == 0) {
        if (modo == 0) ordina(posto_enh_->barra_diretta(0, t));
        else ordina({t, TipoOrdine::accosta_per, sensato(d.rotta()) * 1.0, 15.0, 0});
    } else if (modo == 0) ordina({t, TipoOrdine::angolo_immersione, 0.0, 0.0, 0});
    else if (modo_boksit_mostrato(1) == 0 || modo == 1) azione_posto(Azione::barra_zero);
}

// Il mouse sul pannello: un clic su un quadrante ordina quel valore, il telegrafo la campana toccata; le cloche e le leve del
// soffiaggio si trascinano; la rotella gira la manopola che sta sotto
void InterfacciaMissione::comandi_manovra_larga(const Comandi& c, double dt) {
    using Sotto = ManovraLarga::Zona;   // che cosa sta sotto il puntatore
    namespace pb_ = posti_boksit;
    const bool sovietico = alfa();
    const auto tocco = [&](int x, int y) { return ManovraLarga::tocco(x, y, sovietico); };
    coperchio_poks_s_ = std::max(0.0, coperchio_poks_s_ - dt);
    PostoEnhanced& posto = *posto_enh_;
    const auto* g = m_.giocatore();
    const DinamicaSottomarino& d = *m_.dinamica(g->id);
    const auto& cd = st_.comandi_dinamica();
    const double t = m_.tempo();
    if (tempo_disegno_ >= 0.0) {   // in finestra il cappuccio va giu'
        for (const auto& k : c.nominati) {
            static const std::pair<const char*, int> TASTI[] = {{"sfoga", 0}, {"compensa_piu", 1}, {"compensa_meno", 2}, {"radar_giocatore", 6}, {"manovra_scandaglio", 15}, {"registro_messaggi", 19}, {"tan", 8}};
            for (const auto& [nome, n] : TASTI) if (k == nome) manovra_larga_->premi(n);
        }
        for (const Azione a : c.azioni) {
            static constexpr std::pair<Azione, int> TASTI[] = {{Azione::posati, 3}, {Azione::periscopio, 4}, {Azione::antenna, 5}, {Azione::pilota_automatico, 8}, {Azione::quota_periscopica, 9},
                                                               {Azione::quota_150_piedi, 10}, {Azione::barra_zero, 11}, {Azione::timone_sinistra, 12}, {Azione::timone_centro, 13},
                                                               {Azione::timone_dritta, 14}, {Azione::barra_su, 16}, {Azione::barra_giu, 17}, {Azione::immersione_emergenza, 18}};
            for (const auto& [azione, n] : TASTI) if (a == azione && !(sovietico && n == 8)) manovra_larga_->premi(n);
        }
        if (c.silenzio) manovra_larga_->premi(7);
    }
    mouse_manovra_ = c.mouse;
    // un ordine a mano sulla stessa cosa toglie quello che aspetta
    for (const Azione a : c.azioni) {
        if (a == Azione::barra_su || a == Azione::barra_giu || a == Azione::barra_zero || a == Azione::quota_periscopica || a == Azione::quota_150_piedi) attesa_manovra_.quota_m.reset();
        if (a == Azione::telegrafo_avanti || a == Azione::telegrafo_indietro) attesa_manovra_.nodi.reset();
        if (a == Azione::timone_sinistra || a == Azione::timone_dritta || a == Azione::timone_centro) attesa_manovra_.rotta.reset();
    }
    const auto barra = [&](int gradi) { attesa_manovra_.rotta.reset(); ordina(posto.barra_diretta(gradi, t)); };
    const auto campana = [&](int n) { attesa_manovra_.nodi.reset(); if (n != posto.campana() || !cd || std::fabs(campana_dei_giri(cd->giri) - n) > 0.02) ordina(posto.campana_diretta(n, t)); };
    const auto aspetta = [&] { attesa_manovra_.fra_s = tempo_disegno_ >= 0.0 ? ATTESA_S : 0.0; };
    const auto rotta = [&](double r) { attesa_manovra_.rotta = normalizza_360(std::round(r)); aspetta(); };
    const auto quota = [&](double q) { attesa_manovra_.quota_m = std::clamp(std::round(q), 0.0, std::max(quota_collaudo_, 450.0)); aspetta(); };
    const auto nodi = [&](double v) { attesa_manovra_.nodi = std::clamp(std::round(v), pm_::VELOCITA_MIN, std::min(sovietico ? pb_::VELOCITA_MAX : pm_::VELOCITA_MAX, d.parametri().velocita_max_kn)); aspetta(); };
    // da dove parte una manopola: l'ordine che aspetta, quello dato, o com'e' il battello
    const auto rotta_di = [&] { return attesa_manovra_.rotta.value_or(cd && cd->rotta ? *cd->rotta : d.rotta()); };
    const auto quota_di = [&] {
        UnitaClassica u = *g;
        u.quota = cd && cd->quota_m ? *cd->quota_m : d.quota_m();
        return attesa_manovra_.quota_m.value_or(quota_a_schermo(m_, u));
    };
    const auto nodi_di = [&] { return attesa_manovra_.nodi.value_or((cd ? cd->giri : d.giri()) * d.parametri().velocita_max_kn * (cd && cd->giri < 0.0 ? 0.5 : 1.0)); };
    const auto angolo = [&](int passi) {   // vale per l'ordine di quota in corso e per i prossimi
        const double prima = posto.angolo();
        posto.angolo(prima + 5.0 * passi);
        if (posto.angolo() != prima && cd && cd->quota_m && std::fabs(*cd->quota_m - d.quota_m()) > 2.0) attesa_manovra_.quota_m = quota_di(), aspetta();
    };
    const auto gira = [&](int quale, int scatti, double fine, double grosso) {
        const double p = (c.veloce ? grosso : fine) * scatti;
        if (quale == 0) rotta(rotta_di() + p);
        else if (quale == 1) quota(quota_di() + p);
        else angolo(scatti);
    };
    if (c.tab) pagina_manovra_ = ((pagina_manovra_ + c.tab) % PAGINE_MANOVRA + PAGINE_MANOVRA) % PAGINE_MANOVRA;
    if (c.minuti) angolo(c.minuti);                   // [ ]: l'angolo massimo
    for (const int n : c.cifre) if (n >= 1 && n <= PostoEnhanced::CAMPANE) campana(n - 1);
    for (const auto& k : c.nominati) {
        if (k.rfind("manovra_pagina_", 0) == 0) pagina_manovra_ = std::clamp(std::atoi(k.c_str() + 15), 0, PAGINE_MANOVRA - 1);
        if (k == "manovra_scandaglio") ordina({t, TipoOrdine::ecoscandaglio_ping});
    }
    const auto attorno = [](int x, int y) { return gradi(std::atan2(x + 0.5 - pm_::CLOCHE_X[1], pm_::CLOCHE_Y - y - 0.5)); };
    auto& q = presa_manovra_;
    for (const auto& [x, y] : c.clic) {
        const auto z = tocco(x, y);
        q = {};
        switch (z.zona) {
            case Sotto::rotta: rotta(d.rotta() + z.valore), manda_attesa_manovra(); break;
            case Sotto::velocita: nodi(z.valore), manda_attesa_manovra(); break;
            case Sotto::quota: quota(5.0 * std::round(z.valore / 5.0)), manda_attesa_manovra(); break;
            case Sotto::timone: barra(intero(z.valore / 5.0) * 5); break;
            case Sotto::telegrafo: campana(intero(z.valore)); break;
            case Sotto::manopola: gira(z.quale, z.verso, 5.0, 25.0); break;
            case Sotto::modo: imposta_modo_boksit(z.quale, z.verso); break;
            case Sotto::cloche: {
                if (z.quale == 2) { q = {PresaManovra::Cosa::leva_unica, x, y, x, y, 0.0, 0.0, false}; break; }
                const double ora = z.quale ? (cd && !cd->rotta ? cd->barra_deg : d.barra_deg()) : 0.0;
                q = {z.quale ? PresaManovra::Cosa::timone : PresaManovra::Cosa::piani, x, y, x, y, ora, z.quale ? ora : 1e9, false};
                break;
            }
            case Sotto::leva:
                if (sovietico) {   // il primo tocco alza il coperchio, il secondo soffia; poi ricade da solo
                    if (coperchio_poks_s_ > 0.0) coperchio_poks_s_ = 0.0, azione_posto(Azione::emersione_emergenza);
                    else coperchio_poks_s_ = COPERCHIO_S;
                } else q = {PresaManovra::Cosa::leva, x, y, x, y, 0.0, 0.0, false}; break;
            case Sotto::assetto:
                if (st_.danni()) {
                    const auto* sc = st_.danni()->sottomarino(g->id);
                    const double obiettivo = sc && sc->danni ? sc->danni->assetto_obiettivo_m3() : 0.0, m3 = std::round((z.valore / T_M3 - obiettivo) * 2.0) / 2.0;
                    if (std::fabs(m3) > 0.1) ordina({t, TipoOrdine::compensa, m3, 0.0, 0});
                }
                break;
            default: break;
        }
    }
    if (q.cosa != PresaManovra::Cosa::niente) {
        const auto [x, y] = c.mouse;
        if (x >= 0) {
            q.mossa = q.mossa || std::hypot(x - q.x0, y - q.y0) > 3.0;
            if (q.mossa && q.cosa == PresaManovra::Cosa::timone) {   // la cloche segue la mano attorno al mozzo
                q.valore = std::clamp(q.valore + normalizza_180(attorno(x, y) - attorno(q.x, q.y)) / pm_::VOLANTE_PER_GRADO, -35.0, 35.0);
                if (const int b = intero(q.valore / 5.0) * 5; b != intero(q.ordinato)) q.ordinato = b, barra(b);
            }
            if (q.mossa && q.cosa == PresaManovra::Cosa::piani) {   // avanti (in su) la prua scende, indietro sale
                q.valore = std::clamp((q.y0 - y) * 0.45, -SPINTA_MAX, SPINTA_MAX);
                const double ang = std::clamp(5.0 * std::round(q.valore * posto.angolo() / SPINTA_MAX / 5.0), -posto.angolo(), posto.angolo());
                if (std::fabs(ang - q.ordinato) > 0.1) q.ordinato = ang, attesa_manovra_.quota_m.reset(), ordina({t, TipoOrdine::angolo_immersione, ang, 0.0, 0});
            }
            if (q.mossa && q.cosa == PresaManovra::Cosa::leva_unica) {   // in avanti si scende, di lato si accosta: ognuno solo se la leva ci va
                const double gradi_barra = std::clamp((x - q.x0) * 0.7, -LEVA_BARRA, LEVA_BARRA), piani = std::clamp((q.y0 - y) * 0.45, -SPINTA_MAX, SPINTA_MAX);
                q.valore = gradi_barra, q.piani = piani;
                if (const int b = intero(gradi_barra / 5.0) * 5; b != intero(q.ordinato)) q.ordinato = b, q.di_lato = true, barra(b);
                const double ang = std::clamp(5.0 * std::round(piani * posto.angolo() / SPINTA_MAX / 5.0), -posto.angolo(), posto.angolo());
                if (std::fabs(ang - q.angolo) > 0.1) q.angolo = ang, q.in_lungo = true, attesa_manovra_.quota_m.reset(), ordina({t, TipoOrdine::angolo_immersione, ang, 0.0, 0});
            }
            if (q.cosa == PresaManovra::Cosa::leva && y - q.y0 >= 18) {   // la leva e' tirata: aria alle casse
                q = {};
                azione_posto(Azione::emersione_emergenza);
            }
            q.x = x, q.y = y;
        }
        if (!c.premuto || !c.rilascio.empty()) {
            const PresaManovra fine = q;
            q = {};
            if (fine.cosa == PresaManovra::Cosa::timone && !fine.mossa) {   // un tocco: uno scatto da quella parte, sul mozzo al centro
                const int dx = fine.x0 - pm_::CLOCHE_X[1];
                azione_posto(std::abs(dx) <= 22 ? Azione::timone_centro : dx > 0 ? Azione::timone_dritta : Azione::timone_sinistra);
            }
            if (fine.cosa == PresaManovra::Cosa::leva_unica) {   // la molla la riporta al centro: barra a zero, e si tiene la quota di li'
                if (fine.di_lato && intero(fine.ordinato) != 0) barra(0);
                if (fine.in_lungo) azione_posto(Azione::barra_zero);
                if (!fine.mossa) {
                    const int dx = fine.x0 - pb_::LEVA_X, dy = fine.y0 - pb_::LEVA_Y;
                    if (std::hypot(dx, dy) <= 20.0) azione_posto(Azione::timone_centro);
                    else if (std::abs(dx) > std::abs(dy)) azione_posto(dx > 0 ? Azione::timone_dritta : Azione::timone_sinistra);
                    else azione_posto(dy < 0 ? Azione::barra_giu : Azione::barra_su);
                }
            }
            if (fine.cosa == PresaManovra::Cosa::piani) azione_posto(fine.mossa ? Azione::barra_zero : fine.y0 < pm_::CLOCHE_Y ? Azione::barra_giu : Azione::barra_su);
        }
    }
    if (c.rotella && c.mouse.first >= 0) {
        auto z = tocco(c.mouse.first, c.mouse.second);
        if (z.zona == Sotto::nessuna && sovietico) {
            for (const auto& [cx, cy] : {std::pair{pb_::VELOCITA_X, pb_::VELOCITA_Y}, {pb_::ROTTA_X, pb_::QUADRANTI_Y}, {pb_::QUOTA_X, pb_::QUADRANTI_Y}})
                if (std::hypot(c.mouse.first - cx, c.mouse.second - cy) < 10.0) z = tocco(cx, cy - 20);
        } else if (z.zona == Sotto::nessuna)          // sul perno dell'ago non c'e' un valore da toccare, ma la rotella gira lo strumento
            for (const int cx : {pm_::VELOCITA_X, pm_::ROTTA_X, pm_::QUOTA_X})
                if (std::hypot(c.mouse.first - cx, c.mouse.second - pm_::QUADRANTI_Y) < 10.0) z = ManovraLarga::tocco(cx, pm_::QUADRANTI_Y - 20);
        const int verso = c.rotella > 0 ? 1 : -1;
        switch (z.zona) {
            case Sotto::rotta: gira(0, c.rotella, 1.0, 10.0); break;
            case Sotto::quota: gira(1, -c.rotella, 5.0, 25.0); break;   // in avanti si sale
            case Sotto::velocita: nodi(nodi_di() + c.rotella * (c.veloce ? 5.0 : 1.0)); break;
            case Sotto::manopola: gira(z.quale, c.rotella, z.quale ? 5.0 : 1.0, z.quale ? 25.0 : 10.0); break;
            case Sotto::telegrafo: campana(std::clamp(posto.campana() + verso, 0, PostoEnhanced::CAMPANE - 1)); break;
            case Sotto::timone: azione_posto(verso > 0 ? Azione::timone_dritta : Azione::timone_sinistra); break;
            case Sotto::cloche: azione_posto(z.quale ? (verso > 0 ? Azione::timone_dritta : Azione::timone_sinistra) : (verso > 0 ? Azione::barra_giu : Azione::barra_su)); break;
            case Sotto::schermo: pagina_manovra_ = std::clamp(pagina_manovra_ - verso, 0, PAGINE_MANOVRA - 1); break;
            default: break;
        }
    }
    if (attesa_manovra_.rotta || attesa_manovra_.quota_m || attesa_manovra_.nodi)
        if ((attesa_manovra_.fra_s -= dt) <= 0.0) manda_attesa_manovra();
    // le cloche e i piani hanno la loro inerzia
    if (tempo_disegno_ >= 0.0) {
        const Cloche v = cloche_volute();
        if (!cloche_) cloche_ = v;
        const auto verso = [](double& x, double a, double passo) { x += std::clamp(a - x, -passo, passo); };
        verso(cloche_->volante, v.volante, VOLANTE_GRADI_S * dt);
        verso(cloche_->vela, v.vela, PIANI_GRADI_S * dt);
        verso(cloche_->poppa, v.poppa, PIANI_GRADI_S * dt);
        if (q.cosa == PresaManovra::Cosa::timone && q.mossa) cloche_->volante = q.valore;
    }
}

}  // namespace m688
