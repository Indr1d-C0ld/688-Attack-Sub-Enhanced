// La postazione Carta a 960x540 dentro la partita (roadmap 40): quello che il tavolo mostra (app/carta_larga) preso dalla
// missione, le pagine dello schermo del plottaggio, i comandi del mouse. I tasti e gli strumenti sono quelli della stazione
// Navigazione di sempre (interfaccia.cpp); qui niente cambia la simulazione, se non attraverso gli stessi ordini.
#include <algorithm>
#include <cmath>
#include <cstdio>

#include "carta.hpp"
#include "carta_larga.hpp"
#include "grafica/etichetta_tasti.hpp"
#include "interfaccia.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "sonar_interni.hpp"
#include "stazione_radio.hpp"
#include "vista_fondale.hpp"

namespace m688 {

namespace po = posti_carta;
using Luce = StatoCartaLarga::Luce;

namespace {

constexpr larga::Rampa fosf{po::I_FOSFORO, po::N_FOSFORO};
constexpr int SX = 6, DX = po::SCHERMO.w - 6, LARGA = DX - SX;   // i margini delle pagine
constexpr double PRESA_PX = 10.0;                                 // quanto vicino deve cadere un clic a un contatto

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
std::string ora_z(double s, bool secondi = false) {
    const int q = static_cast<int>(std::fmod(std::fmod(s, 86400.0) + 86400.0, 86400.0));
    return secondi ? forma("%02d:%02d:%02dZ", q / 3600, q / 60 % 60, q % 60) : forma("%02d%02dZ", q / 3600, q / 60 % 60);
}
std::string gradi_primi(double g, bool latitudine) {
    const double a = std::fabs(g);
    int gradi = static_cast<int>(a), decimi = static_cast<int>(std::lround((a - gradi) * 600.0));
    if (decimi == 600) ++gradi, decimi = 0;
    return forma(latitudine ? "%02d°%02d.%d'%c" : "%03d°%02d.%d'%c", gradi, decimi / 10, decimi % 10, latitudine ? (g >= 0 ? 'N' : 'S') : (g >= 0 ? 'E' : 'W'));
}
int sul_vetro(std::uint8_t ega) { return ega >= 1 && ega <= 6 ? ega + 8 : ega; }   // i colori scuri dell'EGA, chiari sul vetro
int sensato(double gradi) { return static_cast<int>(std::lround(normalizza_360(gradi))) % 360; }

VoceSchermo voce(int x, std::string s, double forza = 0.80) { VoceSchermo v; v.x = x; v.testo = std::move(s); v.forza = forza; return v; }
VoceSchermo destra(int x, std::string s, double forza = 0.92) { auto v = voce(x, std::move(s), forza); v.destra = true; return v; }
VoceSchermo tinta(VoceSchermo v, int colore) { v.colore = colore; return v; }
VoceSchermo grande(VoceSchermo v) { v.grande = true; return v; }
RigaSchermo riga(std::vector<VoceSchermo> v, int alta = 11) { RigaSchermo r; r.voci = std::move(v); r.alta = alta; return r; }
RigaSchermo filo() { RigaSchermo r; r.filo = true; return r; }
RigaSchermo coppia(const char* nome, std::string valore) { return riga({voce(SX, nome, 0.55), destra(DX, std::move(valore))}); }
RigaSchermo comando(std::string testo, std::string c) { auto r = riga({voce(SX, std::move(testo), 0.62)}); r.comando = std::move(c); return r; }

const char* sigla_sensore(const std::string& id) {
    if (id == "bqq5_sfera") return tr("SFERA");
    if (id == "tb16") return "TB-16";
    if (id == "wlr9") return "WLR-9";
    if (id == "vista") return tr("VISTA");
    if (id == "esm") return "ESM";
    if (id == "radar") return "RADAR";
    return "";
}
// per le colonne strette dello schermo: gli stessi nomi e motivi del menu (interfaccia.cpp), in 14-16 lettere
std::string punto_nave_corto(const std::string& id) {
    return id == "radar_costa" ? trc("punto nave", "RADAR COSTIERO") : id == "visivo" ? trc("punto nave", "VISIVO, COSTA") : nome_punto_nave(id);
}
const char* motivo_corto(MotivoPuntoNave m) {
    switch (m) {
        case MotivoPuntoNave::nessuno: return "";
        case MotivoPuntoNave::marina: return trc("punto nave", "DI ALTRA MARINA");
        case MotivoPuntoNave::anno: return trc("punto nave", "NON IN SERVIZIO");
        case MotivoPuntoNave::opzione: return trc("punto nave", "OPZIONE 1990+");
        case MotivoPuntoNave::copertura: return tr("FUORI COPERTURA");
        case MotivoPuntoNave::quota: return tr("TROPPO PROFONDI");
        case MotivoPuntoNave::velocita: return tr("TROPPO VELOCI");
        case MotivoPuntoNave::albero: return trc("punto nave", "ANTENNA GIÙ");
        case MotivoPuntoNave::filo: return tr("SERVE IL FILO");
        case MotivoPuntoNave::cielo: return tr("CIELO COPERTO");
        case MotivoPuntoNave::notte: return trc("punto nave", "TROPPA LUCE");
        case MotivoPuntoNave::costa: return trc("punto nave", "COSTA LONTANA");
        case MotivoPuntoNave::fari: return trc("punto nave", "NESSUN FARO");
    }
    return "";
}
// «CACCIATORPEDINIERE CLASSE FORREST SHERMAN» o «FORREST SHERMAN CLASS DESTROYER»: nella tabella solo la classe
std::string classe_breve(const std::string& titolo) {
    if (const auto k = titolo.find("CLASSE "); k != std::string::npos) return titolo.substr(k + 7);
    if (const auto k = titolo.find(" CLASS"); k != std::string::npos && k > 0) return titolo.substr(0, k);
    return titolo;
}
std::string attivo(double periodo_min) { return periodo_min > 0.0 ? trf("OGNI {} MIN", static_cast<int>(periodo_min)) : std::string(tr("A COMANDO")); }

}  // namespace

// Le pagine: ognuna una lista di righe per CartaLarga::schermo
struct PagineCarta {
    using S = InterfacciaMissione::StrumentoCarta;
    const InterfacciaMissione& i;
    const Missione& m;
    const CartaGiocatore& c;
    const UnitaClassica& g;
    const Font& f;   // il 5x7, per andare a capo
    Vec2 qui;        // dove il battello crede di essere
    double ora_giorno(double t) const { return c.ora_inizio_s + t; }
    const Fondale* carta() const { return m.fondale_carta(c.urss ? Parte::urss : Parte::nato); }
    std::optional<Geografiche> geografiche(Vec2 p) const {
        const Fondale* q = carta();
        if (!q || !q->georeferenziato()) return std::nullopt;
        return q->geografiche(p);
    }
    void a_capo(std::vector<RigaSchermo>& r, const std::string& testo, int colore = -1, double forza = 0.80) const {
        for (const auto& x : StazioneRadio::a_capo(f, testo, LARGA)) r.push_back(riga({tinta(voce(SX, x, forza), colore)}, 10));
    }
    std::optional<Cpa> cpa_con(int id) const {
        const auto ct = g.contatti.find(id);
        const BarraBersaglio bb = barra_bersaglio(m, id);
        if (!bb.dati || ct == g.contatti.end()) return std::nullopt;
        return cpa(g.pos, vettore(g.rotta, m.metri_al_secondo(g.velocita)), ct->second.pos_stimata, vettore(bb.rotta, m.metri_al_secondo(bb.velocita_kn)));
    }

