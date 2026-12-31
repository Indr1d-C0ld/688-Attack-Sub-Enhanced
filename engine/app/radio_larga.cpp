#include "radio_larga.hpp"

#include "radio_alfa_posti.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

using namespace posti_radio;
using larga::largo;

namespace {

using Rgb = ConsolleLarga::Rgb;
constexpr larga::Rampa fosf{I_FOSFORO, N_FOSFORO}, rosso{I_ROSSO, N_ROSSO}, verde{I_VERDE, N_VERDE};
constexpr Rgb ARANCIO{255, 128, 40}, ROSSO{224, 40, 30}, NERO{12, 12, 16}, SU_LUCE{8, 18, 14};
constexpr std::uint8_t RISCHI[3] = {10, 14, 12};   // sicuro, attenzione, minaccia

const std::array<const char*, SPIE> SPIE_{N_("ARRIVO"), N_("MINACCIA"), N_("IN ONDA")};
const std::array<const char*, LUCI_TELEX> TELEX_{N_("LINEA"), N_("COPIA"), "FLASH", N_("VERIFICA")};
const std::array<const char*, TIPI> TIPI_{N_("CONTATTO"), N_("ATTACCO"), N_("SITUAZIONE"), N_("CONFERMA"), N_("RICHIESTA"), N_("PREVISIONE")};
constexpr const char BANDE_[] = "BCDEFGHIJ";

double ago_strumento(const Strumento& m, double v) { return -m.gradi + 2.0 * m.gradi * std::clamp(v, -0.04, 1.04); }

}  // namespace

RadioLarga::RadioLarga(const std::string& dati, BattelloTema battello) : c_(larga::Caratteri::carica(dati)), alfa_(battello == BattelloTema::alfa) {
    const std::string nome = dati + "/consolle/radio_";   // il posto centrale dell'Alfa tiene la luce bianca anche di notte
    giorno_ = std::make_shared<ConsolleLarga>(ConsolleLarga::carica(nome + (alfa_ ? "alfa.con" : "688_giorno.con")));
    notte_ = alfa_ ? giorno_ : std::make_shared<ConsolleLarga>(ConsolleLarga::carica(nome + "688_notte.con"));
    if (alfa_) stampino_ = Font::carica(dati + "/font/stampino_urss_7.fnt");
    for (const auto& k : {giorno_, notte_})
        if (k->larghezza() != LARGO || k->altezza() != ALTO) throw std::runtime_error("consolle della radio: misure inattese");
}

void RadioLarga::area(Rettangolo r, std::string comando) const {
    if (aree_ && !comando.empty()) aree_->push_back({r.x, r.y, r.w, r.h, std::move(comando)});
}

void RadioLarga::premi(int tasto) const {
    if (tasto < 0 || tasto >= TASTI) return;
    premuto_ = tasto;
    premuto_ancora_ = 7;
}

RadioLarga::Tocco RadioLarga::tocco(int x, int y, bool alfa) {
    if (alfa) return tocco_alfa(x, y);
    const auto dentro = [&](const Rettangolo& r) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; };
    const auto da = [&](int cx, int cy) { return std::hypot(x + 0.5 - cx, y + 0.5 - cy); };
    const auto angolo = [&](int cx, int cy) { return gradi(std::atan2(x + 0.5 - cx, cy - y - 0.5)); };   // dall'alto, orario
    if (dentro(SCHERMO_ESM)) {
        if (y - SCHERMO_ESM.y < PAN_Y + 10) return {Zona::panoramica, 0, 0, (x + 0.5 - SCHERMO_ESM.x) / SCHERMO_ESM.w};
        return {Zona::tempo, 0, 0, 0.0};
    }
    if (da(DF_X, DF_Y) <= DF_R + 7) return {Zona::mirino, 0, 0, angolo(DF_X, DF_Y)};
    for (int k = 0; k < MANOPOLE_ESM; ++k)
        if (const int cx = MANOPOLA_ESM_X[static_cast<std::size_t>(k)]; dentro({cx - 21, MANOPOLA_ESM_Y - 15, 42, 41})) return {Zona::manopola, k, x < cx ? -1 : 1, 0.0};
    if (dentro(VETRO_LISTA)) return {Zona::elenco, 0, 0, 0.0};
    if (dentro(VANO_CARTA)) return {Zona::carta, 0, 0, 0.0};
    if (dentro(SCHERMO)) return {Zona::schermo, 0, 0, 0.0};
    if (const double d = da(SELETTORE_X, SELETTORE_Y); d <= SELETTORE_R + 14) {   // il numero toccato, o il mozzo: il prossimo
        const double g = angolo(SELETTORE_X, SELETTORE_Y);
        if (d < SELETTORE_R + 2) return {Zona::selettore, -1, x < SELETTORE_X ? -1 : 1, 0.0};
        if (std::fabs(g) <= 78.0) return {Zona::selettore, std::clamp(static_cast<int>(std::lround((g + 60.0) / 24.0)), 0, TIPI - 1), 0, 0.0};
        return {};
    }
    if (da(CONTAMETRI_X, CONTAMETRI_Y) <= CONTAMETRI_R + 5) return {Zona::contametri, 0, 0, 0.0};
    if (dentro({DISPLAY_RITARDO.x - 2, PIASTRA_BASSA.y + 6, PIASTRA_BASSA.x + PIASTRA_BASSA.w - DISPLAY_RITARDO.x - 4, 50})) return {Zona::ritardo, 0, x < MANOPOLA_X ? -1 : 1, 0.0};
    return {};
}

