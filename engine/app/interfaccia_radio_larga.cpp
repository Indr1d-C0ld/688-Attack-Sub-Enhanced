// La postazione Radio a 960x540 dentro la partita (roadmap 40): la telescrivente con tutto il traffico della missione, il
// ricevitore ESM, le antenne, le regole d'ingaggio e il trasmettitore (app/radio_larga) presi dalla sala radio
// (nucleo/radio), dall'ESM del battello (nucleo/elettronica) e dal registro. I tasti sono quelli della stazione di sempre
// (interfaccia.cpp, cifra); ogni comando e' un ordine, quindi entra nello storico, nel replay e nella ripresa.
//
// L'esito di una trasmissione (il rilevamento della radiogoniometria nemica) non si mostra: il comandante non lo sa.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string_view>

#include "interfaccia.hpp"
#include "missioni/periscopi_missione.hpp"
#include "nucleo/elettronica.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "nucleo/radio.hpp"
#include "radio_alfa_posti.hpp"
#include "radio_larga.hpp"

namespace m688 {

namespace pr_ = posti_radio;
namespace pa_ = posti_molnija;   // l'Alfa: la carta, lo schermo e il registro hanno le stesse misure
using LuceTasto = StatoRadioLarga::Luce;

namespace {

constexpr larga::Rampa fosf{pr_::I_FOSFORO, pr_::N_FOSFORO};
constexpr int SX = 6, DX = pr_::SCHERMO.w - 6;        // i margini dei fogli
constexpr int PAGINE_RADIO = 5;
constexpr int COLONNA_CARTA = pr_::TESTO_CARTA.w - 6;
constexpr double GUARDIA_APERTA_S = 8.0, GUARDIA_PREMUTA_S = 0.5;
constexpr std::array<double, 5> SCALE_TEMPO{6.0, 12.0, 30.0, 60.0, 120.0};   // secondi nella traccia dell'ESM
constexpr const char BANDE_ESM[] = "BCDEFGHIJ";
// i limiti delle bande NATO, GHz (docs/ricerca/11 §2)
constexpr std::array<std::pair<double, double>, pr_::BANDE> GHZ{{{0.25, 0.5}, {0.5, 1.0}, {1.0, 2.0}, {2.0, 3.0}, {3.0, 4.0}, {4.0, 6.0}, {6.0, 8.0}, {8.0, 10.0}, {10.0, 20.0}}};
constexpr double LARGO_LOBO_CONTINUO_S = 0.35;        // sotto questo giro il ricevitore sente un tono continuo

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
std::string testo(const TestoRadio& t) { return t.it.empty() ? t.en : bil(t.it, t.en); }
std::string ora_dtg(const std::string& dtg) { return dtg.size() >= 7 ? dtg.substr(2, 5) : dtg; }   // «241530Z OCT 89» -> «1530Z»

VoceSchermo voce(int x, std::string s, double forza = 0.80) { VoceSchermo v; v.x = x; v.testo = std::move(s); v.forza = forza; return v; }
VoceSchermo destra(int x, std::string s, double forza = 0.92) { auto v = voce(x, std::move(s), forza); v.destra = true; return v; }
VoceSchermo tinta(VoceSchermo v, int colore) { v.colore = colore; return v; }
RigaSchermo riga(std::vector<VoceSchermo> v, int alta = 10) { RigaSchermo r; r.voci = std::move(v); r.alta = alta; return r; }
RigaSchermo filo() { RigaSchermo r; r.filo = true; return r; }

int banda_esm(const std::string& b) {
    const char* p = b.empty() ? nullptr : std::strchr(BANDE_ESM, b[0]);
    return p && *p ? static_cast<int>(p - BANDE_ESM) : -1;
}
int rischio_a_colore(Rischio r) { return r == Rischio::sicuro ? 0 : r == Rischio::attenzione ? 1 : 2; }
constexpr int COLORI_RISCHIO[3] = {10, 14, 12};

// Ogni apparato sta sulla sua frequenza dentro la banda: il catalogo da' quella tipica del modello, l'esemplare se ne scosta
double ghz_apparato(const Radar& r, int unita) {
    const int b = banda_esm(r.banda);
    if (b < 0) return r.ghz;
    unsigned h = static_cast<unsigned>(unita + 1) * 2654435761u;
    for (const char c : r.id) h = (h ^ static_cast<unsigned char>(c)) * 16777619u;
    const auto [lo, hi] = GHZ[static_cast<std::size_t>(b)];
    return std::clamp(r.ghz + (static_cast<double>(h >> 16 & 1023u) / 1023.0 - 0.5) * 0.7 * (hi - lo), lo, hi);
}

// Il periodo del giro come lo misura l'operatore dai passaggi sentiti: il fascio non si sente a ogni giro, e l'errore cala
// coi passaggi
struct Misura { double periodo = 0.0, errore = 0.0; };
std::optional<Misura> periodo_misurato(const Intercettazione& x, const Radar& r) {
    if (x.passaggi < 3 || x.ultima <= x.prima) return std::nullopt;
    const double giri_sentiti = r.ghz < 2.0 ? 0.8 : 0.95;
    const double p = (x.ultima - x.prima) / (x.passaggi - 1) * giri_sentiti;
    return Misura{p, p / std::sqrt(static_cast<double>(x.passaggi))};
}

// Il nome per il registro: senza RADAR, che ha la sua colonna, e senza la parentesi con le classi; col punto di domanda
// finche' e' solo il mestiere del radar
std::string senza_radar(std::string s) {
    constexpr std::string_view CODA = " RADAR";
    if (const std::size_t k = s.find(" ("); k != std::string::npos) s.erase(k);
    if (s.size() > CODA.size() && std::string_view(s).substr(s.size() - CODA.size()) == CODA) s.erase(s.size() - CODA.size());
    for (const std::string_view testa : {std::string_view("RADAR "), std::string_view("DI ")}) if (s.rfind(testa, 0) == 0) s.erase(0, testa.size());
    return s;
}
std::string nome_radar(const Intercettazione& x) {
    const std::string s = senza_radar(radar_breve(x));
    return x.identificato || x.passaggi < 2 ? s : s + " ?";
}
const char* rischio_breve(Rischio r) {
    return r == Rischio::sicuro ? tr("SICURO") : r == Rischio::attenzione ? tr("ATTENZIONE") : r == Rischio::probabile ? trc("radio", "PROBABILE") : tr("SCOPERTO");
}

std::string minuti_e(double s) {   // 4 MIN, 45 S
    return s < 90.0 ? forma("%d S", std::max(0, intero(s))) : s < 5400.0 ? forma("%d MIN", intero(s / 60.0)) : forma("%.1f H", s / 3600.0);
}

}  // namespace

// I fogli dello schermo: il traffico, che cosa va in onda, dove ricevono le antenne, l'intelligence, che cosa si e' trasmesso
struct PagineRadio {
    const InterfacciaMissione& i;
    const Missione& m;
    const SalaRadio& r;
    const UnitaClassica& g;
    const StatoAntenne antenne;
    double ora;                      // s di missione
    const Font& f;

    std::string z(double t) const { return ora_dtg(r.dtg(t)); }
    int colore(Precedenza p) const { return p == Precedenza::flash ? 14 : -1; }

    std::vector<RigaSchermo> traffico() const {
        std::vector<RigaSchermo> v;
        const auto lista = i.radio_.archivio(r);
        if (lista.empty()) {
            v.push_back(riga({voce(SX, i.radio_.solo_ordini() ? tr("NESSUN ORDINE DI MISSIONE") : tr("NESSUN MESSAGGIO RICEVUTO"), 0.62)}));
            return v;
        }
        v.push_back(riga({destra(26, trc("radio", "N."), 0.55), voce(33, trc("radio", "P"), 0.55), voce(45, trc("radio", "ORA"), 0.55), voce(81, trc("radio", "DA"), 0.55), voce(152, trc("radio", "OGGETTO"), 0.55)}));
        constexpr int POSTI = 10;
        const int n = static_cast<int>(lista.size()), scelto = std::clamp(i.radio_.scelto(), 0, n - 1), primo = std::clamp(scelto - POSTI / 2, 0, std::max(0, n - POSTI));
        for (int k = primo; k < std::min(n, primo + POSTI); ++k) {
            const Ricevuto& x = *lista[static_cast<std::size_t>(k)];
            const MessaggioRadio& q = x.messaggio;
            const int col = colore(q.precedenza);
            const bool falso = x.verificato && !q.autentico, aperto = !q.autenticazione.empty() && !x.verificato;
            RigaSchermo l = riga({tinta(destra(26, std::to_string(q.serie)), col), tinta(voce(33, std::string(1, sigla_precedenza(q.precedenza)), 0.92), col), voce(45, ora_dtg(q.dtg), 0.7),
                                  voce(81, larga::entro(f, alto(q.da), 66), 0.7), tinta(voce(152, larga::entro(f, alto(q.oggetto), DX - 152 - (falso || aperto ? 10 : 0)), k == scelto ? 1.0 : 0.85), col)});
            if (falso || aperto) l.voci.push_back(tinta(destra(DX, falso ? "!" : "?"), falso ? 12 : 14));
            l.comando = "radio_msg_" + std::to_string(k);
            l.scelta = k == scelto;
            v.push_back(std::move(l));
        }
        if (n < POSTI) v.push_back(filo()), v.push_back(riga({tinta(voce(SX, larga::entro(f, buchi(), DX - SX), 0.7), r.persi().empty() ? -1 : 14)}));
        return v;
    }

