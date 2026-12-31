// La Radio dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.1, §3.2 e §6.8): il pulto unico di «Molnija» e «Bulava», con
// la sezione «Bukhta» dell'ESM. La carta, lo schermo, le regole e i cappucci sono quelli di radio_larga; qui le scritte, il
// tubo dei rilevamenti, le bande a lampade, l'oscilloscopio a scansione circolare, il registro a scarica di gas, le
// antenne, l'orologio di Mosca, il trasmettitore.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "radio_alfa_posti.hpp"
#include "radio_larga.hpp"

namespace m688 {

namespace po = posti_molnija;
using larga::fmt, larga::largo;
using Rgb = ConsolleLarga::Rgb;

namespace {

constexpr larga::Rampa fosf{po::I_FOSFORO, po::N_FOSFORO}, gas{po::I_ROSSO, po::N_ROSSO}, verde{po::I_VERDE, po::N_VERDE};
constexpr Rgb NERO{30, 31, 26}, AVORIO{240, 232, 208}, LACCA{190, 30, 24}, ARANCIO{236, 120, 30}, VERDE{60, 170, 92};
constexpr std::uint8_t RISCHI[3] = {10, 14, 12};   // sicuro, attenzione, minaccia
constexpr const char BANDE_[] = "BCDEFGHIJ";
const std::array<const char*, po::TIPI> TIPI_{N_("CONTATTO"), N_("ATTACCO"), N_("SITUAZIONE"), N_("CONFERMA"), N_("RICHIESTA"), N_("PREVISIONE")};

double ago(const po::Strumento& m, double v) { return -m.gradi + 2.0 * m.gradi * std::clamp(v, -0.04, 1.04); }
bool dentro(const Rettangolo& r, int x, int y) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; }

}  // namespace

RadioLarga::Tocco RadioLarga::tocco_alfa(int x, int y) {
    const auto da = [&](int cx, int cy) { return std::hypot(x + 0.5 - cx, y + 0.5 - cy); };
    if (da(po::DF_X, po::DF_Y) <= po::DF_R + 7) return {Zona::mirino, 0, 0, gradi(std::atan2(x + 0.5 - po::DF_X, po::DF_Y - y - 0.5))};   // dall'alto, orario
    if (da(po::TEMPO_X, po::TEMPO_Y) <= po::TEMPO_R + 5) return {Zona::tempo, 0, 0, 0.0};
    for (int k = 0; k < po::MANOPOLE_ESM; ++k)
        if (dentro({po::MANOPOLA_ESM_X - 21, po::MANOPOLA_ESM_Y[static_cast<std::size_t>(k)] - 15, 42, 38}, x, y)) return {Zona::manopola, k, x < po::MANOPOLA_ESM_X ? -1 : 1, 0.0};
    if (dentro(po::VETRO_LISTA, x, y)) return {Zona::elenco, 0, 0, 0.0};
    if (dentro(po::VANO_CARTA, x, y)) return {Zona::carta, 0, 0, 0.0};
    if (dentro(po::SCHERMO, x, y)) return {Zona::schermo, 0, 0, 0.0};
    if (da(po::CONTAMETRI_X, po::CONTAMETRI_Y) <= po::CONTAMETRI_R + 5) return {Zona::contametri, 0, 0, 0.0};
    if (dentro({po::CIFRE_RITARDO.x - 4, po::CIFRE_RITARDO.y - 3, 30, 52}, x, y)) return {Zona::ritardo, 0, x < po::MANOPOLA_X ? -1 : 1, 0.0};
    for (int k = 0; k < po::TIPI; ++k) if (const Rettangolo r = po::tipo(k); dentro({r.x - 3, r.y - 3, r.w + 6, r.h + 6}, x, y)) return {Zona::selettore, k, 0, 0.0};
    return {};
}