// ------------------------------------------------------------------------------------------------- i 256 colori
void RadioLarga::palette(Palette& p, bool notte) const {
    static constexpr int EGA[16][3] = {{0, 0, 0},    {0, 0, 170},   {0, 170, 0},   {0, 170, 170},  {170, 0, 0},   {170, 0, 170},  {170, 85, 0},   {170, 170, 170},
                                       {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85}, {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    for (int i = 0; i < 16; ++i) p.imposta(i, static_cast<std::uint8_t>(EGA[i][0]), static_cast<std::uint8_t>(EGA[i][1]), static_cast<std::uint8_t>(EGA[i][2]));
    if (alfa_) {   // il fosforo verde dei tubi, il gas arancione delle lampade a cifre e di «Bulava»
        larga::rampa_colori(p, I_FOSFORO, N_FOSFORO, {{8, 18, 12}, {16, 70, 36}, {40, 152, 72}, {128, 234, 122}, {236, 255, 214}});
        larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{40, 14, 6}, {140, 46, 10}, {255, 130, 36}, {255, 222, 170}});
    } else {
        larga::rampa_colori(p, I_FOSFORO, N_FOSFORO, {{5, 16, 20}, {10, 62, 68}, {26, 146, 142}, {92, 226, 204}, {226, 255, 244}});
        larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{26, 4, 6}, {92, 12, 14}, {238, 44, 34}, {255, 178, 150}});
    }
    larga::rampa_colori(p, I_VERDE, N_VERDE, {{6, 20, 10}, {16, 84, 40}, {60, 220, 96}, {214, 255, 206}});
    consolle(notte).applica(p);
}

// ------------------------------------------------------------------------------------------------- lo sfondo, con le scritte ferme
void RadioLarga::base(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const std::string chiave = std::string(inglese() ? "en" : "it") + (s.notte ? "n" : "g");
    if (!base_ || base_chiave_ != chiave) {
        base_chiave_ = chiave;
        base_.emplace(LARGO, ALTO);
        k.posa(*base_, "sfondo");
        const Rgb scuro = s.notte ? Rgb{20, 8, 8} : Rgb{28, 32, 38}, chiaro = s.notte ? Rgb{232, 150, 130} : Rgb{226, 228, 220}, spento = s.notte ? Rgb{186, 96, 82} : Rgb{160, 166, 160};
        const auto centrata = [&](const Font& f, int x, int y, const std::string& z, Rgb ink, double forza) { k.incidi(*base_, f, x - largo(f, z) / 2, y, z, ink, forza); };
        const auto in = [&](const Rettangolo& r, const std::string& z, Rgb ink, double forza, int bordo = 6) {   // in mezzo a un rettangolo
            const Font& f = sceglie(z, r.w - bordo);
            centrata(f, r.x + r.w / 2, r.y + (r.h - f.righe()) / 2, z, ink, forza);
        };
        // l'architrave
        in(TARGA_SISTEMA, trc("radio", "SALA RADIO"), chiaro, 0.95, 20);
        for (int i = 0; i < SPIE; ++i) in(spia(i), trc("radio", SPIE_[static_cast<std::size_t>(i)]), spento, 1.0);
        const std::string nomi[MOSTRE] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), trc("radio", "PERSI"), trc("radio", "FINESTRA FRA"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (std::size_t i = 0; i < DISPLAY.size(); ++i) {
            const int prima = i == 0 ? spia(SPIE - 1).x + spia(SPIE - 1).w : DISPLAY[i - 1].x + DISPLAY[i - 1].w;
            const Font& f = sceglie(nomi[i], DISPLAY[i].x - 5 - prima - 3);
            k.incidi(*base_, f, DISPLAY[i].x - 5 - largo(f, nomi[i]), 7 + (19 - f.righe()) / 2, nomi[i], scuro, 0.95);
        }
        // l'ESM
        in(TARGA_ESM, "ESM  AN/WLR-8(V)2", chiaro, 0.95, 16);
        in(LUCE_MINACCIA, trc("radio", "MINACCIA"), spento, 1.0);
        for (int i = 0; i < BANDE; ++i) centrata(c_.i7, banda(i).x + banda(i).w / 2, banda(i).y + 5, std::string(1, BANDE_[i]), spento, 1.0);
        centrata(c_.i5, MANOPOLA_ESM_X[0], MANOPOLA_ESM_Y + 18, trc("radio", "TRACCIA"), scuro, 0.95);
        centrata(c_.i5, MANOPOLA_ESM_X[1], MANOPOLA_ESM_Y + 18, trc("radio", "SECONDI"), scuro, 0.95);
        // le antenne
        in(TARGA_ANTENNE, trc("radio", "ANTENNE"), chiaro, 0.95, 16);
        const Rgb smalto{24, 28, 34};
        k.incidi(*base_, c_.i5, 53 - largo(c_.i5, trc("radio", "ANTENNA")), 338, trc("radio", "ANTENNA"), smalto, 0.95);
        k.incidi(*base_, c_.i5, 74, 333, trc("radio", "PERISC."), smalto, 0.95);
        k.incidi(*base_, c_.i5, 126, 339, trc("radio", "BOA"), smalto, 0.95);
        k.incidi(*base_, c_.i5, 167 - largo(c_.i5, "FLTSATCOM"), 330, "FLTSATCOM", smalto, 0.95);
        k.incidi(*base_, c_.i5, 146, 359, trc("radio", "FILO"), {226, 238, 240}, s.notte ? 0.5 : 0.9);
        centrata(c_.i5, CONTAMETRI_X, CONTAMETRI_Y + 14, "M", spento, 1.0);
        centrata(c_.i5, LEVA[0].x + LEVA[0].w / 2, LEVA[0].y + LEVA[0].h + 3, trc("radio", "ANTENNA"), scuro, 0.95);
        centrata(c_.i5, LEVA[1].x + LEVA[1].w / 2, LEVA[1].y + LEVA[1].h + 3, trc("radio", "FILO"), scuro, 0.95);
        // gli strumenti
        const std::pair<std::string, std::string> strumenti[POTENZA] = {{"VLF", "14-30 KHZ"}, {"HF", "2-30 MHZ"}, {"UHF", "225-400 MHZ"}, {trc("radio", "COPIA"), trc("radio", "DEL MESSAGGIO")}};
        for (int i = 0; i < POTENZA; ++i) {
            const Rettangolo r = strumento(i).r;
            centrata(c_.i7, r.x + r.w / 2, r.y + r.h + 5, strumenti[i].first, scuro, 0.95);
            centrata(c_.i5, r.x + r.w / 2, r.y + r.h + 15, strumenti[i].second, scuro, 0.8);
        }
        // la telescrivente
        in(TARGA_TELEX, "AN/UGC-136CX", chiaro, 0.95, 16);
        for (int i = 0; i < LUCI_TELEX; ++i) in(luce_telex(i), trc("radio", TELEX_[static_cast<std::size_t>(i)]), spento, 1.0);
        // a destra
        centrata(c_.i7, MOBILE.x + MOBILE.w / 2, MOBILE.y + MOBILE.h - 14, trc("radio", "TERMINALE DEL TRAFFICO"), s.notte ? Rgb{196, 104, 88} : Rgb{172, 180, 184}, 0.85);
        centrata(c_.i5, OROLOGIO_X, PIASTRA_OROLOGIO.y + PIASTRA_OROLOGIO.h - 11, trc("radio", "ORA ZULU, 24 ORE"), scuro, 0.95);
        in(TARGA_ROE, trc("radio", "REGOLE D'INGAGGIO"), chiaro, 0.95, 16);
        const std::string stati[STATI] = {trc("roe", "LIB."), trc("roe", "STR."), trc("roe", "TRAT.")};
        for (int i = 0; i < STATI; ++i) centrata(c_.i5, luce_roe(0, i).x, 233, stati[i], scuro, 0.95);
        const std::string categorie[CATEGORIE] = {trc("roe", "SOTTOMARINI"), trc("roe", "NAVI"), trc("roe", "MERCANTILI"), trc("roe", "NEUTRALI"), trc("roe", "AEREI")};
        for (int i = 0; i < CATEGORIE; ++i) k.incidi(*base_, c_.i7, riga_roe(i).x + 5, riga_roe(i).y + 5, categorie[i], scuro, 0.95);
        in(TARGA_TX, trc("radio", "TRASMETTITORE"), chiaro, 0.95, 16);
        for (int i = 0; i < TIPI; ++i) in(tipo(i), trc("radio", TIPI_[static_cast<std::size_t>(i)]), spento, 1.0, 4);
        const std::string durata = trc("radio", "DURATA S");
        k.incidi(*base_, c_.i5, DISPLAY_DURATA.x - 6 - largo(c_.i5, durata), DISPLAY_DURATA.y + 7, durata, scuro, 0.95);
        centrata(c_.i5, strumento(POTENZA).r.x + 22, strumento(POTENZA).r.y + strumento(POTENZA).r.h + 5, trc("radio", "POTENZA"), scuro, 0.95);
        in(LUCE_ONDA, trc("radio", "IN ONDA"), spento, 1.0, 4);
        const int yb = PIASTRA_BASSA.y + 10;
        centrata(c_.i7, VETRO_SCARICO.x + VETRO_SCARICO.w / 2, yb, trc("radio", "SATELLITE"), scuro, 0.95);
        in(LUCE_COPERTURA, trc("radio", "COPERTURA"), spento, 1.0);
        centrata(c_.i7, (boa(0).x + boa(BOE - 1).x) / 2, yb, trc("radio", "BOE SLOT"), scuro, 0.95);
        const std::string rit = trc("radio", "RITARDO MIN");
        centrata(c_.i5, 909, yb + 2, rit, scuro, 0.95);
    }
    std::memcpy(t.riga(0), base_->dati(), static_cast<std::size_t>(LARGO) * ALTO);
}

