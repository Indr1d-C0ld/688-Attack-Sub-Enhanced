// Lo Stato dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §6.7): il pulto di «Ritm». I fogli dello schermo, i cappucci, la
// striscia e il registro sono quelli di stato_largo; qui le scritte, lo spaccato coi sei otsek, il sinottico a lampade
// («Gamma», «Tembr», «Takt-T»), il televisore in bianco e nero, i quadranti bianchi, le scale di lampade, i sistemi a scarica
// di gas.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "stato_alfa_posti.hpp"
#include "stato_largo.hpp"

namespace m688 {

namespace po = posti_ritm;
using larga::fmt, larga::largo;
using Rgb = ConsolleLarga::Rgb;

namespace {

constexpr larga::Rampa fosf{po::I_FOSFORO, po::N_FOSFORO}, gas{po::I_ROSSO, po::N_ROSSO};
constexpr Rgb NERO{30, 31, 26}, AVORIO{240, 232, 208}, LACCA{190, 30, 24}, SU_LUCE{34, 12, 6}, PRIMARIO{255, 232, 170};
constexpr std::uint8_t GIALLO = 14, ROSSO = 12, VERDE = 10, CIANO = 11, BIANCO_EGA = 15;
constexpr const char* NUMERI[po::OTSEK] = {"I", "II", "III", "IV", "V", "VI"};

// le colonne del registro dei sistemi, dal bordo del vetro
constexpr int COL_NOME = 18, COL_BARRA = 148, BARRA_L = 66, COL_PERCENTO = 246, COL_SQUADRE = 252;

std::uint8_t tv(double u) { return po::tv(std::clamp(static_cast<int>(std::lround(u * (po::N_TV - 1))), 0, po::N_TV - 1)); }
bool dentro(const Rettangolo& r, int x, int y) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; }
int grado(double efficienza) { return efficienza < 0.5 ? 2 : efficienza < 0.9 ? 1 : 0; }   // verde da 90, ambra da 50, rossa sotto

const std::array<const char*, po::AVARIE> AVARIE_{N_("TEMP. OLTRE 60°"), N_("FUMO NEI LOCALI"), N_("OSSIGENO BASSO"), N_("ARIA HP BASSA"), N_("BATTERIA BASSA"), N_("SCAFO DEFORMATO")};
const std::array<const char*, po::SPIE> SPIE_{N_("ALLAGAMENTO"), N_("INCENDIO"), "SCRAM"};

}  // namespace

StatoLargo::Tocco StatoLargo::tocco_alfa(int x, int y) {
    const auto da = [&](int cx, int cy) { return std::hypot(x + 0.5 - cx, y + 0.5 - cy); };
    if (dentro(po::VETRO, x, y)) return {Zona::spaccato, 0, -1};
    if (dentro(po::LENTE, x, y)) return {Zona::lente, 0, -1};
    for (int k = 0; k < po::QUADRANTI; ++k) if (da(po::quadrante_x(k), po::QUADRANTE_Y) <= po::QUADRANTE_R + 5) return {Zona::quadrante, k, -1};
    for (int k = 0; k < po::STRUMENTI; ++k) if (da(po::strumento_x(k), po::STRUMENTO_Y) <= po::STRUMENTO_R + 4) return {Zona::strumento, k, -1};
    for (int k = 0; k < po::SISTEMI_; ++k) {   // la lampada e il suo nome; la propulsione e i motori il loro disegno
        const po::PuntoStato p = po::lampada(k);
        const bool gamma = p.x < 754;
        if (dentro(gamma ? Rettangolo{p.x - 16, p.y - 18, 34, 46} : Rettangolo{p.x - 8, p.y - 7, p.x == 776 ? 82 : 78, 15}, x, y)) return {Zona::impianto, k, -1};
    }
    for (int k = 0; k < po::AVARIE; ++k) if (dentro(po::avaria(k), x, y)) return {Zona::avaria, k, -1};
    if (dentro(po::VETRO_SISTEMI, x, y)) {
        const int q = y - po::riga_sistema(0).y;
        return {Zona::sistemi, q < 0 ? -1 : std::min(q / po::RIGA_SISTEMA, po::SISTEMI_ - 1), -1};
    }
    for (int c = 0; c < po::OTSEK; ++c)
        if (dentro({po::modulo_x(c), po::nome_otsek(c).y, po::MODULO_L, po::porta(c).y + po::porta(c).h + 3 - po::nome_otsek(c).y}, x, y)) {
            if (y >= po::scala(c).y && y < po::scala(c).y + po::scala(c).h + 11) return {Zona::compartimento, c, std::clamp((x - po::modulo_x(c) - 2) / 12, 0, po::LIVELLI - 1)};
            return {Zona::compartimento, c, -1};
        }
    if (dentro(po::SCHERMO, x, y)) return {Zona::schermo, 0, -1};
    return {};
}