    std::vector<RigaSchermo> contatti() const {
        std::vector<RigaSchermo> r;
        const auto lista = i.segni();
        const int bersaglio = i.st_.armi().bersaglio();
        if (lista.empty()) {
            r.push_back(riga({voce(SX, tr("NESSUN CONTATTO"), 0.62)}));
            return r;
        }
        r.push_back(riga({voce(18, trc("carta", "CONTATTO"), 0.6), destra(114, trc("carta", "RIL"), 0.6), destra(148, "NM", 0.6), destra(DX, trc("carta", "SENSORE"), 0.6)}, 10));
        const std::size_t posti = bersaglio >= 0 ? 6 : 11;
        std::size_t messi = 0;
        for (const auto& s : lista) {
            if (messi == posti) { r.push_back(riga({voce(18, trf("E ALTRI {}", static_cast<int>(lista.size() - messi)), 0.5)}, 10)); break; }
            ++messi;
            const BarraBersaglio bb = barra_bersaglio(m, s.id);
            const bool traccia = s.traccia() && s.lettera;
            const std::string nome = i.nome_breve(bb);   // il tipo per esteso e' sotto
            RigaSchermo q = riga({tinta(voce(SX, traccia ? std::string(1, s.lettera) : "X"), sul_vetro(colore_segno(s))), voce(18, larga::entro(f, nome, 74), s.id == bersaglio ? 1.0 : 0.80),
                                  destra(114, forma("%03d", sensato(s.rilevamento))), destra(148, traccia ? forma("%.1f", distanza(g.pos, s.pos_stimata) / MIGLIO) : "--"),
                                  destra(DX, sigla_sensore(s.sensore), 0.55)});
            q.comando = "carta_contatto_" + std::to_string(s.id);
            q.scelta = s.id == bersaglio;
            r.push_back(std::move(q));
        }
        if (bersaglio < 0) return r;
        // il bersaglio delle armi: quello che dice la barra, con gli stessi errori di lettura
        const BarraBersaglio bb = barra_bersaglio(m, bersaglio);
        if (bb.titolo == BarraBersaglio::Titolo::nessuno) return r;
        r.push_back(filo());
        a_capo(r, i.titolo_contatto(bb), -1, 1.0);
        const auto& b = i.barra_;
        const bool letti = b.bersaglio == bersaglio && b.validi;
        r.push_back(riga({voce(SX, trc("carta", "ROTTA"), 0.5), voce(44, forma("%03d°", sensato(bb.rotta)), 0.92), voce(80, tr("NODI"), 0.5), voce(110, letti ? forma("%.0f", b.velocita) : "--", 0.92),
                          voce(132, trc("carta", "QUOTA"), 0.5), destra(DX, letti ? forma("%.0f M", b.quota * 0.3048) : "--")}));
        if (const auto k = cpa_con(bersaglio); k && k->tempo_s > 0.0)
            r.push_back(riga({voce(SX, "CPA", 0.5), voce(28, forma("%.1f NM", k->distanza_m / MIGLIO), 0.92), voce(82, trf("FRA {} MIN", static_cast<int>(std::lround(k->tempo_s / 60.0))), 0.80), destra(DX, forma("%03d°", sensato(k->rilevamento)))}));
        else r.push_back(riga({voce(SX, k ? tr("CPA PASSATO") : tr("CPA: SERVE LA DISTANZA"), 0.55)}));
        return r;
    }

    std::vector<RigaSchermo> rotta() const {
        std::vector<RigaSchermo> r;
        const auto& punti = m.punti_di_rotta();
        const double v = m.metri_al_secondo(g.velocita);
        r.push_back(riga({voce(SX, trc("carta", "PILOTA AUTOMATICO"), 0.55), tinta(destra(DX, m.pilota_automatico() ? tr("INSERITO") : tr("DISINSERITO")), m.pilota_automatico() ? colori::VERDE_CHIARO : colori::GIALLO)}));
        r.back().comando = "pilota_automatico";
        r.push_back(filo());
        if (punti.empty()) {
            a_capo(r, tr("NESSUN PUNTO DI ROTTA. W NE METTE UNO SULLA CARTA."), -1, 0.62);
            return r;
        }
        r.push_back(riga({voce(SX, trc("carta", "PUNTO"), 0.6), destra(82, trc("carta", "RIL"), 0.6), destra(122, "NM", 0.6), destra(DX, trc("carta", "ARRIVO"), 0.6)}, 10));
        Vec2 da = qui;
        double somma = 0.0;
        for (std::size_t k = 0; k < punti.size(); ++k) {
            const double d = distanza(da, punti[k]);
            somma += d;
            if (k < 9)
                r.push_back(riga({voce(SX + 6, std::to_string(k + 1), k ? 0.80 : 1.0), destra(82, forma("%03d", sensato(rilevamento(da, punti[k])))), destra(122, forma("%.1f", d / MIGLIO)),
                                  destra(DX, v > 0.3 ? ora_z(ora_giorno(m.tempo() + somma / v)) : "----")}));
            da = punti[k];
        }
        r.push_back(filo());
        r.push_back(coppia(trc("carta", "IN TUTTO"), forma("%.1f NM", somma / MIGLIO) + (v > 0.3 ? "  " + forma("%d H %02d MIN", static_cast<int>(somma / v) / 3600, static_cast<int>(somma / v) / 60 % 60) : "")));
        r.push_back(comando(trf("{} AGGIUNGE UN PUNTO", i.tasto_vero("punto_di_rotta")), "punto_di_rotta"));
        r.push_back(comando(trf("{} TOGLIE L'ULTIMO", i.tasto_vero("cancella_punto")), "cancella_punto"));
        return r;
    }

    std::vector<RigaSchermo> nave() const {
        std::vector<RigaSchermo> r;
        if (const auto q = geografiche(qui)) {
            r.push_back(riga({grande(voce(SX, gradi_primi(q->lat, true), 0.95)), grande(destra(DX, gradi_primi(q->lon, false), 0.95))}, 14));
        }
        if (m.con_navigazione()) {
            if (const auto e = m.ellisse_navigazione(g.id, ELLISSE_95)) r.push_back(coppia(trc("carta", "ERRORE AL 95%"), forma("+-%.1f NM", e->maggiore_m / MIGLIO)));
            const Missione::EsitoPuntoNave* ultimo = nullptr;
            for (const auto& x : m.punti_nave()) if (x.fatto) ultimo = &x;
            r.push_back(coppia(trc("carta", "ULTIMO PUNTO NAVE"), ultimo ? larga::entro(f, punto_nave_corto(ultimo->tipo), 60) + " " + ora_z(ora_giorno(ultimo->t)) : std::string(tr("NESSUNO"))));
            if (const auto pn = m.punto_nave_in_corso(); pn && pn->in_corso)
                r.push_back(riga({tinta(voce(SX, nome_punto_nave(pn->tipo) + "  " + (pn->attesa_s > 0.0 ? trf("FRA {} MIN", static_cast<int>(std::ceil(pn->attesa_s / 60.0))) : trf("ANCORA {} S", static_cast<int>(std::ceil(pn->rimasto_s))))), colori::GIALLO)}));
            r.push_back(comando(trf("{}: I PUNTI NAVE POSSIBILI", i.tasto_vero("punto_nave")), "punto_nave"));
        } else {
            r.push_back(coppia(trc("carta", "POSIZIONE"), trc("carta", "ESATTA")));
        }
        r.push_back(filo());
        const auto numero = [](double v) { return v > 0.0 && v < 12000.0 ? forma("%.0f M", v) : std::string("--"); };
        const Fondale* q = carta();
        r.push_back(coppia(trc("carta", "FONDO SULLA CARTA"), q ? numero(q->profondita(qui)) : "--"));
        if (const auto e = m.ecoscandaglio(g.id)) {
            r.push_back(coppia(trc("carta", "FONDO MISURATO"), e->ultimo && e->ultimo->eco ? numero(e->ultimo->fondo_m) + "  " + ora_z(ora_giorno(e->ultimo->t)) : "--"));
            r.push_back(coppia(tr("ECOSCANDAGLIO"), attivo(e->periodo_min)));
        }
        r.push_back(coppia(trc("carta", "ISOBATA DI SICUREZZA"), numero(c.contorno_sicurezza_m)));
        r.push_back(filo());
        if (q) r.push_back(coppia(trc("carta", "FOGLIO"), larga::entro(f, alto(m.teatro()) + (q->carta_epoca() ? "  " + trf("ED. {}", q->edizione()) : ""), 140)));
        r.push_back(coppia(trc("carta", "LARGHEZZA DEL FOGLIO"), forma("%.0f NM", i.vista_del_foglio().metri_per_pixel * po::CARTA.w / MIGLIO)));
        return r;
    }