    std::string buchi() const {
        const auto persi = r.persi();
        if (persi.empty()) return tr("SERIE COMPLETA");
        std::string s = tr("MANCANO NELLA SERIE:");
        for (const int n : persi) s += " " + std::to_string(n);
        return s;
    }

    std::vector<RigaSchermo> in_onda() const {
        std::vector<RigaSchermo> v;
        const auto prossimi = r.in_programma();
        const auto adesso = r.in_onda();
        const double finestra = r.prossima_finestra(ora), tolleranza = r.tolleranza_finestra_s();
        // la linea del tempo: a sinistra il passato, la riga chiara e' adesso, i blocchi sono le messe in onda
        double lunga = 1200.0;
        for (std::size_t k = 0; k < std::min<std::size_t>(prossimi.size(), 4); ++k) lunga = std::max(lunga, prossimi[k].fine - ora);
        lunga = std::clamp(std::ceil(lunga / 600.0) * 600.0, 1200.0, 7200.0);
        const double prima = lunga / 6.0;
        constexpr int H = 31, X0 = SX, X1 = DX;
        const auto x_di = [&](double t) { return X0 + std::clamp((t - ora + prima) / (lunga + prima), 0.0, 1.0) * (X1 - X0); };
        GraficoSchermo k;
        for (int x = X0; x <= X1; x += 3) k.punti.push_back({x, 22, 1, fosf(0.35)});
        for (int y = 24; y < 27; ++y) k.linee.push_back({x_di(finestra - tolleranza), y + 0.0, x_di(finestra + tolleranza), y + 0.0, 9});   // la finestra
        int libera = X0 - 20;                         // dove finisce l'ultimo numero scritto: due vicini si coprirebbero
        const auto blocco = [&](const MessaInOnda& o, bool ora_in_onda) {
            const double x0 = x_di(o.inizio), x1 = std::max(x0 + 2.0, x_di(o.fine) - 1.0);
            if (o.inizio > ora + lunga) return;
            const std::uint8_t col = o.precedenza == Precedenza::flash ? std::uint8_t{14} : fosf(ora_in_onda ? 1.0 : 0.55);
            for (int y = 11; y < 21; ++y) if (ora_in_onda || y == 11 || y == 20) k.linee.push_back({x0, y + 0.0, x1, y + 0.0, col});
            k.linee.push_back({x0, 11.0, x0, 20.0, col}), k.linee.push_back({x1, 11.0, x1, 20.0, col});
            if (const int x = std::clamp(intero(x0), X0, X1 - 16); x >= libera) k.scritte.push_back({x, 1, std::to_string(o.serie), ora_in_onda ? 1.0 : 0.6}), libera = x + 6 * static_cast<int>(std::to_string(o.serie).size()) + 2;
        };
        if (adesso) blocco(*adesso, true);
        for (std::size_t n = 0; n < std::min<std::size_t>(prossimi.size(), 6); ++n) blocco(prossimi[n], false);
        k.linee.push_back({x_di(ora), 9.0, x_di(ora), 27.0, 15});
        RigaSchermo tempo;
        tempo.alta = H;
        tempo.grafico = std::move(k);
        v.push_back(std::move(tempo));
        if (adesso)
            v.push_back(riga({tinta(voce(SX, trf("IN ONDA {}  {} {}", adesso->serie, std::string(1, sigla_precedenza(adesso->precedenza)), nome_precedenza(adesso->precedenza)), 1.0), colore(adesso->precedenza)),
                              destra(DX, trf("{}a, FINO ALLE {}", adesso->ripetizione, z(adesso->fine)), 0.7)}));
        else v.push_back(riga({voce(SX, tr("IN ONDA  -"), 0.6)}));
        for (std::size_t n = 0; n < std::min<std::size_t>(prossimi.size(), 3); ++n) {
            const auto& o = prossimi[n];
            v.push_back(riga({tinta(voce(SX, trf("POI {}  {} {}", o.serie, std::string(1, sigla_precedenza(o.precedenza)), nome_precedenza(o.precedenza)), 0.7), colore(o.precedenza)),
                              destra(DX, trf("{}, FRA {}", z(o.inizio), minuti_e(o.inizio - ora)), 0.7)}));
        }
        v.push_back(filo());
        const bool aperta = std::fabs(finestra - ora) <= tolleranza;
        v.push_back(riga({voce(SX, tr("FINESTRA"), 0.6), tinta(destra(DX, aperta ? trf("APERTA FINO ALLE {}", z(finestra + tolleranza)) : trf("{} +- {}, FRA {}", z(finestra), minuti_e(tolleranza), minuti_e(finestra - tolleranza - ora))), aperta ? 10 : -1)}));
        if (const auto ss = r.sessioni(ora); !ss.empty()) {   // il guinzaglio: le sessioni obbligatorie
            int fatte = 0, mancate = 0;
            for (const auto& x : ss) fatte += x.stato == Sessione::Stato::fatta, mancate += x.stato == Sessione::Stato::mancata;
            v.push_back(riga({voce(SX, tr("SESSIONI"), 0.6), tinta(destra(DX, trf("FATTE {}, MANCATE {}", fatte, mancate)), mancate ? 14 : -1)}));
        }
        v.push_back(riga({tinta(voce(SX, larga::entro(f, buchi(), DX - SX), 0.8), r.persi().empty() ? -1 : 14)}));
        return v;
    }

