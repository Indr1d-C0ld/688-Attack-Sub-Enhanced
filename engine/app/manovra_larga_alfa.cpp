// La Manovra dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.1, §3.2 e §6.2): il pulto di «Boksit», che tiene rotta e
// profondita' a mano, in automatico o a programma, e il quadro ПОКС delle casse. Lo schermo, i cappucci e gli ordini sono
// quelli di manovra_larga; qui le scritte, i due canali, la leva unica, il telegrafo a tasti, le casse.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "manovra_alfa_posti.hpp"
#include "manovra_larga.hpp"
#include "nucleo/comando.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

namespace po = posti_boksit;
using larga::fmt, larga::largo;
using Rgb = ConsolleLarga::Rgb;

namespace {

constexpr larga::Rampa gas{po::I_ROSSO, po::N_ROSSO};
constexpr Rgb NERO{30, 31, 26}, AVORIO{240, 232, 208}, LACCA{190, 30, 24}, ARANCIO{236, 120, 30}, ACQUA{44, 104, 168}, CRESTA{128, 190, 226}, VERDE{60, 150, 90}, FONDO{150, 104, 58};

// un cuneo attorno a (cx, cy), a `g` gradi dall'alto: la punta al raggio `r0`, la base a `r1`
void cuneo(Tela& t, const ConsolleLarga& k, double cx, double cy, double g, double r0, double r1, double stretto, Rgb c) {
    const double a = radianti(g), ux = std::sin(a), uy = -std::cos(a);
    for (int y = static_cast<int>(cy - r1) - 1; y <= static_cast<int>(cy + r1) + 1; ++y)
        for (int x = static_cast<int>(cx - r1) - 1; x <= static_cast<int>(cx + r1) + 1; ++x) {
            const double dx = x + 0.5 - cx, dy = y + 0.5 - cy, u = dx * ux + dy * uy, v = std::fabs(-dx * uy + dy * ux);
            if (u > r0 && u < r1 && v <= (u - r0) * stretto + 0.3) k.tingi(t, x, y, c, 1.0);
        }
}
void fascia(Tela& t, const ConsolleLarga& k, double cx, double cy, double r0, double r1, double da, double a, Rgb c, double forza) {
    for (int y = static_cast<int>(cy - r1) - 1; y <= static_cast<int>(cy + r1) + 1; ++y)
        for (int x = static_cast<int>(cx - r1) - 1; x <= static_cast<int>(cx + r1) + 1; ++x) {
            const double dx = x + 0.5 - cx, dy = y + 0.5 - cy, d = std::hypot(dx, dy);
            if (d < r0 || d > r1) continue;
            double g = gradi(std::atan2(dx, -dy));
            while (g < da) g += 360.0;
            if (g <= a) k.tingi(t, x, y, c, forza);
        }
}
double sincro(int quale, double v) {   // il timone ha lo zero in alto, i piani a destra
    const double fondo = po::INDICATORE_GRADI[static_cast<std::size_t>(quale)];
    return std::clamp(v, -1.08 * fondo, 1.08 * fondo) * 120.0 / fondo + (quale == 1 ? 0.0 : 90.0);
}

}  // namespace