    std::vector<RigaSchermo> meteo() const {
        std::vector<RigaSchermo> r;
        const Meteo* me = m.meteo();
        if (!me) { r.push_back(riga({voce(SX, tr("NESSUN BOLLETTINO"), 0.62)})); return r; }
        const double t = m.tempo(), emesso = m.ultimo_bollettino(t);
        const StatoMeteo q = me->in(g.pos), b = me->previsione(emesso, t);
        r.push_back(riga({voce(SX, trc("carta", "SUL MARE, QUI"), 1.0)}, 12));
        // la rosa del vento: la freccia va dove va il vento
        GraficoSchermo rosa;
        const int cx = DX - 24, cy = 17, R = 20;
        for (int a = 0; a < 360; a += 15) {
            const double k = radianti(a);
            rosa.punti.push_back({cx + static_cast<int>(std::lround(std::sin(k) * R)), cy - static_cast<int>(std::lround(std::cos(k) * R)), a % 90 ? 1 : 2, fosf(a % 90 ? 0.40 : 0.75)});
        }
        const double k = radianti(q.vento_da_gradi), sx = std::sin(k), sy = -std::cos(k);
        rosa.linee.push_back({cx + sx * (R - 4), cy + sy * (R - 4), cx - sx * (R - 6), cy - sy * (R - 6), fosf(1.0)});
        for (const double s : {-0.5, 0.5}) rosa.linee.push_back({cx - sx * (R - 6), cy - sy * (R - 6), cx - sx * 4 + sy * 8 * s * 1.4, cy - sy * 4 - sx * 8 * s * 1.4, fosf(1.0)});
        RigaSchermo v = riga({voce(SX, tr("VENTO"), 0.55), voce(44, forma("%03d°  %.0f KN", sensato(q.vento_da_gradi), q.vento_m_s * 1.943844), 0.92)});
        v.grafico = std::move(rosa);
        r.push_back(std::move(v));
        r.push_back(riga({voce(SX, tr("MARE"), 0.55), voce(44, forma("%d  %.1f M", q.stato_mare(), q.hs_m()), 0.92)}));
        r.push_back(riga({voce(SX, trc("carta", "ONDA"), 0.55), voce(44, q.hs_swell_m > 0.2 ? forma("%03d°  %.0f S", sensato(q.swell_da_gradi), q.tp_swell_s) : std::string("--"), 0.92)}));
        r.push_back(filo());
        r.push_back(riga({voce(SX, trf("BOLLETTINO DELLE {}", ora_z(ora_giorno(emesso))), 1.0)}, 12));
        r.push_back(coppia(tr("VENTO"), forma("%03d°  %.0f KN", sensato(b.vento_da_gradi), b.vento_m_s * 1.943844)));
        r.push_back(coppia(tr("MARE"), forma("%d  %.1f M", b.stato_mare(), b.hs_m())));
        r.push_back(coppia(trc("carta", "NUBI"), forma("%.0f/8  %.0f M", b.nubi_ottavi, b.plafond_m)));
        r.push_back(coppia(trc("carta", "VISIBILITÀ"), b.visibilita_m >= 10000.0 ? forma("%.0f KM", b.visibilita_m / 1000.0) : forma("%.1f KM", b.visibilita_m / 1000.0)));
        r.push_back(coppia(trc("carta", "ARIA E MARE"), forma("%.0f°  %.0f° C", b.t_aria_c, b.t_mare_c)));
        r.push_back(coppia(trc("carta", "PRESSIONE"), forma("%.0f HPA  %+.0f", b.pressione_hpa, b.tendenza_hpa_3h)));
        if (b.ghiaccio > 0.01) r.push_back(coppia(trc("carta", "GHIACCIO"), forma("%.0f%%", b.ghiaccio * 100.0)));
        if (b.nebbia != Nebbia::nessuna) r.push_back(riga({tinta(voce(SX, trc("carta", "POSSIBILI BANCHI DI NEBBIA")), colori::GIALLO)}));
        return r;
    }

    std::vector<RigaSchermo> mate() const {
        std::vector<RigaSchermo> r;
        const Tma& tma = i.st_.tma();
        const SoluzioneTma& s = i.soluzione_;
        r.push_back(riga({voce(SX, tr("DIST."), 0.6), voce(80, trc("carta", "ROTTA"), 0.6), destra(DX, tr("NODI"), 0.6)}, 9));
        r.push_back(riga({grande(voce(SX, forma("%.1f NM", s.distanza_m / MIGLIO), 1.0)), grande(voce(80, forma("%03d°", sensato(s.rotta)), 1.0)), grande(destra(DX, forma("%.1f", s.velocita_m_s / m.metri_al_secondo(1.0)), 1.0))}, 14));
        // gli scarti: un punto per rilevamento, +-5 gradi a tutta altezza
        GraficoSchermo k;
        constexpr int H = 56;
        for (const double y : {0.0, H - 1.0}) k.linee.push_back({static_cast<double>(SX), y, static_cast<double>(DX), y, fosf(0.26)});
        for (int x = SX; x <= DX; x += 3) k.punti.push_back({x, H / 2, 1, fosf(0.45)});
        const auto e = tma.scarti(s);
        for (std::size_t j = 0; j < e.size(); ++j)
            k.punti.push_back({SX + static_cast<int>(j * static_cast<std::size_t>(LARGA - 1) / std::max<std::size_t>(e.size(), 1)), H / 2 - static_cast<int>(std::clamp(e[j], -5.0, 5.0) / 5.0 * (H / 2 - 2)), 2,
                               static_cast<std::uint8_t>(std::fabs(e[j]) < 1.0 ? colori::VERDE_CHIARO : colori::GIALLO)});
        k.scritte.push_back({SX + 2, 3, tr("SCARTI MATE +-5°"), 0.5});
        RigaSchermo gr;
        gr.alta = H + 5;
        gr.grafico = std::move(k);
        r.push_back(std::move(gr));
        r.push_back(coppia(trf("SCARTO SU {} RILEVAMENTI", static_cast<int>(e.size())).c_str(), forma("%.2f°", tma.scarto_quadratico_medio(s))));
        const auto rateo = tma.rateo(m.tempo() - 120.0, m.tempo());
        r.push_back(coppia(trc("carta", "RATEO"), rateo ? forma("%+.2f°/MIN", *rateo) : "--"));
        const int bersaglio = i.st_.armi().bersaglio();
        for (auto it = m.osservazioni_aob().rbegin(); it != m.osservazioni_aob().rend(); ++it)
            if (it->contatto == bersaglio) {
                const double d = normalizza_180(it->rotta - s.rotta);
                r.push_back(coppia(trf("PERISCOPIO {}", ora_z(ora_giorno(it->t))).c_str(), trc("carta", "ROTTA") + forma(" %03d° (%+.0f)", sensato(it->rotta), d)));
                r.back().voci.back().colore = std::fabs(d) <= it->incertezza_gradi ? colori::VERDE_CHIARO : colori::GIALLO;
                break;
            }
        if (const auto& rm = i.sonar_enh_.riga_misurata(); rm && rm->cpa.valida && rm->contatto == bersaglio)
            if (const auto sc = confronta_cpa(tma, s, rm->cpa)) {
                r.push_back(coppia(trc("carta", "CPA MISURATO"), forma("%.1f KM  %+.0f S", rm->cpa.distanza_cpa_m / 1000.0, sc->scarto_t_s)));
                r.back().voci.back().colore = sc->coerente ? colori::VERDE_CHIARO : colori::GIALLO;
                if (soluzione_da_cpa(tma, rm->cpa)) r.push_back(comando(tr("INVIO: LA SOLUZIONE DAL CPA"), "conferma"));
            }
        r.push_back(filo());
        a_capo(r, tr("FRECCE ROTTA E DISTANZA, CON MAIUSC I NODI"), -1, 0.5);
        return r;
    }

