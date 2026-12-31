#include "carta_larga.hpp"

#include <cstring>
#include <stdexcept>

#include "carta.hpp"
#include "carta_alfa_posti.hpp"
#include "grafica/carta_vga.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

using namespace posti_carta;
using larga::largo;
using Rgb = ConsolleLarga::Rgb;

namespace {

constexpr larga::Rampa fosf{I_FOSFORO, N_FOSFORO}, rosso{I_ROSSO, N_ROSSO};

std::string gradi(double g, bool latitudine) {   // 62°10.4N, 006°50.1W
    const double a = std::fabs(g);
    int interi = static_cast<int>(a), decimi = static_cast<int>(std::lround((a - interi) * 600.0));
    if (decimi == 600) ++interi, decimi = 0;
    char b[32];
    std::snprintf(b, sizeof b, latitudine ? "%02d-%02d.%d" : "%03d-%02d.%d", interi, decimi / 10, decimi % 10);
    return b;
}

// i colori del foglio: quelli che la carta usa, su cui si cerca l'ombra
bool del_foglio(int i) { return i < 16 || (i >= 48 && i < 80) || (i >= 96 && i < 144) || (i >= 199 && i < 232); }

}  // namespace

CartaLarga::CartaLarga(const std::string& dati, BattelloTema battello)
    : alfa_(battello == BattelloTema::alfa), po_(alfa_ ? posti_sozh::POSTI : DEL_688), c_(larga::Caratteri::carica(dati)) {
    const std::vector<std::uint8_t> indici(COLORI_CONSOLLE.begin(), COLORI_CONSOLLE.end());
    giorno_ = std::make_shared<ConsolleLarga>(ConsolleLarga::carica(dati + (alfa_ ? "/consolle/carta_alfa.con" : "/consolle/carta_688_giorno.con"), indici));
    notte_ = alfa_ ? giorno_ : std::make_shared<ConsolleLarga>(ConsolleLarga::carica(dati + "/consolle/carta_688_notte.con", indici));
    if (alfa_) stampino_ = Font::carica(dati + "/font/stampino_urss_7.fnt");
    for (const auto& k : {giorno_, notte_})
        if (k->larghezza() != LARGO || k->altezza() != ALTO) throw std::runtime_error("consolle della carta: misure inattese");
}

void CartaLarga::area(Rettangolo r, std::string comando) const {
    if (aree_ && !comando.empty()) aree_->push_back({r.x, r.y, r.w, r.h, std::move(comando)});
}

void CartaLarga::premi(int tasto) const {
    if (tasto < 0 || tasto > TASTI) return;
    premuto_ = tasto;
    premuto_ancora_ = 7;
}

CartaLarga::Tocco CartaLarga::tocco(int x, int y) const {
    const auto dentro = [&](const Rettangolo& r) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; };
    if (dentro(po_.carta)) return {Zona::carta, 0, 0};
    if (dentro(po_.schermo)) return {Zona::schermo, 0, 0};
    for (int k = 0; k < 2; ++k) {
        const Rettangolo m = po_.manopola(k), d = po_.display_pomelli[static_cast<std::size_t>(k)];
        if (dentro({m.x - 4, m.y - 4, m.w + 8, d.y + d.h - m.y + 4})) return {Zona::manopola, k, x < po_.manopola_x[static_cast<std::size_t>(k)] ? -1 : 1};
    }
    return {};
}

