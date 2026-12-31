#include "stato_largo.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "stato_alfa_posti.hpp"

namespace m688 {

using namespace posti_stato;
using larga::largo;

namespace {

using Rgb = ConsolleLarga::Rgb;
constexpr larga::Rampa fosf{I_FOSFORO, N_FOSFORO}, rosso{I_ROSSO, N_ROSSO}, verde{I_VERDE, N_VERDE};
constexpr Rgb ARANCIO{255, 128, 40}, BIANCO{236, 232, 214}, SU_LUCE{8, 18, 14};
constexpr std::uint8_t GIALLO = 14, ROSSO = 12, VERDE = 10, CIANO = 11, BIANCO_EGA = 15;

const std::array<const char*, SPIE> SPIE_{N_("ALLAGAMENTO"), N_("INCENDIO"), "SCRAM"};
// le colonne del vetro dei sistemi, dal bordo
constexpr int COL_NOME = 18, COL_BARRA = 148, BARRA_L = 66, COL_PERCENTO = 246, COL_SQUADRE = 252;

std::string conto(int s) {
    char b[16];
    std::snprintf(b, sizeof b, "%d:%02d", s / 60, s % 60);
    return b;
}

}  // namespace

StatoLargo::StatoLargo(const std::string& dati, BattelloTema battello) : c_(larga::Caratteri::carica(dati)), alfa_(battello == BattelloTema::alfa) {
    const std::string nome = dati + "/consolle/stato_";
    if (alfa_) {   // il posto centrale dell'Alfa tiene la luce bianca anche di notte; i primi colori sono i grigi del televisore
        const std::vector<std::uint8_t> indici(COLORI_CONSOLLE.begin() + posti_ritm::N_TV, COLORI_CONSOLLE.end());
        giorno_ = notte_ = std::make_shared<ConsolleLarga>(ConsolleLarga::carica(nome + "alfa.con", indici));
        stampino_ = Font::carica(dati + "/font/stampino_urss_7.fnt");
        Palette p;
        palette_alfa(p);
        for (int i = 0; i < 256; ++i) {
            const auto c = p.rgb(i);
            const double caldo = std::clamp((c[0] - c[2] - 40) / 160.0, 0.0, 1.0);   // il tubo della telecamera vede bene il rosso: le fiamme abbagliano
            const double u = std::min(1.0, std::pow((0.30 * c[0] + 0.59 * c[1] + 0.11 * c[2]) / 255.0, 0.68) + 0.35 * caldo);
            grigi_[static_cast<std::size_t>(i)] = posti_ritm::tv(std::clamp(static_cast<int>(std::lround(u * (posti_ritm::N_TV - 1))), 0, posti_ritm::N_TV - 1));
        }
    } else {
        const std::vector<std::uint8_t> indici(COLORI_CONSOLLE.begin(), COLORI_CONSOLLE.end());
        giorno_ = std::make_shared<ConsolleLarga>(ConsolleLarga::carica(nome + "688_giorno.con", indici));
        notte_ = std::make_shared<ConsolleLarga>(ConsolleLarga::carica(nome + "688_notte.con", indici));
    }
    for (const auto& k : {giorno_, notte_})
        if (k->larghezza() != LARGO || k->altezza() != ALTO) throw std::runtime_error("consolle dello stato: misure inattese");
}

void StatoLargo::area(Rettangolo r, std::string comando) const {
    if (aree_ && !comando.empty()) aree_->push_back({r.x, r.y, r.w, r.h, std::move(comando)});
}

void StatoLargo::premi(int tasto) const {
    if (tasto < 0 || tasto >= TASTI) return;
    premuto_ = tasto;
    premuto_ancora_ = 7;
}

StatoLargo::Tocco StatoLargo::tocco(int x, int y, bool alfa) {
    if (alfa) return tocco_alfa(x, y);
    const auto dentro = [&](const Rettangolo& r) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; };
    if (dentro(VETRO)) return {Zona::spaccato, 0, -1};
    if (dentro(LENTE)) return {Zona::lente, 0, -1};
    for (int k = 0; k < QUADRANTI; ++k)
        if (std::hypot(x + 0.5 - quadrante_x(k), y + 0.5 - QUADRANTE_Y) <= QUADRANTE_R + 5) return {Zona::quadrante, k, -1};
    if (dentro(VETRO_SISTEMI)) {
        const int q = y - riga_sistema(0).y;
        return {Zona::sistemi, q < 0 ? -1 : std::min(q / RIGA_SISTEMA, SISTEMI_ - 1), -1};
    }
    for (int c = 0; c < COMPARTIMENTI; ++c)
        if (dentro({modulo_x(c), nome_compartimento(c).y, MODULO_L, porta(c).y + porta(c).h - nome_compartimento(c).y})) {
            for (int k = 0; k < LIVELLI; ++k) if (const auto r = livello(c, k); dentro({r.x - 4, r.y - 5, 18, r.h + 13})) return {Zona::compartimento, c, k};
            return {Zona::compartimento, c, -1};
        }
    if (dentro(SCHERMO)) return {Zona::schermo, 0, -1};
    return {};
}