    std::vector<RigaSchermo> tempo_rilevamento() const {   // il tempo scende, il rilevamento va di traverso
        std::vector<RigaSchermo> r;
        constexpr double FINESTRA = 20.0 * 60.0;
        const double ora = m.tempo();
        std::vector<std::string> fonti;
        for (const auto& l : c.lucido.linee())
            if (ora - l.tempo <= FINESTRA && std::find(fonti.begin(), fonti.end(), l.fonte) == fonti.end()) fonti.push_back(l.fonte);
        if (fonti.empty()) {
            r.push_back(riga({voce(SX, tr("NESSUNA LINEA (5)"), 0.80)}));
            r.push_back(comando(tr("LE LINEE SI ACCENDONO COL 5"), "pulsante_5"));
            return r;
        }
        const double base = c.lucido.linee().back().rilevamento;
        double lo = 0.0, hi = 0.0;
        for (const auto& l : c.lucido.linee())
            if (ora - l.tempo <= FINESTRA) { const double d = normalizza_180(l.rilevamento - base); lo = std::min(lo, d); hi = std::max(hi, d); }
        lo -= 5.0, hi += 5.0;
        constexpr int H = 116, X0 = SX + 26;
        GraficoSchermo k;
        const auto x_di = [&](double ril) { return X0 + (normalizza_180(ril - base) - lo) / (hi - lo) * (DX - X0); };
        const auto y_di = [&](double t) { return 8 + (ora - t) / FINESTRA * (H - 12); };
        for (int j = 0; j <= 4; ++j) {
            const double y = y_di(ora - j * 300.0);
            for (int x = X0; x <= DX; x += 4) k.punti.push_back({x, static_cast<int>(y), 1, fosf(0.30)});
            k.scritte.push_back({SX, static_cast<int>(y) - 3, j ? "-" + std::to_string(j * 5) + "'" : std::string(tr("ORA")), 0.5});
        }
        const double passo = hi - lo > 220.0 ? 90.0 : hi - lo > 80.0 ? 30.0 : hi - lo > 30.0 ? 10.0 : 5.0;   // le verticali: gradi tondi
        for (double b = std::ceil((base + lo) / passo) * passo; b <= base + hi; b += passo) {
            const double x = X0 + (b - base - lo) / (hi - lo) * (DX - X0);
            k.linee.push_back({x, 9, x, static_cast<double>(H - 4), fosf(0.16)});
            if (x > X0 + 8 && x < DX - 10) k.scritte.push_back({static_cast<int>(x) - 8, 0, forma("%03d", sensato(b)), 0.5});
        }
        static constexpr int COLORI[] = {15, 12, 9, 10, 14, 15};   // le matite, sul vetro
        std::vector<RigaSchermo> ratei;
        for (const auto& fonte : fonti) {
            std::vector<LineaRilevamento> linee;
            for (const auto& l : c.lucido.linee_di(fonte)) if (ora - l.tempo <= FINESTRA) linee.push_back(l);
            const int col = COLORI[std::clamp(linee.front().colore, 0, 5)];
            for (const auto& l : linee) k.punti.push_back({static_cast<int>(x_di(l.rilevamento)), static_cast<int>(y_di(l.tempo)), 3, static_cast<std::uint8_t>(col)});
            if (const auto q = retta_rilevamento(linee, ora)) {
                const double t0 = linee.front().tempo;
                k.linee.push_back({x_di(q->rilevamento), y_di(ora), x_di(q->rilevamento - q->rateo_gradi_min * (ora - t0) / 60.0), y_di(t0), static_cast<std::uint8_t>(col)});
                if (ratei.size() < 3) ratei.push_back(riga({tinta(voce(SX, tr(fonte)), col), destra(DX, forma("%03d°   %+.1f°/MIN", sensato(q->rilevamento), q->rateo_gradi_min))}));
            }
        }
        RigaSchermo gr;
        gr.alta = H + 4;
        gr.grafico = std::move(k);
        r.push_back(std::move(gr));
        r.insert(r.end(), ratei.begin(), ratei.end());
        return r;
    }

    std::vector<RigaSchermo> ekelund() const {
        std::vector<RigaSchermo> r;
        const auto& e = c.ekelund;
        const auto linee = c.lucido.linee_di(e.fonte);
        if (linee.size() < 2) {
            a_capo(r, trf("EKELUND {}: SERVONO ALMENO DUE LINEE DI RILEVAMENTO (5)", e.fonte), colori::GIALLO);
            r.push_back(comando(tr("LE LINEE SI ACCENDONO COL 5"), "pulsante_5"));
            return r;
        }
        const Ekelund k = regolo_ekelund(linee, e.distanza_m, e.rotta, m.metri_al_secondo(e.velocita_kn));
        r.push_back(coppia(trf("FONTE {}", tr(e.fonte)).c_str(), trf("{} LINEE", static_cast<int>(linee.size()))));
        r.push_back(riga({voce(SX, tr("DIST."), 0.6), voce(80, trc("carta", "ROTTA"), 0.6), destra(DX, tr("NODI"), 0.6)}, 9));
        r.push_back(riga({grande(voce(SX, forma("%.1f NM", e.distanza_m / MIGLIO), 1.0)), grande(voce(80, forma("%03d°", sensato(e.rotta)), 1.0)), grande(destra(DX, forma("%.1f", e.velocita_kn), 1.0))}, 16));
        r.push_back(coppia(tr("SCARTO"), forma("%.1f°", k.scarto_gradi)));
        r.back().voci.back().colore = k.scarto_gradi < 1.0 ? colori::VERDE_CHIARO : colori::GIALLO;
        // lo scarto come un ago: piu' corta la barra, piu' le tacche cadono sulle linee
        GraficoSchermo gr;
        gr.linee.push_back({static_cast<double>(SX), 3, static_cast<double>(DX), 3, fosf(0.24)});
        const double u = std::min(1.0, k.scarto_gradi / 10.0);
        for (const double y : {2.0, 3.0, 4.0}) gr.linee.push_back({static_cast<double>(SX), y, SX + u * LARGA, y, static_cast<std::uint8_t>(k.scarto_gradi < 1.0 ? colori::VERDE_CHIARO : colori::GIALLO)});
        RigaSchermo b;
        b.alta = 10;
        b.grafico = std::move(gr);
        r.push_back(std::move(b));
        r.push_back(filo());
        a_capo(r, trf("FRECCE ROTTA E DISTANZA, {} NODI", tasti_valore()), -1, 0.5);
        r.push_back(comando(tr("INVIO: LA SOLUZIONE AL MATE"), "conferma"));
        return r;
    }

    std::vector<RigaSchermo> righello() const {
        std::vector<RigaSchermo> r;
        const auto& q = c.righello;
        const Vec2 a = q.a_battello ? g.pos : q.a;
        const double v = m.metri_al_secondo(g.velocita);
        const Misura mi = misura(a, q.b, v);
        r.push_back(riga({voce(SX, trc("carta", "RIL"), 0.6), destra(DX, trc("carta", "DISTANZA"), 0.6)}, 9));
        r.push_back(riga({grande(voce(SX, forma(c.anni_89 ? "%03.0f°" : "%05.1f°", c.anni_89 ? rilevamento_1989(mi.rilevamento) : mi.rilevamento), 1.0)),
                          grande(destra(DX, forma("%.1f NM", c.anni_89 ? distanza_1989(mi.distanza_m, c.scala()) : mi.distanza_m / MIGLIO), 1.0))}, 15));
        r.push_back(coppia(trf("A {} NODI", forma("%.0f", v / m.metri_al_secondo(1.0))).c_str(), mi.tempo_s > 0.0 ? forma("%.0f MIN", mi.tempo_s / 60.0) : "--"));
        r.push_back(filo());
        const auto estremo = [&](const char* n, Vec2 p, bool attivo, bool battello) {
            const auto geo = geografiche(p);
            RigaSchermo x = riga({voce(SX, n, attivo ? 1.0 : 0.5), destra(DX, battello ? std::string(tr("SUL BATTELLO")) : geo ? gradi_primi(geo->lat, true) + " " + gradi_primi(geo->lon, false) : "--", attivo ? 0.95 : 0.6)});
            x.scelta = attivo;
            x.comando = "zona_avanti";
            r.push_back(std::move(x));
        };
        estremo("A", a, !q.sposta_b, q.a_battello);
        estremo("B", q.b, q.sposta_b, false);
        r.push_back(filo());
        r.push_back(comando(trf("{}: ESTREMO SUL CONTATTO VICINO", i.tasto_vero("carta_aggancia")), "carta_aggancia"));
        r.push_back(comando(tr("INVIO: SEGNA IL TRATTO"), "conferma"));
        r.push_back(comando(trf("{}: CANCELLA L'ULTIMO ({})", i.tasto_vero("cancella_punto"), static_cast<int>(c.lucido.tratti().size())), "cancella_punto"));
        a_capo(r, tr("CLIC O FRECCE SPOSTANO L'ESTREMO SCELTO"), -1, 0.5);
        return r;
    }

