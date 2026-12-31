// Il Periscopio dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.5, 20 §4.1): il «Signal» con la telecamera della vela
// sul monitor della TV-1. Il nastro, l'oculare, le maniglie, i fogli e i comandi sono quelli di periscopio_largo; qui le
// scritte, le spie, le lampade a cifre, l'orologio dell'esposizione, il telemetro a reticolo, la TV-1.
#include <algorithm>
#include <cmath>
#include <cstdio>

#include "grafica/oculare.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "periscopio_alfa_posti.hpp"
#include "periscopio_largo.hpp"

namespace m688 {

namespace po = posti_signal;
using larga::fmt, larga::largo;
using Rgb = ConsolleLarga::Rgb;

namespace {
constexpr larga::Rampa gas{po::I_ROSSO, po::N_ROSSO}, verde{po::I_FOSFORO, po::N_FOSFORO};
constexpr Rgb NERO{30, 31, 26}, AVORIO{240, 232, 208}, GRIGIO{196, 190, 168}, LACCA{190, 30, 24};
}

void PeriscopioLargo::palette_alfa(Palette& p) const {
    larga::rampa_colori(p, po::I_ROSSO, po::N_ROSSO, {{40, 14, 6}, {140, 46, 10}, {255, 130, 36}, {255, 222, 170}});
    for (int i = 0; i < po::N_GRIGI_TV; ++i) {   // il tubo in bianco e nero: un'ombra d'azzurro
        const double v = static_cast<double>(i) / (po::N_GRIGI_TV - 1);
        const auto c = [&](double basso, double alto) { return static_cast<std::uint8_t>(std::lround(basso + (alto - basso) * v)); };
        p.imposta(po::GRIGI_TV[static_cast<std::size_t>(i)], c(9, 222), c(11, 232), c(13, 236));
    }
}

void PeriscopioLargo::base_alfa(const ConsolleLarga& k, const StatoPeriscopioLargo& s) const {
    const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(*stampino_, x) <= w ? *stampino_ : largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
    const auto scrivi = [&](int x, int y, const std::string& n, int w, Rgb col = NERO) { const Font& f = sceglie(n, w); k.incidi(*base_, f, x, y + (7 - std::min(7, f.righe())) / 2, larga::entro(f, n, w), col, 0.95); };
    const auto centrata = [&](int cx, int y, const std::string& n, int w, Rgb col = NERO) { scrivi(cx - std::min(w, largo(sceglie(n, w), n)) / 2, y, n, w, col); };
    const auto a_destra = [&](int fine, int y, const std::string& n, int w, Rgb col = NERO) { scrivi(fine - std::min(w, largo(sceglie(n, w), n)), y, n, w, col); };
    const auto piccola = [&](int x, int y, const std::string& n, Rgb col = NERO) { k.incidi(*base_, c_.i5, x, y, n, col, 0.95); };
    // l'architrave
    centrata(po::TARGA_SISTEMA.x + po::TARGA_SISTEMA.w / 2, 13, trc("periscopio", "PERISCOPIO"), po::TARGA_SISTEMA.w - 18, AVORIO);
    const std::string spie[] = {trc("periscopio", "PERISCOPIO"), "TV-1", "ESM"};
    for (int i = 0; i < po::SPIE; ++i) scrivi(po::spia(i).x + 19, 13, spie[i], po::spia(i).w - 20);
    const std::string nomi[] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), tr("MARE"), trc("periscopio", "VISIB. KM"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
    for (int i = 0; i < po::MOSTRE; ++i) {
        const int prima = i == 0 ? po::spia(po::SPIE - 1).x + po::spia(po::SPIE - 1).w : po::cifre(i - 1).x + po::cifre(i - 1).w + 6;
        a_destra(po::cifre(i).x - 7, 13, nomi[i], po::cifre(i).x - 7 - prima);
    }
    a_destra(static_cast<int>(po::GEMMA_AVARIA_X) - 9, 13, trc("periscopio", "AVARIA"), 34);
    // la testa
    centrata(po_.targa_nome.x + po_.targa_nome.w / 2, po_.targa_nome.y + 9, s.nome, po_.targa_nome.w - 12, AVORIO);
    scrivi(po_.scritta_manopola[0], po::MANOPOLA_Y - 8, trc("periscopio", "FILTRO"), 60);
    a_destra(po_.scritta_manopola[1], po::MANOPOLA_Y - 8, trc("periscopio", "VISTA"), 60);
    if (s.tv) centrata(po_.occhio_x, po_.vista_tv.y + po_.vista_tv.h + 27, s.telecamera_in_testa ? trc("periscopio", "TELECAMERA VELA") : trc("periscopio", "TV DEL PERISCOPIO"), 108, AVORIO);
    // a sinistra
    const std::string sotto[2][2] = {{trc("periscopio", "VIBRA-"), trc("periscopio", "ZIONE")}, {trc("periscopio", "TESTA"), "M"}};
    for (std::size_t i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) piccola(po_.strumento[i].x + po_.strumento[i].w / 2 - largo(c_.i5, sotto[i][j]) / 2, po_.strumento[i].y + po_.strumento[i].h + 8 + j * 7, sotto[i][j]);
    centrata(po::PIASTRA_ELEVAZIONE.x + po::PIASTRA_ELEVAZIONE.w / 2, po::PIASTRA_ELEVAZIONE.y + 4, trc("periscopio", "ELEVAZIONE"), 88);
    centrata(po::PIASTRA_MIRINO.x + po::PIASTRA_MIRINO.w / 2, po::PIASTRA_MIRINO.y + 4, trc("periscopio", "RILEVAMENTO"), 88);
    piccola(po::CIFRE_RELATIVO.x, po::CIFRE_RELATIVO.y - 11, trc("periscopio", "DALLA PRUA"));
    const std::string campo = trc("periscopio", "CAMPO °");
    piccola(po::CIFRE_CAMPO.x + po::CIFRE_CAMPO.w - largo(c_.i5, campo), po::CIFRE_CAMPO.y - 11, campo);
    // a destra
    centrata(po::OROLOGIO_X, po::PIASTRA_OROLOGIO.y + 5, trc("periscopio", "TESTA FUORI"), 86);
    const std::string giri = trc("periscopio", "GIRI D'ORIZZONTE"), aria = trc("periscopio", "RICERCA AEREA");
    const auto accanto = [&](const std::string& n, Rettangolo r) { const std::string x = larga::entro(c_.i5, n, r.x - 6 - po::PIASTRA_OROLOGIO.x - 5); piccola(r.x - 5 - largo(c_.i5, x), r.y + 1, x); };
    accanto(giri.substr(0, giri.find(' ')), po::guardata(0));
    accanto(aria, po::guardata(3));
    centrata(po_.mobile.x + po_.mobile.w / 2, po_.mobile.y + po_.mobile.h - 14, trc("periscopio", "SORVEGLIANZA"), 150, GRIGIO);
    centrata(po::MOBILE_TV1.x + po::MOBILE_TV1.w / 2, po::MOBILE_TV1.y + po::MOBILE_TV1.h - 14, "TV-1", 120, GRIGIO);
    centrata(po::PIASTRA_POLARI.x + po::PIASTRA_POLARI.w / 2, po::PIASTRA_POLARI.y + 6, trc("periscopio", "DALLA PRUA"), 100);
    scrivi(po_.display_ingrandimento.x + po_.display_ingrandimento.w + 7, po_.display_ingrandimento.y + 7, trc("periscopio", "INGRAND."), 41);
    const std::string mostre[] = {trc("periscopio", "ALTEZZA M"), trc("periscopio", "ANGOLO °"), trc("periscopio", "DISTANZA M")};
    for (std::size_t i = 0; i < 3; ++i) piccola(po_.display_stadimetro[i].x + po_.display_stadimetro[i].w - largo(c_.i5, mostre[i]), po_.display_stadimetro[i].y - 9, mostre[i]);
    const std::string fonti[] = {trc("periscopio", "PRESUNTA"), trc("periscopio", "A MANO"), trc("periscopio", "TAVOLA")};
    for (int i = 0; i < 3; ++i) piccola(po::FONTE_X + 8, po::FONTE_Y + 1 + i * 12, larga::entro(c_.i5, fonti[i], po_.display_stadimetro[1].x - 4 - po::FONTE_X - 8));
}

void PeriscopioLargo::architrave_alfa(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    static constexpr const char* COMANDI[po::SPIE] = {"peri_scegli_0", "pulsante_7", "peri_pagina_2"};
    for (int i = 0; i < po::SPIE; ++i) {
        if (s.spie[static_cast<std::size_t>(i)]) k.posa(t, "spia" + std::to_string(i));
        area(po::spia(i), COMANDI[i]);
    }
    if (s.avaria) k.posa(t, "avaria");
    const long sec = static_cast<long>(std::floor(s.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % 24, sec / 60 % 60, sec % 60);
    const double km = s.visibilita_m / 1000.0;
    const std::string valori[] = {fmt("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)),
                                  fmt("%03.0f", std::clamp(s.quota_m, 0.0, 999.0)), s.mare < 0 ? "-" : std::to_string(s.mare),
                                  s.visibilita_m < 0.0 ? "--" : fmt(km < 9.95 ? "%.1f" : "%.0f", std::min(km, 99.0)), ora, fmt("%.0f", std::min(s.compressione, 99.0))};
    for (int i = 0; i < po::MOSTRE; ++i) cifre(t, po::cifre(i), valori[i]);
}

// L'orologio: la lancetta rossa fa un giro in un minuto da quando la testa e' uscita; i minuti interi nel quadrante
void PeriscopioLargo::orologio_alfa(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const double q = std::clamp(s.esposto_s, 0.0, 5999.0);
    const int minuti = static_cast<int>(q) / 60;
    if (minuti > 0) {
        const std::string m = std::to_string(minuti) + "'";
        k.incidi(t, c_.i7, po::OROLOGIO_X - largo(c_.i7, m) / 2, po::OROLOGIO_Y + 9, m, LACCA, 1.0);
    }
    lancetta(t, s, po::OROLOGIO_X, po::OROLOGIO_Y, std::fmod(q, 60.0) * 6.0, -9.0, po::OROLOGIO_R - 4.0, LACCA, 1.4);
    for (int y = -3; y <= 3; ++y) for (int x = -3; x <= 3; ++x) if (x * x + y * y <= 10) k.tingi(t, po::OROLOGIO_X + x, po::OROLOGIO_Y + y, NERO, 1.0);
    for (int i = 0; i < 3; ++i) if (s.giri > i) k.posa(t, "guardata" + std::to_string(i));
    if (s.aria) k.posa(t, "guardata3");
}

void PeriscopioLargo::mira_alfa(Tela& t, const StatoPeriscopioLargo& s) const {
    // il rilevamento, coi palloncini grandi: le cifre a doppia grandezza, ognuna nel suo
    const std::string v = fmt("%05.1f", std::fmod(std::round(normalizza_360(s.rilevamento) * 10.0) / 10.0, 360.0));
    const Font& f = c_.f79;
    for (std::size_t i = 0; i < v.size(); ++i) {
        const std::string l(1, v[i]);
        const int x = po::CIFRE_RILEVAMENTO.x + static_cast<int>(i) * po::CIFRA_GRANDE + (po::CIFRA_GRANDE - f.larghezza(l, 2, f.spazio_predefinito())) / 2 + 1, y = po::CIFRE_RILEVAMENTO.y + 9;
        for (const auto& [dx, dy] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) f.scrivi(t, x + dx, y + dy, l, gas(0.26), 2, f.spazio_predefinito());
        f.scrivi_toni(t, x, y, l, {gas(0.44), gas(0.80), gas(0.92)}, 2, f.spazio_predefinito());
    }
    const double rel = normalizza_180(s.rilevamento - s.prua);
    const int a = static_cast<int>(std::lround(std::fabs(rel)));
    cifre(t, po::CIFRE_RELATIVO, fmt("%03.0f", a) + (a == 0 || a == 180 ? " " : rel > 0 ? trc("periscopio", "D") : trc("periscopio", "S")));
    cifre(t, po::CIFRE_CAMPO, fmt("%.0f", s.campo_gradi));
    lancetta(t, s, po_.quadrante_x, po_.quadrante_y, 90.0 - s.elevazione, 7.0, po_.quadrante_r - 4.0, LACCA, 1.5);
}

void PeriscopioLargo::telemetro_alfa(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const int g = static_cast<int>(std::floor(s.angolo_gradi > 0.0 ? s.angolo_gradi * 40.0 : 0.0)) % po::GIRI_VOLANTINO;   // il cursore e' lineare
    k.posa(t, "volantino_" + std::to_string(g));
    cifre(t, po_.display_stadimetro[0], fmt("%.0f", std::clamp(s.altezza_m, 0.0, 99.0)));
    cifre(t, po_.display_stadimetro[1], s.angolo_gradi > 0.0 ? fmt(s.angolo_gradi < 1.0 ? "%.3f" : "%.2f", s.angolo_gradi) : "----");
    cifre(t, po_.display_stadimetro[2], s.distanza_m > 0.0 ? fmt("%.0f", std::min(s.distanza_m, 99999.0)) : "-----");
    for (int i = 0; i < 3; ++i) {   // da dove viene l'altezza
        const bool si = static_cast<int>(s.fonte) == i;
        t.rettangolo_pieno(po::FONTE_X - 1, po::FONTE_Y + i * 12, 5, 7, 0);
        t.rettangolo_pieno(po::FONTE_X, po::FONTE_Y + 1 + i * 12, 3, 5, si ? static_cast<std::uint8_t>(i ? 10 : 14) : verde(0.12));
    }
}

// La TV-1: la telecamera della vela guarda in su, anche col periscopio giu'. Con l'immagine portata sul monitor della testa
// questo resta spento, con la scritta
void PeriscopioLargo::tv1_alfa(Tela& t, const StatoPeriscopioLargo& s) const {
    const Rettangolo& r = po::TV1;
    area(r, "pulsante_7");
    if (s.telecamera_in_testa || !s.telecamera) {
        const std::string x = s.telecamera_in_testa ? trc("periscopio", "IMMAGINE IN TESTA") : trc("periscopio", "SENZA SEGNALE");
        const Font& f = c_.f57;
        f.scrivi(t, r.x + (r.w - largo(f, x)) / 2, r.y + r.h / 2 - 4, x, po::GRIGI_TV[4], 1, f.spazio_predefinito());
        return;
    }
    Tela q(r.w, r.h);
    oculare::telecamera_verticale(q, {0, 0, r.w, r.h}, s.telecamera->quota_m, s.telecamera->luce, s.telecamera->ghiaccio, s.telecamera->tempo_s);
    static constexpr int BAYER[2][2] = {{1, 3}, {4, 2}};
    for (int y = 0; y < r.h; ++y)
        for (int x = 0; x < r.w; ++x) {
            const double ax = std::max(0.0, std::fabs(x + 0.5 - r.w / 2.0) - (r.w / 2.0 - 9.0)), ay = std::max(0.0, std::fabs(y + 0.5 - r.h / 2.0) - (r.h / 2.0 - 9.0));
            const double bordo = 9.0 - std::hypot(ax, ay);   // gli angoli tondi del tubo, e la luce che cala verso il bordo
            if (bordo < 0.0) continue;
            const double v = std::clamp((q.riga(y)[x] - oculare::RAMPA) / (oculare::N_RAMPA - 1.0), 0.0, 1.0) * std::min(1.0, 0.45 + bordo * 0.08) * (po::N_GRIGI_TV - 1);
            const int i = std::clamp(static_cast<int>(v + BAYER[y & 1][x & 1] / 5.0), 0, po::N_GRIGI_TV - 1);
            t.riga(r.y + y)[r.x + x] = po::GRIGI_TV[static_cast<std::size_t>(i)];
        }
    const Font& f = c_.f57;   // la quota della telecamera e il ghiaccio sopra, impressi nell'immagine
    const auto scritta = [&](int x, const std::string& n) {
        for (const auto& [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) f.scrivi(t, x + dx, r.y + r.h - 13 + dy, n, po::GRIGI_TV[0], 1, f.spazio_predefinito());
        f.scrivi(t, x, r.y + r.h - 13, n, po::GRIGI_TV[7], 1, f.spazio_predefinito());
    };
    scritta(r.x + 7, fmt("%.0f M", s.telecamera->quota_m));
    if (s.telecamera->ghiaccio > 0.0) {
        const std::string n = trf("GHIACCIO {}%", static_cast<int>(std::lround(s.telecamera->ghiaccio * 100.0)));
        scritta(r.x + r.w - 7 - largo(f, n), n);
    }
}

}  // namespace m688
