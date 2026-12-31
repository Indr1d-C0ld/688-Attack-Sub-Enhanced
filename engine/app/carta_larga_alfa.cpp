// La Carta dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.1): il plottatore automatico «Sozh». Il foglio, le pagine e
// i comandi sono quelli di carta_larga; qui le scritte, le spie, le lampade a cifre, i contatori a tamburo della posizione e
// il carrello, che porta il pennino dove il battello crede di essere.
#include <algorithm>
#include <cmath>
#include <cstdio>

#include "carta_alfa_posti.hpp"
#include "carta_larga.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

namespace po = posti_sozh;
using larga::fmt, larga::largo;
using Rgb = ConsolleLarga::Rgb;

namespace {
constexpr Rgb NERO{30, 31, 26}, AVORIO{240, 232, 208}, GRIGIO{196, 190, 168};
}

void CartaLarga::base_alfa(const ConsolleLarga& k) const {
    const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(*stampino_, x) <= w ? *stampino_ : largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
    const auto scrivi = [&](int x, int y, const std::string& n, int w, Rgb col = NERO) { const Font& f = sceglie(n, w); k.incidi(*base_, f, x, y + (7 - std::min(7, f.righe())) / 2, larga::entro(f, n, w), col, 0.95); };
    const auto centrata = [&](int cx, int y, const std::string& n, int w, Rgb col = NERO) { scrivi(cx - std::min(w, largo(sceglie(n, w), n)) / 2, y, n, w, col); };
    const auto a_destra = [&](int fine, int y, const std::string& n, int w, Rgb col = NERO) { scrivi(fine - std::min(w, largo(sceglie(n, w), n)), y, n, w, col); };
    centrata(po::TARGA_SISTEMA.x + po::TARGA_SISTEMA.w / 2, 13, "SOZH", po::TARGA_SISTEMA.w - 18, AVORIO);
    const char* spie[] = {trc("carta", "PILOTA"), trc("carta", "PUNTO NAVE"), trc("carta", "FONDALE")};
    for (int i = 0; i < po::SPIE; ++i) scrivi(po::spia(i).x + 19, 13, spie[i], po::spia(i).w - 20);
    const std::string nomi[] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
    for (int i = 0; i < static_cast<int>(po::CIFRE.size()); ++i) {
        const int prima = i == 0 ? po::spia(po::SPIE - 1).x + po::spia(po::SPIE - 1).w : po::cifre(i - 1).x + po::cifre(i - 1).w + 6;
        a_destra(po::cifre(i).x - 7, 13, nomi[i], po::cifre(i).x - 7 - prima);
    }
    a_destra(883, 13, trc("carta", "DERIVA"), 42);
    a_destra(933, 13, trc("carta", "RETE"), 30);
    centrata(po_.mobile.x + po_.mobile.w / 2, po_.mobile.y + po_.mobile.h - 13, trc("carta", "PLOTTAGGIO"), 150, GRIGIO);
    scrivi(po_.eco.x + 8, po_.display_eco.y + 1, "NEL-5", 58);
    const std::string sotto = trc("carta", "SOTTO CHIGLIA");
    scrivi(po_.eco.x + 8, po_.display_eco.y + 12, sotto, 62);
    const char* manopole[] = {trc("carta", "SCALA"), trc("carta", "MINUTI")};
    for (std::size_t i = 0; i < 2; ++i) centrata(po_.manopola_x[i], po_.manopola_y + 22, manopole[i], 44);
    const char* coordinate[] = {trc("carta", "LATITUDINE"), trc("carta", "LONGITUDINE")};
    const int posto = po::tamburo(1, 0).x - po::CONTATORI.x - 12;   // tutte e due per intero, o tutte e due corte
    const bool intere = largo(c_.i5, coordinate[0]) <= posto && largo(c_.i5, coordinate[1]) <= posto;
    for (int i = 0; i < 2; ++i) scrivi(po::CONTATORI.x + 8, po::tamburo(i, 0).y + 6, intere ? coordinate[i] : i ? "LON" : "LAT", posto, GRIGIO);
}