// ------------------------------------------------------------------------------------------------- i 256 colori
void CartaLarga::palette(Palette& p, StileCarta stile, bool notte, bool pagina_fondale) const {
    static constexpr int EGA[16][3] = {{0, 0, 0},    {0, 0, 170},   {0, 170, 0},   {0, 170, 170},  {170, 0, 0},   {170, 0, 170},  {170, 85, 0},   {170, 170, 170},
                                       {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85}, {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    for (int i = 0; i < 16; ++i) p.imposta(i, static_cast<std::uint8_t>(EGA[i][0]), static_cast<std::uint8_t>(EGA[i][1]), static_cast<std::uint8_t>(EGA[i][2]));
    applica_palette_carta(p, stile);
    applica_palette_rilievo(p, stile);
    if (notte)   // le matite e i segni, che sono anche i colori sul vetro: un po' piu' spenti e caldi
        for (int i = 1; i < 16; ++i) {
            const auto c = p.rgb(i);
            p.imposta(i, static_cast<std::uint8_t>(c[0] * 0.94), static_cast<std::uint8_t>(c[1] * 0.74), static_cast<std::uint8_t>(c[2] * 0.68));
        }
    if (notte)   // la lampada rossa sul foglio: tutto piu' scuro, i freddi di piu'; i colori si distinguono ancora
        for (int i = 16; i < 256; ++i)
            if (del_foglio(i)) {
                const auto c = p.rgb(i);
                const double l = 0.30 * c[0] + 0.55 * c[1] + 0.15 * c[2];
                p.imposta(i, static_cast<std::uint8_t>(std::min(255.0, c[0] * 0.42 + l * 0.34)), static_cast<std::uint8_t>(c[1] * 0.52), static_cast<std::uint8_t>(c[2] * 0.55));
            }
    if (pagina_fondale) {   // il quadro del fondale porta i suoi colori (16-47) al posto della terra
        Palette tema;
        applica_tema(tema, tema_consolle(alfa_ ? BattelloTema::alfa : BattelloTema::usa688, 1.0));
        for (int i = 0; i < 32; ++i) {
            const auto c = tema.rgb(16 + i);
            p.imposta(48 + i, c[0], c[1], c[2]);
        }
    }
    larga::rampa_colori(p, I_FOSFORO, N_FOSFORO, {{5, 16, 20}, {10, 62, 68}, {26, 146, 142}, {92, 226, 204}, {226, 255, 244}});
    if (alfa_) larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{40, 14, 6}, {140, 46, 10}, {255, 130, 36}, {255, 222, 170}});   // il gas delle lampade a cifre
    else larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{26, 4, 6}, {92, 12, 14}, {238, 44, 34}, {255, 178, 150}});
    consolle(notte).applica(p);
}

