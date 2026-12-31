#include "manovra_larga.hpp"

#include "manovra_alfa_posti.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

using namespace posti_manovra;
using larga::largo;

namespace {

using Rgb = ConsolleLarga::Rgb;
constexpr larga::Rampa fosf{I_FOSFORO, N_FOSFORO}, rosso{I_ROSSO, N_ROSSO};
constexpr Rgb AVORIO{236, 236, 222}, ARANCIO{255, 128, 40}, ROSSO{224, 40, 30}, NERO{12, 12, 16}, CIANO{96, 214, 226}, ACQUA{38, 104, 188}, CRESTA{132, 196, 236},
    FONDO{168, 122, 68};

double sincro(int quale, double g) {   // l'ago di un indicatore d'angolo: il timone ha lo zero in alto, i piani a destra
    const auto k = static_cast<std::size_t>(quale);
    return std::clamp(g, -1.08 * INDICATORE_GRADI[k], 1.08 * INDICATORE_GRADI[k]) * 120.0 / INDICATORE_GRADI[k] + (quale == 1 ? 0.0 : 90.0);
}

// Un arco dipinto lungo la scala, a pennellate piene
template <typename F>
void arco(double cx, double cy, double r0, double r1, double da, double a, F&& punto) {
    const int m = static_cast<int>(r1) + 1;
    for (int y = static_cast<int>(cy) - m; y <= static_cast<int>(cy) + m; ++y)
        for (int x = static_cast<int>(cx) - m; x <= static_cast<int>(cx) + m; ++x) {
            const double dx = x + 0.5 - cx, dy = y + 0.5 - cy, d = std::hypot(dx, dy);
            if (d < r0 || d > r1) continue;
            double g = gradi(std::atan2(dx, -dy));
            while (g < da) g += 360.0;
            if (g <= a) punto(x, y);
        }
}

}  // namespace

ManovraLarga::ManovraLarga(const std::string& dati, BattelloTema battello) : c_(larga::Caratteri::carica(dati)), alfa_(battello == BattelloTema::alfa) {
    const std::string nome = dati + "/consolle/manovra_";   // il posto centrale dell'Alfa tiene la luce bianca anche di notte
    giorno_ = std::make_shared<ConsolleLarga>(ConsolleLarga::carica(nome + (alfa_ ? "alfa.con" : "688_giorno.con")));
    notte_ = alfa_ ? giorno_ : std::make_shared<ConsolleLarga>(ConsolleLarga::carica(nome + "688_notte.con"));
    if (alfa_) stampino_ = Font::carica(dati + "/font/stampino_urss_7.fnt");
    for (const auto& k : {giorno_, notte_})
        if (k->larghezza() != LARGO || k->altezza() != ALTO) throw std::runtime_error("consolle della manovra: misure inattese");
}

void ManovraLarga::area(Rettangolo r, std::string comando) const {
    if (aree_ && !comando.empty()) aree_->push_back({r.x, r.y, r.w, r.h, std::move(comando)});
}

void ManovraLarga::premi(int tasto) const {
    if (tasto < 0 || tasto >= TASTI) return;
    premuto_ = tasto;
    premuto_ancora_ = 7;
}

ManovraLarga::Tocco ManovraLarga::tocco(int x, int y, bool alfa) {
    if (alfa) return tocco_alfa(x, y);
    const auto dentro = [&](const Rettangolo& r) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; };
    const auto da = [&](int cx, int cy) { return std::hypot(x + 0.5 - cx, y + 0.5 - cy); };
    const auto angolo = [&](int cx, int cy) { return gradi(std::atan2(x + 0.5 - cx, cy - y - 0.5)); };   // dall'alto, orario
    if (dentro(SCHERMO)) return {Zona::schermo, 0, 0, 0.0};
    if (da(ROTTA_X, QUADRANTI_Y) <= QUADRANTE_R + 2 && da(ROTTA_X, QUADRANTI_Y) > 6.0) return {Zona::rotta, 0, 0, angolo(ROTTA_X, QUADRANTI_Y)};
    if (da(VELOCITA_X, QUADRANTI_Y) <= QUADRANTE_R + 2 && da(VELOCITA_X, QUADRANTI_Y) > 8.0) {
        const double v = VELOCITA_MIN + (angolo(VELOCITA_X, QUADRANTI_Y) + VELOCITA_GIRO / 2.0) / VELOCITA_GIRO * (VELOCITA_MAX - VELOCITA_MIN);
        return {Zona::velocita, 0, 0, std::clamp(v, VELOCITA_MIN, VELOCITA_MAX)};
    }
    if (da(QUOTA_X, QUADRANTI_Y) <= QUADRANTE_R + 2 && da(QUOTA_X, QUADRANTI_Y) > 8.0)
        return {Zona::quota, 0, 0, std::clamp((angolo(QUOTA_X, QUADRANTI_Y) + QUOTA_GIRO / 2.0) / QUOTA_GIRO * QUOTA_FONDO, 0.0, QUOTA_FONDO)};
    if (da(INDICATORE_X[1], INDICATORI_Y) <= INDICATORE_R[1] + 2)
        return {Zona::timone, 0, 0, std::clamp(angolo(INDICATORE_X[1], INDICATORI_Y) / 120.0 * INDICATORE_GRADI[1], -1.0 * INDICATORE_GRADI[1], 1.0 * INDICATORE_GRADI[1])};
    if (da(TELEGRAFO_X, TELEGRAFO_Y) <= TELEGRAFO_R + 4) {   // il settore toccato; fra MASSIMA e INDIETRO TUTTA non c'e' niente
        double g = angolo(TELEGRAFO_X, TELEGRAFO_Y);
        if (g < angolo_campana(-0.5)) g += 360.0;
        const int c = static_cast<int>(std::floor(g / 32.0 + STOP + 0.5));
        if (c >= 0 && c < CAMPANE && da(TELEGRAFO_X, TELEGRAFO_Y) > 5.0) return {Zona::telegrafo, 0, 0, static_cast<double>(c)};
        return {};
    }
    for (int k = 0; k < 2; ++k) {
        if (dentro(LEVA[static_cast<std::size_t>(k)])) return {Zona::leva, k, 0, 0.0};
        const int cx = CLOCHE_X[static_cast<std::size_t>(k)];
        if (da(cx, CLOCHE_Y) <= CLOCHE_R + 12 || dentro({cx - 32, CLOCHE_Y, 64, 100})) return {Zona::cloche, k, 0, 0.0};
    }
    for (int k = 0; k < ORDINI; ++k)
        if (const Rettangolo d = display_ordine(k); dentro({d.x - 2, d.y - 8, 86, 34})) return {Zona::manopola, k, x < MANOPOLA_X ? -1 : 1, 0.0};
    if (dentro({SCALA_ASSETTO.x - 3, SCALA_ASSETTO.y - 2, SCALA_ASSETTO.w + 6, SCALA_ASSETTO.h + 4}))
        return {Zona::assetto, 0, 0, std::clamp((x + 0.5 - SCALA_ASSETTO.x - SCALA_ASSETTO.w / 2.0) / (SCALA_ASSETTO.w / 2.0 - 10.0) * FONDO_ASSETTO_T, -FONDO_ASSETTO_T, FONDO_ASSETTO_T)};
    return {};
}