int StatoLargo::compartimento_a(const Spaccato& d, int x, bool alfa) {
    const Rettangolo& vetro = alfa ? posti_ritm::SPACCATO : SPACCATO;
    for (int k = 0; k < d.compartimenti(); ++k) {
        double x0 = 0.0, x1 = 0.0;
        if (!d.estensione(k, x0, x1)) continue;
        const int a = d.x_tela(vetro, x0), b = d.x_tela(vetro, x1);
        if (x >= std::min(a, b) && x < std::max(a, b)) return k;
    }
    return -1;
}

// ------------------------------------------------------------------------------------------------- i 256 colori
void StatoLargo::palette(Palette& p, bool notte) const {
    if (alfa_) { palette_alfa(p); consolle(false).applica(p); return; }
    static constexpr int EGA[16][3] = {{0, 0, 0},    {0, 0, 170},   {0, 170, 0},   {0, 170, 170},  {170, 0, 0},   {170, 0, 170},  {170, 85, 0},   {170, 170, 170},
                                       {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85}, {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    static constexpr int FIAMME[6][3] = {{116, 24, 8}, {186, 52, 10}, {232, 96, 18}, {252, 152, 36}, {255, 206, 88}, {255, 246, 196}};   // la brace, poi il bianco-giallo
    const auto tinta = [&](int i, const int (&c)[3]) { p.imposta(i, static_cast<std::uint8_t>(c[0]), static_cast<std::uint8_t>(c[1]), static_cast<std::uint8_t>(c[2])); };
    for (int i = 0; i < 16; ++i) tinta(i, EGA[i]);
    for (int i = 0; i < 6; ++i) tinta(colori::FUOCO[i], FIAMME[i]);
    larga::rampa_colori(p, I_FOSFORO, N_FOSFORO, {{5, 16, 20}, {10, 62, 68}, {26, 146, 142}, {92, 226, 204}, {226, 255, 244}});
    larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{26, 4, 6}, {92, 12, 14}, {238, 44, 34}, {255, 178, 150}});
    larga::rampa_colori(p, I_VERDE, N_VERDE, {{6, 20, 10}, {16, 84, 40}, {60, 220, 96}, {214, 255, 206}});
    Spaccato::imposta_palette(p);
    if (notte)   // dietro il vetro la luce si abbassa: di notte non deve abbagliare
        for (const auto& [da, a] : {std::pair{96, 143}, {199, 247}})
            for (int i = da; i <= a; ++i) {
                const auto c = p.rgb(i);
                p.imposta(i, static_cast<std::uint8_t>(c[0] * 0.86), static_cast<std::uint8_t>(c[1] * 0.74), static_cast<std::uint8_t>(c[2] * 0.72));
            }
    consolle(notte).applica(p);
}