    // Dove si riceve: la velocita' in orizzontale, la quota in verticale, e il battello dentro
    std::vector<RigaSchermo> ricevitori() const {
        const ParametriRadio& p = r.parametri();
        constexpr int H = 82, X0 = 28, X1 = 176, Y0 = 2, Y1 = 70;
        constexpr double KN = 25.0;
        const double albero_m = std::min(p.quota_albero_m, PostoEnhanced::QUOTA_PERISCOPICA_M + 1.0);   // piu' giu' rientrano da soli
        const double fondo = r.elf() ? p.quota_elf_m * 1.1 : p.quota_filo_m * 1.25;
        const auto mostrata = [&](double q) { UnitaClassica u = g; u.quota = q; return quota_a_schermo(m, u); };
        const auto x_di = [&](double kn) { return X0 + std::clamp(kn / KN, 0.0, 1.0) * (X1 - X0); };
        const auto y_di = [&](double q) { return Y0 + std::clamp(q / fondo, 0.0, 1.0) * (Y1 - Y0); };
        GraficoSchermo k;
        for (int y = Y0; y <= Y1; ++y)
            for (int x = X0; x < X1; ++x) {   // pieno, a meta', niente: tre retini
                const double kn = (x - X0) / static_cast<double>(X1 - X0) * KN, q = (y - Y0) / static_cast<double>(Y1 - Y0) * fondo;
                const bool albero = y <= std::max(Y0 + 5.0, y_di(albero_m)), sotto = q <= p.quota_filo_m;
                if (albero) {
                    if ((x + y) % (kn <= p.velocita_albero_kn ? 2 : 4) == 0) k.punti.push_back({x, y, 1, static_cast<std::uint8_t>(kn <= p.velocita_albero_kn ? 10 : 2)});
                } else if (sotto && kn <= p.filo_meta_kn) {
                    if ((x + 2 * y) % (kn <= p.filo_pieno_kn ? 3 : 7) == 0) k.punti.push_back({x, y, 1, fosf(kn <= p.filo_pieno_kn ? 0.75 : 0.5)});
                } else if (r.elf() && q <= p.quota_elf_m && kn <= p.velocita_elf_kn) {
                    if (x % 4 == 0 && y % 4 == 0) k.punti.push_back({x, y, 1, 9});
                }
                if (kn >= p.filo_rottura_kn && (x - y) % 6 == 0) k.punti.push_back({x, y, 1, 4});   // qui il filo si strappa
            }
        k.linee.push_back({X0 - 1.0, Y0 + 0.0, X0 - 1.0, Y1 + 1.0, fosf(0.4)}), k.linee.push_back({X0 - 1.0, Y1 + 1.0, X1 + 0.0, Y1 + 1.0, fosf(0.4)});
        for (double kn = 0.0; kn <= KN; kn += 5.0) k.scritte.push_back({intero(x_di(kn)) - (kn < 10.0 ? 2 : 5), Y1 + 4, forma("%.0f", kn), 0.45});
        for (const double q : {PostoEnhanced::QUOTA_PERISCOPICA_M, p.quota_filo_m / 2.0, p.quota_filo_m, r.elf() ? p.quota_elf_m : -1.0})
            if (q >= 0.0) k.scritte.push_back({mostrata(q) < 99.5 ? 12 : 6, std::clamp(intero(y_di(q)) - 3, 0, Y1 - 4), forma("%.0f", mostrata(q)), 0.45});
        const double x = x_di(antenne.velocita_kn), y = y_di(antenne.quota_m);
        k.linee.push_back({x - 5.0, y, x + 5.0, y, 15}), k.linee.push_back({x, y - 4.0, x, y + 4.0, 15});
        // a destra le bande, com'e' la ricezione adesso
        int ry = 2;
        const auto lato = [&](const std::string& a, const std::string& b, double forza) { k.scritte.push_back({186, ry, a, 0.6}), k.scritte.push_back({216, ry, b, forza}), ry += 10; };
        for (const Banda b : {Banda::elf, Banda::vlf, Banda::hf, Banda::uhf}) {
            if ((b == Banda::elf && !r.elf()) || (b == Banda::uhf && i.alfa())) continue;   // l'Alfa non ha il satellite
            const Ricezione q = r.ricezione(b);
            lato(nome_banda(b), q == Ricezione::si ? trc("radio", "PIENA") : q == Ricezione::meta ? trc("radio", "A METÀ") : trc("radio", "NIENTE"), q == Ricezione::si ? 1.0 : q == Ricezione::meta ? 0.7 : 0.4);
        }
        ry += 4;
        const bool su = (g.flag54 & 6) != 0;
        lato(trc("radio", "ALBERI"), "", 0.6), ry -= 10;
        k.scritte.push_back({228, ry, su ? trc("albero", "SU") : trc("albero", "GIÙ"), su ? 1.0 : 0.5}), ry += 10;
        lato(trc("radio", "FILO"), r.filo_rotto() ? tr("ROTTO") : r.filo() ? tr("FILATO") : r.filo_in_filata() ? forma("%d%%", intero(100.0 * r.filo_fuori(ora))) : trc("radio", "A BORDO"), r.filo() ? 1.0 : 0.6);
        RigaSchermo gr;
        gr.alta = H + 2;
        gr.grafico = std::move(k);
        std::vector<RigaSchermo> v;
        v.push_back(std::move(gr));
        // perche' non si riceve, o quanto manca per perdere il segnale
        std::string perche;
        int col = 14;
        const double filo_m = mostrata(p.quota_filo_m);
        if (r.filo_rotto()) perche = tr("IL FILO È STRAPPATO: RESTANO GLI ALBERI"), col = 12;
        else if (antenne.ghiaccio) perche = tr("SOTTO IL GHIACCIO: NIENTE ALBERI NÉ FILO");
        else if (r.filo() && antenne.velocita_kn > p.filo_rottura_kn) perche = trf("OLTRE {} NODI IL FILO SI STRAPPA", intero(p.filo_rottura_kn)), col = 12;
        else if (const double s = r.filo_cieco(ora); s > 0.0 && !su) perche = trf("IL FILO È CIECO PER LA VIRATA: ANCORA {}", minuti_e(s));
        else if (r.ricezione(Banda::vlf) == Ricezione::si) perche = tr("SI RICEVE: IL BROADCAST ARRIVA INTERO"), col = 10;
        else if (r.ricezione(Banda::vlf) == Ricezione::meta) perche = tr("TROPPO VELOCI: MEZZO BROADCAST VA PERSO");
        else if (r.filo() && antenne.quota_m > p.quota_filo_m) perche = trf("TROPPO FONDI: IL FILO VUOLE {} M", intero(filo_m));
        else if (r.filo()) perche = trf("TROPPO VELOCI: IL FILO VUOLE {} NODI", intero(p.filo_pieno_kn));
        else if (r.filo_in_filata()) perche = tr("IL FILO STA USCENDO");
        else perche = tr("SENZA ANTENNE: CALA IL FILO O ALZA L'ALBERO");
        v.push_back(riga({tinta(voce(SX, larga::entro(f, perche, DX - SX), 0.92), col)}));
        v.push_back(riga({voce(SX, trf("FILO: {} M, {} NODI", intero(filo_m), intero(p.filo_pieno_kn)), 0.55), destra(DX, trf("ALBERI: {} M, {} NODI", intero(mostrata(PostoEnhanced::QUOTA_PERISCOPICA_M)), intero(p.velocita_albero_kn)), 0.55)}));
        return v;
    }

    static std::string sensore(const std::string& s) {   // chi ha visto il contatto, come lo scrivono le missioni
        if (s == "aereo") return trc("intelligence", "AEREO");
        if (s == "costiera") return trc("intelligence", "COSTIERA");
        if (s == "comando") return trc("intelligence", "COMANDO");
        if (s == "satellite") return trc("intelligence", "SATELLITE");
        return alto(s);   // sigle: SOSUS, P3, LAMPS, TU95...
    }
    std::vector<RigaSchermo> intelligence() const {
        std::vector<RigaSchermo> v;
        const auto lista = i.radio_.archivio(r);
        const auto posto = [&](int serie) {   // il messaggio che l'ha detto
            for (std::size_t k = 0; k < lista.size(); ++k) if (lista[k]->messaggio.serie == serie) return "radio_msg_" + std::to_string(k);
            return std::string();
        };
        const auto contatti = r.intelligence(ora);
        v.push_back(riga({destra(26, trc("radio", "N."), 0.55), voce(33, trc("radio", "FONTE"), 0.55), destra(108, trc("carta", "RIL"), 0.55), destra(148, "NM", 0.55), destra(196, "+- NM", 0.55), destra(DX, trc("radio", "VISTO DA"), 0.55)}));
        if (contatti.empty()) v.push_back(riga({voce(SX, tr("NESSUN CONTATTO D'INTELLIGENCE"), 0.62)}));
        for (const auto& c : contatti) {
            const Vec2 q = c.centro(ora);
            RigaSchermo l = riga({destra(26, std::to_string(c.serie)), voce(33, larga::entro(f, sensore(c.dati.sensore), 50), 0.8), destra(108, forma("%03d", sensato(rilevamento(g.pos, q)))), destra(148, forma("%.1f", distanza(g.pos, q) / MIGLIO)),
                                  destra(196, forma("%.1f", c.semiasse_rotta(ora) / MIGLIO), 0.7), destra(DX, minuti_e(c.eta(ora)), 0.7)});
            l.comando = posto(c.serie);
            v.push_back(std::move(l));
        }
        v.push_back(filo());
        for (const auto& zc : m.zone_ricevute()) {
            const Zona& x = zc.zona;
            static constexpr const char* TIPI[] = {N_("ZONA D'AZIONE"), N_("LIBERA ASW"), N_("PROTETTA"), N_("PROTETTA MOBILE")};
            const std::string fino = !x.valida(ora) ? (x.dal_s > ora ? trf("DALLE {}", z(x.dal_s)) : std::string(tr("SCADUTA"))) : x.al_s < 1e17 ? trf("FINO ALLE {}", z(x.al_s)) : std::string(tr("IN VIGORE"));
            RigaSchermo l = riga({destra(26, std::to_string(x.serie)), voce(33, larga::entro(f, alto(x.id), 60), 0.9), tinta(voce(100, tr(TIPI[static_cast<std::size_t>(x.tipo)]), 0.7), x.dubbia ? 14 : -1), destra(DX, fino, 0.7)});
            l.comando = posto(x.serie);
            v.push_back(std::move(l));
        }
        for (const auto& x : r.ricevuti()) {   // i compiti con una scadenza
            const MessaggioRadio& q = x.messaggio;
            if (q.scade_s < 0.0 || x.tardi) continue;
            const std::string s = trf("COMPITO: {}", alto(q.oggetto));
            RigaSchermo l = riga({destra(26, std::to_string(q.serie)), voce(33, larga::entro(f, s, 220), 0.8)});
            l.comando = posto(q.serie);
            v.push_back(std::move(l));
        }
        salta(v, 1);
        return v;
    }