// ------------------------------------------------------------------------------------------------- i 256 colori
void ManovraLarga::palette(Palette& p, bool notte) const {
    static constexpr int EGA[16][3] = {{0, 0, 0},    {0, 0, 170},   {0, 170, 0},   {0, 170, 170},  {170, 0, 0},   {170, 0, 170},  {170, 85, 0},   {170, 170, 170},
                                       {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85}, {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    for (int i = 0; i < 16; ++i) p.imposta(i, static_cast<std::uint8_t>(EGA[i][0]), static_cast<std::uint8_t>(EGA[i][1]), static_cast<std::uint8_t>(EGA[i][2]));
    larga::rampa_colori(p, I_FOSFORO, N_FOSFORO, {{5, 16, 20}, {10, 62, 68}, {26, 146, 142}, {92, 226, 204}, {226, 255, 244}});
    if (alfa_) larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{40, 14, 6}, {140, 46, 10}, {255, 130, 36}, {255, 222, 170}});   // il gas delle lampade a cifre
    else larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{26, 4, 6}, {92, 12, 14}, {238, 44, 34}, {255, 178, 150}});
    consolle(notte).applica(p);
}

// ------------------------------------------------------------------------------------------------- lo sfondo, con le scritte ferme
void ManovraLarga::base(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    std::string chiave = std::string(inglese() ? "en" : "it") + (s.notte ? "n" : "g");
    for (const auto& x : s.aperture) chiave += x.nome + "|";
    for (const auto& x : s.avvisi) chiave += x.nome + "|";
    if (!base_ || base_chiave_ != chiave) {
        base_chiave_ = chiave;
        base_.emplace(LARGO, ALTO);
        k.posa(*base_, "sfondo");
        const Rgb scuro = s.notte ? Rgb{20, 8, 8} : Rgb{28, 32, 38}, chiaro = s.notte ? Rgb{232, 150, 130} : Rgb{226, 228, 220}, spento = s.notte ? Rgb{186, 96, 82} : Rgb{160, 166, 160};
        const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        const auto centrata = [&](const Font& f, int x, int y, const std::string& z, Rgb ink, double forza) { k.incidi(*base_, f, x - largo(f, z) / 2, y, z, ink, forza); };
        const auto in = [&](const Rettangolo& r, const std::string& z, Rgb ink, double forza, int bordo = 6) {   // in mezzo a un rettangolo
            const Font& f = sceglie(z, r.w - bordo);
            centrata(f, r.x + r.w / 2, r.y + (r.h - f.righe()) / 2, z, ink, forza);
        };
        // l'architrave
        in(TARGA_SISTEMA, trc("manovra", "GOVERNO"), chiaro, 0.95, 20);   // fra i due ribattini
        const std::string spie[SPIE] = {trc("manovra", "PILOTA"), trc("manovra", "PERISC."), trc("manovra", "CAVITA")};
        for (int i = 0; i < SPIE; ++i) in(spia(i), spie[i], spento, 1.0);
        const std::string nomi[MOSTRE] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), tr("MARE"), trc("manovra", "SOTTO LA CHIGLIA M"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (std::size_t i = 0; i < DISPLAY.size(); ++i) {
            const int prima = i == 0 ? spia(SPIE - 1).x + spia(SPIE - 1).w : DISPLAY[i - 1].x + DISPLAY[i - 1].w;
            const Font& f = sceglie(nomi[i], DISPLAY[i].x - 5 - prima - 3);
            k.incidi(*base_, f, DISPLAY[i].x - 5 - largo(f, nomi[i]), 7 + (19 - f.righe()) / 2, nomi[i], scuro, 0.95);
        }
        // il quadro delle casse
        in(TARGA_SOFFIO, trc("manovra", "SOFFIAGGIO D'EMERGENZA"), chiaro, 0.95, 16);
        const int sx = LEVA[0].x + LEVA[0].w, dx = LEVA[1].x;
        k.incidi(*base_, c_.i5, sx + 4, 68, trc("manovra", "PRUA"), scuro, 0.95);
        const std::string poppa = trc("manovra", "POPPA");
        k.incidi(*base_, c_.i5, dx - 4 - largo(c_.i5, poppa), 68, poppa, scuro, 0.95);
        k.incidi(*base_, c_.i5, sx + 4, 112, trc("manovra", "ARIA"), scuro, 0.95);
        k.incidi(*base_, c_.i5, dx - 4 - largo(c_.i5, "BAR"), 112, "BAR", scuro, 0.95);
        const std::string locali[3] = {trc("manovra", "PRODIERO"), trc("manovra", "REATT."), trc("manovra", "MACCHINE")};
        for (std::size_t i = 0; i < 3; ++i) centrata(c_.i5, FINESTRA_SENTINA[i].x + FINESTRA_SENTINA[i].w / 2, SCAFO_Y + SCAFO_MEZZO + 4, locali[i], scuro, 0.95);
        const int ya = DISPLAY_ASSETTO.y - 9;
        k.incidi(*base_, c_.i5, DISPLAY_ASSETTO.x - 1, ya, trc("manovra", "ASSETTO T"), scuro, 0.95);
        const std::string imb = trc("manovra", "IMBARCATA T"), pes = trc("manovra", "PESANTE");
        k.incidi(*base_, c_.i5, DISPLAY_IMBARCATA.x + DISPLAY_IMBARCATA.w - largo(c_.i5, imb) + 1, ya, imb, scuro, 0.95);
        k.incidi(*base_, c_.i5, SCALA_ASSETTO.x + 12, ya, trc("manovra", "LEGGERO"), scuro, 0.8);
        k.incidi(*base_, c_.i5, SCALA_ASSETTO.x + SCALA_ASSETTO.w - 14 - largo(c_.i5, pes), ya, pes, scuro, 0.8);
        k.incidi(*base_, c_.i7, 18, 255, trc("manovra", "APERTURE DELLO SCAFO"), scuro, 0.95);
        centrata(c_.i7, LUCE_SCAFO.x + LUCE_SCAFO.w / 2, LUCE_SCAFO.y + 1, trc("manovra", "SCAFO CHIUSO"), {8, 26, 16}, 0.95);
        for (int i = 0; i < APERTURE; ++i) {
            const Rettangolo r = apertura(i);
            k.incidi(*base_, c_.i5, r.x + r.w + 4, r.y + 4, larga::entro(c_.i5, s.aperture[static_cast<std::size_t>(i)].nome, 64), scuro, 0.95);
        }
        for (int i = 0; i < AVVISI; ++i) in(avviso(i), s.avvisi[static_cast<std::size_t>(i)].nome, spento, 1.0);
        // i quadranti: il nome sotto il centro
        const int yn = QUADRANTI_Y + 28;
        centrata(c_.i5, VELOCITA_X, yn, tr("NODI"), spento, 1.0);
        centrata(c_.i5, QUOTA_X, yn, trc("manovra", "METRI"), spento, 1.0);
        centrata(c_.i5, QUOTA_X, QUADRANTI_Y - 16, trc("manovra", "PIEDI"), {196, 156, 86}, 0.9);
        const std::string indicatori_[3] = {trc("manovra", "PIANI DELLA VELA"), trc("manovra", "TIMONE"), trc("manovra", "PIANI DI POPPA")};
        for (std::size_t i = 0; i < 3; ++i) centrata(c_.i5, INDICATORE_X[i], INDICATORI_Y + 49 + (i == 1 ? 2 : 0), indicatori_[i], chiaro, 0.9);
        const int yf = 303;
        k.incidi(*base_, c_.i5, 302, yf, trc("manovra", "ASSETTO"), chiaro, 0.9);
        centrata(c_.i5, RATEO.x + RATEO.w / 2 - 6, yf, "M/MIN", chiaro, 0.9);
        const std::string sale = trc("manovra", "SALE"), scende = trc("manovra", "SCENDE");
        k.incidi(*base_, c_.i5, RATEO.x - 7 - largo(c_.i5, sale), RATEO.y + 14, sale, chiaro, 0.7);
        k.incidi(*base_, c_.i5, RATEO.x - 7 - largo(c_.i5, scende), RATEO.y + RATEO.h - 19, scende, chiaro, 0.7);
        // le cloche e il piedistallo
        centrata(c_.i5, LIVELLA.x + LIVELLA.w / 2, LIVELLA.y + LIVELLA.h + 6, trc("manovra", "SBANDAMENTO"), scuro, 0.95);
        // lo schermo e il telegrafo
        centrata(c_.i7, MOBILE.x + MOBILE.w / 2, MOBILE.y + MOBILE.h - 14, trc("manovra", "RIPETITORE DI MANOVRA"), s.notte ? Rgb{196, 104, 88} : Rgb{172, 180, 184}, 0.85);
        in(TARGA_TELEGRAFO, trc("manovra", "TELEGRAFO"), chiaro, 0.95, 16);
        const std::string macchina[3] = {trc("manovra", "NODI ORDINATI"), trc("manovra", "GIRI %"), trc("manovra", "CAVITA DA NODI")};
        for (std::size_t i = 0; i < 3; ++i) {
            const Rettangolo& r = DISPLAY_MACCHINA[i];
            k.incidi(*base_, c_.i5, r.x + r.w - largo(c_.i5, macchina[i]) + 1, r.y - 9, macchina[i], scuro, 0.95);
        }
    }
    std::memcpy(t.riga(0), base_->dati(), static_cast<std::size_t>(LARGO) * ALTO);
}