// ------------------------------------------------------------------------------------------------- lo sfondo, con le scritte ferme
void StatoLargo::base(Tela& t, const StatoDanniLargo& s) const {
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
        in(TARGA_SISTEMA, trc("stato", "CONTROLLO DANNI"), chiaro, 0.95, 20);
        for (int i = 0; i < SPIE; ++i) in(spia(i), trc("stato", SPIE_[static_cast<std::size_t>(i)]), spento, 1.0);
        const std::string nomi[MOSTRE] = {tr("QUOTA M"), trc("stato", "ASSETTO"), tr("NODI"), trc("stato", "ACQUA T"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (std::size_t i = 0; i < DISPLAY.size(); ++i) {
            const int prima = i == 0 ? spia(SPIE - 1).x + spia(SPIE - 1).w : DISPLAY[i - 1].x + DISPLAY[i - 1].w;
            const Font& f = sceglie(nomi[i], DISPLAY[i].x - 5 - prima - 3);
            k.incidi(*base_, f, DISPLAY[i].x - 5 - largo(f, nomi[i]), 7 + (19 - f.righe()) / 2, nomi[i], scuro, 0.95);
        }
        in(TARGA_SISTEMI, trc("stato", "SISTEMI, IN ORDINE DI RIPARAZIONE"), chiaro, 0.95, 16);
        in(TARGA_COMPARTIMENTI, trc("stato", "COMPARTIMENTI"), chiaro, 0.95, 16);
        const std::string quadri[QUADRANTI] = {trc("stato", "QUOTA X100"), trc("stato", "ASSETTO"), trc("stato", "ARIA HP"), trc("stato", "BATTERIA")};
        for (int i = 0; i < QUADRANTI; ++i) centrata(sceglie(quadri[i], 74), quadrante_x(i), QUADRANTE_Y + QUADRANTE_R + 9, quadri[i], scuro, 0.95);
        const std::string livelli[LIVELLI] = {trc("livello", "ACQ"), trc("livello", "FUO"), trc("livello", "FUM"), "O2"};
        for (int c = 0; c < COMPARTIMENTI; ++c)
            for (int i = 0; i < LIVELLI; ++i) centrata(c_.i5, livello(c, i).x + livello(c, i).w / 2, livello(c, i).y + livello(c, i).h + 4, livelli[i], scuro, 0.95);
    }
    t = *base_;
}

void StatoLargo::luce(Tela& t, const StatoDanniLargo& s, const std::string& pezzo, Rettangolo r, const std::string& nome) const {
    const ConsolleLarga& k = consolle(s.notte);
    k.posa(t, pezzo);
    const Font& f = sceglie(nome, r.w - 6);
    k.incidi(t, f, r.x + (r.w - largo(f, nome)) / 2, r.y + (r.h - f.righe()) / 2, nome, SU_LUCE, 1.0);
}

void StatoLargo::architrave(Tela& t, const StatoDanniLargo& s) const {
    static constexpr const char* COMANDI[SPIE] = {"stato_allagato", "stato_in_fiamme", "stato_pagina_3"};
    for (int i = 0; i < SPIE; ++i) {
        const auto q = static_cast<std::size_t>(i);
        if (s.spie[q] && std::fmod(s.tempo_s, 1.0) < (i == 2 ? 2.0 : 0.65)) luce(t, s, "spia" + std::to_string(i), spia(i), trc("stato", SPIE_[q]));
        area(spia(i), COMANDI[i]);
    }
    const long sec = static_cast<long>(std::floor(s.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % 24, sec / 60 % 60, sec % 60);
    const auto mostra = [&](Mostra m, const std::string& v) { larga::sette_segmenti(t, c_, DISPLAY[m], v, rosso); };
    const double a = std::round(s.assetto);
    mostra(QUOTA, larga::fmt("%.0f", std::max(0.0, s.quota_m)));
    mostra(ASSETTO, larga::fmt(a > 0.0 ? "+%.0f" : "%.0f", a == 0.0 ? 0.0 : a));
    mostra(NODI, larga::fmt("%.1f", std::fabs(s.nodi)));
    mostra(ACQUA, larga::fmt(s.acqua_t < 99.95 ? "%.1f" : "%.0f", s.acqua_t));
    mostra(ORA, ora);
    mostra(TEMPO, larga::fmt("%.0f", s.compressione));
}

// ------------------------------------------------------------------------------------------------- lo spaccato
void StatoLargo::spaccato(Tela& t, const StatoDanniLargo& s) const {
    if (!s.disegno) return;
    larga::Schermo q(t, c_, VETRO, fosf);
    s.disegno->disegna(t, SPACCATO, s.danni);
    t.imposta_ritaglio(VETRO);
    // la fascia: sotto ogni compartimento il nome e che cosa c'e' dentro
    t.rettangolo_pieno(FASCIA.x, FASCIA.y, FASCIA.w, FASCIA.h, 0);
    q.orizzontale(0, q.w - 1, FASCIA.y - VETRO.y, fosf(0.30));
    const int n = std::min<int>(s.disegno->compartimenti(), static_cast<int>(s.squadre.porte.size()));
    for (int k = 0; k < n; ++k) {
        double x0 = 0.0, x1 = 0.0;
        if (!s.disegno->estensione(k, x0, x1)) continue;
        const int a = std::min(s.disegno->x_tela(SPACCATO, x0), s.disegno->x_tela(SPACCATO, x1)) - VETRO.x;
        const int b = std::max(s.disegno->x_tela(SPACCATO, x0), s.disegno->x_tela(SPACCATO, x1)) - VETRO.x;
        const int y = FASCIA.y - VETRO.y;
        const auto& p = s.squadre.porte[static_cast<std::size_t>(k)];
        const bool scelto = k == s.squadre.scelto;
        if (scelto) q.pieno(a + 1, y + 1, b - a - 2, FASCIA.h - 2, fosf(0.24));
        q.verticale(a, y, y + FASCIA.h - 1, fosf(0.45)), q.verticale(b - 1, y, y + FASCIA.h - 1, fosf(0.45));
        if (scelto) {   // la parentesi della lente, sopra la fascia
            q.orizzontale(a, b - 1, y - 1, GIALLO), q.verticale(a, y - 5, y - 1, GIALLO), q.verticale(b - 1, y - 5, y - 1, GIALLO);
        }
        const Font& fn = largo(c_.f79, p.nome) <= b - a - 10 ? c_.f79 : c_.f57;   // il reattore e' stretto
        int x = q.testo(fn, a + 5, y + (&fn == &c_.f79 ? 2 : 3), larga::entro(fn, p.nome, b - a - 8), 0.95) + 10;
        const auto voce = [&](const std::string& z, std::uint8_t col) {
            if (x + largo(c_.f57, z) > b - 4) return;
            x = q.colorato(c_.f57, x, y + 3, z, col) + 9;
        };
        const double fumo = k < COMPARTIMENTI ? s.fumo[static_cast<std::size_t>(k)] : 0.0;
        if (p.fuoco >= 0.005) voce(trf("FUOCO {}%", std::max(1, static_cast<int>(std::lround(p.fuoco * 100.0)))), ROSSO);
        if (p.acqua >= 0.0005) voce(trf("ACQUA {}%", std::max(1, static_cast<int>(std::lround(p.acqua * 100.0)))), CIANO);
        if (fumo >= 0.05) voce(trf("FUMO {}%", static_cast<int>(std::lround(fumo * 100.0))), BIANCO_EGA);
        if (p.fuoco < 0.005 && p.acqua < 0.0005 && fumo < 0.05 && p.stato != PortaOtsek::Stato::chiuso) voce(trc("stato", "IN ORDINE"), VERDE);
        // le porte chiuse o in chiusura: le due paratie accese e la targa in alto, col conto e gli uomini dentro
        if (p.stato == PortaOtsek::Stato::chiuso || p.stato == PortaOtsek::Stato::in_chiusura) {
            const bool chiuso = p.stato == PortaOtsek::Stato::chiuso;
            const std::uint8_t col = chiuso ? ROSSO : GIALLO;
            const int alto = 26, basso = SPACCATO.h - 6;
            for (int j = 0; j < 2; ++j) q.verticale(a + j, alto, basso, col), q.verticale(b - 1 - j, alto, basso, col);
            const std::string uno = chiuso ? std::string(tr("CHIUSO")) : trf("FUORI {} S", p.conto_s), due = p.uomini_dentro > 0 ? trf("{} DENTRO", p.uomini_dentro) : std::string();
            const Font& f = c_.f57;
            const int w = std::max(largo(f, uno), largo(f, due)) + 10, h = due.empty() ? 13 : 23, cx = (a + b) / 2;
            q.pieno(cx - w / 2, alto, w, h, 0), q.bordo(cx - w / 2, alto, w, h, col);
            q.colorato(f, cx - largo(f, uno) / 2, alto + 2, uno, col);
            if (!due.empty()) q.colorato(f, cx - largo(f, due) / 2, alto + 12, due, BIANCO_EGA);
        }
        area({VETRO.x + a, VETRO.y, b - a, VETRO.h}, "stato_comp_" + std::to_string(k));
    }
}

void StatoLargo::lente(Tela& t, const StatoDanniLargo& s) const {
    double x0 = 0.0, x1 = 0.0;
    if (!s.disegno || !s.disegno->estensione(s.squadre.scelto, x0, x1)) return;
    larga::Schermo q(t, c_, LENTE, fosf);
    s.disegno->disegna_dettaglio(t, LENTE, s.danni, x0, x1);
    t.imposta_ritaglio(LENTE);
    const Font& f = c_.f57;
    const auto targhetta = [&](int x, int y, const std::string& z, std::uint8_t col) {
        q.pieno(x, y, largo(f, z) + 8, 13, 0);
        q.bordo(x, y, largo(f, z) + 8, 13, fosf(0.45));
        q.colorato(f, x + 4, y + 2, z, col);
    };
    if (s.squadre.scelto < static_cast<int>(s.squadre.porte.size())) {
        const auto& p = s.squadre.porte[static_cast<std::size_t>(s.squadre.scelto)];
        targhetta(4, 4, p.nome, BIANCO_EGA);
        const std::string z = s.automatico ? trc("stato", "IL PIÙ COLPITO") : trc("stato", "SCELTO A MANO");
        targhetta(q.w - largo(f, z) - 12, 4, z, s.automatico ? VERDE : GIALLO);
    }
    area(LENTE, "stato_lente");
}

void StatoLargo::quadranti(Tela& t, const StatoDanniLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const Rgb chiaro = s.notte ? Rgb{240, 150, 120} : BIANCO;
    const double gradi[QUADRANTI] = {angolo_quota(std::clamp(s.quota_m, 0.0, FONDO_QUOTA_M)), angolo_assetto(std::clamp(s.assetto, -32.0, 32.0)),
                                     angolo_frazione(std::clamp(s.aria, 0.0, 1.0)), angolo_frazione(std::clamp(s.batteria, 0.0, 1.0))};
    for (int i = 0; i < QUADRANTI; ++i) {
        const double cx = quadrante_x(i), cy = QUADRANTE_Y;
        if (i == Q_ASSETTO) {   // il battello di fianco che s'inclina, la prua a destra; l'indice sulla scala
            const double g = std::clamp(s.assetto, -32.0, 32.0);
            larga::lancetta(t, k, cx, cy, 90.0 - g, -15.0, 16.0, chiaro, 2.6);
            larga::lancetta(t, k, cx, cy, -g, 0.0, 6.0, chiaro, 1.8);   // la vela
            larga::lancetta(t, k, cx, cy, gradi[i], 17.0, 23.0, ARANCIO, 1.4);
        } else {
            larga::lancetta(t, k, cx, cy, gradi[i], -6.0, 19.0, ARANCIO, 1.5);
            larga::lancetta(t, k, cx, cy, 0.0, -2.0, 2.0, {30, 30, 34}, 2.4);
        }
    }
}

// ------------------------------------------------------------------------------------------------- i sistemi
void StatoLargo::sistemi(Tela& t, const StatoDanniLargo& s) const {
    larga::Schermo q(t, c_, VETRO_SISTEMI, fosf);
    const Font& f = c_.f57;
    const std::string libere = trf("{} SQUADRE, {} LIBERE", s.squadre.squadre, s.squadre.libere);
    q.testo(c_.i5, COL_NOME, 0, libere, s.squadre.libere ? 0.62 : 0.95);
    q.testo(c_.i5, COL_BARRA, 0, trc("stato", "EFFICIENZA"), 0.62);
    q.testo(c_.i5, q.w - 4 - largo(c_.i5, trc("stato", "SQUADRE")), 0, trc("stato", "SQUADRE"), 0.62);
    const int n = std::min<int>(static_cast<int>(s.squadre.righe.size()), SISTEMI_);
    for (int i = 0; i < n; ++i) {
        const auto& r = s.squadre.righe[static_cast<std::size_t>(i)];
        const int y = PRIMO_SISTEMA + i * RIGA_SISTEMA;
        const bool scelto = i == s.squadre.cursore;
        if (scelto) q.pieno(1, y, q.w - 2, RIGA_SISTEMA, fosf(0.26));
        const int per = static_cast<int>(std::lround(r.efficienza * 100.0));
        const std::uint8_t col = r.efficienza < 0.5 ? ROSSO : r.efficienza < 0.995 ? GIALLO : VERDE;
        const std::string posto = std::to_string(i + 1), v = std::to_string(per) + "%";
        q.testo(f, 14 - largo(f, posto), y - 1, posto, scelto ? 0.95 : 0.45);
        std::string nome = r.nome;
        for (auto& ch : nome) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        const Font& fn = largo(f, nome) <= COL_BARRA - COL_NOME - 4 ? f : c_.i5;   // «aria ad alta pressione» sta nei caratteri piccoli
        nome = larga::entro(fn, nome, COL_BARRA - COL_NOME - 4);
        if (per < 100) q.colorato(fn, COL_NOME, y - 1, nome, col);
        else q.testo(fn, COL_NOME, y - 1, nome, scelto ? 1.0 : 0.72);
        // la barra: piena quanto rende, tratteggiata fin dove si puo' riparare, vuota la parte persa per sempre
        const int piena = static_cast<int>(std::lround(std::clamp(r.efficienza, 0.0, 1.0) * BARRA_L)), limite = static_cast<int>(std::lround(std::clamp(r.massimo, 0.0, 1.0) * BARRA_L));
        for (int x = 0; x < BARRA_L; ++x)
            for (int j = 1; j < RIGA_SISTEMA - 1; ++j)
                q.punto(COL_BARRA + x, y + j, x < piena ? (x % 6 == 5 ? std::uint8_t{0} : col) : x < limite ? ((x + j) % 3 ? std::uint8_t{0} : fosf(0.45)) : fosf(0.08));
        if (limite < BARRA_L) q.verticale(COL_BARRA + limite, y + 1, y + RIGA_SISTEMA - 1, ROSSO);
        if (per < 100) q.colorato(f, COL_PERCENTO - largo(f, v), y - 1, v, col);
        else q.testo(f, COL_PERCENTO - largo(f, v), y - 1, v, 0.72);
        for (int j = 0; j < std::min(r.squadre, 3); ++j) {   // chi ci lavora: una figurina per squadra
            const int x = COL_SQUADRE + 4 + j * 9;
            q.pieno(x + 1, y + 1, 2, 2, GIALLO), q.orizzontale(x - 1, x + 4, y + 4, GIALLO), q.pieno(x + 1, y + 3, 2, 3, GIALLO);
            const int passo = std::fmod(s.tempo_s + j * 0.3, 0.8) < 0.4 ? 0 : 1;
            q.verticale(x + passo, y + 6, y + 7, GIALLO), q.verticale(x + 3 - passo, y + 6, y + 7, GIALLO);
        }
        area(riga_sistema(i), "stato_sistema_" + std::to_string(i));
    }
}

// ------------------------------------------------------------------------------------------------- i compartimenti
void StatoLargo::compartimenti(Tela& t, const StatoDanniLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    using S = PortaOtsek::Stato;
    const Rgb inciso = s.notte ? Rgb{186, 96, 82} : Rgb{160, 166, 160};
    const auto scritta = [&](const Rettangolo& r, const std::string& z) {
        const Font& f = sceglie(z, r.w - 6);
        k.incidi(t, f, r.x + (r.w - largo(f, z)) / 2, r.y + (r.h - f.righe()) / 2, z, inciso, 1.0);
    };
    const int n = std::min<int>(COMPARTIMENTI, static_cast<int>(s.squadre.porte.size()));
    for (int c = 0; c < n; ++c) {
        const auto i = static_cast<std::size_t>(c);
        const auto& p = s.squadre.porte[i];
        const std::string sc = std::to_string(c);
        const bool pericolo = p.acqua >= 0.0005 || p.fuoco >= 0.005;
        // il nome: rosso se c'e' pericolo (lampeggia), ciano se e' quello della lente
        const std::string nome = larga::entro(c_.i5, p.nome, MODULO_L - 6);
        if (pericolo && std::fmod(s.tempo_s, 1.0) < 0.65) luce(t, s, "nome" + sc + "_1", nome_compartimento(c), nome);
        else if (c == s.squadre.scelto) luce(t, s, "nome" + sc + "_0", nome_compartimento(c), nome);
        else scritta(nome_compartimento(c), nome);
        area({modulo_x(c), nome_compartimento(c).y, MODULO_L, 72}, "stato_comp_" + sc);
        // i livelli: l'ossigeno ha il fondo scala al 21%
        const double v[LIVELLI] = {p.acqua, p.fuoco, s.fumo[i], p.ossigeno / 0.21};
        for (int l = 0; l < LIVELLI; ++l) {
            const Rettangolo r = livello(c, l);
            const int h = v[l] <= 0.0005 ? 0 : std::max(1, static_cast<int>(std::lround(std::clamp(v[l], 0.0, 1.0) * r.h)));
            for (int y = 0; y < h; ++y)
                for (int x = 1; x < r.w - 1; ++x) {
                    const bool cima = y == h - 1, bordo = x == 1 || x == r.w - 2, lume = x == 3;
                    std::uint8_t col = 0;
                    if (l == L_ACQUA) col = cima || lume ? CIANO : bordo ? 1 : 9;
                    else if (l == L_FUOCO) col = static_cast<std::uint8_t>(colori::FUOCO[cima ? 5 : bordo ? 1 : lume ? 4 : 2 + (static_cast<int>(s.tempo_s * 8.0) + y + x) % 2]);
                    else if (l == L_FUMO) col = cima || lume ? 15 : bordo ? 8 : 7;
                    else col = p.ossigeno < 0.12 ? (cima || lume ? ROSSO : 4) : p.ossigeno < 0.17 ? (cima || lume ? GIALLO : 6) : (cima || lume ? VERDE : 2);
                    t.pixel(r.x + x, r.y + r.h - 1 - y, col);
                }
        }
        // le squadre: una lampada per una, ciano chi ripara, ambra chi tampona o spegne, verde chi pompa
        for (int j = 0; j < std::min<int>(SQUADRE, static_cast<int>(s.al_lavoro[i].size())); ++j) {
            static constexpr const char* COLORE[COMPITI] = {"_0", "_1", "_2"};
            k.posa(t, "squadra" + sc + std::to_string(j) + COLORE[s.al_lavoro[i][static_cast<std::size_t>(j)]]);
        }
        // le porte
        const std::string dentro = p.uomini_dentro > 0 ? "  " + trf("{} DENTRO", p.uomini_dentro) : std::string();
        if (p.stato == S::chiuso) luce(t, s, "porta" + sc + "_2", porta(c), trc("porte", "CHIUSO") + dentro);
        else if (p.stato == S::in_chiusura) {
            if (std::fmod(s.tempo_s, 0.6) < 0.42) luce(t, s, "porta" + sc + "_1", porta(c), trf("CHIUDE {}", conto(p.conto_s)));
            else scritta(porta(c), trf("CHIUDE {}", conto(p.conto_s)));
        } else if (p.stato == S::comando) scritta(porta(c), trc("porte", "COMANDO"));
        else luce(t, s, "porta" + sc + "_0", porta(c), trc("porte", "APERTO"));
        if (p.stato != S::comando) area(porta(c), "stato_porta_" + sc);
    }
}

void StatoLargo::tasti(Tela& t, const StatoDanniLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (premuto_ancora_ > 0) --premuto_ancora_;
    for (int i = 0; i < TASTI; ++i) {
        const Rettangolo r = alfa_ ? posti_ritm::tasto(i) : tasto(i);
        const auto& x = s.tasti[static_cast<std::size_t>(i)];
        const bool giu = premuto_ancora_ > 0 && premuto_ == i;
        const char* stato = giu ? "_premuto" : x.luce == StatoDanniLargo::acceso ? "_acceso" : x.luce == StatoDanniLargo::avviso ? "_ambra" : nullptr;
        if (stato) k.posa(t, "tasto" + std::to_string(i) + stato);
        const bool scuro = alfa_ && (i >= 13 || (i >= 4 && i <= 6)) && x.luce == StatoDanniLargo::spento;   // i cappucci neri e quello rosso
        larga::cappuccio(t, k, c_, r, x.lettera, x.nome, x.sotto, x.luce != StatoDanniLargo::spento, giu, true, scuro ? std::optional<Rgb>(Rgb{240, 232, 208}) : std::nullopt);
        if (!x.nome.empty()) area({r.x - 1, r.y - 1, r.w + 2, r.h + 2}, x.comando);
    }
}

void StatoLargo::finale(Tela& t, const StatoDanniLargo& s, Rettangolo vetro) const {
    if (!s.allarme.empty()) {   // la targa dell'allarme siluro, in cima al vetro
        const Font& f = c_.f79;
        const int w = largo(f, s.allarme) + 20, x = vetro.x + vetro.w / 2 - w / 2, y = vetro.y + 5;
        const std::uint8_t col = s.allarme_rosso ? ROSSO : GIALLO;
        t.rettangolo_pieno(x - 1, y - 1, w + 2, 17, 0);
        if (s.allarme_acceso) t.rettangolo_pieno(x, y, w, 15, col);
        f.scrivi(t, x + 10, y + 3, s.allarme, s.allarme_acceso ? std::uint8_t{0} : col, 1, f.spazio_predefinito());
    }
    larga::striscia(t, c_, STRISCIA, s.messaggi, fosf);
    if (s.registro) larga::registro(t, c_, {130, 110, 700, 300}, *s.registro, fosf);
}

void StatoLargo::disegna(Tela& t, const StatoDanniLargo& s, std::vector<AreaAttiva>* aree) const {
    if (t.larghezza() != LARGO || t.altezza() != ALTO) throw std::runtime_error("la postazione Stato vuole una tela 960x540");
    aree_ = aree;
    t.togli_ritaglio();
    if (alfa_) {
        disegna_alfa(t, s);
        aree_ = nullptr;
        return;
    }
    base(t, s);
    architrave(t, s);
    spaccato(t, s);
    lente(t, s);
    t.togli_ritaglio();
    quadranti(t, s);
    sistemi(t, s);
    compartimenti(t, s);
    {
        larga::Schermo q(t, c_, SCHERMO, fosf);
        larga::foglio(q, s.linguette, s.righe, "stato_pagina_", [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
    }
    tasti(t, s);
    finale(t, s, VETRO);
    aree_ = nullptr;
}

}  // namespace m688