// ------------------------------------------------------------------------------------------------- il tavolo
void CartaLarga::base(Tela& t, const StatoCartaLarga& s) const {
    const std::string chiave = std::string(inglese() ? "en" : "it") + (s.notte ? "n" : "g");
    const bool nuova = !base_ || base_chiave_ != chiave;
    if (nuova) {
        base_chiave_ = chiave;
        base_.emplace(LARGO, ALTO);
        const ConsolleLarga& k = consolle(s.notte);
        k.posa(*base_, "sfondo");
        if (alfa_) base_alfa(k);
    }
    if (!alfa_ && nuova) {
        const ConsolleLarga& k = consolle(s.notte);
        const auto centrata = [&](const Font& f, int cx, int y, const std::string& x, Rgb col, double forza) { k.incidi(*base_, f, cx - largo(f, x) / 2, y, x, col, forza); };
        const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        const Rgb scuro = s.notte ? Rgb{20, 8, 8} : Rgb{28, 32, 38}, chiaro = s.notte ? Rgb{255, 150, 120} : Rgb{226, 228, 220};
        const std::string titolo = trc("carta", "CARTEGGIO");
        const Font& ft = sceglie(titolo, TARGA_SISTEMA.w - 18);
        centrata(ft, TARGA_SISTEMA.x + TARGA_SISTEMA.w / 2, TARGA_SISTEMA.y + (TARGA_SISTEMA.h - ft.righe()) / 2 + 1, titolo, chiaro, 0.95);
        const char* spie[SPIE] = {trc("carta", "PILOTA"), trc("carta", "PUNTO NAVE"), trc("carta", "FONDALE")};
        for (int i = 0; i < SPIE; ++i) {
            const Font& f = sceglie(spie[i], spia(i).w - 6);
            centrata(f, spia(i).x + spia(i).w / 2, spia(i).y + (19 - f.righe()) / 2, spie[i], s.notte ? Rgb{190, 96, 80} : Rgb{150, 168, 156}, 1.0);
        }
        const std::string nomi[] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), "LAT", "LON", trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (std::size_t i = 0; i < DISPLAY.size(); ++i) {
            const int prima = i == 0 ? spia(SPIE - 1).x + spia(SPIE - 1).w : DISPLAY[i - 1].x + DISPLAY[i - 1].w, posto = DISPLAY[i].x - 5 - prima - 3;
            const Font& f = sceglie(nomi[i], posto);
            k.incidi(*base_, f, DISPLAY[i].x - 5 - largo(f, nomi[i]), 7 + (19 - f.righe()) / 2, nomi[i], scuro, 0.95);
        }
        centrata(c_.i7, MOBILE.x + MOBILE.w / 2, MOBILE.y + MOBILE.h - 14, trc("carta", "PLOTTAGGIO"), s.notte ? Rgb{220, 110, 90} : Rgb{206, 210, 206}, 0.85);
        // l'ecoscandaglio: la sigla, e che cosa segna il display
        const std::string sotto = trc("carta", "SOTTO CHIGLIA");
        const Font& fs = sceglie(sotto, DISPLAY_ECO.x - ECO.x - 10);
        k.incidi(*base_, c_.i7, ECO.x + 9, DISPLAY_ECO.y, "AN/BQN-17", scuro, 0.95);
        k.incidi(*base_, fs, ECO.x + 9, DISPLAY_ECO.y + 11, sotto, scuro, 0.85);
        const char* manopole[] = {trc("carta", "SCALA"), trc("carta", "MINUTI")};
        for (std::size_t i = 0; i < MANOPOLA_X.size(); ++i) centrata(sceglie(manopole[i], 44), MANOPOLA_X[i], MANOPOLA_Y + MANOPOLA_R + 9, manopole[i], scuro, 0.95);
    }
    for (int y = 0; y < ALTO; ++y) std::memcpy(t.riga(y), base_->dati() + static_cast<std::size_t>(y) * LARGO, LARGO);
}