// ------------------------------------------------------------------------------------------------- lo sfondo, con le scritte ferme
void RadioLarga::base_alfa(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const std::string chiave = inglese() ? "en" : "it";
    if (!base_ || base_chiave_ != chiave) {
        base_chiave_ = chiave;
        base_.emplace(po::LARGO, po::ALTO);
        k.posa(*base_, "sfondo");
        const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(*stampino_, x) <= w ? *stampino_ : largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        const auto scrivi = [&](int x, int y, const std::string& n, int w, Rgb col = NERO) { const Font& f = sceglie(n, w); k.incidi(*base_, f, x, y - (&f == &c_.i5 ? 1 : 2), larga::entro(f, n, w), col, 0.95); };   // le lettere stanno due righe sotto il bordo del carattere
        const auto centrata = [&](int cx, int y, const std::string& n, int w, Rgb col = NERO) { scrivi(cx - std::min(w, largo(sceglie(n, w), n)) / 2, y, n, w, col); };
        const auto a_destra = [&](int fine, int y, const std::string& n, int w) { scrivi(fine - std::min(w, largo(sceglie(n, w), n)), y, n, w); };
        const auto piccola = [&](int x, int y, const std::string& n, Rgb col = NERO) { k.incidi(*base_, c_.i5, x, y, n, col, 0.95); };
        const auto piccola_c = [&](int cx, int y, const std::string& n, Rgb col = NERO) { piccola(cx - largo(c_.i5, n) / 2, y, n, col); };
        const auto targhetta = [&](const Rettangolo& r, const std::string& n) { centrata(r.x + r.w / 2, r.y + (r.h - 7) / 2 + 1, n, r.w - 14, AVORIO); };
        // l'architrave
        targhetta(po::TARGA_SISTEMA, "MOLNIJA-BULAVA");
        const std::string spie[po::SPIE] = {trc("radio", "ARRIVO"), trc("radio", "MINACCIA"), trc("molnija", "IN ONDA")};
        for (int i = 0; i < po::SPIE; ++i) scrivi(po::spia(i).x + 18, 13, spie[i], po::spia(i).w - 20);
        const std::string nomi[po::MOSTRE] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), trc("molnija", "PERSI"), trc("molnija", "SEDUTA FRA"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (int i = 0; i < po::MOSTRE; ++i) {
            const int prima = i == 0 ? po::spia(po::SPIE - 1).x + po::spia(po::SPIE - 1).w : po::cifre(i - 1).x + po::cifre(i - 1).w + 6;
            a_destra(po::cifre(i).x - 7, 13, nomi[i], po::cifre(i).x - 7 - prima);
        }
        // la telescrivente e le antenne
        targhetta(po::TARGA_TELEX, trc("molnija", "TELESCRIVENTE"));
        const std::string telex[po::LUCI_TELEX] = {trc("radio", "LINEA"), trc("radio", "COPIA"), "FLASH", trc("radio", "VERIFICA")};
        for (int i = 0; i < po::LUCI_TELEX; ++i) scrivi(po::luce_telex(i).x + 17, po::luce_telex(i).y + 4, telex[i], po::luce_telex(i).w - 19, AVORIO);
        targhetta(po::TARGA_ANTENNE, trc("radio", "ANTENNE"));
        piccola(po::VETRO_ALBERO.x - 4 - largo(c_.i5, trc("radio", "ANTENNA")), po::VETRO_ALBERO.y + 2, trc("radio", "ANTENNA"));
        piccola(po::VETRO_PERISCOPIO.x + 9, po::VETRO_PERISCOPIO.y - 7, trc("radio", "PERISC."));
        piccola(po::LUCE_BOA.x + 8, po::LUCE_BOA.y - 3, trc("radio", "BOA"));
        piccola(po::filo(9).x - 4, po::filo(9).y + 9, trc("radio", "FILO"), AVORIO);
        piccola_c(po::CONTAMETRI_X, po::CONTAMETRI_Y + po::CONTAMETRI_R + 4, trc("molnija", "FILO X 100 M"));
        piccola_c(po::LEVA[0].x + po::LEVA[0].w / 2, po::LEVA[0].y + po::LEVA[0].h + 4, trc("molnija", "ANT."));
        piccola_c(po::LEVA[1].x + po::LEVA[1].w / 2, po::LEVA[1].y + po::LEVA[1].h + 4, trc("radio", "FILO"));
        piccola_c((po::boa(0).x + po::boa(po::BOE - 1).x) / 2, 448, trc("molnija", "BOE RADIO"));
        const std::string rit = trc("radio", "RITARDO MIN");
        piccola(po::MANOPOLA_X - 17 - largo(c_.i5, rit), po::MANOPOLA_Y - 2, rit);
        // «Bukhta»
        targhetta(po::TARGA_BUKHTA, "BUKHTA");
        scrivi(po::LUCE_MINACCIA.x + 22, po::LUCE_MINACCIA.y + 5, trc("radio", "MINACCIA"), 74);
        piccola_c((po::colonna(0).x + po::colonna(po::BANDE - 1).x + 14) / 2, 46, trc("molnija", "FORZA PER BANDA"));
        for (int i = 0; i < po::BANDE; ++i) k.incidi(*base_, c_.i7, po::banda(i).x + 4, po::banda(i).y + 1, std::string(1, BANDE_[i]), NERO, 0.95);
        piccola_c(po::MANOPOLA_ESM_X, po::MANOPOLA_ESM_Y[0] + 17, trc("radio", "TRACCIA"));
        piccola_c(po::MANOPOLA_ESM_X, po::MANOPOLA_ESM_Y[1] + 17, trc("radio", "SECONDI"));
        // «Bulava» e i ricevitori
        targhetta(po::TARGA_BULAVA, "BULAVA");
        scrivi(po::TARGA_BULAVA.x + po::TARGA_BULAVA.w + 10, po::TARGA_BULAVA.y + 4, trc("molnija", "INTERCETTAZIONE RADAR"), 178);
        const std::pair<std::string, std::string> strumenti[po::POTENZA] = {{"ELF", "82 HZ"}, {"VLF", "14-30 KHZ"}, {"HF", "2-30 MHZ"}, {trc("radio", "COPIA"), trc("molnija", "MESSAGGIO")}};
        for (int i = 0; i < po::POTENZA; ++i) {
            const Rettangolo r = po::strumento(i).r;
            centrata(r.x + r.w / 2, r.y + r.h + 6, strumenti[i].first, r.w);
            piccola_c(r.x + r.w / 2, r.y + r.h + 17, strumenti[i].second);
        }
        // a destra
        centrata(po::MOBILE.x + po::MOBILE.w / 2, po::MOBILE.y + po::MOBILE.h - 14, trc("radio", "TERMINALE DEL TRAFFICO"), 230, {196, 190, 168});
        piccola_c(po::OROLOGIO_X, po::PIASTRA_OROLOGIO.y + po::PIASTRA_OROLOGIO.h - 12, trc("molnija", "ORA DI MOSCA"));
        targhetta(po::TARGA_ROE, trc("radio", "REGOLE D'INGAGGIO"));
        const std::string stati[po::STATI] = {trc("roe", "LIB."), trc("roe", "STR."), trc("roe", "TRAT.")};
        for (int i = 0; i < po::STATI; ++i) piccola_c(po::luce_roe(0, i).x + po::luce_roe(0, i).w / 2, 232, stati[i]);
        const std::string categorie[po::CATEGORIE] = {trc("roe", "SOTTOMARINI"), trc("roe", "NAVI"), trc("roe", "MERCANTILI"), trc("roe", "NEUTRALI"), trc("roe", "AEREI")};
        for (int i = 0; i < po::CATEGORIE; ++i) k.incidi(*base_, c_.i5, po::riga_roe(i).x + 8, po::riga_roe(i).y + 5, larga::entro(c_.i5, categorie[i], 60), NERO, 0.95);
        targhetta(po::TARGA_TX, trc("radio", "TRASMETTITORE"));
        for (int i = 0; i < po::TIPI; ++i) {
            const Rettangolo r = po::tipo(i);
            const std::string n = trc("radio", TIPI_[static_cast<std::size_t>(i)]);
            k.incidi(*base_, c_.i7, r.x + (r.w - largo(c_.i7, n)) / 2, r.y + 1, n, NERO, 0.95);
        }
        const std::string durata = trc("radio", "DURATA S");
        piccola(po::CIFRE_DURATA.x - 7 - largo(c_.i5, durata), po::CIFRE_DURATA.y + 8, durata);
        const Rettangolo p = po::strumento(po::POTENZA).r;
        piccola_c(p.x + p.w / 2, p.y + p.h + 5, trc("radio", "POTENZA"));
        piccola(po::LUCE_ONDA.x + 16, po::LUCE_ONDA.y + 6, trc("molnija", "IN ONDA"));
    }
    std::memcpy(t.riga(0), base_->dati(), static_cast<std::size_t>(po::LARGO) * po::ALTO);
}