ManovraLarga::Tocco ManovraLarga::tocco_alfa(int x, int y) {
    const auto dentro = [&](const Rettangolo& r) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; };
    const auto da = [&](int cx, int cy) { return std::hypot(x + 0.5 - cx, y + 0.5 - cy); };
    const auto angolo = [&](int cx, int cy) { return gradi(std::atan2(x + 0.5 - cx, cy - y - 0.5)); };
    if (dentro(po::SCHERMO)) return {Zona::schermo, 0, 0, 0.0};
    if (const double d = da(po::ROTTA_X, po::QUADRANTI_Y); d <= po::QUADRANTE_R + 2 && d > 6.0) return {Zona::rotta, 0, 0, angolo(po::ROTTA_X, po::QUADRANTI_Y)};
    if (const double d = da(po::VELOCITA_X, po::VELOCITA_Y); d <= po::VELOCITA_R + 2 && d > 8.0) {
        const double v = po::VELOCITA_MIN + (angolo(po::VELOCITA_X, po::VELOCITA_Y) + po::VELOCITA_GIRO / 2.0) / po::VELOCITA_GIRO * (po::VELOCITA_MAX - po::VELOCITA_MIN);
        return {Zona::velocita, 0, 0, std::clamp(v, po::VELOCITA_MIN, po::VELOCITA_MAX)};
    }
    if (const double d = da(po::QUOTA_X, po::QUADRANTI_Y); d <= po::QUADRANTE_R + 2 && d > 8.0)
        return {Zona::quota, 0, 0, std::clamp((angolo(po::QUOTA_X, po::QUADRANTI_Y) + po::QUOTA_GIRO / 2.0) / po::QUOTA_GIRO * po::QUOTA_FONDO, 0.0, po::QUOTA_FONDO)};
    const double fondo = po::INDICATORE_GRADI[1];
    if (da(po::INDICATORE_X[1], po::INDICATORE_Y[1]) <= po::INDICATORE_R[1] + 2)
        return {Zona::timone, 0, 0, std::clamp(angolo(po::INDICATORE_X[1], po::INDICATORE_Y[1]) / 120.0 * fondo, -fondo, fondo)};
    for (int c = 0; c < po::CAMPANE; ++c) {
        const Rettangolo r = po::campana(c);
        if (dentro({r.x - 2, r.y - 2, po::RISPOSTA.x + po::RISPOSTA.w - r.x + 6, r.h + 4})) return {Zona::telegrafo, 0, 0, static_cast<double>(c)};
    }
    for (int a = 0; a < 2; ++a) for (int m = 0; m < po::MODI; ++m) if (const Rettangolo r = po::modo(a, m); dentro({r.x - 2, r.y - 2, r.w + 4, r.h + 4})) return {Zona::modo, a, m, 0.0};
    if (dentro(po::SOFFIO)) return {Zona::leva, 0, 0, 0.0};
    if (dentro(po::LEVA)) return {Zona::cloche, 2, 0, 0.0};
    for (int k = 0; k < po::ORDINI; ++k) {
        const Rettangolo r = po::rullo(k, 0);
        const int cx = po::CONTATORE[static_cast<std::size_t>(k)].manopola;
        if (dentro({r.x - 5, r.y - 6, cx + 18 - r.x + 5, r.h + 12})) return {Zona::manopola, k, x < cx ? -1 : 1, 0.0};
    }
    const Rettangolo& a = po::SCALA_ASSETTO;
    if (dentro({a.x - 3, a.y - 3, a.w + 6, a.h + 6}))
        return {Zona::assetto, 0, 0, std::clamp((x + 0.5 - a.x - a.w / 2.0) / (a.w / 2.0 - 7.0) * po::FONDO_ASSETTO_T, -po::FONDO_ASSETTO_T, po::FONDO_ASSETTO_T)};
    return {};
}