    std::vector<RigaSchermo> segni() const {
        std::vector<RigaSchermo> r;
        const auto& s = c.segni;
        if (s.scrivendo) {
            const Segno* u = c.lucido.segni().empty() ? nullptr : &c.lucido.segni().back();
            r.push_back(riga({voce(SX, tr("SCRIVI LA NOTA, INVIO CHIUDE"), 0.80)}, 16));
            r.push_back(riga({grande(voce(SX, (u ? u->testo : std::string()) + "_", 1.0))}, 14));
            return r;
        }
        static constexpr const char* TIPI[] = {N_("SOTTOMARINO"), N_("NAVE"), N_("AEREO"), N_("NOTA"), N_("CROCE"), N_("ZONA")};
        for (int k = 0; k < 6; k += 2) {
            std::vector<VoceSchermo> v;
            for (int j = 0; j < 2; ++j) {
                VoceSchermo x = voce(j ? 108 : SX + 4, trc("segno", TIPI[k + j]), 0.80);
                x.scelta = s.tipo == k + j;
                x.comando = "carta_segno_" + std::to_string(k + j);
                v.push_back(std::move(x));
            }
            r.push_back(riga(std::move(v), 14));
        }
        r.push_back(filo());
        if (s.tipo == 5) {
            r.push_back(coppia(trc("carta", "RAGGIO"), forma("%.1f NM", s.raggio_zona_m / MIGLIO)));
            a_capo(r, tr("MAIUSC CON SU E GIÙ CAMBIA IL RAGGIO"), -1, 0.5);
        } else {
            for (int k = 0; k < 4; k += 2) {
                std::vector<VoceSchermo> v;
                for (int j = 0; j < 2; ++j) {
                    static constexpr int NTDS_DI[] = {1, 2, 0, 3};
                    VoceSchermo x = tinta(voce(j ? 108 : SX + 4, tr(nome_affiliazione(static_cast<Segno::Affiliazione>(k + j)))), colori_carta::NTDS + NTDS_DI[k + j]);
                    x.scelta = static_cast<int>(s.affiliazione) == k + j;
                    x.comando = "carta_affiliazione_" + std::to_string(k + j);
                    v.push_back(std::move(x));
                }
                r.push_back(riga(std::move(v), 14));
            }
        }
        r.push_back(filo());
        if (const auto q = geografiche(s.cursore)) r.push_back(coppia(trc("carta", "MATITA"), gradi_primi(q->lat, true) + " " + gradi_primi(q->lon, false)));
        r.push_back(comando(tr("INVIO: METTE IL SEGNO"), "conferma"));
        r.push_back(comando(trf("{}: TOGLIE L'ULTIMO", i.tasto_vero("cancella_punto")), "cancella_punto"));
        a_capo(r, tr("CLIC O FRECCE SPOSTANO LA MATITA"), -1, 0.5);
        return r;
    }

    std::vector<RigaSchermo> punto_nave() const {
        std::vector<RigaSchermo> r;
        const auto possibili = m.punti_nave_possibili();
        for (std::size_t k = 0; k < possibili.size() && k < 9; ++k) {
            const auto& [id, v] = possibili[k];
            RigaSchermo x = riga({voce(SX, std::to_string(k + 1), v.possibile ? 1.0 : 0.4), voce(SX + 12, larga::entro(f, punto_nave_corto(id), 88), v.possibile ? 1.0 : 0.4)}, 12);
            if (v.possibile) {
                x.voci.push_back(tinta(destra(DX, forma("+-%.2f NM  %.0f S", v.sigma_nm, v.durata_s)), v.emissione ? static_cast<int>(colori::GIALLO) : -1));
                x.comando = "pulsante_" + std::to_string(k + 1);
            } else x.voci.push_back(destra(DX, larga::entro(f, motivo_corto(v.motivo), LARGA - 100), 0.4));
            r.push_back(std::move(x));
        }
        r.push_back(filo());
        a_capo(r, tr("LA CIFRA LO ORDINA, ESC CHIUDE. IN GIALLO QUELLI CHE EMETTONO."), -1, 0.5);
        return r;
    }

    std::vector<RigaSchermo> scelta() const {   // W o Ctrl+I: il tempo e' fermo, si aspetta un punto sul foglio
        std::vector<RigaSchermo> r;
        a_capo(r, i.scelta_ == InterfacciaMissione::Scelta::direct ? tr("CLIC DOVE MANDARE IL SILURO") : tr("CLIC DOVE METTERE IL PUNTO DI ROTTA"), -1, 1.0);
        r.push_back(filo());
        const double d = distanza(qui, i.cursore_);
        r.push_back(coppia(trc("carta", "DAL BATTELLO"), forma("%03d°  %.1f NM", sensato(rilevamento(qui, i.cursore_)), d / MIGLIO)));
        if (const auto q = geografiche(i.cursore_)) r.push_back(coppia(trc("carta", "MATITA"), gradi_primi(q->lat, true) + " " + gradi_primi(q->lon, false)));
        if (const Fondale* q = carta()) { const double p = q->profondita(i.cursore_); r.push_back(coppia(trc("carta", "FONDO SULLA CARTA"), p > 0.0 && p < 12000.0 ? forma("%.0f M", p) : p <= 0.0 ? std::string(trc("carta", "TERRA")) : "--")); }
        r.push_back(filo());
        a_capo(r, tr("O LE FRECCE E INVIO. ESC LASCIA PERDERE."), -1, 0.5);
        return r;
    }

    std::vector<RigaSchermo> fondale() const {
        std::vector<RigaSchermo> r;
        const auto e = m.ecoscandaglio(g.id);
        if (!e) { r.push_back(riga({voce(SX, tr("NESSUN QUADRO DEL FONDALE"), 0.62)})); return r; }
        const auto voce_comando = [&](const char* n, const std::string& nome, std::string valore, const char* cmd) {
            r.push_back(riga({voce(SX, n, 1.0), voce(SX + 12, nome, 0.62), destra(DX, std::move(valore))}, 13));
            r.back().comando = cmd;
        };
        voce_comando("1", trc("carta", "BATTE UN COLPO"), "", "pulsante_1");
        voce_comando("2", trc("carta", "PERIODO"), attivo(e->periodo_min), "pulsante_2");
        voce_comando("3", trc("carta", "POTENZA"), e->potenza == PotenzaEco::piena ? trc("carta", "PIENA") : trc("carta", "BASSA"), "pulsante_3");
        voce_comando("4", trc("carta", "MISURE SULLA CARTA"), i.misure_fondale_ ? tr("SI") : tr("NO"), "pulsante_4");
        r.push_back(filo());
        if (e->ultimo) {
            r.push_back(coppia(trc("carta", "ULTIMO COLPO"), ora_z(ora_giorno(e->ultimo->t), true)));
            r.push_back(coppia(tr("SOTTO LA CHIGLIA"), e->ultimo->eco ? forma("%.0f M", e->ultimo->sotto_chiglia_m) : std::string(tr("NESSUN ECO"))));
            if (e->ultimo->eco) r.push_back(coppia(trc("carta", "FONDO"), forma("%.0f M  +-%.0f", e->ultimo->fondo_m, e->ultimo->sigma_m)));
        }
        if (const Fondale* q = carta()) { const double p = q->profondita(qui); r.push_back(coppia(trc("carta", "FONDO SULLA CARTA"), p > 0.0 && p < 12000.0 ? forma("%.0f M", p) : "--")); }
        r.push_back(filo());
        a_capo(r, tr("OGNI COLPO SI SENTE: CHI ASCOLTA SA CHE CI SIAMO."), -1, 0.5);
        return r;
    }