void CartaLarga::architrave_alfa(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    static constexpr const char* COMANDI[posti_carta::SPIE] = {"pilota_automatico", "punto_nave", "quadro_fondale"};
    for (int i = 0; i < po::SPIE; ++i) {
        if (s.spie[static_cast<std::size_t>(i)]) k.posa(t, "spia" + std::to_string(i));
        area(po::spia(i), COMANDI[i]);
    }
    if (s.deriva) k.posa(t, "deriva");
    area({838, 6, 66, 22}, "carta_pagina_2");   // l'errore e l'ultimo punto nave
    const long sec = static_cast<long>(std::floor(s.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % 24, sec / 60 % 60, sec % 60);
    const std::string valori[] = {fmt("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)),
                                  fmt("%03.0f", std::clamp(s.quota_m, 0.0, 999.0)), ora, fmt("%.0f", std::min(s.compressione, 99.0))};
    for (int i = 0; i < static_cast<int>(po::CIFRE.size()); ++i) cifre(t, po::cifre(i), valori[i]);
}

// I tamburi: i gradi, i primi, i decimi sul tamburo rosso, l'emisfero. Senza una carta vera restano fermi sui trattini
void CartaLarga::contatori_alfa(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const auto conta = [&](int riga, double g, char emisfero) {
        const int decimi = static_cast<int>(std::lround(std::fabs(g) * 600.0)), gradi = decimi / 600, primi = decimi / 10 % 60;
        const std::string v = fmt("%03.0f", gradi) + fmt("%02.0f", primi) + std::to_string(decimi % 10) + emisfero;
        for (int i = riga ? 0 : 1; i < po::TAMBURI; ++i) {
            const Rettangolo r = po::tamburo(riga, i);
            const std::string c(1, s.dove ? v[static_cast<std::size_t>(i)] : '-');
            k.incidi(t, c_.f79, r.x + (r.w - largo(c_.f79, c)) / 2, r.y + 5, c, Rgb{236, 230, 208}, 1.0);
        }
    };
    conta(0, s.dove ? s.dove->first : 0.0, !s.dove || s.dove->first >= 0 ? 'N' : 'S');
    conta(1, s.dove ? s.dove->second : 0.0, !s.dove || s.dove->second >= 0 ? 'E' : 'W');
}

// Il carrello segue il battello; se il foglio e' stato spostato e il battello ne e' uscito, aspetta al bordo, senza pennino
void CartaLarga::carrello_alfa(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const Rettangolo& r = po_.carta;
    constexpr int M = po::PENNINO_R + 1;
    const bool sul_foglio = s.battello && !s.pagina_fondale && s.battello->first >= r.x && s.battello->first < r.x + r.w && s.battello->second >= r.y && s.battello->second < r.y + r.h;
    const int bx = s.battello && !s.pagina_fondale ? s.battello->first : r.x, by = s.battello ? s.battello->second : r.y;
    const int x = std::clamp(bx, r.x + M, r.x + r.w - 1 - M), y = std::clamp(by, r.y + M, r.y + r.h - 1 - M), dx = x - po::CENTRO_X;
    if (sul_foglio) {
        // le aste e il pennino stanno sopra il foglio: l'ombra cade a destra e in basso
        const auto ombra = [&](int px, int py) { if (px >= r.x && py >= r.y && px < r.x + r.w && py < r.y + r.h) { auto& q = t.riga(py)[px]; q = ombre_[0][q]; } };
        for (int py = r.y + 5; py < r.y + r.h; ++py) for (const int lato : {-po::ASTA - 1, po::ASTA}) for (int i = 0; i < 2; ++i) ombra(x + lato + 3 + i, py);
        for (int j = -po::PENNINO_R; j <= po::PENNINO_R; ++j)
            for (int i = -po::PENNINO_R; i <= po::PENNINO_R; ++i)
                if (const double d = std::hypot(i, j); d <= po::PENNINO_R && d >= 7.0 && (i > 0 || j > 0)) ombra(x + i + 2, y + j + 3);
        k.posa(t, "aste", dx);
        k.posa(t, "pennino", dx, y - po::CENTRO_Y);
    }
    k.posa(t, "carrello_su", dx);
    k.posa(t, "carrello_giu", dx);
}

}  // namespace m688