void RadioLarga::architrave_alfa(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    static constexpr const char* COMANDI[po::SPIE] = {"radio_ultimo", "radio_minaccia", "radio_pagina_4"};
    for (int i = 0; i < po::SPIE; ++i) {
        if (s.spie[static_cast<std::size_t>(i)] && std::fmod(s.tempo_s, 1.0) < (i == 1 ? 0.65 : 2.0)) k.posa(t, "spia" + std::to_string(i));   // la minaccia lampeggia
        area(po::spia(i), COMANDI[i]);
    }
    const long minuti = static_cast<long>(std::floor(s.ora_utc_s / 60.0));
    char ora[16], fra[16] = "--:--";
    std::snprintf(ora, sizeof ora, "%02ld:%02ld", minuti / 60 % 24, minuti % 60);
    if (s.finestra_aperta) std::snprintf(fra, sizeof fra, "00:00");
    else if (s.finestra_s >= 0.0) {   // ore e minuti; sotto l'ora, minuti e secondi
        const int q = static_cast<int>(s.finestra_s);
        std::snprintf(fra, sizeof fra, "%02d:%02d", q >= 3600 ? std::min(q / 3600, 99) : q / 60, q >= 3600 ? q / 60 % 60 : q % 60);
    }
    const std::string valori[po::MOSTRE] = {fmt("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)), fmt("%03.0f", std::clamp(s.quota_m, 0.0, 999.0)),
                                            std::to_string(std::min(s.persi, 99)), fra, ora, fmt("%.0f", std::min(s.compressione, 99.0))};
    for (int i = 0; i < po::MOSTRE; ++i) larga::lampade_a_cifre(t, c_, po::cifre(i), po::CIFRA_L, valori[i], gas);
    area({po::cifre(4).x - 60, 6, po::cifre(4).w + 62, 21}, "radio_pagina_1");
}

// ------------------------------------------------------------------------------------------------- «Bukhta» e «Bulava»
void RadioLarga::bukhta(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const long fremito = static_cast<long>(s.tempo_s * 12.0);
    const auto rumore = [&](int x, int n) { return static_cast<double>((x * 7919L + (fremito + n) * 104729L + x * x * 31L) % 97L + 97L) / 97.0 - 1.0; };   // l'erba del ricevitore, 0-1
    const auto punto = [&](double cx, double cy, double r, double x, double y, std::uint8_t col) {
        if (std::hypot(x - cx, y - cy) < r) t.pixel(static_cast<int>(std::floor(x)), static_cast<int>(std::floor(y)), col);
    };
    {   // il tubo dei rilevamenti: la prua in alto, il nord sul bordo; ogni radar un raggio lungo quanto e' forte
        constexpr double CX = po::DF_X, CY = po::DF_Y, R = po::DF_R - 1.5;
        for (const double r : {18.0, 36.0, 54.0}) for (double g = 0; g < 360.0; g += r < 20 ? 12.0 : 6.0) punto(CX, CY, R, CX + std::sin(radianti(g)) * r, CY - std::cos(radianti(g)) * r, fosf(0.25));
        for (double g = 0; g < 360.0; g += 30.0) for (double q = 6.0; q < R; q += 3.0) punto(CX, CY, R, CX + std::sin(radianti(g)) * q, CY - std::cos(radianti(g)) * q, fosf(std::fmod(g, 90.0) == 0.0 ? 0.24 : 0.12));
        if (s.esm)   // l'erba attorno al centro
            for (int i = 0; i < 90; ++i) { const double a = radianti(i * 4.0), q = 2.0 + 5.0 * rumore(i, 3); punto(CX, CY, R, CX + std::sin(a) * q, CY - std::cos(a) * q, fosf(0.55)); }
        for (std::size_t n = 0; n < s.echi.size(); ++n) {
            const auto& e = s.echi[n];
            const double a = radianti(e.rilevamento - s.prua), r = 12.0 + 9.0 * e.ampiezza;
            const bool scelto = static_cast<int>(n) == s.eco_scelto;
            if (scelto)   // la sua incertezza, due tratteggi
                for (const double v : {-1.0, 1.0}) for (double q = 8.0; q < R; q += 2.5) punto(CX, CY, R, CX + std::sin(a + v * radianti(e.errore)) * q, CY - std::cos(a + v * radianti(e.errore)) * q, fosf(0.45));
            const bool spento = e.rischio && e.acceso < 0.35;
            for (double q = 3.0; q < r; q += 0.4) {
                const std::uint8_t col = !e.rischio ? fosf((0.40 + 0.60 * e.acceso) * (0.7 + 0.3 * q / r)) : spento ? static_cast<std::uint8_t>(e.rischio == 2 ? 4 : 6) : RISCHI[e.rischio];
                const double x = CX + std::sin(a) * q, y = CY - std::cos(a) * q;
                punto(CX, CY, R, x, y, col);
                if (scelto) punto(CX, CY, R, x + std::cos(a) * 0.8, y + std::sin(a) * 0.8, col);
            }
            const double x = CX + std::sin(a) * r, y = CY - std::cos(a) * r;   // la testa del raggio, un punto grosso
            for (int j = -1; j <= 1; ++j) for (int i = -1; i <= 1; ++i) punto(CX, CY, R, x + i, y + j, e.rischio ? RISCHI[e.rischio] : fosf(0.5 + 0.5 * e.acceso));
        }
        if (!s.esm) {
            const std::string a = trc("radio", "ALBERI GIÙ:"), b = trc("radio", "L'ESM NON SENTE");
            larga::Schermo q(t, c_, {po::DF_X - 52, po::DF_Y - 14, 104, 28}, fosf);
            const Font& f = largo(c_.f57, b) <= q.w ? c_.f57 : c_.i5;
            q.testo(f, (q.w - largo(f, a)) / 2, 4, a, 0.8), q.testo(f, (q.w - largo(f, b)) / 2, 15, b, 0.8);
        }
        const double n = radianti(-s.prua);
        k.incidi(t, c_.i5, static_cast<int>(std::lround(CX + std::sin(n) * (po::DF_R + 4.0))) - 2, static_cast<int>(std::lround(CY - std::cos(n) * (po::DF_R + 4.0))) - 2, "N", ARANCIO, 1.0);
        for (int q = 0; q < 4; ++q) t.linea_orizzontale(po::DF_X - 3 + q, po::DF_X + 2 - q, po::DF_Y - po::DF_R + 1 + q, fosf(0.9));   // la prua
    }
    {   // le nove bande: tante lampade quanto e' forte il segnale piu' alto
        std::array<int, po::BANDE> forza{}, rischio{};
        if (s.esm)
            for (const auto& e : s.echi) {
                const auto b = static_cast<std::size_t>(std::clamp(static_cast<int>(e.posto * po::BANDE), 0, po::BANDE - 1));
                forza[b] = std::max(forza[b], std::clamp(e.ampiezza, 0, po::LAMPADE_BANDA)), rischio[b] = std::max(rischio[b], e.rischio);
            }
        for (int b = 0; b < po::BANDE; ++b) {
            const auto q = static_cast<std::size_t>(b);
            const Rettangolo c = po::colonna(b);
            for (int n = 0; n < forza[q]; ++n) {
                const int y = c.y + 1 + (po::LAMPADE_BANDA - 1 - n) * 9;
                const bool cima = n == forza[q] - 1 && rischio[q] > 0;
                t.rettangolo_pieno(c.x + 2, y + 1, 10, 5, cima ? static_cast<std::uint8_t>(rischio[q] == 2 ? 4 : 6) : gas(0.55));
                t.rettangolo_pieno(c.x + 3, y + 2, 8, 3, cima ? RISCHI[rischio[q]] : gas(0.85));
            }
            if (s.bande[q] || b == s.banda_scelta) {
                k.posa(t, "banda" + std::to_string(b));
                k.incidi(t, c_.i7, po::banda(b).x + 4, po::banda(b).y + 1, std::string(1, BANDE_[b]), NERO, 1.0);
            }
            if (b == s.banda_scelta) {   // il filtro: un filo rosso sopra e sotto il tasto
                const Rettangolo r = po::banda(b);
                for (int x = r.x; x < r.x + r.w; ++x) k.tingi(t, x, r.y - 2, LACCA, 1.0), k.tingi(t, x, r.y + r.h + 1, LACCA, 1.0);
            }
            area({c.x - 1, c.y, 16, po::banda(b).y + po::banda(b).h - c.y + 2}, "radio_banda_" + std::to_string(b));
        }
    }
    {   // l'oscilloscopio: il punto gira in tondo, un giro dura la finestra di tempo; il lobo del radar salta in fuori
        constexpr double CX = po::TEMPO_X, CY = po::TEMPO_Y, R = po::TEMPO_R - 1.5, BASE = 17.0, SU = 17.0;
        for (double g = 0; g < 360.0; g += 30.0) for (double q = 12.0; q < 15.0; q += 1.0) punto(CX, CY, R, CX + std::sin(radianti(g)) * q, CY - std::cos(radianti(g)) * q, fosf(0.30));
        const double testa = 360.0 * std::fmod(s.tempo_s / s.finestra_tempo_s, 1.0);
        const bool radar = s.esm && s.scansione_s > 0.0 && s.eco_scelto >= 0 && s.eco_scelto < static_cast<int>(s.echi.size());
        for (double g = 0.0; g < 360.0; g += 1.0) {   // g: quanto indietro rispetto al punto
            const int passo = static_cast<int>(g);
            const double tau = g / 360.0 * s.finestra_tempo_s, a = radianti(testa - g), sbiadito = 1.0 - 0.72 * g / 360.0;
            double v = s.esm ? 0.03 + 0.06 * rumore(passo, 5) : 0.0;
            if (radar && tau >= s.sentito_a_s && tau <= s.sentito_da_s) {
                const double forza = 0.34 + 0.13 * s.echi[static_cast<std::size_t>(s.eco_scelto)].ampiezza, mezzo = std::max(0.022, 3.0 * s.finestra_tempo_s / 360.0 / s.scansione_s);
                if (mezzo > 0.35) v += forza * (0.82 + 0.18 * rumore(passo, 9));   // un radar di tiro: non smette mai
                else {
                    double u = s.fase - tau / s.scansione_s;
                    u -= std::round(u);
                    const double z = u / mezzo;
                    v += forza * (std::exp(-z * z) + 0.20 * std::exp(-std::pow((std::fabs(z) - 2.6) / 0.6, 2.0)) + 0.09 * std::exp(-std::pow((std::fabs(z) - 4.4) / 0.6, 2.0)));
                }
            }
            const double h = std::min(v, 1.0) * SU;
            for (double q = 1.0; q < h; q += 0.7) punto(CX, CY, R, CX + std::sin(a) * (BASE + q), CY - std::cos(a) * (BASE + q), fosf(0.42 * sbiadito));
            punto(CX, CY, R, CX + std::sin(a) * (BASE + h), CY - std::cos(a) * (BASE + h), fosf((h > 4.0 ? 1.0 : 0.62) * sbiadito));
        }
        if (s.esm) {   // il punto, vivo
            const double a = radianti(testa);
            for (int j = 0; j < 2; ++j) for (int i = 0; i < 2; ++i) punto(CX, CY, R, CX + std::sin(a) * BASE + i - 0.5, CY - std::cos(a) * BASE + j - 0.5, fosf(1.0));
        }
        const std::string scala = fmt("%.0f S", s.finestra_tempo_s);
        larga::Schermo q(t, c_, {po::TEMPO_X - 12, po::TEMPO_Y - 5, 25, 10}, fosf);
        q.testo(c_.i5, (q.w - largo(c_.i5, scala)) / 2, 2, scala, 0.75);
    }
    if (s.spie[1] && std::fmod(s.tempo_s, 0.7) < 0.45) k.posa(t, "minaccia");
    area(po::LUCE_MINACCIA, "radio_minaccia");
    manopola(t, s, 0), manopola(t, s, 1);
    {   // il radar scelto e il suo giro
        larga::Schermo q(t, c_, po::VETRO_SCRITTA, gas);
        const Font& f = c_.f57;
        const int destra = s.scritta_periodo.empty() ? 0 : largo(f, s.scritta_periodo) + 8;
        q.testo(f, 4, 3, larga::entro(f, s.scritta_tempo, q.w - 8 - destra), s.esm ? 1.0 : 0.6);
        if (destra) q.testo(f, q.w + 4 - destra, 3, s.scritta_periodo, 0.8);
    }
    larga::Schermo q(t, c_, po::VETRO_LISTA, gas);
    larga::scrivi_righe(q, s.intercetti, 2, [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
}

// ------------------------------------------------------------------------------------------------- le antenne, le boe, i ricevitori
void RadioLarga::antenne_alfa(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const auto corsa = [&](const Rettangolo& r, double u) {   // le barre dal basso: dentro la vela, poi fuori
        const int n = r.h / 4, su = static_cast<int>(std::lround(std::clamp(u, 0.0, 1.0) * (n - 1)));
        for (int i = 0; i < n; ++i) t.rettangolo_pieno(r.x + 1, r.y + r.h - 4 * i - 3, r.w - 2, 3, i <= su && u > 0.0 ? verde(i == su ? 0.95 : 0.62) : i == 0 ? verde(0.35) : std::uint8_t{0});
    };
    corsa(po::VETRO_ALBERO, s.albero), corsa(po::VETRO_PERISCOPIO, s.periscopio);
    const int fuori = s.filo_rotto ? 4 : static_cast<int>(std::lround(std::clamp(s.filo, 0.0, 1.0) * po::LUCI_FILO));
    for (int i = 0; i < fuori; ++i)
        if (!((s.filo_muove || s.filo_rotto) && i == fuori - 1) || std::fmod(s.tempo_s, 0.6) < 0.35) k.posa(t, "filo" + std::to_string(i));
    if (s.boa && std::fmod(s.tempo_s, 1.2) < 0.7) k.posa(t, "boa");
    larga::lancetta(t, k, po::CONTAMETRI_X, po::CONTAMETRI_Y, -135.0 + std::clamp(s.filo_m / po::FILO_M, 0.0, 1.0) * 270.0, -5.0, po::CONTAMETRI_R - 5.0, s.filo_rotto ? LACCA : NERO, 1.3);
    for (std::size_t i = 0; i < 2; ++i) {
        if (s.leve[i]) k.posa(t, "leva" + std::to_string(i));
        area({po::LEVA[i].x, po::LEVA[i].y, po::LEVA[i].w, po::LEVA[i].h + 10}, i ? "pulsante_2" : "pulsante_1");
    }
    area({po::VETRO_ALBERO.x - 46, po::VETRO_ALBERO.y, 53, po::VETRO_ALBERO.h}, "pulsante_1");
    area({po::VETRO_PERISCOPIO.x - 3, po::VETRO_PERISCOPIO.y - 8, 44, po::VETRO_PERISCOPIO.h + 8}, "periscopio");
    area({po::LUCE_BOA.x - 8, po::LUCE_BOA.y - 13, 32, 26}, "radio_pagina_4");
    for (int i = 0; i < po::BOE; ++i) {
        if (i >= s.boe) k.posa(t, "vuota" + std::to_string(i));
        else area({po::boa(i).x - 10, po::boa(i).y - 10, 20, 20}, "pulsante_9");
    }
    larga::lampade_a_cifre(t, c_, po::CIFRE_RITARDO, po::CIFRA_L, s.ritardo, gas);
    manopola(t, s, 2);
    for (int i = 0; i < po::STRUMENTI; ++i) {
        const po::Strumento m = po::strumento(i);
        const double g = ago(m, s.strumenti[static_cast<std::size_t>(i)]);
        larga::lancetta(t, k, m.r.x + m.r.w / 2.0, m.r.y + m.r.h + m.perno, g, (m.perno + 9.0) / std::cos(radianti(g)), m.raggio + 3.0, i == po::POTENZA ? LACCA : NERO, 1.0);
        if (i < po::POTENZA) area(m.r, "radio_pagina_2");
    }
}

// ------------------------------------------------------------------------------------------------- a destra
void RadioLarga::orologio_alfa(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    constexpr double CX = po::OROLOGIO_X, CY = po::OROLOGIO_Y;
    const double ora = std::fmod(s.ora_utc_s + po::MOSCA_H * 3600.0, 86400.0);
    if (s.finestra_da_h >= 0.0) {   // la seduta di comunicazione, sulle ventiquattro ore
        const double lunga = std::fmod(s.finestra_a_h - s.finestra_da_h + 48.0, 24.0);
        for (double h = 0.0; h <= std::max(lunga, 0.35); h += 0.05)
            for (double r = 26.0; r < 30.5; r += 0.5) { const double a = radianti((s.finestra_da_h + po::MOSCA_H + h) * 15.0); k.tingi(t, static_cast<int>(std::floor(CX + std::sin(a) * r)), static_cast<int>(std::floor(CY - std::cos(a) * r)), s.finestra_aperta ? VERDE : ARANCIO, 0.95); }
    }
    larga::lancetta(t, k, CX, CY, ora / 86400.0 * 360.0, -6.0, 23.0, AVORIO, 2.2);
    larga::lancetta(t, k, CX, CY, std::fmod(ora / 3600.0, 1.0) * 360.0, -6.0, 36.0, AVORIO, 1.5);
    larga::lancetta(t, k, CX, CY, std::floor(std::fmod(ora, 60.0)) * 6.0, -9.0, 38.0, LACCA, 0.8);
    for (int y = -3; y <= 2; ++y) for (int x = -3; x <= 2; ++x) if (std::hypot(x + 0.5, y + 0.5) < 2.9) k.tingi(t, po::OROLOGIO_X + x, po::OROLOGIO_Y + y, {150, 118, 62}, 1.0);
    area({po::PIASTRA_OROLOGIO.x + 6, po::PIASTRA_OROLOGIO.y + 4, po::PIASTRA_OROLOGIO.w - 12, po::PIASTRA_OROLOGIO.h - 8}, "radio_pagina_1");
}

void RadioLarga::trasmettitore_alfa(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (s.tipo >= 0 && s.tipo < po::TIPI) {   // il tasto acceso; i clic li prende tocco_alfa
        const Rettangolo r = po::tipo(s.tipo);
        const std::string n = trc("radio", TIPI_[static_cast<std::size_t>(s.tipo)]);
        k.posa(t, "tipo" + std::to_string(s.tipo));
        k.incidi(t, c_.i7, r.x + (r.w - largo(c_.i7, n)) / 2, r.y + 1, n, {8, 22, 12}, 1.0);
    }
    larga::lampade_a_cifre(t, c_, po::CIFRE_DURATA, po::CIFRA_L, s.durata, gas);
    {
        larga::Schermo q(t, c_, po::VETRO_VIA, gas);
        const Font& f = c_.f57;
        const std::string z = larga::entro(f, s.via, q.w - 4);
        const int x = (q.w - largo(f, z)) / 2;
        if (s.via_colore == 2) q.colorato(f, x, 5, z, 12);
        else q.testo(f, x, 5, z, 0.95);
    }
    if (s.in_onda && std::fmod(s.tempo_s, 0.5) < 0.38) k.posa(t, "onda");
    if (s.guardia) k.posa(t, "guardia" + std::to_string(std::min(s.guardia, 2)));
    area(po::GUARDIA, "radio_guardia");
}

}  // namespace m688
