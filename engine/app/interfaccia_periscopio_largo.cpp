// La postazione Periscopio a 960x540 dentro la partita (roadmap 40): quello che la testa del periscopio mostra
// (app/periscopio_largo) preso dalla missione, i fogli dello schermo, i comandi del mouse. I tasti sono quelli della stazione
// di sempre (interfaccia.cpp); alzata, scelta, elevazione e foto restano ordini, il resto e' della vista.
#include <algorithm>
#include <cmath>
#include <cstdio>

#include "grafica/oculare.hpp"
#include "interfaccia.hpp"
#include "missioni/periscopi_missione.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "nucleo/periscopi.hpp"
#include "periscopio_largo.hpp"
#include "rilievo_vista.hpp"
#include "vista_ghiaccio.hpp"

namespace m688 {

namespace pp_ = posti_periscopio;
using Luce = StatoPeriscopioLargo::Luce;

namespace {

constexpr larga::Rampa fosf{pp_::I_FOSFORO, pp_::N_FOSFORO};
constexpr int SX = 6, DX = pp_::SCHERMO.w - 6;                    // i margini dei fogli
constexpr double BRANDEGGIO_GRADI_S = 60.0;                      // la rotazione rapida del periscopio
constexpr int PAGINE_PERISCOPIO = 4;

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
int sensato(double g) { return static_cast<int>(std::lround(normalizza_360(g))) % 360; }
int sul_vetro(std::uint8_t ega) { return ega >= 1 && ega <= 6 ? ega + 8 : ega; }   // i colori scuri dell'EGA, chiari sul nero
std::string ora_z(double s) {
    const int q = static_cast<int>(std::fmod(std::fmod(s, 86400.0) + 86400.0, 86400.0));
    return forma("%02d:%02d:%02dZ", q / 3600, q / 60 % 60, q % 60);
}
std::string dalla_prua(double gradi) {   // D 045, S 120, 000
    const double d = normalizza_180(gradi);
    const int a = static_cast<int>(std::lround(std::fabs(d)));
    return a == 0 || a == 180 ? forma("%03d", a) : forma("%s %03d", d > 0 ? trc("periscopio", "D") : trc("periscopio", "S"), a);
}
std::string durata(double s) { return s < 60.0 ? forma("%.0f S", s) : forma("%d:%02d", static_cast<int>(s) / 60, static_cast<int>(s) % 60); }

VoceSchermo voce(int x, std::string s, double forza = 0.80) { VoceSchermo v; v.x = x; v.testo = std::move(s); v.forza = forza; return v; }
VoceSchermo destra(int x, std::string s, double forza = 0.92) { auto v = voce(x, std::move(s), forza); v.destra = true; return v; }
VoceSchermo tinta(VoceSchermo v, int colore) { v.colore = colore; return v; }
RigaSchermo riga(std::vector<VoceSchermo> v, int alta = 11) { RigaSchermo r; r.voci = std::move(v); r.alta = alta; return r; }

const char* nome_modo(ModoVista m) {
    static constexpr const char* NOMI[] = {N_("GIORNO"), N_("BASSA LUCE"), N_("INTENSIF."), N_("TV"), N_("TERMICO")};
    return trc("modo della vista", NOMI[static_cast<std::size_t>(m)]);
}

bool sul_monitor(const StatoPeriscopio& s) { return s.modo == ModoVista::tv || s.telecamera_verticale; }   // al posto dell'oculare

}  // namespace

// Il nome di un radar nella tabella dell'ESM: la banda e la parola RADAR hanno gia' la loro colonna
std::string radar_breve(const Intercettazione& x) {
    if (x.identificato) return alto(tr(x.identita));
    if (x.identita == trf("radar in banda {}", x.banda)) return tr("SCONOSCIUTO");
    std::string s = alto(x.identita);
    for (const std::string& coda : {" IN BANDA " + alto(x.banda), ", " + alto(x.banda) + " BAND", std::string(" RADAR")})
        if (s.size() > coda.size() && s.compare(s.size() - coda.size(), coda.size(), coda) == 0) s.erase(s.size() - coda.size());
    if (s.rfind("RADAR ", 0) == 0) s.erase(0, 6);
    return s;
}

// I fogli dello schermo: gli alberi sopra la vela, i contatti, l'ESM, le guardate
struct PaginePeriscopio {
    const InterfacciaMissione& i;
    const Missione& m;
    const PostoPeriscopi& pp;
    const UnitaClassica& g;
    const Font& f;
    double ora_z_s;   // l'ora di adesso, s del giorno