void RadioLarga::luce(Tela& t, const StatoRadioLarga& s, const std::string& pezzo, Rettangolo r, const std::string& nome) const {
    const ConsolleLarga& k = consolle(s.notte);
    k.posa(t, pezzo);
    const Font& f = sceglie(nome, r.w - 6);
    k.incidi(t, f, r.x + r.w / 2 - largo(f, nome) / 2, r.y + (r.h - f.righe()) / 2, nome, SU_LUCE);
}

void RadioLarga::architrave(Tela& t, const StatoRadioLarga& s) const {
    static constexpr const char* COMANDI[SPIE] = {"radio_ultimo", "radio_minaccia", "radio_pagina_4"};
    for (int i = 0; i < SPIE; ++i) {
        const auto q = static_cast<std::size_t>(i);
        if (s.spie[q] && std::fmod(s.tempo_s, 1.0) < (i == 1 ? 0.65 : 2.0)) luce(t, s, "spia" + std::to_string(i), spia(i), trc("radio", SPIE_[q]));   // la minaccia lampeggia
        area(spia(i), COMANDI[i]);
    }
    const long sec = static_cast<long>(std::floor(s.ora_utc_s));
    char ora[16], fra[16] = "--:--";
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % 24, sec / 60 % 60, sec % 60);
    if (s.finestra_aperta) std::snprintf(fra, sizeof fra, "00:00");
    else if (s.finestra_s >= 0.0) {   // ore e minuti; sotto l'ora, minuti e secondi
        const int q = static_cast<int>(s.finestra_s);
        std::snprintf(fra, sizeof fra, "%02d:%02d", q >= 3600 ? std::min(q / 3600, 99) : q / 60, q >= 3600 ? q / 60 % 60 : q % 60);
    }
    const auto num = [](const char* f, double v) { return larga::fmt(f, v); };
    larga::sette_segmenti(t, c_, DISPLAY[PRUA], num("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), rosso);
    larga::sette_segmenti(t, c_, DISPLAY[NODI], num("%.1f", std::fabs(s.nodi)), rosso);
    larga::sette_segmenti(t, c_, DISPLAY[QUOTA], num("%.0f", std::max(0.0, s.quota_m)), rosso);
    larga::sette_segmenti(t, c_, DISPLAY[PERSI], std::to_string(std::min(s.persi, 99)), rosso);
    larga::sette_segmenti(t, c_, DISPLAY[FINESTRA], fra, rosso);
    larga::sette_segmenti(t, c_, DISPLAY[ORA], ora, rosso);
    larga::sette_segmenti(t, c_, DISPLAY[TEMPO], num("%.0f", s.compressione), rosso);
}

// ------------------------------------------------------------------------------------------------- l'ESM
void RadioLarga::manopola(Tela& t, const StatoRadioLarga& s, int quale) const {
    const int g = static_cast<int>(std::floor(s.giri[static_cast<std::size_t>(quale)])) % GIRI_MANOPOLA;
    consolle(s.notte).posa(t, "manopola" + std::to_string(quale) + "_" + std::to_string(g < 0 ? g + GIRI_MANOPOLA : g));
}

void RadioLarga::esm(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const long fremito = static_cast<long>(s.tempo_s * 12.0);
    const auto rumore = [&](int x, int n) { return static_cast<double>((x * 7919L + (fremito + n) * 104729L + x * x * 31L) % 97L + 97L) / 97.0 - 1.0; };   // l'erba del ricevitore, 0-1
    {
        larga::Schermo q(t, c_, SCHERMO_ESM, fosf);
        const Font& f = c_.f57;
        // la panoramica: le nove bande, ognuna larga uguale
        const double passo = static_cast<double>(q.w) / BANDE;
        for (int b = 1; b < BANDE; ++b) q.punti_v(static_cast<int>(b * passo), 13, PAN_Y, fosf(0.22), 3);
        for (int h = 1; h < 5; ++h) q.punti_o(0, q.w - 1, PAN_Y - h * 9, fosf(0.16), 6);
        for (int b = 0; b < BANDE; ++b) {
            const std::string z(1, BANDE_[b]);
            const int x = static_cast<int>((b + 0.5) * passo) - largo(f, z) / 2;
            if (b == s.banda_scelta) q.pieno(static_cast<int>(b * passo) + 1, PAN_Y + 2, static_cast<int>(passo) - 1, 9, fosf(0.66)), q.colorato(f, x, PAN_Y + 3, z, 0);
            else q.testo(f, x, PAN_Y + 3, z, s.bande[static_cast<std::size_t>(b)] ? 0.95 : 0.42);
        }
        std::vector<double> alta(static_cast<std::size_t>(q.w), 0.0);
        std::vector<int> chi(static_cast<std::size_t>(q.w), -1);
        for (int x = 0; x < q.w; ++x) alta[static_cast<std::size_t>(x)] = s.esm ? 1.0 + 2.2 * rumore(x, 0) : 0.0;
        for (std::size_t n = 0; n < s.echi.size(); ++n) {
            const auto& e = s.echi[n];
            if (!s.esm) break;
            const double cx = e.posto * q.w, h = (6.0 + 7.6 * e.ampiezza) * (0.45 + 0.55 * e.acceso);
            for (int x = std::max(0, static_cast<int>(cx) - 7); x <= std::min(q.w - 1, static_cast<int>(cx) + 7); ++x) {
                const double d = (x + 0.5 - cx) / 1.7, v = h * std::exp(-d * d) + 0.16 * h * std::exp(-std::pow((std::fabs(x + 0.5 - cx) - 5.0) / 1.2, 2.0));
                if (auto& a = alta[static_cast<std::size_t>(x)]; v > a) a = v, chi[static_cast<std::size_t>(x)] = static_cast<int>(n);
            }
        }
        for (int x = 0; x < q.w; ++x) {   // il profilo: pieno e tenue sotto, vivo sulla cresta
            const auto i = static_cast<std::size_t>(x);
            const int y = PAN_Y - static_cast<int>(std::lround(std::min(alta[i], PAN_Y - 12.0))), prima = x ? PAN_Y - static_cast<int>(std::lround(std::min(alta[i - 1], PAN_Y - 12.0))) : y;
            const int n = chi[i];
            const std::uint8_t cresta = n < 0 ? fosf(0.55) : s.echi[static_cast<std::size_t>(n)].rischio ? RISCHI[s.echi[static_cast<std::size_t>(n)].rischio] : fosf(1.0);
            if (n >= 0) q.verticale(x, y + 1, PAN_Y, fosf(n == s.eco_scelto ? 0.40 : 0.24));
            q.verticale(x, std::min(y, prima), std::max(y, prima), cresta);
        }
        q.orizzontale(0, q.w - 1, PAN_Y + 1, fosf(0.45));
        if (s.esm && s.eco_scelto >= 0 && s.eco_scelto < static_cast<int>(s.echi.size())) q.triangolo(static_cast<int>(s.echi[static_cast<std::size_t>(s.eco_scelto)].posto * q.w), 11, fosf(1.0));
        q.testo(f, 3, 2, larga::entro(f, s.scritta_tempo, q.w - 6), s.esm ? 0.92 : 0.45);
        // la scansione: il tempo scorre verso sinistra, adesso e' il bordo destro
        const int y0 = TEMPO_Y, su = 25;
        for (int x = 0; x < q.w; x += 1) {
            const double tau = (q.w - 1 - x) / static_cast<double>(q.w) * s.finestra_tempo_s;
            double v = s.esm ? 0.05 + 0.08 * rumore(x, 5) : 0.0;
            if (s.esm && s.scansione_s > 0.0 && s.eco_scelto >= 0 && tau >= s.sentito_a_s && tau <= s.sentito_da_s) {
                const double forza = 0.30 + 0.14 * s.echi[static_cast<std::size_t>(s.eco_scelto)].ampiezza;
                const double largo_lobo = std::max(0.022, 1.3 * s.finestra_tempo_s / q.w / s.scansione_s);
                if (largo_lobo > 0.35) v += forza * (0.82 + 0.18 * rumore(x, 9));   // un radar di tiro: non smette mai
                else {
                    double u = s.fase - tau / s.scansione_s;
                    u -= std::round(u);
                    const double z = u / largo_lobo;
                    v += forza * (std::exp(-z * z) + 0.20 * std::exp(-std::pow((std::fabs(z) - 2.6) / 0.6, 2.0)) + 0.09 * std::exp(-std::pow((std::fabs(z) - 4.4) / 0.6, 2.0)));
                }
            }
            const int h = static_cast<int>(std::lround(std::min(v, 1.0) * su));
            if (h > 1) q.verticale(x, y0 - h + 1, y0, fosf(0.28));
            q.punto(x, y0 - h, fosf(h > 5 ? 1.0 : 0.55));
        }
        q.testo(f, 3, y0 + 3, s.scritta_periodo, 0.75);
        const std::string scala = larga::fmt("%.0f S", s.finestra_tempo_s);
        q.testo(f, q.w - 3 - largo(f, scala), y0 + 3, scala, 0.5);
        if (!s.esm) {   // l'albero e' giu'
            const std::string z = tr("ALBERI GIÙ: L'ESM NON SENTE");
            const Font& g = largo(c_.f79, z) <= q.w - 8 ? c_.f79 : f;
            if (largo(g, z) <= q.w - 8) q.testo(g, (q.w - largo(g, z)) / 2, 30, z, 0.8);
            else {
                const std::string a = trc("radio", "ALBERI GIÙ:"), b = trc("radio", "L'ESM NON SENTE");
                q.testo(g, (q.w - largo(g, a)) / 2, 26, a, 0.8), q.testo(g, (q.w - largo(g, b)) / 2, 36, b, 0.8);
            }
        }
    }
    {   // il tubo dei rilevamenti: la prua in alto, il nord sul bordo
        const double cx = DF_X, cy = DF_Y;
        const auto punto = [&](double x, double y, std::uint8_t col) {
            if (std::hypot(x - cx, y - cy) < DF_R - 1.5) t.pixel(static_cast<int>(std::floor(x)), static_cast<int>(std::floor(y)), col);
        };
        for (const double r : {12.0, 24.0, 35.0}) for (double g = 0; g < 360.0; g += r < 13 ? 15.0 : 7.5) punto(cx + std::sin(radianti(g)) * r, cy - std::cos(radianti(g)) * r, fosf(0.25));
        for (int q = -DF_R; q < DF_R; q += 3) punto(cx + q, cy, fosf(0.18)), punto(cx, cy + q, fosf(0.18));
        for (std::size_t n = 0; n < s.echi.size(); ++n) {
            const auto& e = s.echi[n];
            const double a = radianti(e.rilevamento - s.prua), r = 8.0 + 5.6 * e.ampiezza;
            const bool scelto = static_cast<int>(n) == s.eco_scelto;
            if (scelto)   // la sua incertezza, due tratteggi
                for (const double v : {-1.0, 1.0}) for (double q = 6.0; q < DF_R; q += 2.5) punto(cx + std::sin(a + v * radianti(e.errore)) * q, cy - std::cos(a + v * radianti(e.errore)) * q, fosf(0.45));
            const std::uint8_t col = e.rischio ? RISCHI[e.rischio] : fosf(0.40 + 0.60 * e.acceso);
            for (double q = 2.0; q < r; q += 0.4) {
                punto(cx + std::sin(a) * q, cy - std::cos(a) * q, e.rischio && e.acceso < 0.35 ? static_cast<std::uint8_t>(e.rischio == 2 ? 4 : 6) : col);
                if (scelto) punto(cx + std::sin(a) * q + std::cos(a) * 0.8, cy - std::cos(a) * q + std::sin(a) * 0.8, col);
            }
        }
        const double n = radianti(-s.prua);
        k.incidi(t, c_.i5, static_cast<int>(std::lround(cx + std::sin(n) * (DF_R + 4.0))) - 2, static_cast<int>(std::lround(cy - std::cos(n) * (DF_R + 4.0))) - 2, "N", ARANCIO, 1.0);
        for (int q = 0; q < 3; ++q) t.linea_orizzontale(DF_X - 2 + q, DF_X + 1 - q, DF_Y - DF_R + 1 + q, fosf(0.9));   // la prua
    }
    if (s.spie[1] && std::fmod(s.tempo_s, 0.7) < 0.45) luce(t, s, "minaccia", LUCE_MINACCIA, trc("radio", "MINACCIA"));
    area(LUCE_MINACCIA, "radio_minaccia");
    for (int b = 0; b < BANDE; ++b) {
        if (s.bande[static_cast<std::size_t>(b)] || b == s.banda_scelta) luce(t, s, "banda" + std::to_string(b), banda(b), std::string(1, BANDE_[b]));
        if (b == s.banda_scelta) {   // il filtro: un filo rosso sotto la lettera
            const Rettangolo r = banda(b);
            for (int x = r.x + 4; x < r.x + r.w - 4; ++x) k.tingi(t, x, r.y + r.h - 3, ROSSO, 1.0);
        }
        area(banda(b), "radio_banda_" + std::to_string(b));
    }
    manopola(t, s, 0), manopola(t, s, 1);
    larga::Schermo q(t, c_, VETRO_LISTA, fosf);
    larga::scrivi_righe(q, s.intercetti, 2, [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
}

// ------------------------------------------------------------------------------------------------- le antenne
void RadioLarga::antenne(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const auto corsa = [&](const Rettangolo& r, double u) {   // le barre dal basso: dentro la vela, poi fuori
        const int n = r.h / 4, su = static_cast<int>(std::lround(std::clamp(u, 0.0, 1.0) * (n - 1)));
        for (int i = 0; i < n; ++i) t.rettangolo_pieno(r.x + 1, r.y + r.h - 4 * i - 3, r.w - 2, 3, i <= su && u > 0.0 ? verde(i == su ? 0.95 : 0.62) : i == 0 ? verde(0.35) : std::uint8_t{0});
    };
    corsa(VETRO_ALBERO, s.albero), corsa(VETRO_PERISCOPIO, s.periscopio);
    const int fuori = s.filo_rotto ? 4 : static_cast<int>(std::lround(std::clamp(s.filo, 0.0, 1.0) * LUCI_FILO));
    for (int i = 0; i < fuori; ++i)
        if (!((s.filo_muove && i == fuori - 1) || (s.filo_rotto && i == fuori - 1)) || std::fmod(s.tempo_s, 0.6) < 0.35) k.posa(t, "filo" + std::to_string(i));
    if (s.boa && std::fmod(s.tempo_s, 1.2) < 0.7) k.posa(t, "boa");
    if (s.satellite) k.posa(t, "satellite");
    larga::lancetta(t, k, CONTAMETRI_X, CONTAMETRI_Y, -135.0 + std::clamp(s.filo_m / FILO_M, 0.0, 1.0) * 270.0, -5.0, CONTAMETRI_R - 5.0, s.filo_rotto ? ROSSO : Rgb{236, 236, 222}, 1.3);
    for (int y = -3; y <= 2; ++y) for (int x = -3; x <= 2; ++x) if (std::hypot(x + 0.5, y + 0.5) < 3.0) k.tingi(t, CONTAMETRI_X + x, CONTAMETRI_Y + y, {60, 62, 66}, 1.0);
    for (std::size_t i = 0; i < 2; ++i) {
        if (s.leve[i]) k.posa(t, "leva" + std::to_string(i));
        area({LEVA[i].x, LEVA[i].y, LEVA[i].w, LEVA[i].h + 9}, i ? "pulsante_2" : "pulsante_1");
    }
    area({VETRO_ALBERO.x - 40, VETRO_ALBERO.y, 45, VETRO_ALBERO.h}, "pulsante_1");
    area({VETRO_PERISCOPIO.x, VETRO_PERISCOPIO.y - 6, 40, VETRO_PERISCOPIO.h + 6}, "periscopio");
    area({LUCE_BOA.x - 8, LUCE_BOA.y - 11, 26, 24}, "radio_pagina_4");
    for (int i = 0; i < STRUMENTI; ++i) {
        const Strumento m = strumento(i);
        const double g = ago_strumento(m, s.strumenti[static_cast<std::size_t>(i)]);
        larga::lancetta(t, k, m.r.x + m.r.w / 2.0, m.r.y + m.r.h + m.perno, g, (m.perno + 9.0) / std::cos(radianti(g)), m.raggio + 3.0, NERO, 1.0);
        if (i < POTENZA) area(m.r, "radio_pagina_2");
    }
}

// ------------------------------------------------------------------------------------------------- la telescrivente
void RadioLarga::carta(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const Font& f = c_.f57;
    const Rettangolo r = alfa_ ? posti_molnija::TESTO_CARTA : TESTO_CARTA, foglio = alfa_ ? posti_molnija::CARTA : CARTA;
    const Rgb inchiostro = s.notte ? Rgb{16, 4, 6} : Rgb{34, 32, 46}, rossa = s.notte ? Rgb{58, 0, 4} : Rgb{178, 28, 30}, chiara = alfa_ ? Rgb{84, 82, 76} : s.notte ? Rgb{66, 22, 18} : Rgb{122, 114, 104}, matita = alfa_ ? rossa : s.notte ? Rgb{20, 10, 60} : Rgb{38, 74, 176};
    if (s.carta)
        for (int i = 0; i < RIGHE_CARTA; ++i) {
            const int n = s.riga_alta + i, y = r.y + i * RIGA_CARTA;
            if (n < 0 || n >= static_cast<int>(s.carta->size())) continue;
            const RigaCarta& x = (*s.carta)[static_cast<std::size_t>(n)];
            if (x.tipo == RigaCarta::taglio) {   // la perforazione fra un messaggio e l'altro
                for (int q = r.x - 6; q < r.x + r.w + 6; ++q) if (q % 7 < 4) k.tingi(t, q, y + 4, chiara, 0.75);
            } else {
                const Rgb ink = x.tipo == RigaCarta::rosso ? rossa : x.tipo == RigaCarta::grigio ? chiara : inchiostro;
                const int dx = static_cast<int>((n * 2654435761u >> 28) & 1u);   // la carta non torna mai allo stesso punto
                k.incidi(t, f, r.x + dx, y + 1, x.testo, ink, x.tipo == RigaCarta::grigio ? 0.8 : 0.92);
                if (x.tipo == RigaCarta::forte || x.tipo == RigaCarta::rosso) k.incidi(t, f, r.x + dx + 1, y + 1, x.testo, ink, 0.55);
            }
            if (x.messaggio >= 0) {
                if (x.messaggio == s.messaggio_scelto && x.tipo != RigaCarta::taglio) for (int q = 0; q < RIGA_CARTA; ++q) k.tingi(t, r.x - 4 + ((y + q) / 9) % 2, y + q, matita, 0.8);
                area({foglio.x, y, foglio.w, RIGA_CARTA}, "radio_msg_" + std::to_string(x.messaggio));
            }
        }
    if (s.carta)   // i timbri di gomma, storti, sopra quello che c'e' scritto
        for (int i = 0; i <= RIGHE_CARTA; ++i) {
            const int n = s.riga_alta + i;
            if (n < 0 || n >= static_cast<int>(s.carta->size()) || (*s.carta)[static_cast<std::size_t>(n)].timbro.empty()) continue;
            const RigaCarta& x = (*s.carta)[static_cast<std::size_t>(n)];
            const Font& g = c_.i7;
            const Rgb ink = x.timbro_rosso ? rossa : s.notte ? Rgb{10, 34, 14} : Rgb{24, 118, 62};
            const int w = largo(g, x.timbro) + 12, h = 15, x0 = r.x + r.w - w - 2, y0 = r.y + i * RIGA_CARTA - 11;   // sulla riga di sopra, che di solito e' corta
            const auto storto = [&](int px) { return -(px * 4 / std::max(w, 1)); };
            const auto segna = [&](int px, int py, double forza) {
                const int yy = y0 + py + storto(px);
                if (yy < foglio.y || yy >= foglio.y + foglio.h) return;
                const unsigned h1 = static_cast<unsigned>((x0 + px) * 73856093) ^ static_cast<unsigned>((n * 40 + py) * 19349663);
                k.tingi(t, x0 + px, yy, ink, forza * (h1 % 11u < 2u ? 0.35 : 1.0));   // la gomma non inchiostra tutto
            };
            for (int px = 0; px < w; ++px) { segna(px, 0, 0.85), segna(px, 1, 0.85), segna(px, h - 1, 0.85), segna(px, h - 2, 0.85); }
            for (int py = 2; py < h - 2; ++py) { segna(0, py, 0.85), segna(1, py, 0.85), segna(w - 1, py, 0.85), segna(w - 2, py, 0.85); }
            int px = 6;
            for (const char* p = x.timbro.c_str(); *p;) {   // una lettera alla volta, ognuna al suo posto sulla riga storta
                int lungo = 1;
                while ((static_cast<unsigned char>(p[lungo]) & 0xC0) == 0x80) ++lungo;
                const std::string z(p, static_cast<std::size_t>(lungo));
                if (const int yy = y0 + 4 + storto(px); yy >= foglio.y && yy + 7 < foglio.y + foglio.h) k.incidi(t, g, x0 + px, yy, z, ink, 0.85);
                px += largo(g, z) + g.spazio_predefinito();
                p += lungo;
            }
        }
    k.posa(t, "testina", static_cast<int>(std::lround(std::clamp(s.carrello, 0.0, 1.0) * (foglio.w - TESTINA.w))));
    for (int i = 0; i < LUCI_TELEX; ++i) {
        const auto q = static_cast<std::size_t>(i);
        if (!s.luci_telex[q] || (i >= 2 && std::fmod(s.tempo_s, 1.0) >= 0.65) || (i == 1 && std::fmod(s.tempo_s, 0.24) > 0.17)) continue;
        if (alfa_) k.posa(t, "telex" + std::to_string(i));   // una lampadina: la scritta le sta accanto
        else luce(t, s, "telex" + std::to_string(i), luce_telex(i), trc("radio", TELEX_[q]));
    }
    static constexpr const char* COMANDI[LUCI_TELEX] = {"radio_pagina_2", "radio_ultimo", "radio_ultimo", "radio_da_verificare"};
    for (int i = 0; i < LUCI_TELEX; ++i) area(alfa_ ? posti_molnija::luce_telex(i) : luce_telex(i), COMANDI[i]);
}

// ------------------------------------------------------------------------------------------------- a destra
void RadioLarga::orologio(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const double ora = std::fmod(s.ora_utc_s, 86400.0), cx = OROLOGIO_X, cy = OROLOGIO_Y;
    if (s.finestra_da_h >= 0.0) {   // la finestra di comunicazione, sulle ventiquattro ore
        const Rgb col = s.finestra_aperta ? Rgb{30, 150, 70} : Rgb{44, 92, 190};
        double lunga = std::fmod(s.finestra_a_h - s.finestra_da_h + 48.0, 24.0);
        for (double h = 0.0; h <= std::max(lunga, 0.35); h += 0.05)
            for (double r = 27.0; r < 30.5; r += 0.5) { const double a = radianti((s.finestra_da_h + h) * 15.0); k.tingi(t, static_cast<int>(std::floor(cx + std::sin(a) * r)), static_cast<int>(std::floor(cy - std::cos(a) * r)), col, 0.9); }
    }
    const Rgb nera{20, 22, 28};
    larga::lancetta(t, k, cx, cy, ora / 86400.0 * 360.0, -6.0, 23.0, nera, 2.2);
    larga::lancetta(t, k, cx, cy, std::fmod(ora / 3600.0, 1.0) * 360.0, -6.0, 37.0, nera, 1.5);
    larga::lancetta(t, k, cx, cy, std::floor(std::fmod(ora, 60.0)) * 6.0, -9.0, 39.0, ROSSO, 0.8);
    for (int y = -3; y <= 2; ++y) for (int x = -3; x <= 2; ++x) if (std::hypot(x + 0.5, y + 0.5) < 2.9) k.tingi(t, OROLOGIO_X + x, OROLOGIO_Y + y, {150, 118, 62}, 1.0);
    area({PIASTRA_OROLOGIO.x + 6, PIASTRA_OROLOGIO.y + 4, PIASTRA_OROLOGIO.w - 12, PIASTRA_OROLOGIO.h - 8}, "radio_pagina_1");
}

void RadioLarga::regole(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    for (int c = 0; c < CATEGORIE; ++c) {
        const auto q = static_cast<std::size_t>(c);
        const Rettangolo r = alfa_ ? posti_molnija::riga_roe(c) : riga_roe(c);
        if (s.roe[q] >= 0 && (!s.roe_dubbia[q] || std::fmod(s.tempo_s, 1.0) < 0.6)) k.posa(t, "roe" + std::to_string(c) + std::to_string(s.roe[q]));
        if (s.roe_dubbia[q]) k.incidi(t, c_.i7, alfa_ ? r.x + 65 : r.x + r.w - 12, r.y + 5, "?", ROSSO, 1.0);   // da un messaggio che non si autentica
        area(r, "radio_roe_" + std::to_string(c));
    }
}

void RadioLarga::trasmettitore(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    k.posa(t, "selettore" + std::to_string(std::clamp(s.tipo, 0, TIPI - 1)));
    for (int i = 0; i < TIPI; ++i) {
        if (i == s.tipo) luce(t, s, "tipo" + std::to_string(i), tipo(i), trc("radio", TIPI_[static_cast<std::size_t>(i)]));
        area(tipo(i), "radio_tipo_" + std::to_string(i));
    }
    larga::sette_segmenti(t, c_, DISPLAY_DURATA, s.durata, rosso);
    {
        larga::Schermo q(t, c_, VETRO_VIA, verde);
        const Font& f = c_.f57;
        const std::string z = larga::entro(f, s.via, q.w - 4);
        const int x = (q.w - largo(f, z)) / 2;
        if (s.via_colore) q.colorato(f, x, 6, z, s.via_colore == 2 ? 12 : 14);
        else q.testo(f, x, 6, z, 0.9);
    }
    if (s.in_onda && std::fmod(s.tempo_s, 0.5) < 0.38) luce(t, s, "onda", LUCE_ONDA, trc("radio", "IN ONDA"));
    if (s.guardia) k.posa(t, "guardia" + std::to_string(std::min(s.guardia, 2)));
    area(GUARDIA, "radio_guardia");
}

void RadioLarga::basso(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const Rettangolo& r = VETRO_SCARICO;
    const int passo = r.w / BARRE_SCARICO, piene = s.scarico < 0.0 ? 0 : static_cast<int>(std::floor(s.scarico * BARRE_SCARICO));
    for (int i = 0; i < BARRE_SCARICO; ++i)
        if (i < piene || (s.scarico >= 0.0 && i == piene && std::fmod(s.tempo_s, 0.5) < 0.3)) t.rettangolo_pieno(r.x + i * passo + 1, r.y + 2, passo - 1, r.h - 4, verde(i == piene - 1 ? 0.95 : 0.66));
    if (s.satellite) luce(t, s, "copertura", LUCE_COPERTURA, trc("radio", "COPERTURA"));
    area({r.x - 2, PIASTRA_BASSA.y + 6, r.w + 4, PIASTRA_BASSA.h - 10}, "pulsante_8");
    for (int i = 0; i < BOE; ++i) {
        if (i >= s.boe) k.posa(t, "vuota" + std::to_string(i));
        area({boa(i).x - BOA_R - 2, boa(i).y - BOA_R - 2, 2 * BOA_R + 4, 2 * BOA_R + 4}, i < s.boe ? "pulsante_9" : "");
    }
    larga::sette_segmenti(t, c_, DISPLAY_RITARDO, s.ritardo, rosso);
    manopola(t, s, 2);
}

void RadioLarga::tasti(Tela& t, const StatoRadioLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (premuto_ancora_ > 0) --premuto_ancora_;
    for (int i = 0; i < TASTI; ++i) {
        const Rettangolo r = alfa_ ? posti_molnija::tasto(i) : tasto(i);
        const auto& x = s.tasti[static_cast<std::size_t>(i)];
        const bool giu = premuto_ancora_ > 0 && premuto_ == i;
        const char* stato = giu ? "_premuto" : x.luce == StatoRadioLarga::acceso ? "_acceso" : x.luce == StatoRadioLarga::avviso ? "_ambra" : nullptr;
        if (stato) k.posa(t, "tasto" + std::to_string(i) + stato);
        // sui cappucci neri e su quello rosso dell'Alfa le scritte sono chiare
        const bool scuro = alfa_ && (i <= 1 || i == 6 || i == 8 || i == 10 || i == 13) && (x.luce == StatoRadioLarga::spento || giu);
        larga::cappuccio(t, k, c_, r, x.lettera, x.nome, x.sotto, x.luce != StatoRadioLarga::spento, giu, true, scuro ? std::optional<Rgb>({244, 236, 224}) : std::nullopt);
        if (!x.nome.empty()) area({r.x - 1, r.y - 1, r.w + 2, r.h + 2}, x.comando);
    }
}

void RadioLarga::disegna(Tela& t, const StatoRadioLarga& s, std::vector<AreaAttiva>* aree) const {
    if (t.larghezza() != LARGO || t.altezza() != ALTO) throw std::runtime_error("la postazione Radio vuole una tela 960x540");
    aree_ = aree;
    t.togli_ritaglio();
    if (alfa_) base_alfa(t, s), architrave_alfa(t, s), bukhta(t, s), antenne_alfa(t, s);
    else base(t, s), architrave(t, s), esm(t, s), antenne(t, s);
    carta(t, s);
    {
        larga::Schermo q(t, c_, SCHERMO, fosf);
        larga::foglio(q, s.linguette, s.righe, "radio_pagina_", [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
    }
    if (alfa_) orologio_alfa(t, s), trasmettitore_alfa(t, s);
    else orologio(t, s), trasmettitore(t, s), basso(t, s);
    regole(t, s);
    tasti(t, s);
    if (!s.allarme.empty()) {   // la targa dell'allarme siluro, in cima alla carta
        const Font& f = c_.f79;
        const int w = largo(f, s.allarme) + 20, x = (alfa_ ? posti_molnija::CARTA.x : CARTA.x) + CARTA.w / 2 - w / 2, y = CARTA.y + 6;
        const std::uint8_t col = s.allarme_rosso ? 12 : 14;
        t.rettangolo_pieno(x - 1, y - 1, w + 2, 17, 0);
        if (s.allarme_acceso) t.rettangolo_pieno(x, y, w, 15, col);
        f.scrivi(t, x + 10, y + 3, s.allarme, s.allarme_acceso ? std::uint8_t{0} : col, 1, f.spazio_predefinito());
    }
    larga::striscia(t, c_, STRISCIA, s.messaggi, fosf);
    if (s.registro) larga::registro(t, c_, {130, 110, 700, 300}, *s.registro, fosf);
    aree_ = nullptr;
}

}  // namespace m688