    std::vector<RigaSchermo> inviati() const {
        std::vector<RigaSchermo> v;
        std::vector<const EventoMissione*> miei;
        double in_aria = 0.0;
        for (const auto& e : m.registro().eventi())
            if (e.tipo == TipoEvento::trasmissione) miei.push_back(&e), in_aria += e.livello == 1 ? 0.0 : r.via(static_cast<TipoTrasmissione>(e.codice), antenne.latitudine).durata_s;
        int verificati = 0, falsi = 0, tardi = 0, ricevuti = 0;
        for (const auto& x : r.ricevuti()) ricevuti += x.messaggio.serie > 0, verificati += x.verificato, falsi += x.verificato && !x.messaggio.autentico, tardi += x.tardi;
        v.push_back(riga({voce(SX, trf("RICEVUTI {}", ricevuti), 0.8), voce(100, trf("PERSI {}", static_cast<int>(r.persi().size())), 0.8), destra(DX, trf("SCADUTI {}", tardi), 0.8)}));
        v.push_back(riga({voce(SX, trf("VERIFICATI {}", verificati), 0.8), destra(DX, trf("FALSI {}", falsi), 0.8)}));
        v.push_back(riga({voce(SX, trf("TRASMISSIONI {}", static_cast<int>(miei.size())), 0.8), destra(DX, trf("IN ARIA {} S IN TUTTO", forma("%.1f", in_aria)), 0.8)}));
        v.push_back(filo());
        if (const auto s = m.slot_in_attesa()) v.push_back(riga({tinta(voce(SX, i.alfa() ? trf("BOA: TRASMETTE ALLE {}, FRA {}", z(*s), minuti_e(*s - ora)) : trf("BOA SLOT: TRASMETTE ALLE {}, FRA {}", z(*s), minuti_e(*s - ora)), 0.92), 14)}));
        if (miei.empty()) v.push_back(riga({voce(SX, tr("NESSUNA TRASMISSIONE: SILENZIO RADIO"), 0.62)}));
        for (auto it = miei.rbegin(); it != miei.rend(); ++it) {
            const auto t = static_cast<TipoTrasmissione>((*it)->codice);
            const auto via = r.via(t, antenne.latitudine);
            const bool boa = (*it)->livello == 1;
            v.push_back(riga({voce(SX, z((*it)->tempo), 0.7), voce(44, alto(tr(nome_trasmissione(t))), 0.92), voce(140, boa ? trc("radio", "DALLA BOA") : nome_banda(via.banda), 0.7), destra(DX, boa ? std::string("VHF") : forma("%.1f S", via.durata_s), 0.7)}));
        }
        salta(v, 4);
        return v;
    }