// ------------------------------------------------------------------------------------------------- lo sfondo, con le scritte ferme
void ManovraLarga::base_alfa(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    std::string chiave = inglese() ? "en" : "it";
    for (const auto& x : s.aperture) chiave += x.nome + "|";
    if (!base_ || base_chiave_ != chiave) {
        base_chiave_ = chiave;
        base_.emplace(po::LARGO, po::ALTO);
        k.posa(*base_, "sfondo");
        const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(*stampino_, x) <= w ? *stampino_ : largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        const auto scrivi = [&](int x, int y, const std::string& n, int w, Rgb col = NERO) { const Font& f = sceglie(n, w); k.incidi(*base_, f, x, y + (7 - std::min(7, f.righe())) / 2, larga::entro(f, n, w), col, 0.95); };
        const auto centrata = [&](int cx, int y, const std::string& n, int w, Rgb col = NERO) { scrivi(cx - std::min(w, largo(sceglie(n, w), n)) / 2, y, n, w, col); };
        const auto a_destra = [&](int fine, int y, const std::string& n, int w) { scrivi(fine - std::min(w, largo(sceglie(n, w), n)), y, n, w); };
        const auto piccola = [&](int x, int y, const std::string& n, Rgb col = NERO) { k.incidi(*base_, c_.i5, x, y, n, col, 0.95); };
        const auto piccola_c = [&](int cx, int y, const std::string& n, Rgb col = NERO) { piccola(cx - largo(c_.i5, n) / 2, y, n, col); };
        const auto targhetta = [&](const Rettangolo& r, const std::string& n) { centrata(r.x + r.w / 2, r.y + (r.h - 7) / 2 + 1, n, r.w - 16, AVORIO); };
        // l'architrave
        targhetta(po::TARGA_SISTEMA, "BOKSIT");
        const std::string spie[] = {trc("boksit", "PROGRAMMA"), trc("manovra", "PERISC."), trc("manovra", "CAVITA")};
        for (int i = 0; i < po::SPIE; ++i) scrivi(po::spia(i).x + 18, 13, spie[i], po::spia(i).w - 20);
        const std::string nomi[] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), tr("MARE"), trc("boksit", "FONDO M"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (int i = 0; i < po::MOSTRE; ++i) {
            const int prima = i == 0 ? po::spia(po::SPIE - 1).x + po::spia(po::SPIE - 1).w : po::cifre(i - 1).x + po::cifre(i - 1).w + 6;
            a_destra(po::cifre(i).x - 7, 13, nomi[i], po::cifre(i).x - 7 - prima);
        }
        // a sinistra
        centrata(po::VELOCITA_X, po::PIASTRA_VELOCITA.y + 6, trc("boksit", "VELOCITA'"), 100);
        centrata(po::VELOCITA_X, po::VELOCITA_Y + 26, tr("NODI"), 40);
        targhetta(po::TARGA_TELEGRAFO, trc("manovra", "TELEGRAFO"));
        piccola_c(po::RISPOSTA.x + po::RISPOSTA.w / 2, po::RISPOSTA.y - 13, trc("boksit", "MACCHINE"));
        const std::string macchina[] = {trc("boksit", "ORDINE"), trc("manovra", "GIRI %"), trc("boksit", "CAVITA")}, sotto[] = {tr("NODI"), "", trc("boksit", "DA NODI")};
        for (std::size_t i = 0; i < 3; ++i) {
            const Rettangolo& r = po::CIFRE_MACCHINA[i];
            piccola_c(r.x + r.w / 2, r.y - 10, macchina[i]);
            piccola_c(r.x + r.w / 2, r.y + r.h + 6, sotto[i]);
        }
        // i due canali
        centrata(po::ROTTA_X, po::CANALE[0].y + 6, trc("boksit", "ROTTA"), 100);
        centrata(po::QUOTA_X, po::CANALE[1].y + 6, trc("boksit", "PROFONDITA'"), 120);
        piccola_c(po::tappa(0).x + 17, po::tappa(0).y - 11, trc("boksit", "TAPPE"));
        for (int i = 0; i < po::TAPPE; ++i) k.incidi(*base_, c_.i7, po::tappa(i).x + 22, po::tappa(i).y + 3, std::to_string(i + 1), NERO, 0.95);
        centrata(po::QUOTA_X, po::QUADRANTI_Y + 26, trc("manovra", "METRI"), 50);
        piccola_c(po::RATEO.x + po::RATEO.w / 2, po::RATEO.y - 14, "M/MIN");
        piccola_c(po::RATEO.x + po::RATEO.w / 2, po::RATEO.y + po::RATEO.h + 8, trc("boksit", "RATEO"));
        const std::string ordini[] = {trc("boksit", "ORDINATA"), trc("boksit", "ORDINATA"), trc("boksit", "ANGOLO °")};
        for (int i = 0; i < po::ORDINI; ++i) piccola(po::rullo(i, 0).x - 4, po::MANOPOLE_Y - 24, ordini[i]);
        piccola(po::CIFRE_VIRATA.x - 3, po::MANOPOLE_Y - 24, trc("boksit", "VIRATA °/MIN"));
        // la leva, i timoni, i pendoli
        const std::string timoni[] = {trc("boksit", "PIANI PR."), trc("manovra", "TIMONE"), trc("boksit", "PIANI PP.")};
        for (std::size_t i = 0; i < 3; ++i) piccola_c(po::INDICATORE_X[i], po::INDICATORE_Y[i] + po::INDICATORE_R[i] + 8, timoni[i]);
        const std::string pendoli[] = {trc("manovra", "SBANDAMENTO"), trc("manovra", "ASSETTO")};
        for (std::size_t i = 0; i < 2; ++i) piccola_c(po::PENDOLO[i].x, po::PENDOLO[i].y + 45, pendoli[i]);
        const std::string lati[2][2] = {{trc("boksit", "SX"), trc("boksit", "DR")}, {trc("albero", "GIÙ"), trc("albero", "SU")}};
        for (std::size_t i = 0; i < 2; ++i) piccola(po::PENDOLO[i].x - 37, po::PENDOLO[i].y - 2, lati[i][0]), piccola(po::PENDOLO[i].x + 38 - largo(c_.i5, lati[i][1]), po::PENDOLO[i].y - 2, lati[i][1]);
        centrata(po::MOBILE.x + po::MOBILE.w / 2, po::MOBILE.y + po::MOBILE.h - 14, trc("manovra", "RIPETITORE DI MANOVRA"), 190, {196, 190, 168});
        // ПОКС
        targhetta(po::TARGA_POKS, "POKS");
        const std::string imb = trc("boksit", "FALLE T");
        piccola(po::CIFRE_IMBARCATA.x - 7 - largo(c_.i5, imb), po::CIFRE_IMBARCATA.y + 8, imb);
        piccola(po::SCALA_ASSETTO.x - 2, po::SCALA_ASSETTO.y - 10, trc("manovra", "ASSETTO T"));
        piccola_c(po::MANOMETRO_X, po::MANOMETRO_Y - 31, trc("boksit", "ARIA BAR"));
        piccola_c(po::SOFFIO.x + po::SOFFIO.w / 2, po::SOFFIO.y + po::SOFFIO.h + 5, trc("boksit", "SOFFIA"));
        for (int i = 0; i < po::APERTURE; ++i) {
            const Rettangolo r = po::apertura(i);
            piccola(r.x + 14, r.y + 4, larga::entro(c_.i5, s.aperture[static_cast<std::size_t>(i)].nome, 47));
        }
    }
    std::memcpy(t.riga(0), base_->dati(), static_cast<std::size_t>(po::LARGO) * po::ALTO);
}