    // La vela, i due periscopi e l'antenna col mare davanti, in scala: la chiglia vera, la corsa, l'altezza della testa
    std::vector<RigaSchermo> alberi() const {
        const DatiClassePeriscopi& c = pp.classe();
        UnitaClassica u = g;
        u.quota = QUOTA_PERISCOPICA_MISSIONE_M;
        const double chiglia = m.chiglia_vera(g), sopra = m.chiglia_vera(u) - chiglia;   // quanto si sta sopra la quota periscopica
        constexpr int H = 97;
        constexpr double SCALA = 6.4, CIMA_M = 3.6;      // pixel al metro; i metri d'aria sopra il mare
        GraficoSchermo k;
        const auto y_di = [&](double alt) { return (CIMA_M - alt) * SCALA; };   // altezza sul mare calmo -> riga
        const double testa_giu = c.esposto_m + sopra - CORSA_PERISCOPIO_M, vela = testa_giu - 0.25;
        const auto linea = [&](double x0, double y0, double x1, double y1, double forza) {
            if (std::min(y0, y1) > H) return;
            k.linee.push_back({x0, std::min(y0, double(H)), x1, std::min(y1, double(H)), fosf(forza)});
        };
        // il mare: le onde vere, con la loro altezza e il loro passo
        const double hs = m.meteo_qui().hs_m(), lunga = std::max(18.0, 14.0 * hs * SCALA * 0.5), t = m.tempo();
        double prima = 0.0;
        for (int x = 0; x < 118; x += 2) {   // a destra le scritte
            const double y = y_di(0.5 * hs * (0.62 * std::sin(x / lunga * 6.283 + t * 1.1) + 0.38 * std::sin(x / lunga * 11.9 - t * 1.7)));
            if (x) k.linee.push_back({x - 2.0, prima, double(x), y, fosf(0.62)});
            prima = y;
        }
        for (int x = 3; x < 118; x += 9) for (int y = static_cast<int>(y_di(0.0)) + 9; y < H; y += 9) k.punti.push_back({x + (y / 9 % 2) * 4, y, 1, fosf(0.22)});
        // la scala dei metri a sinistra
        for (int q = 3; q >= -9; q -= 3) { const double y = y_di(q); if (y < H - 5) { k.linee.push_back({0, y, 4, y, fosf(0.45)}); k.scritte.push_back({7, static_cast<int>(y) - 3, q ? forma("%+d", q) : std::string("0"), 0.42}); } }
        // la vela, col ponte sotto
        const double yv = y_di(vela);
        const int xa = 44, xb = 112;
        linea(xa + 5, yv, xb, yv, 0.85), linea(xa, yv + 7, xa + 5, yv, 0.85), linea(xa, yv + 7, xa, H, 0.85), linea(xb, yv, xb + 7, H, 0.85);
        linea(xa - 9, yv + 20, xa + 24, yv + 20, 0.60), linea(xa - 9, yv + 23, xa + 24, yv + 23, 0.60);   // il timone di vela
        for (int x = xa + 3; x < xb; x += 4) if (yv + 3 < H) k.punti.push_back({x, static_cast<int>(yv) + 3 + (x % 8 ? 0 : 2), 1, fosf(0.35)});
        // gli alberi
        const auto albero = [&](double x, double su, double largo, bool scelto, std::uint8_t col) {
            const double y = y_di(testa_giu + su * CORSA_PERISCOPIO_M);
            for (double q = 0; q < largo; ++q) if (y < H) k.linee.push_back({x + q, y, x + q, std::min<double>(yv, H), scelto ? col : fosf(0.55)});
            if (y < H) k.punti.push_back({static_cast<int>(x + largo / 2), static_cast<int>(y), static_cast<int>(largo) + 2, scelto ? col : fosf(0.70)});
            return y;
        };
        const auto n = std::min<std::size_t>(pp.periscopi().size(), 2);
        const bool antenna = (g.flag54 & 4) != 0;
        for (std::size_t q = 0; q < n; ++q) {
            const bool in_uso = static_cast<int>(q) == pp.indice();
            albero(62.0 + 14.0 * static_cast<double>(q), in_uso ? pp.stato().alzata : 0.0, q ? 4 : 3, in_uso, fosf(1.0));
        }
        albero(93, antenna ? 1.0 : 0.0, 2, antenna, fosf(0.85));
        // a destra i nomi e lo stato
        const StatoPeriscopio& s = pp.stato();
        for (std::size_t q = 0; q < n; ++q) {
            const bool in_uso = static_cast<int>(q) == pp.indice();
            const int y = 4 + static_cast<int>(q) * 21;
            k.scritte.push_back({122, y, nome_periscopio_pulsante(pp.periscopi()[q].nome), in_uso ? 1.0 : 0.55});
            k.scritte.push_back({122, y + 9, !in_uso || s.alzata <= 0.0 ? std::string(trc("albero", "GIÙ")) : s.altezza_testa_m > 0.0 ? forma("%+.1f M", s.altezza_testa_m) : trf("SU {}%", static_cast<int>(s.alzata * 100.0)), in_uso ? 0.85 : 0.45});
        }
        k.scritte.push_back({122, 46, tr("ANTENNA"), antenna ? 1.0 : 0.55});
        k.scritte.push_back({122, 55, antenna ? trc("albero", "SU") : trc("albero", "GIÙ"), antenna ? 0.85 : 0.45});
        k.scritte.push_back({122, 70, trf("CHIGLIA {} M", static_cast<int>(std::lround(chiglia))), 0.62});
        k.scritte.push_back({122, 80, trf("ONDE {} M", forma("%.1f", hs)), 0.62});
        RigaSchermo r;
        r.alta = H;
        r.grafico = std::move(k);
        std::vector<RigaSchermo> v;
        v.push_back(std::move(r));
        return v;
    }