    std::vector<RigaSchermo> di(S s) const {
        switch (s) {
            case S::punto_nave: return punto_nave();
            case S::scelta: return scelta();
            case S::segni: return segni();
            case S::righello: return righello();
            case S::ekelund: return ekelund();
            case S::mate: return mate();
            case S::tempo: return tempo_rilevamento();
            case S::fondale: return fondale();
            case S::nessuno: break;
        }
        return {};
    }
};

std::string InterfacciaMissione::nome_breve(const BarraBersaglio& bb) const {
    return bb.titolo == BarraBersaglio::Titolo::sconosciuto_superficie   ? trc("carta", "SUPERFICIE")
           : bb.titolo == BarraBersaglio::Titolo::sconosciuto_immersione ? trc("carta", "IMMERSIONE")
           : bb.titolo == BarraBersaglio::Titolo::classe                 ? classe_breve(titolo_contatto(bb))
                                                                         : trc("carta", "SCONOSCIUTO");
}

std::string InterfacciaMissione::tasto_vero(const char* c) const {   // il primo tasto del comando, se l'utente l'ha cambiato
    const auto k = tasti_comandi_.tasti(c);
    return k.empty() ? std::string("-") : alto(tr(k.front()));   // Invio e Spazio, Enter e Space
}

VistaCarta InterfacciaMissione::vista_del_foglio() const {
    VistaCarta v = vista_carta(m_, carta_);
    if (!stazione_larga()) return v;
    const Rettangolo& r = carta_larga_->posti().carta;
    v.x = r.x, v.y = r.y, v.w = r.w, v.h = r.h;
    v.centro = {v.centro.x + scarto_carta_.x, v.centro.y + scarto_carta_.y};
    v.postazione = true;
    return v;
}

std::vector<InterfacciaMissione::StrumentoCarta> InterfacciaMissione::strumenti_aperti() const {
    using S = StrumentoCarta;
    std::vector<S> v;   // l'ultimo e' il piu' in vista quando si chiude quello davanti
    if (carta_.tempo_rilevamento) v.push_back(S::tempo);
    if (carta_.righello.aperto) v.push_back(S::righello);
    if (carta_.ekelund.aperto) v.push_back(S::ekelund);
    if (carta_.segni.aperto) v.push_back(S::segni);
    if (tma_vista_) v.push_back(S::mate);
    if (pagina_fondale_) v.push_back(S::fondale);
    if (menu_punto_nave_) v.push_back(S::punto_nave);
    if (scelta_ == Scelta::punto || scelta_ == Scelta::direct) v.push_back(S::scelta);
    return v;
}

void InterfacciaMissione::disegna_carta_larga(Tela& t, const StatoPannello& p) const {
    using S = StrumentoCarta;
    const auto* g = m_.giocatore();
    const Vec2 qui = m_.con_navigazione() ? m_.posizione_stimata(g->id) : g->pos;
    const larga::Caratteri& car = carta_larga_->caratteri();
    const PagineCarta pagine{*this, m_, carta_, *g, car.f57, qui};
    StatoCartaLarga s;
    s.ora_utc_s = p.tempo_s;
    s.prua = p.manovra ? p.manovra->rotta : g->rotta;
    s.nodi = p.manovra ? p.manovra->velocita_kn : g->velocita / 0.5144;
    s.quota_m = p.manovra ? p.manovra->quota_m : g->quota;
    s.compressione = in_pausa() ? 0.0 : p.compressione;
    if (const auto q = pagine.geografiche(qui)) s.dove = {q->lat, q->lon};
    s.notte = tema_consolle(alfa() ? BattelloTema::alfa : BattelloTema::usa688, p.luce).luce == LuceSala::rossa;
    s.stile = carta_.stile;
    s.pagina_fondale = pagina_fondale_;
    s.spostata = std::hypot(scarto_carta_.x, scarto_carta_.y) > 1.0;
    s.fattore = carta_.fattore();
    s.minuti = carta_.minuti();
    const double ora = m_.tempo();
    s.cronometro_s = carta_.lucido.eventi().empty() ? 0.0 : ora - carta_.lucido.eventi().back().tempo;
    s.spie[0] = m_.pilota_automatico();
    if (const auto pn = m_.punto_nave_in_corso()) s.spie[1] = pn->in_corso;
    const QuadroFondale* fondo = m_.quadro_fondale(g->id);
    if (fondo) {
        for (const auto& x : fondo->sondaggi())
            if (x.t <= ora && ora - x.t <= s.eco_finestra_s) s.sondaggi.emplace_back(ora - x.t, x.eco ? x.sotto_chiglia_m : -1.0);
        s.spie[2] = pagina_fondale_ || (!s.sondaggi.empty() && s.sondaggi.back().first < 3.0);
    }

    // i cappucci
    const auto luce = [](bool si) { return si ? Luce::acceso : Luce::spento; };
    static constexpr const char* STILI[] = {N_("BATIMETRICA"), N_("NAUTICA"), N_("FOGLIO BIANCO")};
    static constexpr const char* LINEE[] = {N_("SPENTE"), N_("DEL BERSAGLIO"), N_("COI TRACKER")};
    const auto corto = [&](const char* c) {   // Ctrl+H si scrive ^H: sul cappuccio c'e' poco posto
        std::string k = tasto_vero(c);
        if (k.rfind("CTRL+", 0) == 0) k = "^" + k.substr(5);
        return k.size() > 4 ? std::string() : k;
    };
    const std::string scarto = tma_vista_ ? larga::fmt("%.1f°", st_.tma().scarto_quadratico_medio(soluzione_)) : std::string();
    s.tasti = {{{"1", trc("tasto", "SCIE"), trc("tasto", "TUTTE"), "pulsante_1", luce(carta_.tutte_le_scie)},
                {"2", trc("tasto", "SCIA"), trc("tasto", "BERSAGLIO"), "pulsante_2", luce(carta_.scia_bersaglio)},
                {"3", trc("tasto", "PROIEZ."), trf("A {} MIN", carta_.minuti()), "pulsante_3", luce(carta_.proiezione)},
                {"5", trc("tasto", "LINEE"), trc("tasto", LINEE[std::clamp(carta_.linee, 0, 2)]), "pulsante_5", luce(carta_.linee > 0)},
                {"8", "CPA", trc("tasto", "BERSAGLIO"), "pulsante_8", luce(carta_.cpa)},
                {"9", trc("tasto", "TEMPO"), trc("tasto", "RILEVAM."), "pulsante_9", luce(carta_.tempo_rilevamento)},
                {corto("mate"), "MATE", scarto, "mate", tma_vista_ ? Luce::avviso : Luce::spento},
                {corto("punto_di_rotta"), trc("tasto rotta", "PUNTO"), trc("tasto rotta", "DI ROTTA"), "punto_di_rotta", scelta_ == Scelta::punto ? Luce::avviso : Luce::spento},
                {corto("cancella_punto"), trc("tasto", "TOGLI"), trc("tasto", "L'ULTIMO"), "cancella_punto", Luce::spento},
                {corto("sfondo"), trc("tasto", "CARTA"), trc("tasto", STILI[static_cast<int>(carta_.stile)]), "sfondo", Luce::spento},
                {corto("quadro_fondale"), trc("tasto", "FONDALE"), pagina_fondale_ ? trc("tasto", "CHIUDE") : "", "quadro_fondale", pagina_fondale_ ? Luce::avviso : Luce::spento},
                {corto("punto_nave"), trc("tasto nave", "PUNTO"), trc("tasto nave", "NAVE"), m_.con_navigazione() ? "punto_nave" : "", menu_punto_nave_ ? Luce::avviso : Luce::spento}}};
    if (menu_punto_nave_ || pagina_fondale_)   // le cifre sono della pagina aperta: quei cappucci tacciono
        for (const std::size_t k : {0u, 1u, 2u, 3u, 4u, 5u}) s.tasti[k].comando.clear(), s.tasti[k].sotto.clear(), s.tasti[k].nome.clear(), s.tasti[k].lettera.clear(), s.tasti[k].luce = Luce::spento;
    if (pagina_fondale_ && !menu_punto_nave_) {
        s.tasti[0] = {"1", trc("tasto", "COLPO"), trc("tasto", "UNO SOLO"), "pulsante_1", luce(s.spie[2] && !s.sondaggi.empty() && s.sondaggi.back().first < 3.0)};
        const auto e = m_.ecoscandaglio(g->id);
        s.tasti[1] = {"2", trc("tasto", "PERIODO"), e ? attivo(e->periodo_min) : "", "pulsante_2", luce(e && e->periodo_min > 0.0)};
        s.tasti[2] = {"3", trc("tasto", "POTENZA"), e && e->potenza == PotenzaEco::piena ? trc("tasto", "PIENA") : trc("tasto", "BASSA"), "pulsante_3", Luce::spento};
        s.tasti[3] = {"4", trc("tasto", "MISURE"), trc("tasto", "SULLA CARTA"), "pulsante_4", luce(misure_fondale_)};
    }
    // il vassoio: con le cifre prese dalla pagina i primi tre restano dove sono
    const bool cifre = !menu_punto_nave_ && !pagina_fondale_, mate = tma_vista_;
    s.attrezzi = {{{"4", trc("tasto", "RIGHELLO"), "", cifre ? "pulsante_4" : "", luce(carta_.righello.aperto)},
                   {"7", trc("tasto", "SEGNI"), "", cifre ? "pulsante_7" : "", luce(carta_.segni.aperto)},
                   {"6", trc("tasto", "ANELLI"), "", cifre ? "pulsante_6" : "", luce(carta_.anelli > 0)},
                   {corto("carta_evento"), trc("tasto", "EVENTO"), "", mate ? "" : "carta_evento", Luce::spento},
                   {corto("carta_ekelund"), "EKELUND", "", mate ? "" : "carta_ekelund", luce(carta_.ekelund.aperto)},
                   {corto("carta_pulisci"), trc("tasto", "PULISCE"), "", mate ? "" : "carta_pulisci", Luce::spento}}};

    // lo schermo del plottaggio: le quattro pagine, e lo strumento appena aperto
    const auto aperti = strumenti_aperti();
    for (const S x : aperti)
        if (std::find(strumenti_visti_.begin(), strumenti_visti_.end(), x) == strumenti_visti_.end()) strumento_in_vista_ = x, mostra_strumento_ = true;
    strumenti_visti_ = aperti;
    if (std::find(aperti.begin(), aperti.end(), strumento_in_vista_) == aperti.end()) strumento_in_vista_ = aperti.empty() ? S::nessuno : aperti.back();
    if (strumento_in_vista_ == S::nessuno) mostra_strumento_ = false;
    static constexpr const char* PAGINE[] = {N_("CONTATTI"), N_("ROTTA"), N_("NAVE"), N_("METEO")};
    static constexpr const char* STRUMENTI[] = {"", N_("P.NAVE"), N_("PUNTO"), N_("SEGNI"), N_("RIGA"), "EKEL.", "MATE", "T/RIL", N_("FONDO")};
    for (int k = 0; k < 4; ++k) s.linguette.emplace_back(trc("linguetta", PAGINE[k]), !mostra_strumento_ && pagina_carta_ == k);
    if (strumento_in_vista_ != S::nessuno) s.linguette.emplace_back(trc("linguetta", STRUMENTI[static_cast<int>(strumento_in_vista_)]), mostra_strumento_);
    s.righe = mostra_strumento_ ? pagine.di(strumento_in_vista_) : pagina_carta_ == 0 ? pagine.contatti() : pagina_carta_ == 1 ? pagine.rotta() : pagina_carta_ == 2 ? pagine.nave() : pagine.meteo();

    // la striscia: a destra dov'e' la matita (il puntatore sul foglio), o i tasti che non stanno sui cappucci
    const VistaCarta v = vista_del_foglio();
    if (alfa()) {
        const Vec2 b = v.a_tela(qui);
        s.battello = {static_cast<int>(std::clamp(std::floor(b.x), -10000.0, 10000.0)), static_cast<int>(std::clamp(std::floor(b.y), -10000.0, 10000.0))};
        if (m_.con_navigazione()) if (const auto e = m_.ellisse_navigazione(g->id, ELLISSE_95)) s.deriva = e->maggiore_m > MIGLIO;
    }
    s.messaggi = {alto(p.missione), p.messaggio, p.barra_titolo, p.barra_dati, trf("ROTELLA ZOOM   TRASCINA SPOSTA   {} MINUTI   F11 COMANDI", tasti_valore()), trf("{} MINUTI   F11 COMANDI", tasti_valore()), {}};
    const bool sul_foglio = !pagina_fondale_ && carta_larga_->tocco(mouse_carta_.first, mouse_carta_.second).zona == CartaLarga::Zona::carta;
    if (sul_foglio) {
        const Vec2 q = v.a_mondo({mouse_carta_.first + 0.5, mouse_carta_.second + 0.5});
        std::string dove = forma("%03d°  %.1f NM", sensato(rilevamento(qui, q)), distanza(qui, q) / MIGLIO);
        if (const auto geo = pagine.geografiche(q)) dove = gradi_primi(geo->lat, true) + "  " + gradi_primi(geo->lon, false) + "   " + dove;
        s.messaggi.aiuto = s.messaggi.breve = dove;
    }
    if (scelta_ == Scelta::bersaglio)
        for (std::size_t i = 0; i < candidati_.size(); ++i)
            s.messaggi.scelte.emplace_back(std::string(1, candidati_[i].first ? candidati_[i].first : 'X'), static_cast<int>(i) == zona_);
    if (registro_aperto_) s.registro = &registro_;

    const auto foglio = [&](Tela& q) {
        if (pagina_fondale_) { foglio_fondale(q); return; }
        const auto lista = segni();
        disegna_carta(q, car.f57, m_, carta_, lista, st_.armi().bersaglio(), scelta_ == Scelta::punto || scelta_ == Scelta::direct ? std::optional<Vec2>(cursore_) : std::nullopt, &v);
        sopra_la_carta(q, car.f57, v);
        if (tma_vista_) disegna_tma(q, car.f57, false);
        if (scelta_ == Scelta::bersaglio && zona_ >= 0 && static_cast<std::size_t>(zona_) < posizioni_.size()) cerchia_contatto(q, posizioni_[static_cast<std::size_t>(zona_)], colori::GIALLO);
        // il contatto sotto il puntatore: gli angoli attorno, e chi e'
        if (sul_foglio && scelta_ == Scelta::nessuna)
            if (const auto vicino = contatto_vicino(mouse_carta_)) {
                cerchia_contatto(q, vicino->q, colori::BIANCO);
                const BarraBersaglio bb = barra_bersaglio(m_, vicino->segno.id);
                const std::string nome = titolo_contatto(bb) + forma("  %03d°", sensato(vicino->segno.rilevamento)) + (vicino->segno.traccia() ? forma("  %.1f NM", distanza(g->pos, vicino->segno.pos_stimata) / MIGLIO) : std::string());
                const int w = larga::largo(car.f57, nome) + 8, x = std::clamp(static_cast<int>(vicino->q.x) + 12, v.x + 4, v.x + v.w - w - 4), y = std::clamp(static_cast<int>(vicino->q.y) - 20, v.y + 4, v.y + v.h - 16);
                q.rettangolo_pieno(x, y, w, 11, colori::NERO);
                car.f57.scrivi(q, x + 4, y + 2, nome, colori::BIANCO, 1, car.f57.spazio_predefinito());
            }
    };
    carta_larga_->disegna(t, s, foglio, &aree_vista_);
}

// Il quadro del fondale sul foglio: le stesse tre viste, piu' grandi. I loro colori (16-47) vanno dove la carta tiene la terra
void InterfacciaMissione::foglio_fondale(Tela& t) const {
    const Font& f = carta_larga_->caratteri().f57;
    const Rettangolo& r = carta_larga_->posti().carta;
    Tela q(po::LARGO, po::ALTO);
    q.riempi(colori::NERO);
    const auto* g = m_.giocatore();
    const QuadroVolta* v = m_.quadro_volta(g->id);
    const bool volta = v && v->celle() > 0;
    disegna_pagina_fondale(q, f, volta ? Rettangolo{0, 0, LARGHEZZA_TELA, 360} : r);
    const int dx = volta ? r.x + (r.w - LARGHEZZA_TELA) / 2 : 0, dy = volta ? r.y + (r.h - 360) / 2 : 0;
    t.rettangolo_pieno(r.x, r.y, r.w, r.h, colori::NERO);
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) {
            const int qx = x - dx, qy = y - dy;
            if (qx < 0 || qy < 0) continue;
            const int c = q.at(qx, qy);
            t.riga(y)[x] = static_cast<std::uint8_t>(c >= 16 && c < 48 ? c + 32 : c);
        }
}