void ManovraLarga::architrave_alfa(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    static constexpr const char* COMANDI[po::SPIE] = {"boksit_tappa", "quota_periscopica", "manovra_pagina_3"};
    for (int i = 0; i < po::SPIE; ++i) {
        if (s.spie[static_cast<std::size_t>(i)] && !(i == 2 && std::fmod(s.tempo_s, 1.0) > 0.7)) k.posa(t, "spia" + std::to_string(i));
        area(po::spia(i), COMANDI[i]);
    }
    const long sec = static_cast<long>(std::floor(s.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % 24, sec / 60 % 60, sec % 60);
    const std::string valori[] = {fmt("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)),
                                  fmt("%03.0f", std::clamp(s.quota_m, 0.0, 999.0)), s.mare < 0 ? "-" : std::to_string(s.mare),
                                  s.sotto_chiglia_m < 0.0 ? "---" : fmt("%.0f", std::min(s.sotto_chiglia_m, 9999.0)), ora, fmt("%.0f", std::min(s.compressione, 99.0))};
    for (int i = 0; i < po::MOSTRE; ++i) larga::lampade_a_cifre(t, c_, po::cifre(i), po::CIFRA_L, valori[i], gas);
}

// ------------------------------------------------------------------------------------------------- a sinistra
void ManovraLarga::macchina_alfa(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    constexpr double CX = po::VELOCITA_X, CY = po::VELOCITA_Y, R = po::VELOCITA_R;
    // in rosso da dove l'elica cavita a questa quota
    if (s.cavitazione_kn < po::VELOCITA_MAX) fascia(t, k, CX, CY, R - 4.0, R - 1.0, po::angolo_velocita(std::max(0.0, s.cavitazione_kn)), po::angolo_velocita(po::VELOCITA_MAX), LACCA, 0.9);
    cuneo(t, k, CX, CY, po::angolo_velocita(std::clamp(s.nodi_ordinati, po::VELOCITA_MIN, po::VELOCITA_MAX)), R - 12.0, R - 0.5, 0.5, ARANCIO);
    ago(t, k, CX, CY, po::angolo_velocita(std::clamp(s.nodi, po::VELOCITA_MIN - 0.5, po::VELOCITA_MAX + 0.7)), -14.0, R - 12.0, NERO, 1.9, 5.0);
    // il telegrafo: il tasto della campana ordinata e' acceso, e lampeggia finche' i giri non ci arrivano
    const int c = std::clamp(s.campana, 0, po::CAMPANE - 1);
    const bool acceso = std::fabs(s.risposta - c) <= 0.25 || std::fmod(s.tempo_s, 0.7) < 0.42;
    if (acceso) k.posa(t, "campana" + std::to_string(c));
    for (int i = 0; i < po::CAMPANE; ++i) {
        const bool su = i == c && acceso;
        larga::cappuccio(t, k, c_, po::campana(i), std::to_string(i + 1), tr(PostoEnhanced::nome_campana(i)), "", su, false, false, su ? Rgb{12, 12, 10} : i <= po::STOP ? Rgb{244, 236, 224} : Rgb{18, 14, 18});
    }
    const int y = static_cast<int>(std::lround(po::y_risposta(std::clamp(s.risposta, -0.2, po::CAMPANE - 0.8))));
    for (int q = -5; q <= 5; ++q) for (int x = po::RISPOSTA.x + 1; x < po::RISPOSTA.x + 9 - std::abs(q); ++x) k.tingi(t, x, y + q, NERO, 1.0);
    for (int x = po::RISPOSTA.x + 1; x < po::RISPOSTA.x + po::RISPOSTA.w - 4; ++x) k.tingi(t, x, y, LACCA, 1.0);
    const std::string valori[] = {fmt("%.0f", s.nodi_ordinati), fmt("%.0f", std::fabs(s.giri) < 0.005 ? 0.0 : s.giri * 100.0), fmt("%.0f", std::min(std::floor(s.cavitazione_kn), 99.0))};
    for (std::size_t i = 0; i < 3; ++i) larga::lampade_a_cifre(t, c_, po::CIFRE_MACCHINA[i], po::CIFRA_L, valori[i], gas);
}

// ------------------------------------------------------------------------------------------------- i due canali
void ManovraLarga::canali_alfa(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    constexpr double CX = po::QUOTA_X, CY = po::QUADRANTI_Y, R = po::QUADRANTE_R;
    // la profondita': il fondo dell'ultimo eco in bruno, lo strato in azzurro, l'ordine in arancio
    if (s.collaudo_m < po::QUOTA_FONDO) fascia(t, k, CX, CY, R - 4.0, R - 1.0, po::angolo_quota(s.collaudo_m), po::angolo_quota(po::QUOTA_FONDO), LACCA, 0.9);
    if (s.fondo_m > 0.0 && s.fondo_m < po::QUOTA_FONDO) fascia(t, k, CX, CY, R - 8.0, R - 1.0, po::angolo_quota(s.fondo_m), po::angolo_quota(po::QUOTA_FONDO), FONDO, 0.75);
    if (s.strato_m > 0.0 && s.strato_m < po::QUOTA_FONDO) fascia(t, k, CX, CY, R - 14.0, R - 1.0, po::angolo_quota(s.strato_m) - 1.0, po::angolo_quota(s.strato_m) + 1.0, ACQUA, 0.95);
    if (s.quota_ordinata) cuneo(t, k, CX, CY, po::angolo_quota(std::clamp(*s.quota_ordinata, 0.0, po::QUOTA_FONDO)), R - 13.0, R - 0.5, 0.5, ARANCIO);
    ago(t, k, CX, CY, po::angolo_quota(std::clamp(s.quota_m, -2.0, po::QUOTA_FONDO + 6.0)), -16.0, R - 13.0, NERO, 2.0, 6.0);
    const int yr = po::RATEO.y + po::RATEO.h / 2 + static_cast<int>(std::lround(std::clamp(s.rateo_quota_m_min, -po::RATEO_M_MIN, po::RATEO_M_MIN) / po::RATEO_M_MIN * (po::RATEO.h / 2.0 - 7.0)));
    for (int q = -4; q <= 4; ++q) for (int x = po::RATEO.x + 1; x < po::RATEO.x + 9 - std::abs(q); ++x) k.tingi(t, x, yr + q, NERO, 1.0);
    for (int x = po::RATEO.x + 1; x < po::RATEO.x + po::RATEO.w - 1; ++x) k.tingi(t, x, yr, LACCA, 1.0);
    // i rulli degli ordini: senza ordine i trattini
    const auto giro = [](double u) { const int g = static_cast<int>(std::floor(u)) % po::GIRI_MANOPOLA; return std::to_string(g < 0 ? g + po::GIRI_MANOPOLA : g); };
    const double prua = s.rotta_ordinata.value_or(s.prua), quota = s.quota_ordinata.value_or(s.quota_m);
    const std::string giri[] = {giro(prua / 5.0), giro(quota / 5.0), giro(s.angolo_max / 5.0)};
    const std::string valori[] = {s.rotta_ordinata ? fmt("%03.0f", std::fmod(std::round(normalizza_360(prua)), 360.0)) : "---", s.quota_ordinata ? fmt("%03.0f", std::clamp(quota, 0.0, 999.0)) : "---", fmt("%02.0f", s.angolo_max)};
    for (int i = 0; i < po::ORDINI; ++i) {
        k.posa(t, "manopola" + std::to_string(i) + "_" + giri[i]);
        for (int c = 0; c < po::CONTATORE[static_cast<std::size_t>(i)].rulli; ++c) {
            const Rettangolo r = po::rullo(i, c);
            const std::string v(1, valori[i][static_cast<std::size_t>(c)]);
            k.incidi(t, c_.f79, r.x + (r.w - largo(c_.f79, v)) / 2, r.y + 7, v, {236, 230, 208}, 1.0);
        }
    }
    const double virata = std::round(s.virata_gradi_s * 60.0);
    larga::lampade_a_cifre(t, c_, po::CIFRE_VIRATA, po::CIFRA_L, virata == 0.0 ? "0" : fmt("%+.0f", std::clamp(virata, -999.0, 999.0)), gas);
    // i modi, uno acceso per canale; le tappe: quelle fatte ferme, quella in corso lampeggia
    const std::string modi[po::MODI] = {trc("boksit", "MANUALE"), trc("boksit", "AUTOMAT."), trc("boksit", "PROGRAMMA")};
    for (int a = 0; a < 2; ++a)
        for (int m = 0; m < po::MODI; ++m) {
            const bool su = s.modo[static_cast<std::size_t>(a)] == m;
            if (su) k.posa(t, "modo" + std::to_string(a) + "_" + std::to_string(m));
            larga::cappuccio(t, k, c_, po::modo(a, m), "", modi[m], "", su, false);
        }
    for (int i = 0; i < std::min(po::TAPPE, s.tappe); ++i)
        if (i < s.tappa - 1 || (i == s.tappa - 1 && std::fmod(s.tempo_s, 1.0) < 0.6)) k.posa(t, "tappa" + std::to_string(i));
}

// La rosa bianca che gira sotto la linea di fede; in mezzo l'Alfa dall'alto
void ManovraLarga::rosa_alfa(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    constexpr double CX = po::ROTTA_X, CY = po::QUADRANTI_Y, R = po::QUADRANTE_R;
    for (int g = 0; g < 360; g += 5) {
        const double a = radianti(g - s.prua), l = g % 30 == 0 ? 11.0 : g % 10 == 0 ? 8.0 : 4.5;
        for (double q = R - 2.0 - l; q <= R - 2.0; q += 0.5)
            k.tingi(t, static_cast<int>(std::floor(CX + std::sin(a) * q)), static_cast<int>(std::floor(CY - std::cos(a) * q)), NERO, g % 10 == 0 ? 0.95 : 0.55);
        if (g % 30) continue;
        const std::string n = g == 0 ? trc("bussola", "N") : g == 90 ? trc("bussola", "E") : g == 180 ? trc("bussola", "S") : g == 270 ? trc("bussola", "O") : std::to_string(g);
        const double giu = R - 13.0 - (g % 90 ? 5.0 + std::fabs(std::sin(a)) * 5.0 : 6.0);
        k.incidi(t, c_.i7, static_cast<int>(std::lround(CX + std::sin(a) * giu - largo(c_.i7, n) / 2.0 + 0.5)), static_cast<int>(std::lround(CY - std::cos(a) * giu - 3.5)), n, g % 90 ? NERO : LACCA, 1.0);
    }
    if (s.rotta_ordinata) cuneo(t, k, CX, CY, *s.rotta_ordinata - s.prua, R - 13.0, R - 0.5, 0.5, ARANCIO);
    if (const double fra = std::clamp(s.virata_gradi_s * 30.0, -150.0, 150.0); std::fabs(fra) > 1.0) {   // dove sara' la prua fra trenta secondi
        fascia(t, k, CX, CY, R - 38.0, R - 36.0, std::min(fra, 0.0), std::max(fra, 0.0), ACQUA, 0.9);
        cuneo(t, k, CX + std::sin(radianti(fra)) * (R - 37.0), CY - std::cos(radianti(fra)) * (R - 37.0), fra + (fra > 0.0 ? -90.0 : 90.0), -4.0, 4.0, 0.55, ACQUA);
    }
    // l'Alfa: la goccia, la vela lunga e bassa, i piani di poppa, il timone col comando
    constexpr Rgb SCAFO{96, 104, 102}, PONTE{140, 148, 142};
    for (int y = -23; y <= 22; ++y) {
        const double u = (y + 23.5) / 46.0, m = 4.6 * (u < 0.2 ? std::sqrt(std::max(0.0, 1.0 - std::pow(1.0 - u / 0.2, 2.0))) : u < 0.5 ? 1.0 : std::max(0.10, 1.0 - std::pow((u - 0.5) / 0.5, 1.6)));
        for (int x = -6; x <= 5; ++x)
            if (const double w = std::clamp(m + 0.5 - std::fabs(x + 0.5), 0.0, 1.0); w > 0.15) k.tingi(t, po::ROTTA_X + x, po::QUADRANTI_Y + y, x < 0 ? PONTE : SCAFO, w);
    }
    for (int y = -9; y <= 6; ++y) {
        const double m = 2.0 * std::sqrt(std::max(0.0, 1.0 - std::pow((y + 1.5) / 8.5, 2.0)));
        for (int x = -2; x <= 1; ++x) if (std::fabs(x + 0.5) < m) k.tingi(t, po::ROTTA_X + x, po::QUADRANTI_Y + y, NERO, 0.9);
    }
    for (int x = -8; x <= 7; ++x) k.tingi(t, po::ROTTA_X + x, po::QUADRANTI_Y + 17, SCAFO, 1.0), k.tingi(t, po::ROTTA_X + x, po::QUADRANTI_Y + 18, SCAFO, 0.7);
    const double a = radianti(-s.barra);
    for (double q = 0.0; q <= 7.0; q += 0.5) k.tingi(t, static_cast<int>(std::floor(CX - std::sin(a) * q)), static_cast<int>(std::floor(CY + 20.0 + std::cos(a) * q)), LACCA, 1.0);
}

// ------------------------------------------------------------------------------------------------- la leva, i timoni, i pendoli
void ManovraLarga::leva_alfa(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const auto passo = [](double v, double fondo, int quanti) { return std::to_string(std::clamp(static_cast<int>(std::lround(v / fondo * (quanti / 2))) + quanti / 2, 0, quanti - 1)); };
    k.posa(t, "leva_" + passo(s.volante, po::LEVA_BARRA, po::LEVE_X) + "_" + passo(-s.spinta, po::LEVA_PIANI, po::LEVE_Y));   // avanti (in su) la prua scende
    const auto scritta = [&](int cx, int y, const std::string& n) { k.incidi(t, c_.i5, cx - largo(c_.i5, n) / 2, y, n, {214, 208, 186}, 0.95); };
    scritta(po::LEVA_X - 52, po::LEVA_Y - 60, trc("boksit", "SCENDI"));
    scritta(po::LEVA_X + 54, po::LEVA_Y + 53, trc("boksit", "SALI"));
    const double valori[3] = {s.piani_vela, s.barra, s.piani_poppa};
    cuneo(t, k, po::INDICATORE_X[1], po::INDICATORE_Y[1], sincro(1, s.barra_ordinata), po::INDICATORE_R[1] - 8.0, po::INDICATORE_R[1] - 0.5, 0.5, ARANCIO);
    for (int i = 0; i < 3; ++i) {
        const auto q = static_cast<std::size_t>(i);
        ago(t, k, po::INDICATORE_X[q], po::INDICATORE_Y[q], sincro(i, valori[i]), -7.0, po::INDICATORE_R[q] - 7.0, NERO, 1.4, 3.0);
    }
    const double inclinazioni[2] = {s.sbandamento, s.assetto};   // + a dritta; + prua in su
    for (std::size_t i = 0; i < 2; ++i) {   // il pendolo: l'asta sottile e il peso rosso
        const double g = 180.0 - std::clamp(inclinazioni[i], -po::PENDOLO_GRADI, po::PENDOLO_GRADI) * po::PENDOLO_APRE / po::PENDOLO_GRADI, cx = po::PENDOLO[i].x, cy = po::PENDOLO[i].y;
        ago(t, k, cx, cy, g, -3.0, po::PENDOLO_R - 3.0, LACCA, 1.2, 2.5);
        const double px = cx + std::sin(radianti(g)) * 20.0, py = cy - std::cos(radianti(g)) * 20.0;
        for (int y = -4; y <= 4; ++y) for (int x = -4; x <= 4; ++x)
            if (const double d = std::hypot(x + 0.5, y + 0.5); d < 4.0) k.tingi(t, static_cast<int>(std::floor(px)) + x, static_cast<int>(std::floor(py)) + y, x + y < -3 ? AVORIO : LACCA, std::clamp(4.2 - d, 0.0, 1.0));
    }
}

// ------------------------------------------------------------------------------------------------- ПОКС
void ManovraLarga::poks_alfa(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (s.soffio) k.posa(t, "soffio");
    else if (s.coperchio) k.posa(t, "coperchio");
    ago(t, k, po::MANOMETRO_X, po::MANOMETRO_Y, -135.0 + std::clamp(s.aria, 0.0, 1.05) * po::ARIA_BAR / po::MANOMETRO_BAR * 270.0, -5.0, po::MANOMETRO_R - 5.0, LACCA, 1.1, 2.5);
    larga::lampade_a_cifre(t, c_, po::CIFRE_IMBARCATA, po::CIFRA_L, fmt(s.imbarcata_t < 99.95 ? "%.1f" : "%.0f", std::min(s.imbarcata_t, 9999.0)), gas);
    larga::lampade_a_cifre(t, c_, po::CIFRE_ASSETTO, po::CIFRA_L, fmt("%.1f", std::fabs(s.assetto_t) < 0.05 ? 0.0 : s.assetto_t), gas);
    const Rettangolo& a = po::SCALA_ASSETTO;
    const auto x_t = [&](double v) { return static_cast<int>(std::floor(a.x + a.w / 2.0 + std::clamp(v, -po::FONDO_ASSETTO_T, po::FONDO_ASSETTO_T) * (a.w / 2.0 - 7.0) / po::FONDO_ASSETTO_T)); };
    const double manca = s.assetto_ordinato_t - s.assetto_t;
    if (std::fabs(manca) > 0.02) for (int q = 0; q < 5; ++q) for (int x = x_t(s.assetto_ordinato_t) - 4 + q; x <= x_t(s.assetto_ordinato_t) + 4 - q; ++x) k.tingi(t, x, a.y + 1 + q, ARANCIO, 1.0);
    for (int y = a.y; y < a.y + 13; ++y) k.tingi(t, x_t(s.assetto_t), y, LACCA, 1.0), k.tingi(t, x_t(s.assetto_t) + 1, y, LACCA, 0.5);
    // il sinottico: l'acqua dietro i vetri, il fuoco, le casse squarciate
    const auto acqua = [&](const Rettangolo& r, double u, double fase, bool bolle) {
        const double livello = std::clamp(u, 0.0, 1.0) * r.h;
        if (livello < 0.3) return;
        for (int x = r.x; x < r.x + r.w; ++x) {
            const double onda = livello > r.h - 1.0 ? 0.0 : 0.6 * std::sin((x + fase) * 0.45 + s.tempo_s * 2.2);
            const int cima = std::clamp(static_cast<int>(std::lround(r.y + r.h - livello + onda)), r.y, r.y + r.h - 1);
            for (int y = cima; y < r.y + r.h; ++y) k.tingi(t, x, y, y == cima ? CRESTA : ACQUA, 0.92);
        }
        for (int q = 0; bolle && q < r.w; ++q)
            if (const double y = std::fmod(q * 7.3 + s.tempo_s * (14.0 + q % 5 * 3.0), static_cast<double>(r.h)); y < livello) k.tingi(t, r.x + (q * 5 + 1) % r.w, r.y + r.h - 1 - static_cast<int>(y), CRESTA, 0.95);
    };
    for (std::size_t i = 0; i < 2; ++i) {
        const Rettangolo& r = po::FINESTRA_ZAVORRA[i];
        acqua(r, s.zavorra[i], 31.0 * static_cast<double>(i), s.soffio && s.zavorra[i] > 0.03);
        if (s.squarciata[i])
            for (int q = 0; q < r.h; ++q) {
                const int x = r.x + q * (r.w - 1) / (r.h - 1);
                k.tingi(t, x, r.y + q, LACCA, 1.0), k.tingi(t, 2 * r.x + r.w - 1 - x, r.y + q, LACCA, 1.0);
            }
    }
    for (int i = 0; i < po::LOCALI; ++i) {
        const Rettangolo r = po::locale(i);
        const double su = s.allagamento[static_cast<std::size_t>(i)], fuoco = s.fuoco[static_cast<std::size_t>(i)];
        if (fuoco > 0.02)
            for (int x = r.x; x < r.x + r.w; ++x) {
                const double h = r.h * std::min(1.0, 0.35 + fuoco) * (0.55 + 0.45 * std::sin(x * 1.7 + s.tempo_s * 9.0) * std::sin(x * 0.63 - s.tempo_s * 5.3));
                for (int y = 0; y < static_cast<int>(h); ++y) k.tingi(t, x, r.y + r.h - 1 - y, y > h * 0.6 ? Rgb{230, 60, 24} : Rgb{255, 176, 60}, 0.85);
            }
        acqua(r, su, 17.0 * i, false);
        const std::string v = su > 0.0 ? fmt("%.0f%%", std::max(1.0, su * 100.0)) : std::to_string(i + 1);
        k.incidi(t, c_.i5, r.x + (r.w - largo(c_.i5, v)) / 2, r.y + 5, v, su > 0.0 || fuoco > 0.02 ? Rgb{255, 250, 236} : Rgb{120, 128, 122}, 1.0);
    }
    if (std::fabs(manca) > 0.02 || s.pompe) {   // l'acqua d'assetto che corre nel tubo verde: dal mare alle casse, o fuori
        const double verso = std::fabs(manca) > 0.02 && manca > 0.0 ? 1.0 : -1.0;
        for (int x = po::SCAFO_X + 13; x < po::SCAFO_X + 219; ++x)
            if (std::fmod(x + (x < po::SCAFO_X + 116 ? verso : -verso) * s.tempo_s * 14.0 + 14000.0, 12.0) < 5.0) k.tingi(t, x, 316, CRESTA, 1.0), k.tingi(t, x, 317, CRESTA, 0.7);
    }
    for (int i = 0; i < po::APERTURE; ++i)
        if (s.aperture[static_cast<std::size_t>(i)].aperta) k.posa(t, "aperta" + std::to_string(i));
    for (int i = 0; i < po::AVVISI; ++i) {   // le finestrelle rosse: il nome si legge anche da spente
        const auto& x = s.avvisi[static_cast<std::size_t>(i)];
        const Rettangolo r = po::avviso(i);
        const bool su = x.acceso && !(i < 2 && std::fmod(s.tempo_s, 0.8) > 0.5);
        if (su) k.posa(t, "avviso" + std::to_string(i));
        k.incidi(t, c_.i5, r.x + (r.w - largo(c_.i5, x.nome)) / 2, r.y + 4, x.nome, su ? Rgb{30, 6, 4} : Rgb{196, 150, 136}, 1.0);
    }
}

}  // namespace m688