    std::vector<RigaSchermo> contatti() const {
        std::vector<RigaSchermo> r;
        const auto lista = i.segni();
        if (lista.empty()) { r.push_back(riga({voce(SX, tr("NESSUN CONTATTO"), 0.62)})); return r; }
        r.push_back(riga({voce(18, trc("carta", "CONTATTO"), 0.6), destra(118, trc("carta", "RIL"), 0.6), destra(156, trc("periscopio", "PRUA"), 0.6), destra(DX, "NM", 0.6)}, 10));
        const int bersaglio = i.st_.armi().bersaglio();
        std::size_t messi = 0;
        for (const auto& s : lista) {
            if (messi == 8) { r.back() = riga({voce(18, trf("E ALTRI {}", static_cast<int>(lista.size() - messi) + 1), 0.5)}); break; }
            ++messi;
            const bool traccia = s.traccia() && s.lettera;
            RigaSchermo q = riga({tinta(voce(SX, traccia ? std::string(1, s.lettera) : "X"), sul_vetro(colore_segno(s))),
                                  voce(18, larga::entro(f, i.nome_breve(barra_bersaglio(m, s.id)), 78), s.id == bersaglio ? 1.0 : 0.80),
                                  destra(118, forma("%03d", sensato(s.rilevamento))), destra(156, dalla_prua(s.rilevamento - g.rotta), 0.7),
                                  destra(DX, traccia ? forma("%.1f", distanza(g.pos, s.pos_stimata) / MIGLIO) : "--")}, 10);
            q.comando = "peri_punta_" + std::to_string(s.id);
            q.scelta = s.id == bersaglio;
            r.push_back(std::move(q));
        }
        return r;
    }

    std::vector<RigaSchermo> esm() const {
        std::vector<RigaSchermo> r;
        const int livello = m.livello_esm();
        GraficoSchermo k;   // la scala del segnale: nove quadri, verdi, gialli, rossi
        for (int q = 0; q < 9; ++q) {
            const bool su = 9 * q < livello;
            const std::uint8_t col = su ? static_cast<std::uint8_t>(q < 6 ? 10 : q < 8 ? 14 : 12) : fosf(0.14);
            for (int y = 0; y < 7; ++y) k.linee.push_back({56.0 + q * 15, double(y), 67.0 + q * 15, double(y), col});
        }
        RigaSchermo barra = riga({voce(SX, trc("periscopio", "SEGNALE"), 0.6)}, 13);
        barra.grafico = std::move(k);
        r.push_back(std::move(barra));
        if (!(g.flag54 & 6)) { r.push_back(riga({voce(SX, tr("ALBERI GIÙ: L'ESM NON SENTE"), 0.62)})); return r; }
        const auto& v = m.intercettazioni();
        if (v.empty()) { r.push_back(riga({voce(SX, tr("NESSUN RADAR IN ARIA"), 0.62)})); return r; }
        r.push_back(riga({voce(SX, trc("carta", "RIL"), 0.6), voce(34, trc("periscopio", "RADAR"), 0.6), destra(150, trc("periscopio", "BANDA"), 0.6), destra(DX, trc("periscopio", "FORZA"), 0.6)}, 10));
        for (std::size_t q = 0; q < std::min<std::size_t>(v.size(), 7); ++q) {
            const Intercettazione& x = v[q];
            const int col = x.rischio == Rischio::sicuro ? 10 : x.rischio == Rischio::attenzione ? 14 : 12;
            const char* verso = x.tendenza == Tendenza::avvicinamento ? "+" : x.tendenza == Tendenza::allontanamento ? "-" : " ";
            RigaSchermo y = riga({tinta(voce(SX, forma("%03d", sensato(x.rilevamento))), col), tinta(voce(34, larga::entro(f, radar_breve(x), 102)), col), destra(150, x.banda), destra(DX, forma("%d%s", x.ampiezza, verso))}, 10);
            y.comando = "peri_ril_" + std::to_string(sensato(x.rilevamento));
            r.push_back(std::move(y));
        }
        return r;
    }