void ManovraLarga::architrave(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const std::string nomi[SPIE] = {trc("manovra", "PILOTA"), trc("manovra", "PERISC."), trc("manovra", "CAVITA")};
    static constexpr const char* COMANDI[SPIE] = {"pilota_automatico", "quota_periscopica", "manovra_pagina_3"};
    for (int i = 0; i < SPIE; ++i) {
        const Rettangolo r = spia(i);
        if (s.spie[static_cast<std::size_t>(i)] && !(i == 2 && std::fmod(s.tempo_s, 1.0) > 0.7)) {   // la cavitazione lampeggia
            k.posa(t, "spia" + std::to_string(i));
            const Font& f = largo(c_.i7, nomi[i]) <= r.w - 6 ? c_.i7 : c_.i5;
            k.incidi(t, f, r.x + r.w / 2 - largo(f, nomi[i]) / 2, r.y + (r.h - f.righe()) / 2, nomi[i], {8, 18, 14});
        }
        area(r, COMANDI[i]);
    }
    const long sec = static_cast<long>(std::floor(s.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % 24, sec / 60 % 60, sec % 60);
    const std::string valori[MOSTRE] = {larga::fmt("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), larga::fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)),
                                        larga::fmt("%03.0f", std::max(0.0, s.quota_m)), s.mare < 0 ? "-" : std::to_string(s.mare),
                                        s.sotto_chiglia_m < 0.0 ? "---" : larga::fmt("%.0f", std::min(s.sotto_chiglia_m, 9999.0)), ora, larga::fmt("%.0f", s.compressione)};
    for (std::size_t i = 0; i < DISPLAY.size(); ++i) larga::sette_segmenti(t, c_, DISPLAY[i], valori[i], rosso);
}

// L'ago di uno strumento: l'ombra sul quadrante, la lancetta, il mozzo
void ManovraLarga::ago(Tela& t, const ConsolleLarga& k, double cx, double cy, double g, double da, double a, Rgb col, double mezza, double mozzo) const {
    larga::lancetta(t, k, cx + 1.5, cy + 2.5, g, da, a, NERO, mezza);
    larga::lancetta(t, k, cx, cy, g, da, a, col, mezza);
    for (int y = static_cast<int>(cy - mozzo) - 1; y <= static_cast<int>(cy + mozzo) + 1; ++y)
        for (int x = static_cast<int>(cx - mozzo) - 1; x <= static_cast<int>(cx + mozzo) + 1; ++x) {
            const double dx = x + 0.5 - cx, dy = y + 0.5 - cy, w = std::clamp(mozzo + 0.5 - std::hypot(dx, dy), 0.0, 1.0);
            if (w > 0.1) k.tingi(t, x, y, dx + dy < -mozzo * 0.6 ? Rgb{150, 152, 156} : dx + dy > mozzo * 0.7 ? Rgb{22, 22, 26} : Rgb{70, 72, 78}, w);
        }
}

// ------------------------------------------------------------------------------------------------- a sinistra
void ManovraLarga::casse(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (s.soffio) k.posa(t, "soffio0"), k.posa(t, "soffio1");
    ago(t, k, MANOMETRO_X, MANOMETRO_Y, -135.0 + std::clamp(s.aria, 0.0, 1.05) * ARIA_BAR / MANOMETRO_BAR * 270.0, -7.0, MANOMETRO_R - 8.0, {150, 26, 20}, 1.2, 3.0);
    // l'acqua dietro i vetri: il livello con la sua cresta che si muove appena; col soffiaggio le bolle salgono
    const auto acqua = [&](const Rettangolo& r, double u, double fase, bool bolle) {
        const double livello = std::clamp(u, 0.0, 1.0) * r.h;
        if (livello < 0.3) return;
        for (int x = r.x; x < r.x + r.w; ++x) {
            const double onda = livello > r.h - 1.0 ? 0.0 : 0.6 * std::sin((x + fase) * 0.45 + s.tempo_s * 2.2);
            const int cima = std::clamp(static_cast<int>(std::lround(r.y + r.h - livello + onda)), r.y, r.y + r.h - 1);
            for (int y = cima; y < r.y + r.h; ++y) k.tingi(t, x, y, y == cima ? CRESTA : ACQUA, y == cima ? 0.9 : 0.9 - 0.02 * (y - cima));
        }
        if (!bolle) return;
        for (int q = 0; q < r.w / 2; ++q) {
            const double y = std::fmod(q * 7.3 + s.tempo_s * (14.0 + q % 5 * 3.0), static_cast<double>(r.h));
            if (y < livello) k.tingi(t, r.x + (q * 5 + 1) % r.w, r.y + r.h - 1 - static_cast<int>(y), CRESTA, 0.95);
        }
    };
    for (std::size_t i = 0; i < 2; ++i) {
        const Rettangolo& r = FINESTRA_ZAVORRA[i];
        acqua(r, s.zavorra[i], 31.0 * static_cast<double>(i), s.soffio && s.zavorra[i] > 0.03);
        if (s.sfoghi) k.posa(t, "sfogo" + std::to_string(i));
        if (s.squarciata[i])
            for (int q = 0; q < r.h; ++q) {
                const int x = r.x + q * (r.w - 1) / (r.h - 1);
                k.tingi(t, x, r.y + q, ROSSO, 1.0), k.tingi(t, 2 * r.x + r.w - 1 - x, r.y + q, ROSSO, 1.0);
            }
    }
    for (std::size_t i = 0; i < 3; ++i) {
        const Rettangolo& r = FINESTRA_SENTINA[i];
        if (s.fuoco[i] > 0.02)   // il fuoco: lingue che guizzano dal pagliolo
            for (int x = r.x; x < r.x + r.w; ++x) {
                const double h = r.h * std::min(1.0, 0.35 + s.fuoco[i]) * (0.55 + 0.45 * std::sin(x * 1.7 + s.tempo_s * 9.0) * std::sin(x * 0.63 - s.tempo_s * 5.3));
                for (int y = 0; y < static_cast<int>(h); ++y) k.tingi(t, x, r.y + r.h - 1 - y, y > h * 0.6 ? Rgb{230, 60, 24} : Rgb{255, 176, 60}, 0.85);
            }
        acqua(r, s.allagamento[i], 17.0 * static_cast<double>(i), false);
        if (s.allagamento[i] > 0.0 || s.fuoco[i] > 0.02) {
            const std::string v = s.allagamento[i] > 0.0 ? larga::fmt("%.0f%%", std::max(1.0, s.allagamento[i] * 100.0)) : std::string(trc("manovra", "FUOCO"));
            if (largo(c_.i5, v) <= r.w) k.incidi(t, c_.i5, r.x + (r.w - largo(c_.i5, v)) / 2, r.y + 2, v, AVORIO, 1.0);
        }
    }
    // la linea d'assetto: finche' l'acqua si muove, tratti di luce verso le casse o verso il mare
    const double manca = s.assetto_ordinato_t - s.assetto_t;
    if (std::fabs(manca) > 0.02 || s.pompe) {
        const double verso = s.pompe && std::fabs(manca) <= 0.02 ? -1.0 : manca > 0.0 ? 1.0 : -1.0;
        for (int x = 49; x < 214; ++x) {
            if (std::abs(x - 135) < 10) continue;
            const double fase = (x < 135 ? 1.0 : -1.0) * verso * -1.0 * s.tempo_s * 14.0;
            if (std::fmod(x + fase + 1400.0, 12.0) < 5.0) k.tingi(t, x, 205, CIANO, 1.0), k.tingi(t, x, 206, CIANO, 0.6);
        }
    }
    larga::sette_segmenti(t, c_, DISPLAY_ASSETTO, larga::fmt("%.1f", std::fabs(s.assetto_t) < 0.05 ? 0.0 : s.assetto_t), rosso);
    larga::sette_segmenti(t, c_, DISPLAY_IMBARCATA, larga::fmt(s.imbarcata_t < 100.0 ? "%.1f" : "%.0f", std::min(s.imbarcata_t, 9999.0)), rosso);
    const auto x_t = [](double v) { return static_cast<int>(std::floor(SCALA_ASSETTO.x + SCALA_ASSETTO.w / 2.0 + std::clamp(v, -FONDO_ASSETTO_T, FONDO_ASSETTO_T) * (SCALA_ASSETTO.w / 2.0 - 10.0) / FONDO_ASSETTO_T)); };
    const int xo = x_t(s.assetto_ordinato_t), xa = x_t(s.assetto_t);
    if (std::fabs(manca) > 0.02)
        for (int q = 0; q < 4; ++q) for (int x = xo - 3 + q; x <= xo + 3 - q; ++x) k.tingi(t, x, SCALA_ASSETTO.y + SCALA_ASSETTO.h - 1 - q, ARANCIO, 1.0);
    for (int y = SCALA_ASSETTO.y; y < SCALA_ASSETTO.y + 11; ++y) k.tingi(t, xa, y, ROSSO, 1.0), k.tingi(t, xa + 1, y, ROSSO, y < SCALA_ASSETTO.y + 5 ? 1.0 : 0.35);
    // le aperture e la luce dello scafo
    bool tutto = true;
    for (int i = 0; i < APERTURE; ++i)
        if (s.aperture[static_cast<std::size_t>(i)].aperta) tutto = false, k.posa(t, "aperta" + std::to_string(i));
    if (!tutto) {
        k.posa(t, "scafo_aperto");
        const std::string v = trc("manovra", "SCAFO APERTO");
        k.incidi(t, c_.i7, LUCE_SCAFO.x + (LUCE_SCAFO.w - largo(c_.i7, v)) / 2, LUCE_SCAFO.y + 1, v, {40, 6, 4}, 0.95);
    }
    for (int i = 0; i < AVVISI; ++i) {
        const auto& a = s.avvisi[static_cast<std::size_t>(i)];
        if (!a.acceso || (i < 2 && std::fmod(s.tempo_s, 0.8) > 0.5)) continue;   // l'acqua e il fuoco lampeggiano
        const Rettangolo r = avviso(i);
        k.posa(t, "avviso" + std::to_string(i));
        const Font& f = largo(c_.i7, a.nome) <= r.w - 6 ? c_.i7 : c_.i5;
        k.incidi(t, f, r.x + (r.w - largo(f, a.nome)) / 2, r.y + (r.h - f.righe()) / 2, a.nome, {24, 8, 4}, 1.0);
    }
}

// ------------------------------------------------------------------------------------------------- al centro
void ManovraLarga::quadranti(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    constexpr double CY = QUADRANTI_Y, R = QUADRANTE_R;
    const auto tinta = [&](Rgb c, double forza) { return [&t, &k, c, forza](int x, int y) { k.tingi(t, x, y, c, forza); }; };
    const auto indice = [&](double cx, double g, Rgb c) {   // l'ordine: un cuneo sul bordo, la punta verso le cifre
        const double a = radianti(g), ux = std::sin(a), uy = -std::cos(a);
        for (int y = static_cast<int>(CY - R); y <= static_cast<int>(CY + R); ++y)
            for (int x = static_cast<int>(cx - R); x <= static_cast<int>(cx + R); ++x) {
                const double dx = x + 0.5 - cx, dy = y + 0.5 - CY, u = dx * ux + dy * uy, v = std::fabs(-dx * uy + dy * ux);
                if (u > R - 11.0 && u < R - 0.5 && v <= (u - (R - 11.5)) * 0.48) k.tingi(t, x, y, c, 1.0);
            }
    };
    // la velocita': in rosso da dove l'elica cavita a questa quota
    if (s.cavitazione_kn < VELOCITA_MAX) arco(VELOCITA_X, CY, R - 3.5, R - 0.5, angolo_velocita(std::max(0.0, s.cavitazione_kn)), angolo_velocita(VELOCITA_MAX), tinta(ROSSO, 0.95));
    indice(VELOCITA_X, angolo_velocita(std::clamp(s.nodi_ordinati, VELOCITA_MIN, VELOCITA_MAX)), ARANCIO);
    ago(t, k, VELOCITA_X, CY, angolo_velocita(std::clamp(s.nodi, VELOCITA_MIN - 0.5, VELOCITA_MAX + 0.7)), -14.0, R - 13.0, AVORIO, 1.9, 6.0);
    // la quota: in rosso oltre il collaudo, in marrone il fondo dell'ultimo eco, in ciano lo strato
    if (s.collaudo_m < QUOTA_FONDO) arco(QUOTA_X, CY, R - 3.5, R - 0.5, angolo_quota(s.collaudo_m), angolo_quota(QUOTA_FONDO), tinta(ROSSO, 0.95));
    if (s.fondo_m > 0.0 && s.fondo_m < QUOTA_FONDO) arco(QUOTA_X, CY, R - 7.0, R - 0.5, angolo_quota(s.fondo_m), angolo_quota(QUOTA_FONDO), tinta(FONDO, 0.85));
    if (s.strato_m > 0.0 && s.strato_m < QUOTA_FONDO) arco(QUOTA_X, CY, R - 13.0, R - 0.5, angolo_quota(s.strato_m) - 0.8, angolo_quota(s.strato_m) + 0.8, tinta(CIANO, 0.95));
    if (s.quota_ordinata) indice(QUOTA_X, angolo_quota(std::clamp(*s.quota_ordinata, 0.0, QUOTA_FONDO)), ARANCIO);
    ago(t, k, QUOTA_X, CY, angolo_quota(std::clamp(s.quota_m, -2.0, QUOTA_FONDO + 6.0)), -14.0, R - 13.0, AVORIO, 1.9, 6.0);
}

// La girobussola: la rosa gira sotto la linea di fede, in mezzo il battello visto dall'alto col suo timone
void ManovraLarga::bussola(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    constexpr double CX = ROTTA_X, CY = QUADRANTI_Y, R = QUADRANTE_R;
    const Rgb segno = s.notte ? Rgb{255, 176, 150} : AVORIO;
    for (int g = 0; g < 360; g += 5) {
        const double a = radianti(g - s.prua), l = g % 30 == 0 ? 10.0 : g % 10 == 0 ? 7.0 : 4.0;
        for (double q = R - 2.0 - l; q <= R - 2.0; q += 0.5)
            k.tingi(t, static_cast<int>(std::floor(CX + std::sin(a) * q)), static_cast<int>(std::floor(CY - std::cos(a) * q)), segno, g % 10 == 0 ? 0.95 : 0.6);
        if (g % 30) continue;
        const std::string n = g == 0 ? trc("bussola", "N") : g == 90 ? trc("bussola", "E") : g == 180 ? trc("bussola", "S") : g == 270 ? trc("bussola", "O") : std::to_string(g / 10);
        const bool quarto = g % 90 == 0;
        const int w = largo(c_.i7, n);
        k.incidi(t, c_.i7, static_cast<int>(std::lround(CX + std::sin(a) * (R - 19.0) - w / 2.0 + 0.5)), static_cast<int>(std::lround(CY - std::cos(a) * (R - 19.0) - 3.5)), n,
                 quarto ? Rgb{255, 164, 72} : segno, 1.0);
    }
    if (s.rotta_ordinata) {   // la rotta ordinata: il cuneo sul bordo della rosa
        const double a = radianti(*s.rotta_ordinata - s.prua), ux = std::sin(a), uy = -std::cos(a);
        for (int y = static_cast<int>(CY - R); y <= static_cast<int>(CY + R); ++y)
            for (int x = static_cast<int>(CX - R); x <= static_cast<int>(CX + R); ++x) {
                const double dx = x + 0.5 - CX, dy = y + 0.5 - CY, u = dx * ux + dy * uy, v = std::fabs(-dx * uy + dy * ux);
                if (u > R - 11.0 && u < R - 0.5 && v <= (u - (R - 11.5)) * 0.48) k.tingi(t, x, y, ARANCIO, 1.0);
            }
    }
    if (const double fra = std::clamp(s.virata_gradi_s * 30.0, -150.0, 150.0); std::fabs(fra) > 1.0) {   // dove sara' la prua fra trenta secondi
        arco(CX, CY, R - 32.0, R - 30.0, std::min(fra, 0.0), std::max(fra, 0.0), [&](int x, int y) { k.tingi(t, x, y, CIANO, 0.85); });
        const double a = radianti(fra);
        for (int y = -2; y <= 2; ++y) for (int x = -2; x <= 2; ++x)
            if (std::abs(x) + std::abs(y) < 4) k.tingi(t, static_cast<int>(std::lround(CX + std::sin(a) * (R - 31.0))) + x, static_cast<int>(std::lround(CY - std::cos(a) * (R - 31.0))) + y, CIANO, 0.95);
    }
    // il battello dall'alto: 48 pixel, il timone gira col comando
    const Rgb scafo = s.notte ? Rgb{170, 92, 78} : Rgb{126, 140, 146}, ponte = s.notte ? Rgb{214, 128, 110} : Rgb{176, 190, 194};
    for (int y = -24; y <= 23; ++y) {
        const double u = (y + 24.5) / 48.0, m = 3.7 * (u < 0.14 ? std::sqrt(std::max(0.0, 1.0 - std::pow(1.0 - u / 0.14, 2.0))) : u < 0.72 ? 1.0 : std::max(0.12, 1.0 - std::pow((u - 0.72) / 0.28, 1.6)));
        for (int x = -5; x <= 4; ++x)
            if (const double w = std::clamp(m + 0.5 - std::fabs(x + 0.5), 0.0, 1.0); w > 0.15) k.tingi(t, ROTTA_X + x, QUADRANTI_Y + y, x < 0 ? ponte : scafo, w * 0.95);
    }
    for (int x = -8; x <= 7; ++x) k.tingi(t, ROTTA_X + x, QUADRANTI_Y - 10, ponte, 0.8);                       // i piani della vela
    for (int y = -12; y <= -6; ++y) for (int x = -1; x <= 0; ++x) k.tingi(t, ROTTA_X + x, QUADRANTI_Y + y, NERO, 0.9);   // la vela
    for (int x = -7; x <= 6; ++x) k.tingi(t, ROTTA_X + x, QUADRANTI_Y + 19, scafo, 0.9);                        // i piani di poppa
    const double a = radianti(-s.barra);   // a dritta la pala va a dritta
    for (double q = 0.0; q <= 6.0; q += 0.5) k.tingi(t, static_cast<int>(std::floor(CX - std::sin(a) * q)), static_cast<int>(std::floor(CY + 20.0 + std::cos(a) * q)), ARANCIO, 0.95);
}

void ManovraLarga::indicatori(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const double valori[3] = {s.piani_vela, s.barra, s.piani_poppa};
    {   // la barra ordinata
        const double a = radianti(sincro(1, s.barra_ordinata)), ux = std::sin(a), uy = -std::cos(a), R = INDICATORE_R[1];
        for (int y = -INDICATORE_R[1]; y <= INDICATORE_R[1]; ++y)
            for (int x = -INDICATORE_R[1]; x <= INDICATORE_R[1]; ++x) {
                const double dx = x + 0.5, dy = y + 0.5, u = dx * ux + dy * uy, v = std::fabs(-dx * uy + dy * ux);
                if (u > R - 8.0 && u < R - 0.5 && v <= (u - (R - 8.5)) * 0.5) k.tingi(t, INDICATORE_X[1] + x, INDICATORI_Y + y, ARANCIO, 1.0);
            }
    }
    for (int i = 0; i < 3; ++i) {
        const auto q = static_cast<std::size_t>(i);
        ago(t, k, INDICATORE_X[q], INDICATORI_Y, sincro(i, valori[i]), -8.0, INDICATORE_R[q] - 8.0, AVORIO, 1.5, 4.0);
    }
    // la bolla della fiala: prua in su, la bolla sale
    const double a = radianti(-90.0 + std::clamp(s.assetto, -FIALA_GRADI, FIALA_GRADI) * FIALA_APRE / FIALA_GRADI);
    const double bx = FIALA_X + std::sin(a) * FIALA_R, by = FIALA_Y - std::cos(a) * FIALA_R;
    for (int y = static_cast<int>(by) - 11; y <= static_cast<int>(by) + 11; ++y)
        for (int x = static_cast<int>(bx) - 11; x <= static_cast<int>(bx) + 11; ++x) {
            const double dx = x + 0.5 - bx, dy = y + 0.5 - by, lungo = dx * std::cos(a) + dy * std::sin(a), traverso = dx * std::sin(a) - dy * std::cos(a);
            const double d = std::hypot(lungo / 8.0, traverso / 4.4);
            if (d > 1.12) continue;
            if (d > 0.86) k.tingi(t, x, y, {52, 74, 24}, std::clamp((1.12 - d) / 0.12, 0.0, 1.0) * 0.85);
            else k.tingi(t, x, y, dx - dy * 0.4 < -1.5 && d < 0.6 ? Rgb{255, 255, 240} : Rgb{222, 240, 170}, 0.95);
        }
    // la sfera della livella: rotola dalla parte dello sbandamento
    const double u = std::clamp(s.sbandamento / LIVELLA_GRADI, -1.0, 1.0) * (LIVELLA.w / 2.0 - 7.0) / (LIVELLA.w / 2.0);
    const double sx = LIVELLA.x + LIVELLA.w / 2.0 * (1.0 + u), sy = LIVELLA.y + 5.0 + 3.0 * (1.0 - u * u);
    for (int y = static_cast<int>(sy) - 5; y <= static_cast<int>(sy) + 5; ++y)
        for (int x = static_cast<int>(sx) - 5; x <= static_cast<int>(sx) + 5; ++x) {
            const double dx = x + 0.5 - sx, dy = y + 0.5 - sy, d = std::hypot(dx, dy);
            if (d < 4.6) k.tingi(t, x, y, std::hypot(dx + 1.4, dy + 1.4) < 1.2 ? Rgb{220, 220, 224} : d > 3.4 ? Rgb{10, 10, 12} : Rgb{42, 42, 48}, std::clamp(4.6 - d, 0.0, 1.0));
        }
    for (const int x : {LIVELLA.x + LIVELLA.w / 2 - 6, LIVELLA.x + LIVELLA.w / 2 + 5}) for (int y = LIVELLA.y + 2; y < LIVELLA.y + LIVELLA.h - 1; ++y) k.tingi(t, x, y, NERO, 0.75);
    // il rateo della quota: il cuneo e la riga rossa
    const int yr = RATEO.y + RATEO.h / 2 + static_cast<int>(std::lround(std::clamp(s.rateo_quota_m_min, -RATEO_M_MIN, RATEO_M_MIN) / RATEO_M_MIN * (RATEO.h / 2.0 - 6.0)));
    for (int q = -5; q <= 5; ++q) for (int x = RATEO.x + 1; x < RATEO.x + 10 - std::abs(q); ++x) k.tingi(t, x, yr + q, NERO, 1.0);
    for (int x = RATEO.x + 1; x < RATEO.x + RATEO.w - 1; ++x) k.tingi(t, x, yr, ROSSO, 1.0);
}

void ManovraLarga::cloche(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const auto passo = [](double v, double per, int quanti) { return std::to_string(std::clamp(static_cast<int>(std::lround(v / per)) + quanti / 2, 0, quanti - 1)); };
    k.posa(t, "cloche_" + passo(s.spinta, PIANI_MAX / (SPINTE / 2), SPINTE));
    k.posa(t, "timone_" + passo(s.volante, 2.5, GIRI_TIMONE));
    const Rgb chiaro = s.notte ? Rgb{232, 150, 130} : Rgb{226, 228, 220};
    const std::string nomi[2] = {trc("manovra", "PIANI: SPINGI E TIRA"), trc("manovra", "TIMONE: GIRA")};
    for (std::size_t i = 0; i < 2; ++i) k.incidi(t, c_.i5, CLOCHE_X[i] - largo(c_.i5, nomi[i]) / 2, 327, nomi[i], chiaro, 0.75);
    const auto giro = [](double u) { const int g = static_cast<int>(std::floor(u)) % GIRI_MANOPOLA; return std::to_string(g < 0 ? g + GIRI_MANOPOLA : g); };
    const double prua = s.rotta_ordinata.value_or(s.prua);
    k.posa(t, "manopola0_" + giro(prua / 5.0));
    k.posa(t, "manopola1_" + giro(s.quota_ordinata.value_or(s.quota_m) / 5.0));
    k.posa(t, "manopola2_" + giro(s.angolo_max / 5.0));
    const std::string ordini[ORDINI] = {trc("manovra", "ROTTA ORD."), trc("manovra", "QUOTA ORD. M"), trc("manovra", "ANGOLO MAX °")};
    for (int i = 0; i < ORDINI; ++i)   // sopra le manopole: il pezzo della manopola ha con se' un pezzo di piedistallo
        k.incidi(t, c_.i5, display_ordine(i).x, display_ordine(i).y - 9, larga::entro(c_.i5, ordini[i], 86), s.notte ? Rgb{20, 8, 8} : Rgb{28, 32, 38}, 0.95);
    larga::sette_segmenti(t, c_, display_ordine(0), s.rotta_ordinata ? larga::fmt("%03.0f", std::fmod(std::round(normalizza_360(prua)), 360.0)) : "---", rosso);
    larga::sette_segmenti(t, c_, display_ordine(1), s.quota_ordinata ? larga::fmt("%03.0f", std::max(0.0, *s.quota_ordinata)) : "---", rosso);
    larga::sette_segmenti(t, c_, display_ordine(2), larga::fmt("%.0f", s.angolo_max), rosso);
}

// ------------------------------------------------------------------------------------------------- a destra
void ManovraLarga::telegrafo(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const int c = std::clamp(s.campana, 0, CAMPANE - 1);
    // l'indice delle macchine: dove sono i giri veri. Finche' non raggiunge l'ordine la luce della campana lampeggia
    const bool risponde = std::fabs(s.risposta - c) > 0.25;
    if (!risponde || std::fmod(s.tempo_s, 0.7) < 0.42) k.posa(t, "campana" + std::to_string(c));
    k.posa(t, "leva" + std::to_string(c));
    {   // un cuneo rosso sul giro dei settori, la punta verso le luci
        const double a = radianti(angolo_campana(std::clamp(s.risposta, -0.4, CAMPANE - 0.6))), ux = std::sin(a), uy = -std::cos(a);
        for (int y = -TELEGRAFO_R; y <= TELEGRAFO_R; ++y)
            for (int x = -TELEGRAFO_R; x <= TELEGRAFO_R; ++x) {
                const double dx = x + 0.5, dy = y + 0.5, u = dx * ux + dy * uy, v = std::fabs(-dx * uy + dy * ux);
                if (u > 56.5 && u < 65.0 && v <= (65.5 - u) * 0.55) k.tingi(t, TELEGRAFO_X + x, TELEGRAFO_Y + y, ROSSO, 1.0);
                else if (u > 55.5 && u < 66.0 && v <= (66.5 - u) * 0.55 + 0.9) k.tingi(t, TELEGRAFO_X + x, TELEGRAFO_Y + y, NERO, 0.7);
            }
    }
    const std::pair<std::string, std::string> nomi[CAMPANE] = {
        {trc("campana", "IND."), trc("campana", "TUTTA")}, {trc("campana", "IND."), "2/3"}, {trc("campana", "IND."), "1/3"}, {"STOP", ""},
        {trc("campana", "AV."), "1/3"}, {trc("campana", "AV."), "2/3"}, {trc("campana", "STD."), ""}, {trc("campana", "TUTTA"), ""}, {trc("campana", "MASS."), ""}};
    for (int i = 0; i < CAMPANE; ++i) {
        const auto& [su, giu] = nomi[i];
        const double a = radianti(angolo_campana(i)), r = 47.0;
        const int x = static_cast<int>(std::lround(TELEGRAFO_X + std::sin(a) * r)), y = static_cast<int>(std::lround(TELEGRAFO_Y - std::cos(a) * r));
        const Rgb ink = i < STOP ? (s.notte ? Rgb{255, 120, 96} : Rgb{255, 146, 120}) : (s.notte ? Rgb{255, 170, 146} : AVORIO);
        k.incidi(t, c_.i5, x - largo(c_.i5, su) / 2, y - (giu.empty() ? 4 : 7), su, ink, 1.0);
        if (!giu.empty()) k.incidi(t, c_.i5, x - largo(c_.i5, giu) / 2, y, giu, ink, 1.0);
    }
    larga::sette_segmenti(t, c_, DISPLAY_MACCHINA[0], larga::fmt("%.0f", s.nodi_ordinati), rosso);
    larga::sette_segmenti(t, c_, DISPLAY_MACCHINA[1], larga::fmt("%.0f", std::fabs(s.giri) < 0.005 ? 0.0 : s.giri * 100.0), rosso);
    larga::sette_segmenti(t, c_, DISPLAY_MACCHINA[2], larga::fmt("%.1f", std::min(s.cavitazione_kn, 99.0)), rosso);
}

void ManovraLarga::tasti(Tela& t, const StatoManovraLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (premuto_ancora_ > 0) --premuto_ancora_;
    for (int i = 0; i < TASTI; ++i) {
        const Rettangolo r = alfa_ ? posti_boksit::tasto(i) : tasto(i);
        const auto& x = s.tasti[static_cast<std::size_t>(i)];
        const bool giu = premuto_ancora_ > 0 && premuto_ == i;
        const char* stato = giu ? "_premuto" : x.luce == StatoManovraLarga::acceso ? "_acceso" : x.luce == StatoManovraLarga::avviso ? "_ambra" : nullptr;
        if (stato) k.posa(t, "tasto" + std::to_string(i) + stato);
        // sui cappucci neri e su quello rosso dell'Alfa le scritte sono chiare
        const bool scuro = alfa_ && ((i >= 3 && i <= 7) || i == 15 || i >= 18) && (x.luce == StatoManovraLarga::spento || giu);
        larga::cappuccio(t, k, c_, r, x.lettera, x.nome, x.sotto, x.luce != StatoManovraLarga::spento, giu, false, scuro ? std::optional<Rgb>({244, 236, 224}) : std::nullopt);
        if (!x.nome.empty()) area({r.x - 1, r.y - 1, r.w + 2, r.h + 2}, x.comando);
    }
}

void ManovraLarga::disegna(Tela& t, const StatoManovraLarga& s, std::vector<AreaAttiva>* aree) const {
    if (t.larghezza() != LARGO || t.altezza() != ALTO) throw std::runtime_error("la postazione Manovra vuole una tela 960x540");
    aree_ = aree;
    t.togli_ritaglio();
    if (alfa_) {
        base_alfa(t, s);
        architrave_alfa(t, s);
        macchina_alfa(t, s);
        canali_alfa(t, s);
        rosa_alfa(t, s);
        leva_alfa(t, s);
        poks_alfa(t, s);
    } else {
        base(t, s);
        architrave(t, s);
        casse(t, s);
        quadranti(t, s);
        bussola(t, s);
        indicatori(t, s);
        cloche(t, s);
        telegrafo(t, s);
    }
    tasti(t, s);
    {
        larga::Schermo q(t, c_, SCHERMO, fosf);
        larga::foglio(q, s.linguette, s.righe, "manovra_pagina_", [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
    }
    if (!s.allarme.empty()) {   // la targa dell'allarme siluro, fra i quadranti e gli indicatori (sull'Alfa sopra i quadranti)
        const Font& f = c_.f79;
        const int w = largo(f, s.allarme) + 20, x = ROTTA_X - w / 2, y = alfa_ ? 40 : 176;
        const std::uint8_t col = s.allarme_rosso ? 12 : 14;
        t.rettangolo_pieno(x - 1, y - 1, w + 2, 17, 0);
        if (s.allarme_acceso) t.rettangolo_pieno(x, y, w, 15, col);
        f.scrivi(t, x + 10, y + 3, s.allarme, s.allarme_acceso ? std::uint8_t{0} : col, 1, f.spazio_predefinito());
    }
    larga::striscia(t, c_, STRISCIA, s.messaggi, fosf);
    if (s.registro) larga::registro(t, c_, {ROTTA_X - 350, 110, 700, 300}, *s.registro, fosf);
    aree_ = nullptr;
}

}  // namespace m688