VistaCarta InterfacciaMissione::vista_dei_contatti() const {
    VistaCarta v = vista_del_foglio();
    if (v.postazione && m_.con_navigazione()) {   // i contatti stanno rispetto alla posizione stimata, come li disegna la carta
        const auto* g = m_.giocatore();
        const Vec2 st = m_.posizione_stimata(g->id);
        v.centro = {v.centro.x - (st.x - g->pos.x), v.centro.y - (st.y - g->pos.y)};
    }
    return v;
}

std::optional<SegnoSuCarta> InterfacciaMissione::contatto_vicino(std::pair<int, int> dove) const {
    std::optional<SegnoSuCarta> meglio;
    double dmin = PRESA_PX;
    for (const auto& s : segni_su_carta(vista_dei_contatti(), m_, segni()))
        if (const double d = std::hypot(s.q.x - dove.first, s.q.y - dove.second); d <= dmin) dmin = d, meglio = s;
    return meglio;
}

void InterfacciaMissione::cerchia_contatto(Tela& t, Vec2 q, std::uint8_t colore) {   // quattro angoli attorno al segno
    const int x = static_cast<int>(q.x), y = static_cast<int>(q.y);
    for (const auto& [col, o] : {std::pair<std::uint8_t, int>{0, 1}, {colore, 0}})
        for (const int sx : {-1, 1})
            for (const int sy : {-1, 1})
                for (int k = 0; k < 4; ++k) {
                    t.pixel(x + sx * (9 - k) + o, y + sy * 9 + o, col);
                    t.pixel(x + sx * 9 + o, y + sy * (9 - k) + o, col);
                }
}