// i colori degli schermi e dello spaccato; quelli della consolle li mette lei
void StatoLargo::palette_alfa(Palette& p) const {
    static constexpr int EGA[16][3] = {{0, 0, 0},    {0, 0, 170},   {0, 170, 0},   {0, 170, 170},  {170, 0, 0},   {170, 0, 170},  {170, 85, 0},   {170, 170, 170},
                                       {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85}, {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    static constexpr int FIAMME[6][3] = {{116, 24, 8}, {186, 52, 10}, {232, 96, 18}, {252, 152, 36}, {255, 206, 88}, {255, 246, 196}};
    const auto tinta = [&](int i, const int (&c)[3]) { p.imposta(i, static_cast<std::uint8_t>(c[0]), static_cast<std::uint8_t>(c[1]), static_cast<std::uint8_t>(c[2])); };
    for (int i = 0; i < 16; ++i) tinta(i, EGA[i]);
    for (int i = 0; i < 6; ++i) tinta(colori::FUOCO[i], FIAMME[i]);
    larga::rampa_colori(p, po::I_FOSFORO, po::N_FOSFORO, {{8, 18, 12}, {16, 70, 36}, {40, 152, 72}, {128, 234, 122}, {236, 255, 214}});
    larga::rampa_colori(p, po::I_ROSSO, po::N_ROSSO, {{40, 14, 6}, {140, 46, 10}, {255, 130, 36}, {255, 222, 170}});
    larga::rampa_colori(p, po::I_VERDE, po::N_VERDE, {{6, 20, 10}, {16, 84, 40}, {60, 220, 96}, {214, 255, 206}});
    Spaccato::imposta_palette(p);
    larga::rampa_colori(p, po::tv(0), po::N_TV, {{7, 9, 11}, {58, 66, 72}, {138, 150, 156}, {240, 248, 246}});   // il fosforo bianco, freddo
}

// ------------------------------------------------------------------------------------------------- lo sfondo, con le scritte ferme
void StatoLargo::base_alfa(Tela& t) const {
    const ConsolleLarga& k = consolle(false);
    const std::string chiave = inglese() ? "en" : "it";
    if (!base_ || base_chiave_ != chiave) {
        base_chiave_ = chiave;
        base_.emplace(po::LARGO, po::ALTO);
        k.posa(*base_, "sfondo");
        const auto quale = [&](const std::string& x, int w) -> const Font& { return largo(*stampino_, x) <= w ? *stampino_ : largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        const auto scrivi = [&](int x, int y, const std::string& n, int w, Rgb col = NERO) { const Font& f = quale(n, w); k.incidi(*base_, f, x, y - (&f == &c_.i5 ? 1 : 2), larga::entro(f, n, w), col, 0.95); };
        const auto centrata = [&](int cx, int y, const std::string& n, int w, Rgb col = NERO) { scrivi(cx - std::min(w, largo(quale(n, w), n)) / 2, y, n, w, col); };
        const auto a_destra = [&](int fine, int y, const std::string& n, int w) { scrivi(fine - std::min(w, largo(quale(n, w), n)), y, n, w); };
        const auto piccola = [&](int x, int y, const std::string& n, Rgb col = NERO) { k.incidi(*base_, c_.i5, x, y, n, col, 0.95); };
        const auto piccola_c = [&](int cx, int y, const std::string& n, Rgb col = NERO) { piccola(cx - largo(c_.i5, n) / 2, y, n, col); };
        const auto targhetta = [&](const Rettangolo& r, const std::string& n) { centrata(r.x + r.w / 2, r.y + (r.h - 7) / 2 + 1, n, r.w - 14, AVORIO); };
        // l'architrave
        targhetta(po::TARGA_SISTEMA, "PULT RITM");
        for (int i = 0; i < po::SPIE; ++i) scrivi(po::spia(i).x + 18, 13, trc("stato", SPIE_[static_cast<std::size_t>(i)]), po::spia(i).w - 20);
        const std::string nomi[po::MOSTRE] = {tr("QUOTA M"), trc("stato", "ASSETTO"), tr("NODI"), trc("stato", "ACQUA T"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (int i = 0; i < po::MOSTRE; ++i) {
            const int prima = i == 0 ? po::spia(po::SPIE - 1).x + po::spia(po::SPIE - 1).w  : po::cifre(i - 1).x + po::cifre(i - 1).w + 6;
            a_destra(po::cifre(i).x - 7, 13, nomi[i], po::cifre(i).x - 7 - prima);
        }
        // il sinottico
        static constexpr const char* GRUPPI_[po::GRUPPI] = {"GAMMA", "TEMBR", "TAKT-T"};
        for (std::size_t i = 0; i < po::GRUPPI; ++i) targhetta(po::TARGA_GRUPPO[i], GRUPPI_[i]);
        piccola_c(po::strumento_x(0), po::STRUMENTO_Y + 25, trc("ritm", "POTENZA"));
        piccola_c(po::strumento_x(1), po::STRUMENTO_Y + 25, trc("ritm", "PRIMARIO"));
        piccola_c(po::strumento_x(1), po::STRUMENTO_Y + 9, "°C");
        piccola_c(po::strumento_x(0), po::STRUMENTO_Y + 9, "%");
        const std::string impianti[po::SISTEMI_] = {trc("ritm", "CALC. SONAR"), trc("ritm", "SCHIERA"), trc("ritm", "PERISCOPIO"), trc("ritm", "SONAR TIRO"), trc("ritm", "TURBINA"), trc("ritm", "ANTENNA"),
                                                    trc("ritm", "PIANI"), trc("ritm", "TIMONE"), trc("ritm", "REATTORE"), trc("ritm", "ARIA HP"), trc("ritm", "POMPE"), trc("ritm", "SONAR PRUA"), trc("ritm", "INERZIALE")};
        for (int i = 0; i < po::SISTEMI_; ++i) {
            const po::PuntoStato p = po::lampada(i);
            if (p.x < 754) piccola_c(p.x + (i == 8 ? 6 : 4), 162, impianti[i]);
            else piccola(p.x + 9, p.y - 4, impianti[i]);
        }
        for (int i = 0; i < po::AVARIE; ++i) {
            const Rettangolo r = po::avaria(i);
            const std::string n = trc("ritm", AVARIE_[static_cast<std::size_t>(i)]);
            const Font& f = largo(c_.i7, n) <= r.w - 6 ? c_.i7 : c_.i5;
            k.incidi(*base_, f, r.x + (r.w - largo(f, n)) / 2, r.y + (r.h - f.righe()) / 2, n, {150, 144, 126}, 1.0);
        }
        // il televisore e i quadranti
        for (int i = 0; i < po::CANALI; ++i) {
            const Rettangolo r = po::canale(i);
            const std::string n = i < po::OTSEK ? NUMERI[i] : trc("ritm", "AUTO");
            piccola_c(r.x + r.w / 2, r.y + 1, n, {170, 164, 146});
        }
        const std::string quadri[po::QUADRANTI] = {trc("stato", "QUOTA X100"), trc("stato", "ASSETTO"), trc("stato", "ARIA HP"), trc("stato", "BATTERIA")};
        for (int i = 0; i < po::QUADRANTI; ++i) centrata(po::quadrante_x(i), po::QUADRANTE_Y + po::QUADRANTE_R + 11, quadri[i], 62);
        const std::string sotto[po::QUADRANTI] = {trf("COLLAUDO {}", static_cast<int>(po::COLLAUDO_M)), trc("ritm", "GRADI"), trc("ritm", "BOMBOLE %"), trc("ritm", "RISERVA %")};
        for (int i = 0; i < po::QUADRANTI; ++i) piccola_c(po::quadrante_x(i), po::QUADRANTE_Y + po::QUADRANTE_R + 21, larga::entro(c_.i5, sotto[i], 64));
        // gli otsek e i sistemi
        targhetta(po::TARGA_OTSEK, "OTSEKI");
        targhetta(po::TARGA_SISTEMI, trc("stato", "SISTEMI, IN ORDINE DI RIPARAZIONE"));
    }
    std::memcpy(t.riga(0), base_->dati(), static_cast<std::size_t>(po::LARGO) * po::ALTO);
}

void StatoLargo::architrave_alfa(Tela& t, const StatoDanniLargo& s) const {
    static constexpr const char* COMANDI[po::SPIE] = {"stato_allagato", "stato_in_fiamme", "stato_pagina_3"};
    for (int i = 0; i < po::SPIE; ++i) {
        if (s.spie[static_cast<std::size_t>(i)] && std::fmod(s.tempo_s, 1.0) < (i == 2 ? 2.0 : 0.65)) consolle(false).posa(t, "spia" + std::to_string(i));
        area(po::spia(i), COMANDI[i]);
    }
    const long minuti = static_cast<long>(std::floor(s.ora_utc_s / 60.0));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld", minuti / 60 % 24, minuti % 60);
    const double a = std::clamp(std::round(s.assetto), -99.0, 99.0);
    const std::string valori[po::MOSTRE] = {fmt("%03.0f", std::clamp(s.quota_m, 0.0, 999.0)), a == 0.0 ? "0" : fmt("%+.0f", a), fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)),
                                            fmt(s.acqua_t < 99.95 ? "%.1f" : "%.0f", std::min(s.acqua_t, 9999.0)), ora, fmt("%.0f", std::min(s.compressione, 99.0))};
    for (int i = 0; i < po::MOSTRE; ++i) larga::lampade_a_cifre(t, c_, po::cifre(i), po::CIFRA_L, valori[i], gas);
}

// ------------------------------------------------------------------------------------------------- lo spaccato
void StatoLargo::spaccato_alfa(Tela& t, const StatoDanniLargo& s) const {
    if (!s.disegno) return;
    larga::Schermo q(t, c_, po::VETRO, fosf);
    s.disegno->disegna(t, po::SPACCATO, s.danni);
    t.imposta_ritaglio(po::VETRO);
    const int y = po::FASCIA.y - po::VETRO.y;
    t.rettangolo_pieno(po::FASCIA.x, po::FASCIA.y, po::FASCIA.w, po::FASCIA.h, 0);
    q.orizzontale(0, q.w - 1, y, fosf(0.30));
    const int n = std::min<int>(s.disegno->compartimenti(), static_cast<int>(s.squadre.porte.size()));
    const Font& f = c_.f57;
    for (int k = 0; k < n; ++k) {
        double x0 = 0.0, x1 = 0.0;
        if (!s.disegno->estensione(k, x0, x1)) continue;
        const int xa = s.disegno->x_tela(po::SPACCATO, x0) - po::VETRO.x, xb = s.disegno->x_tela(po::SPACCATO, x1) - po::VETRO.x;
        const int a = std::min(xa, xb), b = std::max(xa, xb);
        const auto& p = s.squadre.porte[static_cast<std::size_t>(k)];
        const double fumo = k < static_cast<int>(s.fumo.size()) ? s.fumo[static_cast<std::size_t>(k)] : 0.0;
        if (k == s.squadre.scelto) {
            q.pieno(a + 1, y + 1, b - a - 2, po::FASCIA.h - 2, fosf(0.24));
            q.orizzontale(a, b - 1, y - 1, GIALLO), q.verticale(a, y - 5, y - 1, GIALLO), q.verticale(b - 1, y - 5, y - 1, GIALLO);
        }
        q.verticale(a, y, y + po::FASCIA.h - 1, fosf(0.45)), q.verticale(b - 1, y, y + po::FASCIA.h - 1, fosf(0.45));
        // gli otsek sono stretti: il nome e i guai si danno il turno, un secondo e mezzo per uno
        std::vector<std::pair<std::string, int>> voci{{p.nome, -1}};
        const auto percento = [](double v) { return std::max(1, static_cast<int>(std::lround(v * 100.0))); };
        if (p.fuoco >= 0.005) voci.emplace_back(trf("FUOCO {}%", percento(p.fuoco)), ROSSO);
        if (p.acqua >= 0.0005) voci.emplace_back(trf("ACQUA {}%", percento(p.acqua)), CIANO);
        if (fumo >= 0.05) voci.emplace_back(trf("FUMO {}%", percento(fumo)), BIANCO_EGA);
        const auto& [testo, colore] = voci[static_cast<std::size_t>(std::floor(s.tempo_s / 1.5)) % voci.size()];
        const Font& fv = largo(f, testo) <= b - a - 6 ? f : c_.i5;
        const std::string z = larga::entro(fv, testo, b - a - 4);
        const int x = (a + b - largo(fv, z)) / 2;
        if (colore < 0) q.testo(fv, x, y + 3, z, 0.95);
        else q.colorato(fv, x, y + 3, z, static_cast<std::uint8_t>(colore));
        if (p.stato == PortaOtsek::Stato::chiuso || p.stato == PortaOtsek::Stato::in_chiusura) {   // le due paratie accese, la targa in alto
            const bool chiuso = p.stato == PortaOtsek::Stato::chiuso;
            const std::uint8_t col = chiuso ? ROSSO : GIALLO;
            const int alto = 26;
            for (int j = 0; j < 2; ++j) q.verticale(a + j, alto, po::SPACCATO.h - 6, col), q.verticale(b - 1 - j, alto, po::SPACCATO.h - 6, col);
            const std::string uno = chiuso ? std::string(tr("CHIUSO")) : trf("FUORI {} S", p.conto_s), due = p.uomini_dentro > 0 ? trf("{} DENTRO", p.uomini_dentro) : std::string();
            const int w = std::max(largo(f, uno), largo(f, due)) + 10, h = due.empty() ? 13 : 23, cx = std::clamp((a + b) / 2, w / 2 + 1, q.w - w / 2 - 1);
            q.pieno(cx - w / 2, alto, w, h, 0), q.bordo(cx - w / 2, alto, w, h, col);
            q.colorato(f, cx - largo(f, uno) / 2, alto + 2, uno, col);
            if (!due.empty()) q.colorato(f, cx - largo(f, due) / 2, alto + 12, due, BIANCO_EGA);
        }
        area({po::VETRO.x + a, po::VETRO.y, b - a, po::VETRO.h}, "stato_comp_" + std::to_string(k));
    }
}

// ------------------------------------------------------------------------------------------------- il sinottico
void StatoLargo::sinottico(Tela& t, const StatoDanniLargo& s) const {
    const ConsolleLarga& k = consolle(false);
    const auto lampada = [&](const std::string& colore, int da_x, int da_y, int x, int y) { k.posa(t, colore, x - da_x, y - da_y); };
    if (s.potenza > 0.01) {   // il metallo che gira nei due rami del primario, piu' svelto con la potenza
        const double passo = s.tempo_s * (4.0 + 22.0 * s.potenza);
        for (int i = 0; i < 24; ++i)
            if (static_cast<int>(std::floor(i - passo)) % 6 == 0) k.tingi(t, 664 + i, 128, PRIMARIO, 1.0), k.tingi(t, 687 - i, 156, PRIMARIO, 1.0);
    }
    for (int i = 0; i < po::SISTEMI_; ++i) {
        const po::PuntoStato p = po::lampada(i);
        const int g = grado(s.impianti[static_cast<std::size_t>(i)]);
        if (g < 2 || std::fmod(s.tempo_s, 1.0) < 0.65) lampada("impianto_" + std::to_string(g), po::lampada(0).x, po::lampada(0).y, p.x, p.y);   // rossa: lampeggia
        area(p.x < 754 ? Rettangolo{p.x - 16, p.y - 18, 34, 46} : Rettangolo{p.x - 8, p.y - 7, p.x == 776 ? 82 : 78, 15}, "stato_impianto_" + std::to_string(i));
    }
    const double v[po::STRUMENTI] = {s.potenza, (s.temperatura - po::TEMP_DA) / (po::TEMP_A - po::TEMP_DA)};
    for (int i = 0; i < po::STRUMENTI; ++i) larga::lancetta(t, k, po::strumento_x(i), po::STRUMENTO_Y, po::angolo_strumento(std::clamp(v[i], 0.0, 1.0)), -4.0, 14.0, i ? LACCA : NERO, 1.1);
    static constexpr const char* COMANDI[po::AVARIE] = {"stato_in_fiamme", "stato_in_fiamme", "stato_senz_aria", "stato_pagina_3", "stato_pagina_3", "stato_pagina_2"};
    for (int i = 0; i < po::AVARIE; ++i) {
        const auto q = static_cast<std::size_t>(i);
        const Rettangolo r = po::avaria(i);
        if (s.avarie[q] && std::fmod(s.tempo_s + 0.13 * i, 1.0) < 0.7) {
            const std::string n = trc("ritm", AVARIE_[q]);
            const Font& f = largo(c_.i7, n) <= r.w - 6 ? c_.i7 : c_.i5;
            k.posa(t, "avaria" + std::to_string(i));
            k.incidi(t, f, r.x + (r.w - largo(f, n)) / 2, r.y + (r.h - f.righe()) / 2, n, SU_LUCE, 1.0);
        }
        area(r, COMANDI[i]);
    }
}

// ------------------------------------------------------------------------------------------------- il televisore dei locali
void StatoLargo::televisore(Tela& t, const StatoDanniLargo& s) const {
    const ConsolleLarga& k = consolle(false);
    const Rettangolo& r = po::LENTE;
    const int scelto = s.squadre.scelto;
    for (int i = 0; i < po::CANALI; ++i) {   // il canale che si vede; AUTO quando segue da solo il piu' colpito
        const Rettangolo c = po::canale(i);
        if (i == po::OTSEK ? s.automatico : i == scelto) {
            const std::string n = i < po::OTSEK ? NUMERI[i] : trc("ritm", "AUTO");
            k.posa(t, "canale" + std::to_string(i));
            k.incidi(t, c_.i5, c.x + (c.w - largo(c_.i5, n)) / 2, c.y + 1, n, SU_LUCE, 1.0);
        }
        area(c, i < po::OTSEK ? "stato_canale_" + std::to_string(i) : "stato_lente");
    }
    double x0 = 0.0, x1 = 0.0;
    if (!s.disegno || !s.disegno->estensione(scelto, x0, x1)) return;
    const CompartimentoBattello* locale = s.danni.compartimenti && scelto >= 0 && scelto < static_cast<int>(s.danni.compartimenti->size()) ? &(*s.danni.compartimenti)[static_cast<std::size_t>(scelto)] : nullptr;
    const bool cieca = locale && (locale->distrutto || locale->imploso || (locale->volume > 0.0 && locale->acqua / locale->volume > 0.85));   // la telecamera e' sott'acqua
    const long quadro = static_cast<long>(std::floor(s.tempo_s * 12.0));
    const auto neve = [&](int x, int y) { const auto h = static_cast<std::uint32_t>(x * 374761393 + y * 668265263) ^ static_cast<std::uint32_t>(quadro * 2654435761L); return ((h ^ (h >> 13)) * 1274126177u >> 16) % 100u; };
    if (!cieca) s.disegno->disegna_dettaglio(t, r, s.danni, x0, x1);
    larga::Schermo q(t, c_, r, fosf);
    const int barra = static_cast<int>(std::fmod(s.tempo_s * 14.0, r.h + 40.0)) - 20;   // la barra del sincronismo che scorre
    const double fumo = locale ? std::clamp(locale->fumo, 0.0, 1.0) : 0.0;
    for (int y = 0; y < r.h; ++y) {
        std::uint8_t* riga = t.riga(r.y + y) + r.x;
        for (int x = 0; x < r.w; ++x) {
            int g = cieca ? static_cast<int>(neve(x / 2, y) / 12) : grigi_[riga[x]] - po::tv(0);
            if (!cieca && neve(x, y) < 3 + static_cast<unsigned>(fumo * 14.0)) ++g;
            if (y % 2) g -= g > 7 ? 2 : g > 2 ? 1 : 0;                                    // le righe
            if (y >= barra && y < barra + 14) ++g;
            const int bordo = std::min({x, r.w - 1 - x, y, r.h - 1 - y}), angolo = std::max(0, 5 - std::min(x, r.w - 1 - x)) + std::max(0, 5 - std::min(y, r.h - 1 - y));
            if (bordo < 2) --g;
            riga[x] = angolo > 6 ? std::uint8_t{0} : po::tv(std::clamp(g, 0, po::N_TV - 1));
        }
    }
    const Font& f = c_.f57;
    if (scelto < static_cast<int>(s.squadre.porte.size())) {   // il titolista della telecamera
        const auto sovra = [&](int x, int y, const std::string& z) { q.pieno(x - 2, y - 1, largo(f, z) + 4, 11, tv(0.0)), q.colorato(f, x, y, z, tv(1.0)); };
        sovra(7, 5, trf("CANALE {}", scelto + 1) + "  " + s.squadre.porte[static_cast<std::size_t>(scelto)].nome);
        const std::string z = s.automatico ? trc("stato", "IL PIÙ COLPITO") : trc("stato", "SCELTO A MANO");
        sovra(q.w - 7 - largo(f, z), 5, z);
        if (cieca) { const std::string n = trc("ritm", "TELECAMERA PERSA"); sovra((q.w - largo(f, n)) / 2, q.h / 2 - 4, n); }
    }
    area(r, "stato_lente");
}

void StatoLargo::quadranti_alfa(Tela& t, const StatoDanniLargo& s) const {
    const ConsolleLarga& k = consolle(false);
    const double assetto = std::clamp(s.assetto, -32.0, 32.0);
    const double gradi[po::QUADRANTI] = {po::angolo_quota(std::clamp(s.quota_m, 0.0, po::FONDO_QUOTA_M)), posti_stato::angolo_assetto(assetto),
                                         posti_stato::angolo_frazione(std::clamp(s.aria, 0.0, 1.0)), posti_stato::angolo_frazione(std::clamp(s.batteria, 0.0, 1.0))};
    for (int i = 0; i < po::QUADRANTI; ++i) {
        const double cx = po::quadrante_x(i), cy = po::QUADRANTE_Y;
        if (i == posti_stato::Q_ASSETTO) {   // il battello di fianco, la prua a destra; l'indice rosso sulla scala
            larga::lancetta(t, k, cx, cy, 90.0 - assetto, -15.0, 16.0, NERO, 2.8);
            larga::lancetta(t, k, cx, cy, -assetto, 0.0, 6.5, NERO, 2.4);   // la vela
            larga::lancetta(t, k, cx, cy, gradi[i], 18.0, 25.0, LACCA, 1.4);
        } else {
            larga::lancetta(t, k, cx, cy, gradi[i], -7.0, 21.0, NERO, 1.5);
            for (int y = -3; y <= 2; ++y) for (int x = -3; x <= 2; ++x) if (std::hypot(x + 0.5, y + 0.5) < 2.9) k.tingi(t, static_cast<int>(cx) + x, static_cast<int>(cy) + y, {60, 60, 60}, 1.0);
        }
    }
}

// ------------------------------------------------------------------------------------------------- gli otsek
void StatoLargo::otsek(Tela& t, const StatoDanniLargo& s) const {
    const ConsolleLarga& k = consolle(false);
    using S = PortaOtsek::Stato;
    const auto scritta = [&](const Rettangolo& r, const std::string& z, Rgb ink) {
        const Font& f = sceglie(z, r.w - 4);
        k.incidi(t, f, r.x + (r.w - largo(f, z)) / 2, r.y + (r.h - f.righe()) / 2, z, ink, 1.0);
    };
    const int n = std::min<int>(po::OTSEK, static_cast<int>(s.squadre.porte.size()));
    for (int c = 0; c < n; ++c) {
        const auto i = static_cast<std::size_t>(c);
        const auto& p = s.squadre.porte[i];
        const std::string sc = std::to_string(c);
        const bool pericolo = p.acqua >= 0.0005 || p.fuoco >= 0.005;
        const Rettangolo rn = po::nome_otsek(c), rp = po::porta(c);
        if (pericolo && std::fmod(s.tempo_s, 1.0) < 0.65) k.posa(t, "nome" + sc + "_1"), scritta(rn, p.nome, SU_LUCE);
        else if (c == s.squadre.scelto) k.posa(t, "nome" + sc + "_0"), scritta(rn, p.nome, SU_LUCE);
        else scritta(rn, p.nome, {188, 182, 160});
        area({rn.x, rn.y, rn.w, 98}, "stato_comp_" + sc);
        // i livelli: otto lampade, un ottavo per una; l'ossigeno ha il fondo scala al 21% e cambia colore quando manca
        const double v[po::LIVELLI] = {p.acqua, p.fuoco, s.fumo[i], p.ossigeno / 0.21};
        for (int l = 0; l < po::LIVELLI; ++l) {
            const int accese = v[l] <= 0.0005 ? 0 : std::clamp(static_cast<int>(std::lround(v[l] * po::LAMPADE)), 1, po::LAMPADE);
            const std::string pezzo = l < posti_stato::L_OSSIGENO || p.ossigeno >= 0.17 ? "livello_" + std::to_string(l) : p.ossigeno >= 0.12 ? "livello_31" : "livello_32";
            const po::PuntoStato da = po::lampada_livello(0, l, 3);
            for (int j = 0; j < accese; ++j) {
                if (l == posti_stato::L_FUOCO && j == accese - 1 && std::fmod(s.tempo_s * 3.0 + c, 1.0) > 0.7) continue;   // la fiamma tremola
                const po::PuntoStato q = po::lampada_livello(c, l, j);
                k.posa(t, pezzo, q.x - da.x, q.y - da.y);
            }
        }
        // le squadre: verde chi ripara, ambra chi tampona o spegne, blu chi pompa
        for (int j = 0; j < std::min<int>(po::SQUADRE, static_cast<int>(s.al_lavoro[i].size())); ++j)
            k.posa(t, "squadra_" + std::to_string(static_cast<int>(s.al_lavoro[i][static_cast<std::size_t>(j)])), po::squadra(c, j).x - po::squadra(0, 0).x, 0);
        // le porte
        if (p.stato == S::chiuso) k.posa(t, "porta" + sc + "_2"), scritta(rp, p.uomini_dentro > 0 ? trf("{} DENTRO", p.uomini_dentro) : std::string(trc("porte", "CHIUSO")), AVORIO);
        else if (p.stato == S::in_chiusura) {
            if (std::fmod(s.tempo_s, 0.6) < 0.42) k.posa(t, "porta" + sc + "_1");
            scritta(rp, trf("{} S", p.conto_s), NERO);
        } else scritta(rp, p.stato == S::comando ? trc("porte", "COMANDO") : trc("porte", "APERTO"), c == po::COMANDO ? AVORIO : NERO);
        if (p.stato != S::comando) area({rp.x - 3, rp.y - 3, rp.w + 6, rp.h + 6}, "stato_porta_" + sc);
    }
}

// ------------------------------------------------------------------------------------------------- i sistemi, a scarica di gas
void StatoLargo::registro_sistemi(Tela& t, const StatoDanniLargo& s) const {
    larga::Schermo q(t, c_, po::VETRO_SISTEMI, gas);
    const Font& f = c_.f57;
    q.testo(c_.i5, COL_NOME, 0, trf("{} SQUADRE, {} LIBERE", s.squadre.squadre, s.squadre.libere), s.squadre.libere ? 0.62 : 0.95);
    q.testo(c_.i5, COL_BARRA, 0, trc("stato", "EFFICIENZA"), 0.62);
    q.testo(c_.i5, q.w - 4 - largo(c_.i5, trc("stato", "SQUADRE")), 0, trc("stato", "SQUADRE"), 0.62);
    const int n = std::min<int>(static_cast<int>(s.squadre.righe.size()), po::SISTEMI_);
    for (int i = 0; i < n; ++i) {
        const auto& r = s.squadre.righe[static_cast<std::size_t>(i)];
        const int y = po::PRIMO_SISTEMA + i * po::RIGA_SISTEMA, per = static_cast<int>(std::lround(r.efficienza * 100.0));
        const bool scelto = i == s.squadre.cursore, guasto = per < 50, spento = guasto && std::fmod(s.tempo_s, 1.0) > 0.65;
        if (scelto) q.pieno(1, y, q.w - 2, po::RIGA_SISTEMA, gas(0.22));
        const double forza = per < 100 ? (spento ? 0.5 : 1.0) : scelto ? 0.9 : 0.6;   // un colore solo: il guasto e' piu' vivo e lampeggia
        const std::string posto = std::to_string(i + 1), v = std::to_string(per) + "%";
        q.testo(f, 14 - largo(f, posto), y - 1, posto, scelto ? 0.95 : 0.45);
        std::string nome = r.nome;
        for (auto& ch : nome) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        const Font& fn = largo(f, nome) <= COL_BARRA - COL_NOME - 4 ? f : c_.i5;
        q.testo(fn, COL_NOME, y - 1, larga::entro(fn, nome, COL_BARRA - COL_NOME - 4), forza);
        // la barra: piena quanto rende, tratteggiata fin dove si puo' riparare, un fermo dove finisce per sempre
        const int piena = static_cast<int>(std::lround(std::clamp(r.efficienza, 0.0, 1.0) * BARRA_L)), limite = static_cast<int>(std::lround(std::clamp(r.massimo, 0.0, 1.0) * BARRA_L));
        for (int x = 0; x < BARRA_L; ++x)
            for (int j = 1; j < po::RIGA_SISTEMA - 1; ++j) q.punto(COL_BARRA + x, y + j, x < piena ? (x % 6 == 5 ? std::uint8_t{0} : gas(per < 100 ? 0.95 : 0.62)) : x < limite ? ((x + j) % 3 ? std::uint8_t{0} : gas(0.4)) : gas(0.0));
        if (limite < BARRA_L) q.verticale(COL_BARRA + limite, y + 1, y + po::RIGA_SISTEMA - 1, gas(1.0));
        q.testo(f, COL_PERCENTO - largo(f, v), y - 1, v, forza);
        for (int j = 0; j < std::min(r.squadre, po::SQUADRE); ++j) {   // chi ci lavora: una figurina per squadra
            const int x = COL_SQUADRE + 8 + j * 11, passo = std::fmod(s.tempo_s + j * 0.3, 0.8) < 0.4 ? 0 : 1;
            const std::uint8_t col = gas(1.0);
            q.pieno(x + 1, y + 1, 2, 2, col), q.orizzontale(x - 1, x + 4, y + 4, col), q.pieno(x + 1, y + 3, 2, 3, col);
            q.verticale(x + passo, y + 6, y + 7, col), q.verticale(x + 3 - passo, y + 6, y + 7, col);
        }
        area(po::riga_sistema(i), "stato_sistema_" + std::to_string(i));
    }
}

void StatoLargo::disegna_alfa(Tela& t, const StatoDanniLargo& s) const {
    base_alfa(t);
    architrave_alfa(t, s);
    spaccato_alfa(t, s);
    t.togli_ritaglio();
    sinottico(t, s);
    televisore(t, s);
    t.togli_ritaglio();
    quadranti_alfa(t, s);
    otsek(t, s);
    registro_sistemi(t, s);
    {
        larga::Schermo q(t, c_, po::SCHERMO, fosf);
        larga::foglio(q, s.linguette, s.righe, "stato_pagina_", [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
    }
    tasti(t, s);
    finale(t, s, po::VETRO);
}

}  // namespace m688