void CartaLarga::architrave(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const char* nomi[SPIE] = {trc("carta", "PILOTA"), trc("carta", "PUNTO NAVE"), trc("carta", "FONDALE")};
    static constexpr const char* COMANDI[SPIE] = {"pilota_automatico", "punto_nave", "quadro_fondale"};
    for (int i = 0; i < SPIE; ++i) {
        const Rettangolo r = spia(i);
        if (s.spie[static_cast<std::size_t>(i)]) {
            k.posa(t, "spia" + std::to_string(i));
            const Font& f = largo(c_.i7, nomi[i]) <= r.w - 6 ? c_.i7 : c_.i5;
            k.incidi(t, f, r.x + r.w / 2 - largo(f, nomi[i]) / 2, r.y + (r.h - f.righe()) / 2, nomi[i], {8, 18, 14});
        }
        area(r, COMANDI[i]);
    }
    const long sec = static_cast<long>(std::floor(s.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % 24, sec / 60 % 60, sec % 60);
    const std::string lat = s.dove ? gradi(s.dove->first, true) + (s.dove->first >= 0 ? "N" : "S") : "--", lon = s.dove ? gradi(s.dove->second, false) + (s.dove->second >= 0 ? "E" : "W") : "--";
    const std::string valori[] = {larga::fmt("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), larga::fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)),
                                  larga::fmt("%03.0f", std::max(0.0, s.quota_m)), lat, lon, ora, larga::fmt("%.0f", s.compressione)};
    for (std::size_t i = 0; i < DISPLAY.size(); ++i) {
        const Rettangolo& r = DISPLAY[i];
        if (i != LATITUDINE && i != LONGITUDINE) { larga::sette_segmenti(t, c_, r, valori[i], rosso); continue; }
        // i gradi: le cifre a segmenti, l'emisfero col font degli schermi
        const std::string cifre = valori[i].substr(0, valori[i].size() - (s.dove ? 1 : 0)), lettera = s.dove ? valori[i].substr(valori[i].size() - 1) : "";
        const Font& f = largo(c_.c6, cifre) + 9 <= r.w - 2 ? c_.c6 : c_.c5;
        const int w = largo(f, cifre) + (lettera.empty() ? 0 : 9), x = r.x + (r.w - w) / 2;
        f.scrivi_toni(t, x, r.y + (r.h - f.righe()) / 2, cifre, {rosso(0.14), rosso(0.82), rosso(0.95)}, 1, f.spazio_predefinito());
        c_.f57.scrivi(t, x + w - 6, r.y + 7, lettera, rosso(0.82), 1, c_.f57.spazio_predefinito());
    }
}

void CartaLarga::cifre(Tela& t, Rettangolo r, const std::string& valore) const {
    if (alfa_) larga::lampade_a_cifre(t, c_, r, posti_sozh::CIFRA_L, valore, rosso);
    else larga::sette_segmenti(t, c_, r, valore, rosso);
}

void CartaLarga::vassoio(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    for (int i = 0; i < ATTREZZI; ++i) {
        const auto& a = s.attrezzi[static_cast<std::size_t>(i)];
        const Rettangolo r = po_.scomparto(i);
        const bool via = a.luce != StatoCartaLarga::spento;
        if (via && i != CRONOMETRO) k.posa(t, "via" + std::to_string(i));
        const std::string x = a.lettera.empty() ? a.nome : a.lettera + "  " + a.nome;
        const Font& f = largo(c_.i7, x) <= r.w - 4 ? c_.i7 : c_.i5;
        k.incidi(t, f, r.x + (r.w - largo(f, x)) / 2, TARGHETTE.y + (TARGHETTE.h - f.righe()) / 2 + 1, x,
                 via ? Rgb{255, 196, 88} : s.notte ? Rgb{255, 150, 120} : Rgb{226, 228, 220}, via ? 1.0 : 0.92);
        area({r.x, r.y, r.w, TARGHETTE.y + TARGHETTE.h - r.y}, a.comando);
    }
    // il cronometro: la lancetta lunga i secondi, la corta i minuti
    const auto lancetta = [&](double giro, double lunga, double coda, Rgb col) {
        const double a = giro * 2.0 * PI;
        for (double q = -coda; q <= lunga; q += 0.5)
            k.tingi(t, static_cast<int>(std::lround(po_.crono_x + std::sin(a) * q)), static_cast<int>(std::lround(po_.crono_y - std::cos(a) * q)), col, 1.0);
    };
    const double q = std::max(0.0, s.cronometro_s);
    lancetta(std::fmod(q / 3600.0, 1.0), 6.0, 0.0, {24, 28, 36});
    lancetta(std::fmod(std::floor(q) / 60.0, 1.0), 10.0, 3.0, {176, 22, 18});
}

void CartaLarga::tasti(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (premuto_ancora_ > 0) --premuto_ancora_;
    for (int i = 0; i <= TASTI; ++i) {
        const Rettangolo r = i < TASTI ? po_.tasto(i) : po_.centra;
        const StatoCartaLarga::Tasto centra{"", trc("carta", "CENTRA"), "", "carta_centra", s.spostata ? StatoCartaLarga::avviso : StatoCartaLarga::spento};
        const auto& x = i < TASTI ? s.tasti[static_cast<std::size_t>(i)] : centra;
        const bool giu = premuto_ancora_ > 0 && premuto_ == i;
        const char* stato = giu ? "_premuto" : x.luce == StatoCartaLarga::acceso ? "_acceso" : x.luce == StatoCartaLarga::avviso ? "_ambra" : nullptr;
        if (stato) k.posa(t, "tasto" + std::to_string(i) + stato);
        if (x.nome.empty()) continue;
        const int dy = giu ? 1 : 0;
        const bool scuro = alfa_ && i >= 6 && (x.luce == StatoCartaLarga::spento || giu);   // i cappucci neri dell'Alfa, e CENTRA rosso
        const Rgb ink = scuro ? Rgb{244, 236, 224} : x.luce != StatoCartaLarga::spento && !giu ? Rgb{6, 16, 18} : Rgb{18, 14, 18};
        const int xl = x.lettera.empty() ? 0 : largo(c_.i5, x.lettera) + 3;
        if (!x.lettera.empty()) k.incidi(t, c_.i5, r.x + 4, r.y + 2 + dy, x.lettera, ink, 0.85);
        const Font& fn = largo(c_.i7, x.nome) <= r.w - 8 - 2 * xl ? c_.i7 : c_.i5;
        k.incidi(t, fn, r.x + (r.w - largo(fn, x.nome)) / 2 + (2 * xl + largo(fn, x.nome) > r.w - 8 ? xl / 2 : 0), r.y + (x.sotto.empty() ? (r.h - fn.righe()) / 2 - 1 : 2) + dy, x.nome, ink, 1.0);
        if (!x.sotto.empty()) {
            const Font& fs = largo(c_.i7, x.sotto) <= r.w - 8 ? c_.i7 : c_.i5;
            k.incidi(t, fs, r.x + (r.w - largo(fs, x.sotto)) / 2, r.y + 11 + (&fs == &c_.i5 ? 1 : 0) + dy, x.sotto, ink, 0.80);
        }
        area({r.x - 1, r.y - 1, r.w + 2, r.h + 2}, x.comando);
    }
}

// La carta termica: il pennino brucia il fondo, il piu' recente a destra
void CartaLarga::ecoscandaglio(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const Rettangolo p{po_.carta_eco.x + 2, po_.carta_eco.y + 6, po_.carta_eco.w - 4, po_.carta_eco.h - 12};
    double massimo = 0.0;
    for (const auto& [fa, m] : s.sondaggi) massimo = std::max(massimo, m);
    double scala = 50.0;
    while (scala < massimo * 1.05) scala *= 2.0;
    const Rgb inchiostro = s.notte ? Rgb{40, 6, 6} : Rgb{38, 26, 22};
    for (const auto& [fa, m] : s.sondaggi) {
        const int x = p.x + p.w - 3 - static_cast<int>(fa / s.eco_finestra_s * (p.w - 4));
        if (x < p.x) continue;
        if (m < 0.0) { for (int j = 0; j < 4; ++j) k.tingi(t, x, p.y + p.h - 1 - j, inchiostro, 0.45); continue; }
        const int y = p.y + static_cast<int>(m / scala * (p.h - 4));
        for (int i = 0; i < 3; ++i) k.tingi(t, x + i, y, inchiostro, 1.0), k.tingi(t, x + i, y + 1, inchiostro, i == 1 ? 1.0 : 0.7);
        for (int j = 2; j < 9 && y + j < p.y + p.h; ++j) for (int i = 0; i < 3; ++i) if ((i + j + x) % 2) k.tingi(t, x + i, y + j, inchiostro, 0.62 - 0.07 * j);   // la riverberazione
    }
    k.incidi(t, c_.i5, p.x + 2, p.y + 2, "0", inchiostro, 0.8);
    k.incidi(t, c_.i5, p.x + 2, p.y + p.h - 7, larga::fmt("%.0f M", scala), inchiostro, 0.8);
    const double ultimo = s.sondaggi.empty() ? -1.0 : s.sondaggi.back().second;
    cifre(t, po_.display_eco, ultimo < 0.0 ? "---" : larga::fmt("%.0f", std::min(ultimo, 9999.0)));
    area(po_.eco, "carta_eco");
}

void CartaLarga::manopole(Tela& t, const StatoCartaLarga& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const double frazioni[] = {(s.fattore - 1) / 25.0, (s.minuti - 1) / 98.0};
    for (int i = 0; i < 2; ++i) k.posa(t, "manopola" + std::to_string(i) + "_" + std::to_string(std::clamp(static_cast<int>(std::lround(frazioni[i] * (SCATTI - 1))), 0, SCATTI - 1)));
    cifre(t, po_.display_pomelli[0], larga::fmt("%02.0f", s.fattore));
    cifre(t, po_.display_pomelli[1], larga::fmt("%02.0f", s.minuti));
}

// ------------------------------------------------------------------------------------------------- lo schermo
void CartaLarga::schermo(Tela& t, const StatoCartaLarga& s) const {
    larga::Schermo q(t, c_, po_.schermo, fosf);
    larga::foglio(q, s.linguette, s.righe, "carta_pagina_", [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
}

// Il bordo di legno sta piu' in alto del foglio: in alto e a sinistra gli fa ombra
void CartaLarga::ombra_del_bordo(Tela& t, const StatoCartaLarga& s) const {
    const std::string chiave = std::to_string(static_cast<int>(s.stile)) + (s.notte ? "n" : "g") + (s.pagina_fondale ? "f" : "");
    if (ombra_chiave_ != chiave) {
        ombra_chiave_ = chiave;
        Palette p;
        palette(p, s.stile, s.notte, s.pagina_fondale);
        for (std::size_t grado = 0; grado < 2; ++grado)
            for (int i = 0; i < 256; ++i) {
                ombre_[grado][static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(i);
                if (!del_foglio(i)) continue;
                const auto c = p.rgb(i);
                const double k = grado ? 0.50 : 0.76;
                double dmin = 1e18;
                for (int j = 0; j < 256; ++j) {
                    if (!del_foglio(j)) continue;
                    const auto b = p.rgb(j);
                    const double dr = b[0] - c[0] * k, dg = b[1] - c[1] * k, db = b[2] - c[2] * k, d = 0.30 * dr * dr + 0.55 * dg * dg + 0.15 * db * db;
                    if (d < dmin) dmin = d, ombre_[grado][static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(j);
                }
            }
    }
    const Rettangolo& r = po_.carta;
    for (int y = 0; y < r.h; ++y) {
        std::uint8_t* riga = t.riga(r.y + y) + r.x;
        const int fin = y < 5 ? r.w : 4;
        for (int x = 0; x < fin; ++x) {
            const int d = std::min(x * 5 / 4, y);   // 0 al bordo
            riga[x] = ombre_[d < 2 ? 1 : 0][riga[x]];
        }
    }
}

void CartaLarga::disegna(Tela& t, const StatoCartaLarga& s, const std::function<void(Tela&)>& foglio, std::vector<AreaAttiva>* aree) const {
    if (t.larghezza() != LARGO || t.altezza() != ALTO) throw std::runtime_error("la postazione Carta vuole una tela 960x540");
    aree_ = aree;
    t.togli_ritaglio();
    base(t, s);
    foglio(t);
    t.togli_ritaglio();
    ombra_del_bordo(t, s);
    for (int k = 0; k < 4 && !alfa_ && !s.pagina_fondale; ++k) consolle(s.notte).posa(t, "nastro" + std::to_string(k));
    if (alfa_) {
        carrello_alfa(t, s);
        architrave_alfa(t, s);
        contatori_alfa(t, s);
    } else architrave(t, s);
    vassoio(t, s);
    tasti(t, s);
    ecoscandaglio(t, s);
    manopole(t, s);
    schermo(t, s);
    larga::striscia(t, c_, STRISCIA, s.messaggi, fosf);
    if (s.registro) larga::registro(t, c_, {po_.carta.x + 14, po_.carta.y + 20, po_.carta.w - 28, 286}, *s.registro, fosf);
    aree_ = nullptr;
}

}  // namespace m688