// Il mouse sul tavolo: la rotella fa lo zoom e gira le manopole, un clic su un contatto lo designa, trascinando si sposta il
// foglio. Gli strumenti aperti (righello, segni) prendono loro i clic sul foglio, come sempre
void InterfacciaMissione::comandi_carta_larga(const Comandi& c) {
    using Zona = CartaLarga::Zona;
    if (tempo_disegno_ >= 0.0) {   // in finestra il cappuccio va giu'
        static constexpr int DI_CIFRA[] = {-1, 0, 1, 2, -1, 3, -1, -1, 4, 5};
        for (const int n : c.cifre) if (n >= 1 && n <= 9) carta_larga_->premi(pagina_fondale_ && n == 4 ? 3 : DI_CIFRA[n]);
        if (c.tma) carta_larga_->premi(6);
        if (c.punto) carta_larga_->premi(7);
        if (c.cancella_punto) carta_larga_->premi(8);
        if (c.sfondo) carta_larga_->premi(9);
    }
    mouse_carta_ = c.mouse;
    const auto manopola = [&](int quale, int verso) {
        if (quale == 1) { if (verso > 0) carta_.minuti_piu(); else carta_.minuti_meno(); return; }
        if (const int r = verso > 0 ? carta_.riduci() : carta_.ingrandisci()) messaggio(r);   // a destra piu' mare: la scala cresce
    };
    const bool strumento = carta_.righello.aperto || carta_.segni.aperto;
    const int linguette = 4 + (strumento_in_vista_ != StrumentoCarta::nessuno ? 1 : 0);
    const auto pagina = [&](int n) {
        if (n < 4) { pagina_carta_ = n; mostra_strumento_ = false; return; }
        if (mostra_strumento_ && strumenti_visti_.size() > 1) {   // un altro colpo sulla linguetta: lo strumento dopo
            const auto it = std::find(strumenti_visti_.begin(), strumenti_visti_.end(), strumento_in_vista_);
            strumento_in_vista_ = it == strumenti_visti_.end() || it + 1 == strumenti_visti_.end() ? strumenti_visti_.front() : *(it + 1);
        }
        mostra_strumento_ = true;
    };
    if (c.tab && !strumento) pagina(((mostra_strumento_ ? 4 : pagina_carta_) + c.tab + linguette) % linguette);
    for (const auto& k : c.nominati) {
        const auto numero = [&](const char* prefisso) -> std::optional<int> {
            const std::string p = prefisso;
            return k.rfind(p, 0) == 0 && k.size() > p.size() ? std::optional<int>(std::atoi(k.c_str() + p.size())) : std::nullopt;
        };
        if (k == "quadro_fondale" && tempo_disegno_ >= 0.0) carta_larga_->premi(10);
        if (k == "punto_nave" && tempo_disegno_ >= 0.0) carta_larga_->premi(11);
        if (k == "carta_centra") {
            scarto_carta_ = {};
            if (tempo_disegno_ >= 0.0) carta_larga_->premi(po::TASTI);
        }
        if (k == "carta_eco" && m_.quadro_fondale(m_.giocatore()->id)) pagina_fondale_ = !pagina_fondale_, tma_vista_ = false;
        if (const auto n = numero("carta_pagina_"); n && *n >= 0 && *n < linguette) pagina(*n);
        if (const auto n = numero("carta_contatto_")) {
            const auto lista = segni();   // solo chi e' ancora sulla carta
            if (std::any_of(lista.begin(), lista.end(), [&](const auto& s) { return s.id == *n; })) scelto_ = *n, chiudi_bersaglio(false);
        }
        if (const auto n = numero("carta_segno_"); n && *n >= 0 && *n < 6) carta_.segni.tipo = *n;
        if (const auto n = numero("carta_affiliazione_"); n && *n >= 0 && *n < 4) carta_.segni.affiliazione = static_cast<Segno::Affiliazione>(*n);
    }
    for (const auto& [x, y] : c.clic) {
        const auto q = carta_larga_->tocco(x, y);
        if (q.zona == Zona::manopola) manopola(q.quale, q.verso);
        if (q.zona != Zona::carta || strumento || pagina_fondale_) continue;
        if (const auto s = contatto_vicino({x, y})) scelto_ = s->segno.id, chiudi_bersaglio(false);
        else foglio_preso_ = {true, x, y};
    }
    if (carta_.righello.aperto && c.premuto && c.clic.empty() && carta_larga_->tocco(c.mouse.first, c.mouse.second).zona == Zona::carta) {
        auto& r = carta_.righello;   // tenuto giu', l'estremo scelto segue il puntatore
        if (!r.sposta_b) r.a_battello = false;
        (r.sposta_b ? r.b : r.a) = vista_del_foglio().a_mondo({c.mouse.first + 0.5, c.mouse.second + 0.5});
    }
    if (foglio_preso_.presa) {
        if (c.mouse.first >= 0) {
            const double mpp = vista_del_foglio().metri_per_pixel;
            scarto_carta_.x -= (c.mouse.first - foglio_preso_.x) * mpp;
            scarto_carta_.y += (c.mouse.second - foglio_preso_.y) * mpp;
            foglio_preso_.x = c.mouse.first, foglio_preso_.y = c.mouse.second;
        }
        if (!c.premuto || !c.rilascio.empty()) foglio_preso_ = {};
    }
    if (c.rotella && c.mouse.first >= 0) {
        const auto q = carta_larga_->tocco(c.mouse.first, c.mouse.second);
        if (q.zona == Zona::manopola) manopola(q.quale, c.rotella > 0 ? 1 : -1);
        if (q.zona == Zona::carta && !pagina_fondale_) {   // lo zoom tiene fermo il punto sotto il puntatore
            const Vec2 p{c.mouse.first + 0.5, c.mouse.second + 0.5}, prima = vista_del_foglio().a_mondo(p);
            if (const int r = c.rotella > 0 ? carta_.ingrandisci() : carta_.riduci()) messaggio(r);
            else {
                const Vec2 dopo = vista_del_foglio().a_mondo(p);
                scarto_carta_ = {scarto_carta_.x + prima.x - dopo.x, scarto_carta_.y + prima.y - dopo.y};
            }
        }
    }
}

}  // namespace m688