    void salta(std::vector<RigaSchermo>& v, std::size_t ferme) const {   // la rotella scorre quello che sta sotto l'intestazione
        const std::size_t via = std::min<std::size_t>(static_cast<std::size_t>(std::max(i.radio_viva_.foglio, 0)), v.size() > ferme + 1 ? v.size() - ferme - 1 : 0);
        if (via) v.erase(v.begin() + static_cast<std::ptrdiff_t>(ferme), v.begin() + static_cast<std::ptrdiff_t>(ferme + via));
    }
};

// ------------------------------------------------------------------------------------------------- la carta della telescrivente
const std::vector<RigaCarta>& InterfacciaMissione::rotolo_radio() const {
    const SalaRadio& r = *m_.radio();
    const Font& f = radio_larga_->caratteri().f57;
    const auto lista = radio_.archivio(r);
    int verificati = 0;
    for (const auto* x : lista) verificati += x->verificato + 2 * x->tardi;
    const std::string chiave = forma("%d %zu %d %d", inglese(), lista.size(), verificati, radio_.solo_ordini());
    auto& c = carta_radio_;
    if (chiave != carta_radio_chiave_) {
        carta_radio_chiave_ = chiave;
        c.clear();
        const auto scrivi = [&](const std::string& s, RigaCarta::Tipo tipo, int n) {
            for (const auto& l : StazioneRadio::a_capo(f, s, COLONNA_CARTA)) c.push_back({l, tipo, n, {}, false});
        };
        for (int n = static_cast<int>(lista.size()) - 1; n >= 0; --n) {   // il piu' vecchio in alto, come esce dalla macchina
            const Ricevuto& x = *lista[static_cast<std::size_t>(n)];
            const MessaggioRadio& q = x.messaggio;
            const bool flash = q.precedenza == Precedenza::flash;
            scrivi((q.serie ? trf("SERIE {}", q.serie) : std::string(tr("ORDINI DI MISSIONE"))) + forma("   %c %s", sigla_precedenza(q.precedenza), nome_precedenza(q.precedenza)), flash ? RigaCarta::rosso : RigaCarta::forte, n);
            scrivi(q.dtg + "   " + alto(q.classifica) + (q.serie ? "   " + std::string(nome_banda(x.banda)) + " " + ora_dtg(r.dtg(x.tempo)) : std::string()), RigaCarta::grigio, n);
            if (x.tardi) c.back().timbro = trc("radio", "SCADUTO"), c.back().timbro_rosso = true;
            if (const std::string riga_sola = trf("DA: {}   A: {}", alto(q.da), alto(q.a)); !q.a.empty() && f.larghezza(riga_sola, 1) <= COLONNA_CARTA) scrivi(riga_sola, RigaCarta::nero, n);
            else {
                scrivi(trf("DA: {}", alto(q.da)), RigaCarta::nero, n);
                if (!q.a.empty()) scrivi(trf("A: {}", alto(q.a)), RigaCarta::nero, n);
            }
            if (!q.oggetto.empty()) scrivi(trf("OGG.: {}", alto(q.oggetto)), RigaCarta::nero, n);
            if (!q.autenticazione.empty()) {
                const std::size_t gruppo = c.size();   // il timbro va sulla riga del gruppo, la prima se ne prende due
                scrivi(trf("AUTENTICAZIONE {}: {}", alto(q.autenticazione), !x.verificato ? tr("DA VERIFICARE (INVIO)") : q.autentico ? tr("VALIDA") : tr("NON VALIDA, POSSIBILE INGANNO")), x.verificato && !q.autentico ? RigaCarta::rosso : RigaCarta::nero, n);
                if (x.verificato) c[gruppo].timbro = q.autentico ? trc("radio", "AUTENTICO") : trc("radio", "FALSO"), c[gruppo].timbro_rosso = !q.autentico;
            }
            if (x.tardi) scrivi(tr("RICEVUTO DOPO LA SCADENZA DEL COMPITO: NON VALE PIU'"), RigaCarta::rosso, n);
            c.push_back({{}, RigaCarta::nero, n, {}, false});
            scrivi(alto(testo(q.testo)), RigaCarta::nero, n);
            c.push_back({{}, RigaCarta::nero, n, {}, false});
            c.push_back({{}, RigaCarta::taglio, n, {}, false});
        }
        if (lista.empty()) scrivi(radio_.solo_ordini() ? tr("NESSUN ORDINE DI MISSIONE") : tr("NESSUN MESSAGGIO RICEVUTO"), RigaCarta::grigio, -1);
        carta_ferma_ = c.size();
    }
    c.resize(carta_ferma_);
    if (const std::string arriva = alto(testo(r.testo_in_arrivo())); !arriva.empty()) {   // quello che la macchina sta battendo
        const auto o = r.in_onda();
        const Precedenza p = o ? o->precedenza : Precedenza::routine;
        c.push_back({trf("SERIE {}", o ? o->serie : 0) + forma("   %c %s", sigla_precedenza(p), nome_precedenza(p)), p == Precedenza::flash ? RigaCarta::rosso : RigaCarta::forte, -1, {}, false});
        c.push_back({trf("IN ARRIVO: {} PER CENTO", intero(100.0 * r.progresso())), RigaCarta::grigio, -1, {}, false});
        c.push_back({});
        for (const auto& l : StazioneRadio::a_capo(f, arriva, COLONNA_CARTA)) c.push_back({l, RigaCarta::nero, -1, {}, false});
    }
    return c;
}

double InterfacciaMissione::posto_sulla_carta(int messaggio) const {
    const auto& c = rotolo_radio();
    int prima = -1, ultima = -1;
    for (int n = 0; n < static_cast<int>(c.size()); ++n)
        if (messaggio < 0 || c[static_cast<std::size_t>(n)].messaggio == messaggio) prima = prima < 0 ? n : prima, ultima = n;
    if (messaggio < 0 || prima < 0) return static_cast<double>(c.size()) - pr_::RIGHE_CARTA;
    // tutto, se ci sta: l'ultima riga in fondo; se e' piu' lungo, dall'inizio
    return ultima - prima + 1 >= pr_::RIGHE_CARTA ? prima : ultima + 1 - pr_::RIGHE_CARTA;
}

// ------------------------------------------------------------------------------------------------- l'ESM
std::vector<const Intercettazione*> InterfacciaMissione::intercetti_radio() const {
    std::vector<const Intercettazione*> v;
    for (const auto& x : m_.intercettazioni())
        if (radio_viva_.banda < 0 || banda_esm(x.banda) == radio_viva_.banda) v.push_back(&x);
    std::stable_sort(v.begin(), v.end(), [](const auto* a, const auto* b) {
        const int ra = rischio_a_colore(a->rischio), rb = rischio_a_colore(b->rischio);
        return ra != rb ? ra > rb : a->ampiezza != b->ampiezza ? a->ampiezza > b->ampiezza : a->prima < b->prima;
    });
    return v;
}

int InterfacciaMissione::intercetto_scelto(const std::vector<const Intercettazione*>& v) const {
    if (radio_viva_.emettitore)
        for (std::size_t k = 0; k < v.size(); ++k)
            if (v[k]->unita == radio_viva_.emettitore->first && v[k]->radar == radio_viva_.emettitore->second) return static_cast<int>(k);
    return v.empty() ? -1 : 0;   // il piu' pericoloso
}

void InterfacciaMissione::disegna_radio_larga(Tela& t, const StatoPannello& p) const {
    const auto* g = m_.giocatore();
    const SalaRadio& r = *m_.radio();
    const double ora = m_.tempo(), vivo = tempo_disegno_ >= 0.0 ? tempo_disegno_ : ora;
    const auto utc = [&](double q) { return p.tempo_s + (q - ora); };
    const StatoAntenne antenne = m_.antenne_giocatore();
    const PostoPeriscopi* pp = m_.con_periscopi() ? m_.posto_periscopi() : nullptr;
    const auto& viva = radio_viva_;
    StatoRadioLarga s;
    s.ora_utc_s = p.tempo_s;
    s.compressione = in_pausa() ? 0.0 : p.compressione;
    s.prua = p.manovra ? p.manovra->rotta : g->rotta;
    s.nodi = p.manovra ? p.manovra->velocita_kn : g->velocita;
    s.quota_m = p.manovra ? p.manovra->quota_m : quota_a_schermo(m_, *g);
    s.notte = !alfa() && tema_consolle(BattelloTema::usa688, p.luce).luce == LuceSala::rossa;   // il posto centrale dell'Alfa tiene la luce bianca
    s.tempo_s = vivo;
    s.persi = static_cast<int>(r.persi().size());
    s.giri = viva.giri;
    const bool antenna = (g->flag54 & 4) != 0, periscopio = pp ? pp->stato().alzata > 0.0 : (g->flag54 & 2) != 0;

    // la finestra di comunicazione
    const double centro = r.prossima_finestra(ora), mezza = r.tolleranza_finestra_s();
    s.finestra_aperta = std::fabs(centro - ora) <= mezza;
    s.finestra_s = std::max(0.0, centro - mezza - ora);
    s.finestra_da_h = std::fmod(utc(centro - mezza) / 3600.0 + 48.0, 24.0), s.finestra_a_h = std::fmod(utc(centro + mezza) / 3600.0 + 48.0, 24.0);

    // ---- l'ESM
    s.esm = antenna || (pp ? m_.esm_in_testa() : periscopio);
    const CatalogoElettronico* catalogo = m_.catalogo_elettronico();
    const auto echi = intercetti_radio();
    const int scelto = intercetto_scelto(echi);
    const Font& f = radio_larga_->caratteri().f57;
    bool minaccia = false;
    for (const auto& x : m_.intercettazioni()) {
        if (const int b = banda_esm(x.banda); b >= 0) s.bande[static_cast<std::size_t>(b)] = s.esm;
        minaccia = minaccia || (s.esm && rischio_a_colore(x.rischio) == 2);
    }
    const auto apparato = [&](const Intercettazione& x) { return catalogo ? catalogo->trova_radar(x.radar) : nullptr; };
    for (const auto* x : echi) {
        const Radar* q = apparato(*x);
        const int b = std::max(banda_esm(x->banda), 0);
        const auto [lo, hi] = GHZ[static_cast<std::size_t>(b)];
        const double u = q ? (ghz_apparato(*q, x->unita) - lo) / (hi - lo) : 0.5;
        s.echi.push_back({(b + u) / pr_::BANDE, x->rilevamento, x->errore_gradi, x->ampiezza, rischio_a_colore(x->rischio), std::exp(-std::max(0.0, ora - x->ultima) / std::max(1.5, q ? 0.8 * q->periodo_s : 2.0))});
    }
    s.eco_scelto = scelto;
    s.banda_scelta = viva.banda;
    s.finestra_tempo_s = SCALE_TEMPO[static_cast<std::size_t>(std::clamp(viva.tempi, 0, static_cast<int>(SCALE_TEMPO.size()) - 1))];
    std::string simili;
    if (scelto >= 0) {
        const Intercettazione& x = *echi[static_cast<std::size_t>(scelto)];
        const Radar* q = apparato(x);
        s.scritta_tempo = forma("%03d° ", sensato(x.rilevamento)) + (q ? forma("%.2f ", ghz_apparato(*q, x.unita)) : std::string()) + nome_radar(x);
        if (q) {
            s.scansione_s = q->periodo_s;
            s.fase = (ora - x.prima) / q->periodo_s;
            s.sentito_da_s = ora - x.prima + 0.5 * q->periodo_s;
            s.sentito_a_s = std::max(0.0, ora - x.ultima - std::max(6.0, 4.0 * q->periodo_s));   // se tace da piu' di quattro giri, e' spento
            const auto misura = periodo_misurato(x, *q);
            if (!misura) s.scritta_periodo = trf("GIRO: ANCORA {} PASSAGGI", std::max(1, 3 - x.passaggi));
            else if (misura->periodo < LARGO_LOBO_CONTINUO_S) s.scritta_periodo = tr("SEGNALE CONTINUO");
            else s.scritta_periodo = trf("GIRO {} S, +- {}", forma("%.1f", misura->periodo), forma("%.1f", std::max(0.1, misura->errore)));
            // che cosa puo' essere davvero: i radar del catalogo nella stessa banda, con un giro che torna con la misura
            if (misura)
                for (const auto& [id, altro] : catalogo->radar)
                    if (altro.banda == x.banda && std::fabs(altro.periodo_s - misura->periodo) <= std::max(0.12 * altro.periodo_s, 1.6 * misura->errore))
                        simili += (simili.empty() ? "" : ", ") + senza_radar(alto(tr(altro.nome)));
        }
    }
    {   // il registro delle intercettazioni
        auto& v = s.intercetti;
        constexpr int R = pr_::VETRO_LISTA.w - 6;
        if (!s.esm && echi.empty()) v.push_back(riga({voce(SX, tr("ALBERI GIÙ: L'ESM NON SENTE"), 0.62)}));
        else if (echi.empty()) v.push_back(riga({voce(SX, viva.banda >= 0 ? trf("NESSUN RADAR IN BANDA {}", std::string(1, BANDE_ESM[viva.banda])) : std::string(tr("NESSUN RADAR IN ARIA")), 0.62)}));
        else {
            v.push_back(riga({voce(SX, trc("carta", "RIL"), 0.55), destra(56, "GHZ", 0.55), voce(63, trc("periscopio", "RADAR"), 0.55), destra(236, trc("radio", "RISCHIO"), 0.55), destra(R, trc("periscopio", "FORZA"), 0.55)}));
            constexpr int POSTI = 4;
            const int n = static_cast<int>(echi.size()), primo = std::clamp(scelto - 1, 0, std::max(0, n - POSTI));
            for (int k = primo; k < std::min(n, primo + POSTI); ++k) {
                const Intercettazione& x = *echi[static_cast<std::size_t>(k)];
                const Radar* q = apparato(x);
                const int col = COLORI_RISCHIO[rischio_a_colore(x.rischio)];
                const std::string rischio = rischio_breve(x.rischio);
                const char* verso = x.tendenza == Tendenza::avvicinamento ? "+" : x.tendenza == Tendenza::allontanamento ? "-" : " ";
                RigaSchermo l = riga({voce(SX, forma("%03d", sensato(x.rilevamento)), 0.92), destra(56, q ? forma("%.2f", ghz_apparato(*q, x.unita)) : x.banda, 0.8), voce(63, larga::entro(f, nome_radar(x), 236 - 63 - 5 - larga::largo(f, rischio)), k == scelto ? 1.0 : 0.85),
                                      tinta(destra(236, rischio), col), destra(R, forma("%d%s", x.ampiezza, verso))});
                l.comando = "radio_eco_" + std::to_string(k);
                l.scelta = k == scelto;
                v.push_back(std::move(l));
            }
            v.push_back(filo());
            if (!s.esm) v.push_back(riga({voce(SX, trf("SENTITI PRIMA DI CALARE L'ALBERO, {} FA", minuti_e(ora - echi[static_cast<std::size_t>(scelto)]->ultima)), 0.66)}));
            else v.push_back(riga({voce(SX, larga::entro(f, simili.empty() ? std::string(tr("SIMILI: SERVONO ALTRI PASSAGGI")) : trf("PUÒ ESSERE: {}", simili), R - SX), 0.66)}));
        }
    }

    // ---- le antenne
    s.albero = antenna ? 1.0 : 0.0;
    s.periscopio = pp ? pp->stato().alzata : periscopio ? 1.0 : 0.0;
    s.filo = r.filo_fuori(ora);
    s.filo_m = s.filo * pr_::FILO_M;
    s.filo_rotto = r.filo_rotto();
    s.filo_muove = r.filo_in_filata();
    s.boa = m_.slot_in_attesa() ? 1 : 0;
    s.satellite = r.lato() == LatoRadio::usa && std::fabs(antenne.latitudine) <= r.parametri().latitudine_satellite;
    s.leve = {antenna, r.filo() || r.filo_in_filata()};
    const auto ago = [&](Ricezione q, int k) {   // il segnale trema un poco
        const double tremito = 0.03 * std::sin(vivo * (5.1 + k)) + 0.02 * std::sin(vivo * (11.7 + 2.0 * k));
        return q == Ricezione::si ? 0.84 + tremito : q == Ricezione::meta ? 0.46 + 2.0 * tremito : 0.02;
    };
    const auto adesso = r.in_onda();
    if (alfa()) s.strumenti = {ago(r.elf() ? r.ricezione(Banda::elf) : Ricezione::no, 0), ago(r.ricezione(Banda::vlf), 1), ago(r.ricezione(Banda::hf), 2), std::min(r.progresso(), 1.0), 0.0};   // niente satellite: l'ELF di ZEVS
    else s.strumenti = {ago(r.ricezione(Banda::vlf), 0), ago(r.ricezione(Banda::hf), 1), ago(r.ricezione(Banda::uhf), 2), std::min(r.progresso(), 1.0), 0.0};

    // ---- la telescrivente
    const auto lista = radio_.archivio(r);
    s.carta = &rotolo_radio();
    s.messaggio_scelto = lista.empty() ? -1 : std::clamp(radio_.scelto(), 0, static_cast<int>(lista.size()) - 1);
    s.riga_alta = intero(viva.posta && (tempo_disegno_ >= 0.0 || viva.a_mano) ? viva.riga : posto_sulla_carta(s.carta->size() > carta_ferma_ && s.messaggio_scelto <= 0 ? -1 : s.messaggio_scelto));
    s.batte = s.carta->size() > carta_ferma_;
    if (s.batte) s.carrello = std::clamp(larga::largo(f, s.carta->back().testo) / static_cast<double>(COLONNA_CARTA), 0.0, 1.0);
    bool da_verificare = false, flash = adesso && adesso->precedenza == Precedenza::flash;
    for (const auto& x : r.ricevuti()) {
        da_verificare = da_verificare || (!x.messaggio.autenticazione.empty() && !x.verificato);
        flash = flash || (x.messaggio.precedenza == Precedenza::flash && ora - x.tempo < 60.0);
    }
    s.luci_telex = {r.ricezione(Banda::vlf) != Ricezione::no, r.progresso() > 0.0, flash, da_verificare};

    // ---- le regole d'ingaggio, secondo i messaggi ricevuti
    const Roe roe = r.roe_ricevute();
    for (std::size_t c = 0; c < s.roe.size(); ++c) s.roe[c] = static_cast<int>(roe.stato[c]), s.roe_dubbia[c] = roe.dubbia[c];

    // ---- il trasmettitore
    s.tipo = static_cast<int>(radio_.tipo());
    const auto via = r.via(radio_.tipo(), antenne.latitudine);
    s.durata = via.durata_s < 9.95 ? forma("%.1f", via.durata_s) : forma("%.0f", via.durata_s);
    const bool puo = antenne.albero && antenne.quota_m <= r.parametri().quota_albero_m;
    s.via = !puo ? trc("radio", "ALBERI GIÙ") : via.banda == Banda::uhf ? trc("radio", "UHF, SAT.") : nome_banda(via.banda);
    s.via_colore = !puo ? 2 : via.banda == Banda::uhf ? 0 : 1;
    for (auto it = m_.registro().eventi().rbegin(); it != m_.registro().eventi().rend() && ora - it->tempo < 300.0; ++it)
        if (it->tipo == TipoEvento::trasmissione && it->livello != 1 && ora - it->tempo <= std::max(1.5, r.via(static_cast<TipoTrasmissione>(it->codice), antenne.latitudine).durata_s)) s.in_onda = true;
    if (s.in_onda) s.strumenti[pr_::POTENZA] = 0.82 + 0.03 * std::sin(vivo * 9.0);
    s.guardia = viva.guardia;
    s.scarico = r.scarico_satellite(ora);
    s.boe = std::min(m_.boe_slot(), pr_::BOE);
    s.ritardo = forma("%d", intero(radio_.ritardo_s() / 60.0));
    const bool radar = m_.radar_giocatore_acceso();
    s.spie = {r.progresso() > 0.0, minaccia, s.in_onda || radar};

    // ---- i cappucci
    const auto luce = [](bool si) { return si ? LuceTasto::acceso : LuceTasto::spento; };
    const auto corto = [&](const char* k0) {   // Ctrl+G si scrive ^G
        std::string k = tasto_vero(k0);
        if (k.rfind("CTRL+", 0) == 0) k = "^" + k.substr(5);
        return k.size() > 6 ? std::string() : k;
    };
    const auto albero = [](bool su) { return su ? trc("albero", "SU") : trc("albero", "GIÙ"); };
    const std::string corsa = !pp ? std::string(albero(periscopio)) : pp->stato().danneggiato ? tr("AVARIA") : pp->stato().su ? trc("albero", "SU")
                            : pp->stato().alzata > 0.0 ? forma("%d%%", static_cast<int>(pp->stato().alzata * 100.0)) : std::string(trc("albero", "GIÙ"));
    const auto quota_mostrata = [&](double q) { UnitaClassica u = *g; u.quota = q; return forma("%.0f M", quota_a_schermo(m_, u)); };
    const Ricevuto* aperto = s.messaggio_scelto >= 0 ? lista[static_cast<std::size_t>(s.messaggio_scelto)] : nullptr;
    const bool si_verifica = aperto && !aperto->messaggio.autenticazione.empty() && !aperto->verificato && aperto->messaggio.serie > 0;
    const int n_msg = static_cast<int>(lista.size());
    s.tasti = {{{"1", trc("tasto", "ANTENNA"), albero(antenna), "pulsante_1", luce(antenna)},
                {"2", trc("tasto", "FILO"), r.filo_rotto() ? tr("ROTTO") : r.filo() ? trc("tasto", "FUORI") : r.filo_in_filata() ? forma("%d%%", intero(100.0 * s.filo)) : std::string(trc("tasto", "A BORDO")), r.filo_rotto() ? "" : "pulsante_2",
                 r.filo_rotto() ? LuceTasto::avviso : luce(r.filo() || r.filo_in_filata())},
                {"3", trc("tasto", "PRECED."), n_msg ? trf("{} DI {}", n_msg - s.messaggio_scelto, n_msg) : std::string("-"), "pulsante_3", LuceTasto::spento},
                {"4", trc("tasto", "SUCCESS."), trc("tasto", "MESSAGGIO"), "pulsante_4", LuceTasto::spento},
                {"5", trc("tasto", "ORDINI"), radio_.solo_ordini() ? trc("tasto", "SOLO LORO") : trc("tasto", "TUTTO"), "pulsante_5", luce(radio_.solo_ordini())},
                {"6", trc("tasto", "RAPPORTO"), trc("tasto", "CAMBIA"), "pulsante_6", LuceTasto::spento},
                {"7", trc("tasto", "TRASMETTI"), puo ? trc("tasto", "SUBITO") : trc("tasto", "NO ALBERO"), "pulsante_7", s.in_onda ? LuceTasto::avviso : LuceTasto::spento},
                {"8", trc("tasto", "SATELLITE"), s.scarico >= 0.0 ? forma("%d%%", intero(100.0 * s.scarico)) : std::string(trc("tasto", "SCARICA")), "pulsante_8", luce(s.scarico >= 0.0)},
                {"9", trc("tasto", "BOA SLOT"), s.boa ? std::string(trc("tasto", "IN ATTESA")) : trf("{} A BORDO", m_.boe_slot()), m_.boe_slot() ? "pulsante_9" : "", s.boa ? LuceTasto::avviso : LuceTasto::spento},
                {corto("conferma"), trc("tasto", "VERIFICA"), si_verifica ? trc("tasto", "IL GRUPPO") : trc("tasto", "FATTO"), si_verifica ? "radio_verifica" : "", si_verifica ? LuceTasto::avviso : LuceTasto::spento},
                {corto("periscopio"), trc("tasto", "PERISC."), corsa, "periscopio", pp && pp->stato().danneggiato ? LuceTasto::avviso : luce(periscopio)},
                {corto("quota_periscopica"), trc("tasto", "Q. PERISC."), quota_mostrata(PostoEnhanced::QUOTA_PERISCOPICA_M), "quota_periscopica", luce(p.manovra && p.manovra->quota_periscopica == 1)},
                {corto("quota_150_piedi"), trc("tasto", "150 PIEDI"), forma("%.0f M", PostoEnhanced::QUOTA_150_PIEDI_M), "quota_150_piedi", LuceTasto::spento},
                {corto("radar_giocatore"), trc("tasto", "RADAR"), radar ? trc("tasto", "ACCESO") : trc("tasto", "SPENTO"), m_.con_acustica() ? "radar_giocatore" : "", radar ? LuceTasto::avviso : LuceTasto::spento},
                {corto("intercettazione"), trc("tasto", "INTERCET."), trc("tasto", "SONAR"), m_.con_acustica() ? "intercettazione" : "", LuceTasto::spento},
                {"[", trc("tasto", "RITARDO"), trc("tasto", "-5 MIN"), "valore_meno", LuceTasto::spento},
                {"]", trc("tasto", "RITARDO"), trc("tasto", "+5 MIN"), "valore_piu", LuceTasto::spento},
                {"TAB", trc("tasto", "FOGLIO"), trc("tasto", "IL PROSSIMO"), "radio_foglio", LuceTasto::spento},
                {"", trc("tasto", "PUNTA"), scelto >= 0 ? forma("%03d°", sensato(echi[static_cast<std::size_t>(scelto)]->rilevamento)) : std::string(trc("tasto", "IL PERISC.")), scelto >= 0 && pp && periscopio_largo_ ? "radio_punta" : "", LuceTasto::spento},
                {corto("registro_messaggi"), trc("tasto", "REGISTRO"), trc("tasto", "MESSAGGI"), "registro_messaggi", luce(registro_aperto_)}}};

    if (alfa()) {   // niente satellite: al suo posto la seduta di comunicazione; la boa non e' l'AN/BRT-6 americana
        s.tasti[7] = {"8", trc("molnija", "SEDUTA"), s.finestra_aperta ? trc("molnija", "APERTA") : trf("FRA {}", minuti_e(s.finestra_s)), "radio_pagina_1", luce(s.finestra_aperta)};
        s.tasti[8].nome = trc("molnija", "BOA RADIO");
    }

    // ---- lo schermo
    const PagineRadio pagine{*this, m_, r, *g, antenne, ora, f};
    static constexpr const char* PAGINE[PAGINE_RADIO] = {N_("TRAFFICO"), N_("IN ONDA"), N_("ANTENNE"), N_("INTELL."), N_("INVIATI")};
    for (int k = 0; k < PAGINE_RADIO; ++k) s.linguette.emplace_back(trc("linguetta", PAGINE[k]), pagina_radio_ == k);
    s.righe = pagina_radio_ == 0 ? pagine.traffico() : pagina_radio_ == 1 ? pagine.in_onda() : pagina_radio_ == 2 ? pagine.ricevitori() : pagina_radio_ == 3 ? pagine.intelligence() : pagine.inviati();

    // ---- la striscia: a destra che cosa fa il punto sotto il mouse
    s.messaggi = {alto(p.missione), p.messaggio, p.barra_titolo, p.barra_dati, tr("1-9 I COMANDI   CLICCA CARTA, RADAR E SELETTORI   TAB FOGLIO   F11 COMANDI"), tr("F11 COMANDI"), {}};
    if (scelta_ == Scelta::nessuna && mouse_radio_.first >= 0) {
        const auto [x, y] = mouse_radio_;
        const auto dentro = [&](const Rettangolo& q) { return x >= q.x && y >= q.y && x < q.x + q.w && y < q.y + q.h; };
        using Zona = RadioLarga::Zona;
        const auto q = RadioLarga::tocco(x, y, alfa());
        std::string dove;
        switch (q.zona) {
            case Zona::panoramica: dove = tr("CLICCA UN PICCO: IL SUO RADAR"); break;
            case Zona::tempo: dove = tr("ROTELLA: QUANTI SECONDI SI VEDONO"); break;
            case Zona::mirino: dove = trf("RILEVAMENTO {}, CLICCA IL RADAR", forma("%03d", sensato(s.prua + q.valore))); break;
            case Zona::manopola: dove = q.quale ? tr("ROTELLA: QUANTI SECONDI SI VEDONO") : tr("ROTELLA: IL RADAR SCELTO"); break;
            case Zona::elenco: dove = tr("CLICCA IL RADAR, ROTELLA IL PROSSIMO"); break;
            case Zona::carta: dove = tr("ROTELLA: LA CARTA, CLICCA UN MESSAGGIO"); break;
            case Zona::selettore: dove = q.quale >= 0 ? trf("TRASMETTI: {}", alto(tr(nome_trasmissione(static_cast<TipoTrasmissione>(q.quale))))) : std::string(tr("CHE COSA SI TRASMETTE")); break;
            case Zona::contametri: dove = trf("FILO GALLEGGIANTE: {} M FUORI", intero(s.filo_m)); break;
            case Zona::ritardo: dove = alfa() ? trc("molnija", "ROTELLA: IL RITARDO DELLA BOA") : std::string(tr("ROTELLA: IL RITARDO DELLA BOA SLOT")); break;
            default: break;
        }
        if (dentro(alfa() ? pa_::GUARDIA : pr_::GUARDIA)) dove = !puo ? std::string(tr("PER TRASMETTERE SERVE UN ALBERO FUORI")) : viva.guardia ? trf("PREMI: {} IN {}, {} SECONDI", alto(tr(nome_trasmissione(radio_.tipo()))), nome_banda(via.banda), s.durata) : std::string(tr("APRI LA GUARDIA DEL PULSANTE"));
        for (int c = 0; c < pr_::CATEGORIE; ++c)
            if (dentro(alfa() ? pa_::riga_roe(c) : pr_::riga_roe(c))) {
                const auto k = static_cast<std::size_t>(c);
                dove = std::string(tr(nome_stato_roe(roe.stato[k])));
                dove = alto(dove) + (roe.serie[k] ? ", " + trf("DAL MESSAGGIO {}", roe.serie[k]) : ", " + std::string(tr("DAGLI ORDINI DI MISSIONE"))) + (roe.dubbia[k] ? ", " + std::string(tr("DUBBIA")) : std::string());
            }
        for (int b = 0; b < pr_::BANDE; ++b) if (dentro(alfa() ? pa_::banda(b) : pr_::banda(b))) dove = trf("BANDA {}: {}-{} GHZ, CLICCA PER FILTRARE", std::string(1, BANDE_ESM[b]), forma("%g", GHZ[static_cast<std::size_t>(b)].first), forma("%g", GHZ[static_cast<std::size_t>(b)].second));
        if (!dove.empty()) s.messaggi.aiuto = s.messaggi.breve = dove;
    }
    if (scelta_ == Scelta::bersaglio)
        for (std::size_t k = 0; k < candidati_.size(); ++k)
            s.messaggi.scelte.emplace_back(std::string(1, candidati_[k].first ? candidati_[k].first : 'X'), static_cast<int>(k) == zona_);
    if (registro_aperto_) s.registro = &registro_;
    if (const RicevitoreIntercettazione* a = m_.con_acustica() ? m_.intercettatore_giocatore() : nullptr; a && a->allarme() != Allarme::nessuno) {
        s.allarme_rosso = a->allarme() == Allarme::siluro_in_acquisizione;
        s.allarme = alto(nome_allarme(a->allarme())) + "   " + tasto_vero("intercettazione");
        s.allarme_acceso = static_cast<long>(vivo * (s.allarme_rosso ? 4.0 : 2.0)) % 2 == 0;
    }
    radio_larga_->disegna(t, s, &aree_vista_);
}

// I clic e la rotella sulla postazione: i tasti numerati, [ ], Invio passano per la strada di sempre (cifra e comandi)
void InterfacciaMissione::comandi_radio_larga(const Comandi& c, double dt) {
    using Zona = RadioLarga::Zona;
    const SalaRadio& r = *m_.radio();
    const double t = m_.tempo();
    const bool finestra = tempo_disegno_ >= 0.0;
    auto& viva = radio_viva_;
    mouse_radio_ = c.mouse;
    if (finestra) {   // in finestra il cappuccio va giu'
        for (const int n : c.cifre) if (n >= 1 && n <= 9) radio_larga_->premi(n - 1);
        if (c.invio) radio_larga_->premi(9);
        if (c.minuti) radio_larga_->premi(c.minuti < 0 ? 15 : 16);
        if (c.tab) radio_larga_->premi(17);
        for (const Azione a : c.azioni) radio_larga_->premi(a == Azione::antenna ? 0 : a == Azione::periscopio ? 10 : a == Azione::quota_periscopica ? 11 : a == Azione::quota_150_piedi ? 12 : -1);
        for (const auto& k : c.nominati) radio_larga_->premi(k == "radio_verifica" ? 9 : k == "radar_giocatore" ? 13 : k == "radio_foglio" ? 17 : k == "radio_punta" ? 18 : k == "registro_messaggi" ? 19 : -1);
    }
    // un messaggio arrivato mentre se ne legge un altro non sposta la scelta
    if (const std::size_t quanti = r.ricevuti().size(); quanti != viva.ricevuti) {
        if (viva.ricevuti && quanti > viva.ricevuti && radio_.scelto() > 0 && !radio_.solo_ordini()) radio_.scegli(radio_.scelto() + static_cast<int>(quanti - viva.ricevuti)), viva.scelto = radio_.scelto();
        else viva.scelto = -1;
        viva.ricevuti = quanti;
    }
    const auto lista = radio_.archivio(r);
    if (radio_.scelto() >= static_cast<int>(lista.size())) radio_.scegli(static_cast<int>(lista.size()) - 1);
    const auto echi = intercetti_radio();
    const int eco = intercetto_scelto(echi);
    const auto scegli_eco = [&](int n) {
        if (echi.empty()) return;
        const auto& x = *echi[static_cast<std::size_t>(std::clamp(n, 0, static_cast<int>(echi.size()) - 1))];
        viva.emettitore = {x.unita, x.radar};
    };
    const auto gira_eco = [&](int verso) { if (!echi.empty()) scegli_eco(std::clamp(eco + verso, 0, static_cast<int>(echi.size()) - 1)); viva.giri[0] += verso; };
    const auto tempi = [&](int verso) { viva.tempi = std::clamp(viva.tempi + verso, 0, static_cast<int>(SCALE_TEMPO.size()) - 1); viva.giri[1] += verso; };
    const auto ritardo = [&](int verso) { radio_.cambia_ritardo(verso); viva.giri[2] += verso; };
    const auto pagina = [&](int n) { if (n != pagina_radio_) viva.foglio = 0; pagina_radio_ = (n % PAGINE_RADIO + PAGINE_RADIO) % PAGINE_RADIO; };
    const auto messaggio_n = [&](int n) { radio_.scegli(std::clamp(n, 0, std::max(static_cast<int>(lista.size()) - 1, 0))); viva.a_mano = false; };
    const auto piu_vicino = [&](auto distanza_di, double massima) {
        int n = -1;
        double d = massima;
        for (std::size_t k = 0; k < echi.size(); ++k) if (const double q = distanza_di(*echi[k]); q <= d) d = q, n = static_cast<int>(k);
        if (n >= 0) scegli_eco(n);
    };
    const auto posto = [&](const Intercettazione& x) {
        const int b = std::max(banda_esm(x.banda), 0);
        const Radar* q = m_.catalogo_elettronico() ? m_.catalogo_elettronico()->trova_radar(x.radar) : nullptr;
        const auto [lo, hi] = GHZ[static_cast<std::size_t>(b)];
        return (b + (q ? (ghz_apparato(*q, x.unita) - lo) / (hi - lo) : 0.5)) / pr_::BANDE;
    };
    if (c.minuti) viva.giri[2] += c.minuti;           // [ ]: il ritardo lo cambia la strada di sempre, la manopola gira
    if (c.tab) pagina(pagina_radio_ + c.tab);
    bool vai_al_periscopio = false;
    for (const auto& k : c.nominati) {
        const auto numero = [&](const char* prefisso) -> std::optional<int> {
            const std::string_view q = prefisso;
            return k.rfind(q, 0) == 0 && k.size() > q.size() ? std::optional<int>(std::atoi(k.c_str() + q.size())) : std::nullopt;
        };
        if (const auto n = numero("radio_pagina_")) pagina(std::clamp(*n, 0, PAGINE_RADIO - 1));
        if (const auto n = numero("radio_msg_")) messaggio_n(*n);
        if (const auto n = numero("radio_eco_")) scegli_eco(*n);
        if (const auto n = numero("radio_banda_")) viva.banda = viva.banda == *n ? -1 : std::clamp(*n, 0, pr_::BANDE - 1);
        if (const auto n = numero("radio_tipo_")) radio_.scegli_tipo(static_cast<TipoTrasmissione>(std::clamp(*n, 0, pr_::TIPI - 1)));
        if (const auto n = numero("radio_roe_"); n && *n >= 0 && *n < pr_::CATEGORIE) {   // il messaggio che ha dato quella regola
            const int serie = r.roe_ricevute().serie[static_cast<std::size_t>(*n)];
            for (std::size_t q = 0; q < lista.size(); ++q) if (lista[q]->messaggio.serie == serie) { messaggio_n(static_cast<int>(q)); break; }
        }
        if (k == "radio_foglio") pagina(pagina_radio_ + 1);
        if (k == "radio_ultimo") messaggio_n(0);
        if (k == "radio_da_verificare")
            for (std::size_t q = 0; q < lista.size(); ++q) if (!lista[q]->messaggio.autenticazione.empty() && !lista[q]->verificato) { messaggio_n(static_cast<int>(q)); break; }
        if (k == "radio_verifica") if (const int serie = radio_.serie_scelta(r); serie > 0) ordina({t, TipoOrdine::radio_verifica, 0, 0, serie});
        if (k == "radio_minaccia") viva.banda = -1, viva.emettitore.reset();   // il piu' pericoloso sta in cima
        if (k == "radio_guardia") {   // il primo clic apre la guardia, il secondo preme
            if (viva.guardia == 1) viva.guardia = 2, viva.guardia_s = GUARDIA_PREMUTA_S, cifra(7);
            else if (viva.guardia == 0) viva.guardia = 1, viva.guardia_s = GUARDIA_APERTA_S;
        }
        if (k == "radio_punta" && eco >= 0 && periscopio_largo_) vai_al_periscopio = true;
    }
    for (const auto& [x, y] : c.clic) {
        const auto q = RadioLarga::tocco(x, y, alfa());
        switch (q.zona) {
            case Zona::panoramica: piu_vicino([&](const Intercettazione& e) { return std::fabs(posto(e) - q.valore); }, 0.06); break;
            case Zona::mirino: piu_vicino([&](const Intercettazione& e) { return std::fabs(normalizza_180(e.rilevamento - m_.giocatore()->rotta - q.valore)); }, 25.0); break;
            case Zona::manopola: q.quale ? tempi(q.verso) : gira_eco(q.verso); break;
            case Zona::selettore:
                if (q.quale >= 0) radio_.scegli_tipo(static_cast<TipoTrasmissione>(q.quale));
                else radio_.scegli_tipo(static_cast<TipoTrasmissione>((static_cast<int>(radio_.tipo()) + q.verso + pr_::TIPI) % pr_::TIPI));
                break;
            case Zona::contametri: pagina(2); break;
            case Zona::ritardo: ritardo(q.verso); break;
            default: break;
        }
    }
    if (c.rotella && c.mouse.first >= 0) {
        const auto q = RadioLarga::tocco(c.mouse.first, c.mouse.second, alfa());
        const int verso = c.rotella > 0 ? 1 : -1;
        switch (q.zona) {
            case Zona::panoramica: case Zona::mirino: case Zona::elenco: gira_eco(-verso); break;
            case Zona::tempo: tempi(-verso); break;
            case Zona::manopola: q.quale ? tempi(verso) : gira_eco(verso); break;
            case Zona::carta: {
                const double fondo = static_cast<double>(rotolo_radio().size()) - pr_::RIGHE_CARTA;
                viva.riga = std::clamp(viva.riga - c.rotella * (c.veloce ? 12.0 : 3.0), std::min(0.0, fondo), fondo);
                viva.a_mano = true;
                break;
            }
            case Zona::schermo:
                if (pagina_radio_ == 0) messaggio_n(radio_.scelto() - verso);
                else viva.foglio = std::clamp(viva.foglio - verso, 0, 99);
                break;
            case Zona::selettore: radio_.scegli_tipo(static_cast<TipoTrasmissione>(std::clamp(static_cast<int>(radio_.tipo()) + verso, 0, pr_::TIPI - 1))); break;
            case Zona::ritardo: ritardo(verso); break;
            default: break;
        }
    }
    if (viva.guardia && (viva.guardia_s -= dt) <= 0.0) viva.guardia = 0;
    // la carta va al messaggio scelto, o segue quello che arriva
    const bool arriva = !testo(r.testo_in_arrivo()).empty();
    if (radio_.scelto() != viva.scelto) viva.scelto = radio_.scelto(), viva.a_mano = false;
    if (!viva.a_mano || !viva.posta) {
        const double dove = posto_sulla_carta(arriva && radio_.scelto() == 0 ? -1 : radio_.scelto());
        if (!finestra || !viva.posta) viva.riga = dove;
        else viva.riga += std::clamp(dove - viva.riga, -1.0, 1.0) * std::min(std::fabs(dove - viva.riga), std::max(12.0, 5.0 * std::fabs(dove - viva.riga)) * dt);
        viva.posta = true;
    }
    if (vai_al_periscopio) {   // il periscopio gira da solo sul radar scelto
        brandeggio_ = normalizza_360(echi[static_cast<std::size_t>(eco)]->rilevamento);
        stazione_ = 5;
    }
}

}  // namespace m688