    std::vector<RigaSchermo> guardate() const {
        std::vector<RigaSchermo> r;
        const auto& e = pp.esposizioni();
        const double ora = m.tempo();
        double lunga = 0.0;
        int oltre = 0;
        const auto quanto = [&](const EsposizionePeriscopio& x) { return x.fine < 0.0 ? ora - x.inizio : x.durata(); };
        for (const auto& x : e) lunga = std::max(lunga, quanto(x)), oltre += quanto(x) > ESPOSIZIONE_LUNGA_S;
        r.push_back(riga({voce(SX, trc("periscopio", "GUARDATE"), 0.55), destra(82, std::to_string(e.size())), voce(104, trc("periscopio", "IN TUTTO"), 0.55), destra(DX, durata(pp.esposizione_totale_s()))}));
        r.push_back(riga({voce(SX, trc("periscopio", "LA PIÙ LUNGA"), 0.55), tinta(destra(118, e.empty() ? "--" : durata(lunga)), lunga > ESPOSIZIONE_LUNGA_S ? 14 : -1), voce(132, trc("periscopio", "FOTO"), 0.55), destra(DX, std::to_string(m.foto_periscopio().size()))}));
        r.push_back(riga({voce(SX, trc("periscopio", "OLTRE 30 SECONDI"), 0.55), tinta(destra(DX, std::to_string(oltre)), oltre ? 14 : -1)}));
        RigaSchermo filo;
        filo.filo = true;
        r.push_back(filo);
        if (e.empty()) { r.push_back(riga({voce(SX, tr("LA TESTA NON È ANCORA USCITA"), 0.62)})); return r; }
        for (std::size_t q = 0; q < std::min<std::size_t>(e.size(), 6); ++q) {   // dall'ultima
            const auto& x = e[e.size() - 1 - q];
            const double d = quanto(x);
            std::string nome = x.periscopio;
            for (const auto& y : pp.periscopi()) if (y.id == x.periscopio) nome = nome_periscopio_pulsante(y.nome);
            r.push_back(riga({voce(SX, ora_z(ora_z_s - (ora - x.inizio)), 0.62), voce(74, nome), tinta(destra(DX, x.fine < 0.0 ? trf("{} ADESSO", durata(d)) : durata(d)), d > ESPOSIZIONE_LUNGA_S ? 14 : -1)}, 10));
        }
        return r;
    }
};

void InterfacciaMissione::prepara_vista_larga(VistaPeriscopio& v) const {
    v.oculare.posto = periscopio_largo_->posti().posto(v.oculare.modo == ModoOculare::tv);
    if (const Fondale* fo = m_.fondale(); fo && v.costa.attiva) {
        if (!rilievo_vista_ || rilievo_vista_->fondale() != fo) rilievo_vista_ = std::make_unique<RilievoVista>(*fo);
        v.costa.quota = [rl = rilievo_vista_.get()](Vec2 p) { return rl->quota(p); };
        v.costa.massima_m = rilievo_vista_->massima_m();
        v.costa.fine = true;
    }
}

double InterfacciaMissione::scala_vista_larga() const {   // pixel per radiante della vista larga
    const PostoPeriscopi& pp = *m_.posto_periscopi();
    ParametriOculare q = parametri_oculare(*pp.dati(), pp.stato());
    q.posto = periscopio_largo_->posti().posto(sul_monitor(pp.stato()));
    return oculare::pixel_per_radiante(q);
}

void InterfacciaMissione::disegna_periscopio_largo(Tela& t, const StatoPannello& p, const Palette* colori) const {
    const auto* g = m_.giocatore();
    const PostoPeriscopi& pp = *m_.posto_periscopi();
    const StatoPeriscopio& st = pp.stato();
    const DatiPeriscopio& d = *pp.dati();
    const double ora = tempo_disegno_ >= 0.0 ? tempo_disegno_ : m_.tempo();
    const larga::Caratteri& car = periscopio_largo_->caratteri();
    StatoPeriscopioLargo s;
    s.ora_utc_s = p.tempo_s;
    s.prua = p.manovra ? p.manovra->rotta : g->rotta;
    s.nodi = p.manovra ? p.manovra->velocita_kn : g->velocita;
    s.quota_m = p.manovra ? p.manovra->quota_m : m_.chiglia_vera(*g);
    s.compressione = in_pausa() ? 0.0 : p.compressione;
    s.mare = m_.meteo_qui().stato_mare();
    s.visibilita_m = m_.meteo_qui().visibilita_m;
    s.notte = tema_consolle(alfa() ? BattelloTema::alfa : BattelloTema::usa688, p.luce).luce == LuceSala::rossa;
    s.tv = sul_monitor(st);
    s.avaria = st.danneggiato;
    if (alfa()) {   // la telecamera della vela, sempre accesa sul monitor della TV-1
        const DatiTelecamera c = dati_telecamera(m_);
        s.telecamera = StatoPeriscopioLargo::Telecamera{c.quota_m, p.luce, c.ghiaccio, ora};
        s.telecamera_in_testa = st.telecamera_verticale;
    }
    const auto& po = periscopio_largo_->posti();
    if (colori) PeriscopioLargo::rifinisci_vista(t, *colori, s.tv, rollio_attuale(), po);

    for (std::size_t k = 0; k < std::min<std::size_t>(pp.periscopi().size(), 2); ++k) s.nomi[k] = nome_periscopio_pulsante(pp.periscopi()[k].nome);
    s.nome = nome_periscopio_pulsante(d.nome);
    s.ruolo = d.ruolo == "attacco" ? trc("periscopio", "D'ATTACCO") : d.ruolo == "ricerca" ? trc("periscopio", "DI RICERCA") : "";
    const bool ascolta = (g->flag54 & 6) != 0;
    s.spie = {st.alzata > 0.0 && pp.indice() == 0, st.alzata > 0.0 && pp.indice() == 1, ascolta && !m_.intercettazioni().empty()};
    if (alfa()) s.spie[1] = st.telecamera_verticale;
    s.testa_fuori = st.esposto_s > 0.0;
    s.rilevamento = ril_vista_;
    s.elevazione = st.elevazione;
    const auto ingr = static_cast<std::size_t>(std::clamp(st.ingrandimento, 0, static_cast<int>(d.ingrandimenti.size()) - 1));
    if (!d.ingrandimenti.empty()) s.ingrandimento = d.ingrandimenti[ingr];
    if (ingr < d.campi_gradi.size()) s.campo_gradi = d.campi_gradi[ingr];
    s.pixel_per_radiante = scala_vista_larga();
    const bool filtrato = st.filtro >= 0 && static_cast<std::size_t>(st.filtro) < d.filtri.size();
    s.filtro = filtrato ? st.filtro + 1 : 0;
    s.modo = static_cast<int>(st.modo);
    s.nome_filtro = filtrato ? tr(alto(d.filtri[static_cast<std::size_t>(st.filtro)])) : trc("filtro", "NESSUNO");
    s.nome_modo = nome_modo(st.modo);
    s.tremolio = st.tremolio;
    s.altezza_testa_m = std::max(0.0, st.altezza_testa_m);
    s.onda_m = 0.5 * m_.meteo_qui().hs_m();
    s.esposto_s = st.esposto_s;
    s.giri = static_cast<int>(giro_gradi_ / 360.0);
    s.aria = aria_;

    // i contatti, il bersaglio delle armi per ultimo: sta sopra agli altri
    const int b = st_.armi().bersaglio();
    std::string lettera_b;
    std::vector<double> polari;
    for (const auto& x : segni()) {
        StatoPeriscopioLargo::Segno q;
        q.rilevamento = x.rilevamento;
        q.lettera = x.traccia() && x.lettera ? std::string(1, x.lettera) : "X";
        q.colore = static_cast<std::uint8_t>(sul_vetro(colore_segno(x)));
        q.bersaglio = x.id == b;
        if (q.bersaglio) lettera_b = q.lettera;
        s.contatti.push_back(q);
    }
    for (const auto& x : segni())   // dopo i veri, cosi' i posti sul cerchio sono quelli di sul_cerchio()
        if (x.specchio && !x.traccia()) {
            StatoPeriscopioLargo::Segno q;
            q.rilevamento = *x.specchio, q.lettera = "X", q.specchio = true;
            s.contatti.push_back(q);
        }
    for (const auto& q : s.contatti) polari.push_back(q.rilevamento - s.prua);
    const auto posti = PeriscopioLargo::posti_cerchio(polari, periscopio_largo_->posti());
    for (std::size_t k = 0; k < posti.size(); ++k) s.contatti[k].sul_cerchio = posti[k];
    std::stable_partition(s.contatti.begin(), s.contatti.end(), [](const auto& q) { return !q.bersaglio; });

    // lo stadimetro: aperto, la distanza segue l'angolo; chiuso resta l'ultima misura sul bersaglio
    const Quadrante q = quadrante(b);
    s.altezza_m = q.altezza_m;
    s.angolo_gradi = st.sdoppiamento_gradi;
    if (st.sdoppiamento_gradi > 0.0) s.distanza_m = q.altezza_m / std::tan(radianti(st.sdoppiamento_gradi));
    else if (stadimetro_ && stadimetro_->bersaglio == b) s.distanza_m = stadimetro_->distanza_m;
    s.fonte = q.tavola ? StatoPeriscopioLargo::Fonte::tavola : quadrante_.count(b) ? StatoPeriscopioLargo::Fonte::a_mano : StatoPeriscopioLargo::Fonte::presunta;

    // i cappucci
    const auto luce = [](bool si) { return si ? Luce::acceso : Luce::spento; };
    const auto corto = [&](const char* c) {   // Ctrl+Z si scrive ^Z
        std::string k = tasto_vero(c);
        if (k.rfind("CTRL+", 0) == 0) k = "^" + k.substr(5);
        return k.size() > 7 ? std::string() : k;
    };
    const bool libretto = libretto_aperto_ && libretto_possibile(), aperto = st.sdoppiamento_gradi > 0.0;
    const std::string corsa = st.danneggiato ? tr("AVARIA") : st.su ? trc("albero", "SU") : st.comandato_su ? trf("SALE {}%", static_cast<int>(st.alzata * 100.0)) : st.alzata > 0.0 ? trf("SCENDE {}%", static_cast<int>(st.alzata * 100.0)) : std::string(trc("albero", "GIÙ"));
    const int a = std::abs(aob_);
    const std::string aob = forma("%d°", a) + (a == 0 || a == 180 ? "" : aob_ > 0 ? trc("aob", " DR") : trc("aob", " SN"));
    s.tasti = {{{"1", trc("tasto", "PERISC."), s.nome, "pulsante_1", Luce::spento},
                {"2", trc("tasto", "SU-GIÙ"), corsa, "pulsante_2", st.danneggiato ? Luce::avviso : st.su ? Luce::acceso : st.alzata > 0.0 || st.comandato_su ? Luce::avviso : Luce::spento},
                {"3", trc("tasto", "INGRAND."), forma("%gX", s.ingrandimento), "pulsante_3", luce(st.ingrandimento > 0)},
                {"4", trc("tasto", "VISTA"), st.modo == ModoVista::bassa_luminosita ? std::string(trc("tasto", "B. LUCE")) : s.nome_modo, "pulsante_4", luce(st.modo != ModoVista::giorno)},
                {"5", trc("tasto", "FOTO"), d.foto ? trf("FATTE {}", static_cast<int>(m_.foto_periscopio().size())) : std::string("TYPE 18"), d.foto ? "pulsante_5" : "", luce(d.foto && st.su)},
                {"6", trc("tasto", "FILTRO"), s.nome_filtro, "pulsante_6", luce(filtrato)},
                {corto("bersaglio"), trc("tasto", "BERSAGLIO"), lettera_b.empty() ? trc("tasto", "NESSUNO") : lettera_b, "bersaglio", scelta_ == Scelta::bersaglio ? Luce::avviso : luce(b >= 0)},
                {corto("libretto"), trc("tasto", "LIBRETTO"), libretto ? trc("tasto", "APERTO") : trc("tasto", "CHIUSO"), libretto_possibile() ? "libretto" : "", luce(libretto)},
                {corto("conferma"), trc("tasto", "IDENTIFICA"), trc("tasto", "LIBRETTO"), libretto ? "conferma" : libretto_possibile() ? "libretto" : "", Luce::spento},
                {corto("osserva_aob"), trc("tasto", "AOB A TMA"), libretto ? aob : std::string(trc("tasto", "LIBRETTO")), libretto ? "osserva_aob" : libretto_possibile() ? "libretto" : "", Luce::spento},
                {corto("antenna"), trc("tasto", "ANTENNA"), g->flag54 & 4 ? trc("albero", "SU") : trc("albero", "GIÙ"), "antenna", luce((g->flag54 & 4) != 0)},
                {corto("intercettazione"), trc("tasto", "INTERCET."), trc("tasto", "SONAR"), m_.con_acustica() ? "intercettazione" : "", Luce::spento},
                {corto("stadimetro"), aperto ? trc("tasto", "MISURA") : trc("tasto", "STADIMETRO"), "", "stadimetro", aperto ? Luce::avviso : Luce::spento},
                {"", "[", "", "valore_meno", Luce::spento},
                {"", "]", "", "valore_piu", Luce::spento}}};

    if (alfa()) {   // un periscopio solo: al posto della scelta, la telecamera della vela sul monitor grande
        s.tasti[0] = {"7", trc("tasto", "TV-1"), st.telecamera_verticale ? trc("tasto", "IN TESTA") : trc("tasto", "VELA"), "pulsante_7", luce(st.telecamera_verticale)};
        if (!aperto) s.tasti[12].nome = trc("tasto", "TELEMETRO");
    }

    // lo schermo
    const PaginePeriscopio pagine{*this, m_, pp, *g, car.f57, p.tempo_s};
    static constexpr const char* PAGINE[PAGINE_PERISCOPIO] = {N_("ALBERI"), N_("CONTATTI"), "ESM", N_("GUARDATE")};
    for (int k = 0; k < PAGINE_PERISCOPIO; ++k) s.linguette.emplace_back(trc("linguetta", PAGINE[k]), pagina_periscopio_ == k);
    s.righe = pagina_periscopio_ == 0 ? pagine.alberi() : pagina_periscopio_ == 1 ? pagine.contatti() : pagina_periscopio_ == 2 ? pagine.esm() : pagine.guardate();

    // la striscia: a destra dove punta il mouse, o come si usa
    s.messaggi = {alto(p.missione), p.messaggio, p.barra_titolo, p.barra_dati, tr("ROTELLA INGRANDISCE   TRASCINA BRANDEGGIA   F11 COMANDI"), tr("F11 COMANDI"), {}};
    const auto [mx, my] = mouse_periscopio_;
    const auto zona = periscopio_largo_->tocco(mx, my, s.tv).zona;
    if (!s.telecamera_in_testa && scelta_ == Scelta::nessuna && (zona == PeriscopioLargo::Zona::vista || zona == PeriscopioLargo::Zona::nastro)) {
        const double dx = gradi(std::atan((mx + 0.5 - po.occhio_x) / s.pixel_per_radiante));
        std::string dove = forma("%05.1f°", std::fmod(std::round(normalizza_360(ril_vista_ + dx) * 10.0) / 10.0, 360.0));
        if (zona == PeriscopioLargo::Zona::vista) dove += trf("   ALTO {}°", forma("%+.1f", st.elevazione + gradi(std::atan((posto_vista_y(s.tv) - my - 0.5) / s.pixel_per_radiante))));
        else if (const int id = contatto_sul_nastro(mx); id >= 0) dove = nome_breve(barra_bersaglio(m_, id)) + "   " + dove;
        s.messaggi.aiuto = s.messaggi.breve = dove;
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
    periscopio_largo_->disegna(t, s, &aree_vista_);
    if (scelta_ == Scelta::bersaglio && zona_ >= 0 && static_cast<std::size_t>(zona_) < posizioni_.size()) {   // la zona scelta, col suo riquadro
        const Vec2 q = posizioni_[static_cast<std::size_t>(zona_)];
        const int x = static_cast<int>(q.x), y = static_cast<int>(q.y);
        for (const int k : {y - 7, y + 6}) t.linea_orizzontale(x - 6, x + 6, k, colori::GIALLO);
        for (const int k : {x - 6, x + 6}) t.linea_verticale(k, y - 7, y + 6, colori::GIALLO);
    }
    if (libretto && !registro_aperto_) {   // in mano, davanti ai pannelli di lato: quelli sotto non si toccano
        const Rettangolo& r = po.libretto;
        std::erase_if(aree_vista_, [&](const AreaAttiva& x) { return x.x < r.x + r.w && x.x + x.w > r.x && x.y >= r.y && x.y < r.y + r.h; });
        for (int k = 0; k < 4; ++k) t.linea_verticale(r.x + r.w + k, r.y + 3 + k, r.y + r.h + 10, colori::NERO);
        disegna_libretto(t, car.f79, r);
    }
}

double InterfacciaMissione::posto_vista_y(bool tv) { return pp_::posto(tv).cy; }

int InterfacciaMissione::contatto_sul_nastro(int x) const {   // il contatto sotto quella colonna del nastro, o -1
    const double ppr = scala_vista_larga();
    int id = -1;
    double vicino = 9.0;
    for (const auto& s : segni())
        if (const double d = std::fabs(PeriscopioLargo::x_nastro(normalizza_180(s.rilevamento - ril_vista_), ppr, periscopio_largo_->posti()) - x); d < vicino) vicino = d, id = s.id;
    return id;
}

std::vector<std::pair<int, Vec2>> InterfacciaMissione::sul_cerchio() const {
    std::vector<double> polari;
    const auto lista = segni();
    for (const auto& s : lista) polari.push_back(s.rilevamento - m_.giocatore()->rotta);
    const auto posti = PeriscopioLargo::posti_cerchio(polari, periscopio_largo_->posti());
    std::vector<std::pair<int, Vec2>> v;
    for (std::size_t k = 0; k < posti.size(); ++k) v.emplace_back(lista[k].id, posti[k]);
    return v;
}

void InterfacciaMissione::zone_nastro() {   // la scelta del bersaglio: i segni del nastro, gli altri sul cerchio dei polari
    const auto cerchio = sul_cerchio();
    std::size_t quale = 0;
    const double ppr = scala_vista_larga();
    const Rettangolo& r = periscopio_largo_->posti().nastro;
    for (const auto& s : segni()) {
        const double x = PeriscopioLargo::x_nastro(normalizza_180(s.rilevamento - ril_vista_), ppr, periscopio_largo_->posti());
        const Vec2 dove = cerchio[quale++].second;
        candidati_.emplace_back(s.traccia() && s.lettera ? s.lettera : '\0', s.id);
        posizioni_.push_back(x < r.x + 22 || x >= r.x + r.w - 22 ? dove : Vec2{x, r.y + pp_::NASTRO_NUMERI + 5.0});
    }
}

// Il mouse sulla testa del periscopio: si trascina la vista, la rotella ingrandisce, le maniglie e le manopole si girano, un
// clic sul nastro o sul cerchio porta la mira la', un clic su un contatto del nastro lo designa
void InterfacciaMissione::comandi_periscopio_largo(const Comandi& c, VistaPeriscopio& vista, double dt) {
    using Zona = PeriscopioLargo::Zona;
    const PostoPeriscopi& pp = *m_.posto_periscopi();
    const StatoPeriscopio& s = pp.stato();
    const DatiPeriscopio& d = *pp.dati();
    const double t = m_.tempo();
    const auto& po = periscopio_largo_->posti();
    const bool tv = sul_monitor(s), libretto = libretto_aperto_ && libretto_possibile();
    const auto sotto_il_libretto = [&](int x, int y) { const Rettangolo& r = po.libretto; return libretto && x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h + 12; };
    const auto tocco = [&](std::pair<int, int> q) {
        auto z = q.first < 0 || sotto_il_libretto(q.first, q.second) ? PeriscopioLargo::Tocco{} : periscopio_largo_->tocco(q.first, q.second, tv);
        if (s.telecamera_verticale && z.zona == Zona::vista) z = {};   // la telecamera della vela e' fissa: non si trascina
        return z;
    };
    if (tempo_disegno_ >= 0.0) {   // in finestra il cappuccio va giu'
        for (const int n : c.cifre) if (n >= (alfa() ? 2 : 1) && n <= 6) periscopio_largo_->premi(n - 1); else if (n == 7 && alfa()) periscopio_largo_->premi(0);
        if (c.bersaglio) periscopio_largo_->premi(6);
        if (c.stadimetro) periscopio_largo_->premi(12);
        if (c.minuti) periscopio_largo_->premi(c.minuti < 0 ? 13 : 14);
        if (libretto && c.invio) periscopio_largo_->premi(8);
        for (const auto& k : c.nominati) periscopio_largo_->premi(k == "libretto" ? 7 : k == "osserva_aob" ? 9 : k == "intercettazione" ? 11 : -1);
        for (const Azione a : c.azioni) if (a == Azione::antenna) periscopio_largo_->premi(10); else if (a == Azione::periscopio) periscopio_largo_->premi(1);
    }
    mouse_periscopio_ = c.mouse;
    ril_vista_ = vista.rilevamento;
    const auto ingrandisci = [&](int verso) {
        const int k = std::clamp(s.ingrandimento + verso, 0, std::max(static_cast<int>(d.ingrandimenti.size()) - 1, 0));
        if (k != s.ingrandimento) m_.vista_periscopio(k, s.modo, s.filtro, s.sdoppiamento_gradi, s.telecamera_verticale);
    };
    const auto mira_alta = [&](double g) { elevazione_voluta_ = std::clamp(g, d.elevazione_min, d.elevazione_max); };
    const auto manopola = [&](int quale, int verso) {
        if (quale == 0) {   // il filtro: a destra il successivo, fino in fondo alla corsa
            const int k = std::clamp(s.filtro + verso, -1, static_cast<int>(d.filtri.size()) - 1);
            m_.vista_periscopio(s.ingrandimento, s.modo, k, s.sdoppiamento_gradi, s.telecamera_verticale);
        } else if (!d.modi.empty()) {
            const auto it = std::find(d.modi.begin(), d.modi.end(), s.modo);
            const int k = std::clamp(static_cast<int>(it == d.modi.end() ? 0 : it - d.modi.begin()) + verso, 0, static_cast<int>(d.modi.size()) - 1);
            m_.vista_periscopio(s.ingrandimento, d.modi[static_cast<std::size_t>(k)], s.filtro, s.sdoppiamento_gradi, s.telecamera_verticale);
        }
    };
    const auto altezza = [&](int passi) { imposta_altezza(st_.armi().bersaglio(), passi * (c.veloce ? 5.0 : 1.0)); };
    if (c.tab && !libretto) pagina_periscopio_ = ((pagina_periscopio_ + c.tab) % PAGINE_PERISCOPIO + PAGINE_PERISCOPIO) % PAGINE_PERISCOPIO;
    if (c.minuti && !libretto && s.sdoppiamento_gradi <= 0.0) altezza(c.minuti);   // [ ] senza libretto: l'altezza sul disco
    for (const auto& k : c.nominati) {
        const auto numero = [&](const char* prefisso) -> std::optional<int> {
            const std::string p = prefisso;
            return k.rfind(p, 0) == 0 && k.size() > p.size() ? std::optional<int>(std::atoi(k.c_str() + p.size())) : std::nullopt;
        };
        if (const auto n = numero("peri_pagina_"); n && *n >= 0 && *n < PAGINE_PERISCOPIO) pagina_periscopio_ = *n;
        if (const auto n = numero("peri_ril_")) brandeggio_ = normalizza_360(*n);
        if (const auto n = numero("peri_punta_"))
            for (const auto& x : segni()) if (x.id == *n) brandeggio_ = x.rilevamento;
        if (const auto n = numero("peri_scegli_"); n && *n >= 0 && *n < static_cast<int>(pp.periscopi().size())) {
            if (*n != pp.indice()) ordina({t, TipoOrdine::scegli_periscopio, 0, 0, *n});
            else azione_posto(Azione::periscopio);
        }
    }
    maniglia_ = 0;
    for (const auto& [x, y] : c.clic) {
        const auto q = tocco({x, y});
        presa_periscopio_ = {};
        switch (q.zona) {
            case Zona::vista: presa_periscopio_ = {PresaPeriscopio::Cosa::vista, x, y, 0}; brandeggio_.reset(); break;
            case Zona::maniglia:
                if (q.quale == 1) ingrandisci(q.verso);
                else presa_periscopio_ = {PresaPeriscopio::Cosa::maniglia, x, y, q.verso};
                break;
            case Zona::manopola: manopola(q.quale, q.verso); break;
            case Zona::nastro:
                if (const int id = y >= po.nastro.y + pp_::NASTRO_NUMERI ? contatto_sul_nastro(x) : -1; id >= 0) scelto_ = id, chiudi_bersaglio(false);
                else brandeggio_ = normalizza_360(ril_vista_ + gradi(std::atan((x + 0.5 - po.occhio_x) / scala_vista_larga())));
                break;
            case Zona::cerchio: {   // sopra una lettera, proprio il suo rilevamento
                brandeggio_ = normalizza_360(m_.giocatore()->rotta + q.gradi);
                double vicino = 7.0;
                for (const auto& [id, posto] : sul_cerchio())
                    if (const double lontano = std::hypot(posto.x - x, posto.y - y); lontano < vicino)
                        for (const auto& s : segni()) if (s.id == id) vicino = lontano, brandeggio_ = s.rilevamento;
                break;
            }
            case Zona::quadrante: mira_alta(q.gradi); break;
            case Zona::altezza: altezza(q.verso); break;
            case Zona::stadimetro: presa_periscopio_ = {PresaPeriscopio::Cosa::volantino, x, y, 0}; break;
            default: break;
        }
    }
    if (presa_periscopio_.cosa != PresaPeriscopio::Cosa::niente) {
        auto& q = presa_periscopio_;
        const auto [x, y] = c.mouse;
        if (x >= 0 && q.cosa == PresaPeriscopio::Cosa::vista) {   // la scena segue la mano
            const double ppr = scala_vista_larga();
            vista.rilevamento = normalizza_360(vista.rilevamento - gradi((x - q.x) / ppr));
            if (y != q.y) mira_alta(elevazione_voluta_ + gradi((y - q.y) / ppr));
            q.x = x, q.y = y;
        }
        if (q.cosa == PresaPeriscopio::Cosa::maniglia) maniglia_ = q.verso;   // tenuta: come la freccia, 20 gradi al secondo
        if (x >= 0 && q.cosa == PresaPeriscopio::Cosa::volantino) {   // il volantino si gira attorno al suo centro, uno scatto ogni 15 gradi
            const auto angolo = [&](int ax, int ay) { return gradi(std::atan2(ax + 0.5 - po.stadimetro_x, po.stadimetro_y - ay - 0.5)); };
            const int scatti = static_cast<int>(normalizza_180(angolo(x, y) - angolo(q.x, q.y)) / 15.0);
            if (scatti) { sposta_telemetro(scatti, c.veloce); q.x = x, q.y = y; }
        }
        if (!c.premuto || !c.rilascio.empty()) q = {};
    }
    if (c.rotella) {
        const auto q = tocco(c.mouse);
        const int verso = c.rotella > 0 ? 1 : -1;
        switch (q.zona) {
            case Zona::vista: ingrandisci(verso); break;
            case Zona::maniglia: if (q.quale) ingrandisci(verso); else mira_alta(elevazione_voluta_ + c.rotella); break;
            case Zona::quadrante: mira_alta(elevazione_voluta_ + c.rotella); break;
            case Zona::manopola: manopola(q.quale, verso); break;
            case Zona::nastro: brandeggio_.reset(); vista.rilevamento = normalizza_360(vista.rilevamento + c.rotella * s_campo() / 32.0); break;
            case Zona::cerchio: brandeggio_ = normalizza_360(brandeggio_.value_or(vista.rilevamento) + 5.0 * c.rotella); break;
            case Zona::altezza: altezza(c.rotella); break;
            case Zona::stadimetro: sposta_telemetro(c.rotella, c.veloce); break;
            case Zona::schermo: pagina_periscopio_ = std::clamp(pagina_periscopio_ - verso, 0, PAGINE_PERISCOPIO - 1); break;
            default: break;
        }
    }
    if (c.ruota) brandeggio_.reset();   // le frecce riprendono la mano
    if (brandeggio_) {
        const double manca = normalizza_180(*brandeggio_ - vista.rilevamento), passo = BRANDEGGIO_GRADI_S * dt;
        if (std::fabs(manca) <= passo) vista.rilevamento = *brandeggio_, brandeggio_.reset();
        else vista.rilevamento = normalizza_360(vista.rilevamento + std::copysign(passo, manca));
    }
}

double InterfacciaMissione::s_campo() const {   // il campo dell'ingrandimento scelto, gradi
    const PostoPeriscopi& pp = *m_.posto_periscopi();
    const auto& v = pp.dati()->campi_gradi;
    return v.empty() ? 32.0 : v[static_cast<std::size_t>(std::clamp(pp.stato().ingrandimento, 0, static_cast<int>(v.size()) - 1))];
}

}  // namespace m688
