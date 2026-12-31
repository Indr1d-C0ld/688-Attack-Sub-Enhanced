#include "sonar_largo.hpp"
#include "sonar_interni.hpp"
#include "sonar_alfa_posti.hpp"
#include "sonar_largo_posti.hpp"
#include "stazione_radio.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

#include "grafica/etichetta_tasti.hpp"
#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

using namespace sonar_interni;
using namespace posti_sonar;
using larga::entro, larga::fmt, larga::largo, larga::rampa_colori;
using Cursore = SonarEnhanced::Cursore;

namespace {

constexpr std::uint8_t VETRO = 0;   // negli strati: qui si vede il vetro
constexpr cascate::Scala SCALA{I_CASCATA, N_CASCATA};
constexpr double RIALZO_DB = 1.5;   // con PAV +2 e TETTO +16 la cascata ha la resa della schermata approvata (0,5 e 14)

// il CRT A: la cascata dei rilevamenti, un punto per grado e una riga per misura
constexpr int BX = 32, BY = 44, BL = 360, BH = 206;
constexpr int LISTA_Y = BY + BH - 98;   // la lista delle righe automatiche, otto voci
// il CRT B: l'A-scan, la cascata del fascio, il DEMON
constexpr int LX = 10, LL = 400, SY = 30, SH = 46, LY = SY + SH + 12, DY = 196, LH = DY - 16 - LY, DC = DY + 17, DH = 42;
constexpr int DEMON_PX_HZ = 10;     // 0-40 Hz
static_assert(LH == SonarEnhanced::RIGHE_LARGHE && BH <= SonarEnhanced::RIGHE_FINI && BX + BL < A.w && DC + DH < B.h);
static_assert(SonarLargo::LARGO == LARGO && SonarLargo::ALTO == ALTO);

constexpr larga::Rampa fosf{I_FOSFORO, N_FOSFORO}, ambra{I_AMBRA, N_AMBRA}, verde{I_VERDE, N_VERDE}, rosso{I_ROSSO, N_ROSSO};

float grana(long x, long y, std::uint32_t seme) {   // 0-1, ferma: la stessa per lo stesso punto della stessa riga
    std::uint32_t h = static_cast<std::uint32_t>(x) * 374761393u + static_cast<std::uint32_t>(y) * 668265263u + seme * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return static_cast<float>(h & 0xffffffu) / 16777216.0f;
}

std::string nome_sensore(const std::string& id) {   // sulla spia: corto
    if (id == "bqq5_sfera") return tr("SFERA");
    if (id == "tb16") return "TB-16";
    if (id == "wlr9") return "WLR-9";
    return id_mostrato(id, "sensore").substr(0, 8);
}

}  // namespace

const std::vector<float>& SonarLargo::Memoria::riga(const Spettro& s, long numero, double a, double b) {
    if (a != f0 || b != f1) righe.clear(), f0 = a, f1 = b;
    auto [it, nuova] = righe.try_emplace(numero);
    if (nuova) it->second = pixel_lofar(s, a, b, LL);
    return it->second;
}

SonarLargo::SonarLargo(const std::string& dati, BattelloTema battello)
    : alfa_(battello == BattelloTema::alfa),
      moderna_(std::make_shared<ConsolleLarga>(ConsolleLarga::carica(dati + (alfa_ ? "/consolle/sonar_alfa_moderno.con" : "/consolle/sonar_688_moderno.con")))),
      anni_89_(std::make_shared<ConsolleLarga>(ConsolleLarga::carica(dati + (alfa_ ? "/consolle/sonar_alfa_1989.con" : "/consolle/sonar_688_1989.con")))),
      c_(Caratteri::carica(dati)) {
    if (alfa_) stampino_ = Font::carica(dati + "/font/stampino_urss_7.fnt");
    for (const auto& k : {moderna_, anni_89_})
        if (k->larghezza() != LARGO || k->altezza() != ALTO || k->primo() != I_CONSOLLE) throw std::runtime_error("consolle del sonar: misure inattese");
}

bool SonarLargo::lista_righe(const SonarEnhanced& s) { return s.modo_ == ModoSonar::moderno && s.cursore_ == Cursore::righe; }

void SonarLargo::area(int x, int y, int w, int h, std::string comando) const {
    if (aree_) aree_->push_back({x, y, w, h, std::move(comando)});
}

int SonarLargo::tasto_di(const std::string& k) {
    static constexpr const char* COMANDI[TASTI] = {"pulsante_1", "pulsante_2", "pulsante_3", "pulsante_4", "pulsante_6", "pulsante_7",
                                                   "pulsante_8", "pulsante_9", "sfondo",     "siluro",     "mate",       "cancella_punto"};
    for (int i = 0; i < TASTI; ++i)
        if (k == COMANDI[i]) return i;
    return -1;
}

void SonarLargo::premi(int tasto) const {
    if (tasto < 0 || tasto >= TASTI) return;
    premuto_ = tasto;
    premuto_ancora_ = 7;
}

// ------------------------------------------------------------------------------------------------- i 256 colori
void SonarLargo::palette(Palette& p, const SonarEnhanced& s) const {
    const bool d89 = s.modo() == ModoSonar::anni_89;
    // 0-15: gli indici dell'interfaccia, rivisti per il vetro scuro; nel 1989 tutto lo schermo e' un fosforo verde
    static constexpr int MODERNI[16][3] = {{0, 0, 0},       {36, 74, 168},  {20, 122, 76},   {22, 128, 128}, {186, 56, 34},  {112, 46, 106},
                                           {126, 98, 30},   {120, 146, 148}, {44, 68, 74},   {92, 152, 255}, {104, 236, 134}, {120, 234, 222},
                                           {255, 142, 58},  {244, 110, 216}, {255, 224, 84}, {244, 248, 246}};
    static constexpr int VERDI[16][3] = {{0, 0, 0},      {18, 70, 26},   {28, 118, 40},   {40, 140, 56},  {60, 150, 50},   {24, 84, 30},
                                         {44, 104, 36},  {74, 150, 78},  {20, 58, 26},    {96, 190, 96},  {96, 232, 100},  {150, 250, 150},
                                         {176, 250, 120}, {130, 220, 130}, {214, 255, 150}, {226, 255, 218}};
    for (int i = 0; i < 16; ++i) {
        const auto& c = d89 ? VERDI[i] : MODERNI[i];
        p.imposta(i, static_cast<std::uint8_t>(c[0]), static_cast<std::uint8_t>(c[1]), static_cast<std::uint8_t>(c[2]));
    }
    static constexpr cascate::Tinta TINTE[] = {cascate::Tinta::fosforo, cascate::Tinta::grigio, cascate::Tinta::viridis, cascate::Tinta::turbo, cascate::Tinta::caldo};
    for (int i = 0; i < N_CASCATA; ++i) {
        const double u = static_cast<double>(i) / (N_CASCATA - 1);
        const auto c = cascate::colore(TINTE[static_cast<int>(s.palette())], 0.04 + 0.96 * u);
        const double k = std::min(1.0, 0.18 + 2.6 * u);   // il fondo della cascata scende verso il nero del vetro
        p.imposta(I_CASCATA + i, static_cast<std::uint8_t>(c[0] * k), static_cast<std::uint8_t>(c[1] * k), static_cast<std::uint8_t>(c[2] * k));
    }
    if (d89) rampa_colori(p, I_FOSFORO, N_FOSFORO, {{6, 18, 8}, {16, 66, 24}, {40, 150, 52}, {104, 232, 104}, {224, 255, 214}});
    else rampa_colori(p, I_FOSFORO, N_FOSFORO, {{5, 16, 20}, {10, 62, 68}, {26, 146, 142}, {92, 226, 204}, {226, 255, 244}});
    rampa_colori(p, I_AMBRA, N_AMBRA, {{26, 9, 3}, {84, 30, 6}, {190, 84, 14}, {255, 152, 40}, {255, 226, 160}});
    rampa_colori(p, I_VERDE, N_VERDE, {{4, 20, 14}, {12, 84, 52}, {60, 214, 126}, {206, 255, 214}});
    rampa_colori(p, I_ROSSO, N_ROSSO, {{26, 4, 6}, {92, 12, 14}, {238, 44, 34}, {255, 178, 150}});
    if (alfa_) {   // il fosforo verde giallino dei tubi sovietici, l'arancio delle lampade a cifre, il verde azzurro dei tabelloni
        if (s.palette() == PaletteSonar::fosforo)
            for (int i = 0; i < N_CASCATA; ++i) {
                const double u = static_cast<double>(i) / (N_CASCATA - 1), k = std::min(1.0, 0.18 + 2.6 * u);
                const auto c = cascate::colore(cascate::Tinta::fosforo_alfa, 0.04 + 0.96 * u);
                p.imposta(I_CASCATA + i, static_cast<std::uint8_t>(c[0] * k), static_cast<std::uint8_t>(c[1] * k), static_cast<std::uint8_t>(c[2] * k));
            }
        rampa_colori(p, I_FOSFORO, N_FOSFORO, {{12, 16, 6}, {48, 62, 16}, {124, 150, 36}, {196, 222, 84}, {244, 255, 206}});
        rampa_colori(p, I_AMBRA, N_AMBRA, {{34, 12, 4}, {112, 34, 8}, {226, 84, 18}, {255, 146, 52}, {255, 226, 176}});
        rampa_colori(p, I_VERDE, N_VERDE, {{5, 22, 22}, {12, 84, 78}, {58, 214, 186}, {206, 255, 238}});
        if (d89) {   // un colore solo: gli stessi gradini di luce, sulla tinta di questo tubo
            static constexpr int GIALLINI[16][3] = {{0, 0, 0},      {44, 56, 14},  {76, 94, 24},  {100, 122, 34}, {112, 134, 34}, {54, 68, 18},   {76, 90, 24},   {118, 138, 58},
                                                    {40, 50, 16},   {150, 174, 66}, {178, 208, 72}, {214, 238, 116}, {222, 244, 92}, {188, 212, 98}, {240, 255, 140}, {246, 255, 216}};
            for (int i = 0; i < 16; ++i) p.imposta(i, static_cast<std::uint8_t>(GIALLINI[i][0]), static_cast<std::uint8_t>(GIALLINI[i][1]), static_cast<std::uint8_t>(GIALLINI[i][2]));
        }
    }
    consolle(s).applica(p);
}

// Il colore di un contatto dice a che punto e' la classificazione; sul fosforo del 1989 c'e' un colore solo
SonarLargo::Tono SonarLargo::tono(const TrackerSonar& tr, ModoSonar modo) {
    if (tr.perso) return {fosf(0.50), fosf(0.18)};
    if (modo == ModoSonar::anni_89) return {fosf(0.90), fosf(0.30)};
    switch (tr.passo) {
        case PassoClassifica::certsub:
        case PassoClassifica::probsub: return {rosso(0.74), rosso(0.30)};
        case PassoClassifica::possub: return {static_cast<std::uint8_t>(ROSSO_CHIARO), ambra(0.34)};
        case PassoClassifica::nonsub: return {static_cast<std::uint8_t>(colori::VERDE_CHIARO), verde(0.34)};
        case PassoClassifica::nessuno: break;
    }
    return {static_cast<std::uint8_t>(colori::GIALLO), static_cast<std::uint8_t>(colori::MARRONE)};
}

// ------------------------------------------------------------------------------------------------- la consolle
// Lo sfondo con le scritte ferme: si incidono una volta per lingua, modo e orologio
void SonarLargo::base(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const {
    std::string chiave = std::string(inglese() ? "en" : "it") + (s.modo() == ModoSonar::anni_89 ? "89" : "mod") + (st.orologio_missione ? "m" : "z");
    for (const auto& x : s.sensori_) chiave += " " + x;
    if (!base_ || base_chiave_ != chiave) {
        base_chiave_ = chiave;
        base_.emplace(LARGO, ALTO);
        const ConsolleLarga& k = consolle(s);
        k.posa(*base_, "sfondo");
        const auto centrata = [&](const Font& f, int cx, int y, const std::string& x, ConsolleLarga::Rgb col, double forza) { k.incidi(*base_, f, cx - largo(f, x) / 2, y, x, col, forza); };
        const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        // l'architrave: la targa, le spie spente, le scritte dei display (finiscono 5 pixel prima dell'incasso)
        centrata(c_.i7, TARGA_SISTEMA.x + TARGA_SISTEMA.w / 2, 13, "AN/BQQ-5  SONAR", {226, 228, 220}, 0.95);
        centrata(c_.i7, TARGA_ALLARME.x + TARGA_ALLARME.w / 2, 13, "WLR-9", {226, 228, 220}, 0.95);
        for (int i = 0; i < SPIE; ++i) {
            const auto r = spia(i);
            const std::string n = i == SPIE - 1 ? std::string(tr("ATTIVO")) : i < static_cast<int>(s.sensori_.size()) ? nome_sensore(s.sensori_[static_cast<std::size_t>(i)]) : std::string();
            centrata(sceglie(n, r.w - 6), r.x + r.w / 2, 13, n, {150, 168, 156}, 1.0);
        }
        const std::string nomi[] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), st.orologio_missione ? tr("MISSIONE") : trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (std::size_t i = 0; i < DISPLAY.size(); ++i) {
            const int prima = i == 0 ? spia(SPIE - 1).x + spia(SPIE - 1).w : DISPLAY[i - 1].x + DISPLAY[i - 1].w, posto = DISPLAY[i].x - 5 - prima - 3;
            const Font& f = sceglie(nomi[i], posto);
            k.incidi(*base_, f, DISPLAY[i].x - 5 - largo(f, nomi[i]), 13, nomi[i], {28, 32, 38}, 0.95);
        }
        centrata(c_.i7, TUBO_A.x + TUBO_A.w / 2, 343, trc("sonar", "A   RILEVAMENTI"), {206, 210, 206}, 0.85);
        centrata(c_.i7, TUBO_B.x + TUBO_B.w / 2, 343, trc("sonar", "B   ANALISI DEL FASCIO"), {206, 210, 206}, 0.85);
        centrata(c_.i7, PLASMA.x + PLASMA.w / 2, 493, trc("sonar", "CONTATTI E CLASSIFICAZIONE"), {214, 216, 208}, 0.90);
        centrata(c_.i7, SFERA_X, 484, trc("sonar", "CURSORE"), {24, 28, 34}, 0.95);
        const char* manopole[] = {trc("sonar", "GUADAGNO"), trc("sonar", "FASCIO"), trc("sonar", "CUFFIA")};
        for (std::size_t i = 0; i < MANOPOLA_X.size(); ++i)
            centrata(sceglie(manopole[i], 50), MANOPOLA_X[i], MANOPOLA_Y + MANOPOLA_R + 8, manopole[i], {222, 224, 216}, 0.95);
        // il nastro che qualcuno ha attaccato storto: la meta' destra una riga piu' giu'
        const std::string nastro = trc("sonar", "NIENTE CAFFE' QUI");
        const Font& fn = sceglie(nastro, NASTRO.w - 6);
        centrata(fn, NASTRO.x + NASTRO.w / 2, NASTRO.y + (NASTRO.h - fn.righe()) / 2 + (&fn == &c_.i5 ? 1 : 0), nastro, {236, 236, 232}, 0.90);
    }
    for (int y = 0; y < ALTO; ++y) std::memcpy(t.riga(y), base_->dati() + static_cast<std::size_t>(y) * LARGO, LARGO);
}

void SonarLargo::architrave(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const {
    const ConsolleLarga& k = consolle(s);
    const auto accendi = [&](int i, const std::string& n) {
        k.posa(t, "spia" + std::to_string(i));
        const auto r = spia(i);
        const Font& f = largo(c_.i7, n) <= r.w - 6 ? c_.i7 : c_.i5;
        k.incidi(t, f, r.x + r.w / 2 - largo(f, n) / 2, 13, n, i == SPIE - 1 ? ConsolleLarga::Rgb{36, 6, 4} : ConsolleLarga::Rgb{4, 24, 14});
    };
    for (int i = 0; i < SPIE - 1 && i < static_cast<int>(s.sensori_.size()); ++i) {
        const auto& id = s.sensori_[static_cast<std::size_t>(i)];
        if (id == s.sensore_) accendi(i, nome_sensore(id));
        const auto r = spia(i);
        area(r.x, r.y, r.w, r.h, "sonar_sensore_" + std::to_string(i));
    }
    if (st.impulso) accendi(SPIE - 1, tr("ATTIVO"));
    // i display a sette segmenti
    const long sec = std::lround(std::floor(st.orologio_missione ? st.missione_s : st.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % (st.orologio_missione ? 100 : 24), sec / 60 % 60, sec % 60);
    const std::string valori[] = {fmt("%03.0f", std::fmod(std::round(normalizza_360(st.prua)), 360.0)), fmt("%04.1f", std::min(std::fabs(st.nodi), 99.9)),
                                  fmt("%03.0f", std::max(0.0, st.quota_m)), ora, fmt("%.0f", st.compressione)};
    for (std::size_t i = 0; i < DISPLAY.size(); ++i) larga::sette_segmenti(t, c_, DISPLAY[i], valori[i], rosso);
    area(DISPLAY[3].x - 60, DISPLAY[3].y, DISPLAY[3].w + 60, DISPLAY[3].h, "sonar_orologio");
    // la gemma del WLR-9: lampeggia con l'allarme, piu' in fretta quando il siluro ci ha presi
    if (st.allarme != Allarme::nessuno && static_cast<long>(st.lampeggio_s * (st.allarme == Allarme::siluro_in_acquisizione ? 4.0 : 2.0)) % 2 == 0) k.posa(t, "allarme");
    area(TARGA_ALLARME.x, 5, 72, 24, "intercettazione");
}

void SonarLargo::tasti(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const {
    static constexpr const char* CURSORI[] = {N_("SPENTO"), N_("LETTURA"), "DELTA", N_("ARMONICO"), "DEMON", N_("RIGHE"), N_("STORIA")};
    enum Luce { spento, acceso, avviso };
    struct Cappuccio { std::string numero, nome, sotto; Luce luce; };
    const std::string fascio = s.fascio_fisso_ ? std::string(trc("sonar", "A MANO")) : s.segue_tracker_ ? "S" + std::to_string(s.segue_tracker_) : trc("sonar", "BERSAGLIO");
    Cappuccio v[TASTI] = {
        {"1", trc("sonar", "FILTRO"), s.passa_alto_ ? trc("sonar", "PASSA ALTO") : trc("sonar", "PASSA BANDA"), s.passa_alto_ ? acceso : spento},
        {"2", trc("sonar", "IMPULSO"), tr("ATTIVO"), st.impulso ? acceso : spento},
        {"3", st.schiera, st.schiera_stato.empty() ? "TB-16" : st.schiera_stato, st.schiera_fuori ? acceso : spento},
        {"4", trc("sonar", "ANALIZZA"), s.pagina_analisi_ ? trc("sonar", "CHIUDE") : "", s.pagina_analisi_ ? avviso : spento},
        {"6", trc("sonar", "FASCIO"), fascio, s.segue_tracker_ && !s.fascio_fisso_ ? acceso : spento},
        {"7", trc("sonar", "INTEGR."), std::to_string(s.integrazione_), s.integrazione_ > 1 ? acceso : spento},
        {"8", trc("sonar", "AUTO"), trc("sonar", "SCALA"), spento},
        {"9", trc("sonar", "CURSORE"), tr(CURSORI[static_cast<int>(s.cursore_)]), s.cursore_ != Cursore::spento ? acceso : spento},
        {st.lettere[0], trc("sonar", "LIBRERIA"), s.sovrapposta_ ? trc("sonar", "SUL LOFAR") : "", s.libreria_aperta_ ? avviso : s.sovrapposta_ ? acceso : spento},
        {st.lettere[1], trc("sonar", "SPETTRO"), trf("SALVA {}", s.slot_ + 1), s.confronto_ != SonarEnhanced::Confronto::spento ? acceso : spento},
        {st.lettere[2], "TRACKER", trc("sonar", "NUOVO"), spento},
        {st.lettere[3], "TRACKER", trc("sonar", "TOGLI"), spento},
    };
    static constexpr const char* COMANDI[TASTI] = {"pulsante_1", "pulsante_2", "pulsante_3", "pulsante_4", "pulsante_6", "pulsante_7",
                                                   "pulsante_8", "pulsante_9", "sfondo",     "siluro",     "mate",       "cancella_punto"};
    if (alfa_) {   // cappucci piu' stretti; e l'Alfa non rimorchia niente
        v[0].sotto = s.passa_alto_ ? trc("sonar", "ALTI") : trc("sonar", "BANDA");
        if (!st.schiera_fuori) v[2].nome = trc("sonar", "SCHIERA"), v[2].sotto = trc("sonar", "ASSENTE");
    }
    const ConsolleLarga& k = consolle(s);
    if (premuto_ancora_ > 0) --premuto_ancora_;
    for (int i = 0; i < TASTI; ++i) {
        const auto& x = v[i];
        const Rettangolo r = alfa_ ? posti_okean::tasto(i) : tasto(i);
        const bool giu = premuto_ancora_ > 0 && premuto_ == i;
        const bool rosso_ = i == 1;
        const char* stato = giu ? "_premuto" : x.luce == acceso ? "_acceso" : x.luce == avviso ? "_ambra" : nullptr;
        if (stato) k.posa(t, "tasto" + std::to_string(i) + stato);
        const int dy = giu ? 1 : 0;
        const ConsolleLarga::Rgb ink = rosso_ || (alfa_ && i >= 8 && (x.luce == spento || giu)) ? ConsolleLarga::Rgb{244, 236, 224} : x.luce != spento && !giu ? ConsolleLarga::Rgb{6, 16, 18} : ConsolleLarga::Rgb{18, 20, 26};
        k.incidi(t, c_.i7, r.x + 4, r.y + 3 + dy, x.numero, ink, 0.90);
        const Font& fn = largo(c_.i7, x.nome) <= r.w - 8 ? c_.i7 : c_.i5;
        k.incidi(t, fn, r.x + (r.w - largo(fn, x.nome)) / 2, r.y + (x.sotto.empty() ? 14 : 11) + dy, x.nome, ink, 1.0);
        if (!x.sotto.empty()) {
            const Font& fs = largo(c_.i7, x.sotto) <= r.w - 6 ? c_.i7 : c_.i5;
            k.incidi(t, fs, r.x + (r.w - largo(fs, x.sotto)) / 2, r.y + r.h - 14 + (&fs == &c_.i5 ? 1 : 0) + dy, x.sotto, ink, 0.80);
        }
        area(r.x - 2, r.y - 2, r.w + 4, r.h + 4, COMANDI[i]);
    }
}

void SonarLargo::sfera_e_manopole(Tela& t, const SonarEnhanced& s) const {
    const ConsolleLarga& k = consolle(s);
    // la sfera gira col cursore
    const int giro = static_cast<int>(std::floor(s.cursore_hz_ * 0.6 + s.cursore_riga_ * 0.35)) % GIRI_SFERA;
    k.posa(t, "sfera" + std::to_string((giro + GIRI_SFERA) % GIRI_SFERA));
    // il guadagno: piu' alto il tetto della scala, meno luce; il fascio: un giro della manopola, un giro d'orizzonte
    const double frazioni[] = {1.0 - (s.tetto_ - 5.0) / 35.0, normalizza_360(s.fascio_puntato()) / 360.0, static_cast<double>(s.modo_cuffia_) / 3.0};
    for (int i = 0; i < 3; ++i) k.posa(t, "manopola" + std::to_string(i) + "_" + std::to_string(std::clamp(static_cast<int>(std::lround(frazioni[i] * (SCATTI - 1))), 0, SCATTI - 1)));
}

// Il blocco del sonarista: i contatti come li annota lui, a matita, ogni lettera un po' fuori riga
void SonarLargo::blocco(Tela& t, const SonarEnhanced& s) const {
    const Rettangolo foglio = alfa_ ? posti_okean::GIORNALE : BLOCCO;
    int y = foglio.y + 5, n = 0;
    for (const auto& q : s.tracker_) {
        if (n >= 5) break;
        const double r = q.rateo();
        const std::string x = "S" + std::to_string(q.numero) + " " + fmt("%03.0f", std::fmod(std::round(normalizza_360(q.rilevamento)), 360.0)) +
                              (q.perso ? " ?" : std::fabs(r) < 0.6 ? " =" : r > 0 ? std::string(" ") + trc("rateo", "DR") : std::string(" ") + trc("rateo", "SN"));
        int cx = foglio.x + 15;
        for (std::size_t i = 0; i < x.size(); ++i) {
            const std::string l(1, x[i]);
            consolle(s).incidi(t, c_.i7, cx, y - 1 + static_cast<int>(grana(static_cast<long>(i), n, 41) * 1.5f), l, {44, 46, 58}, 0.90);
            cx += x[i] == ' ' ? 4 : largo(c_.i7, l) + 1;
        }
        y += 8;
        ++n;
    }
}

// ------------------------------------------------------------------------------------------- A: i rilevamenti
void SonarLargo::rilevamenti(Schermo& q, const SonarEnhanced& s, const StatoSonarLargo& st) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    const bool fosforo = s.modo_ == ModoSonar::anni_89;
    const auto k = static_cast<std::size_t>(SonarEnhanced::indice_scala(s.scala_tempi_));
    const auto& righe = s.btr_fine_[k];
    const double secondi = SonarEnhanced::PASSO_S * s.scala_tempi_;
    const int xt = q.testo(f7, 2, 1, trc("sonar", "CASCATA RILEVAMENTI"), 0.95);
    std::string stato = (s.sensore_.empty() ? std::string() : nome_sensore(s.sensore_)) + "   " + trf("INTEGR. {}", s.integrazione_) + "   " + trf("{} S A RIGA", static_cast<int>(secondi));
    if (largo(f5, stato) > q.w - 6 - xt) stato = trf("{} S A RIGA", static_cast<int>(secondi));
    q.testo(f5, q.w - 2 - largo(f5, stato), 3, stato, 0.66);
    q.orizzontale(0, q.w - 1, 13, fosf(0.32));

    const bool storia = s.cursore_ == Cursore::storia && s.storia_btr_;
    if (storia) {
        StileStoria sb;
        sb.modo_1989 = fosforo;
        sb.scala = SCALA;
        sb.pavimento_db = s.pavimento_ - RIALZO_DB;
        sb.tetto_db = s.tetto_ - RIALZO_DB;
        sb.gradi = true;
        s.vista_storia_.disegna(q.t, f5, {q.ox + BX, q.oy + BY, BL, BH}, *s.storia_btr_, s.tempo_, sb);
    } else {
        // lo strato colorato: si rifa' con una riga nuova o un'altra presentazione
        Strato& z = strato_btr_;
        std::vector<double> chiave{static_cast<double>(righe.empty() ? 0 : righe.front().numero), static_cast<double>(righe.size()), static_cast<double>(k), s.pavimento_, s.tetto_,
                                   fosforo ? 1.0 : 0.0};
        if (z.chiave != chiave || z.indici.empty()) {
            z.chiave = std::move(chiave);
            z.indici.assign(static_cast<std::size_t>(BL) * BH, VETRO);
            for (int y = 0; y < BH && y < static_cast<int>(righe.size()); ++y) {
                const auto& r = righe[static_cast<std::size_t>(y)];
                const double ey = (BY + y + 0.5) / q.h * 2 - 1;
                for (int x = 0; x < BL; ++x) {
                    auto& cella = z.indici[static_cast<std::size_t>(y) * BL + static_cast<std::size_t>(x)];
                    const int px = q.ox + BX + x, py = q.oy + BY + y;
                    if (r.cieco[static_cast<std::size_t>(x)]) {   // il cono di poppa: a tratteggio
                        if ((x + y) % 6 == 0) cella = fosf(0.24);
                        continue;
                    }
                    const double db = static_cast<double>(r.db[static_cast<std::size_t>(x)]) + RIALZO_DB + (static_cast<double>(grana(x, r.numero, 77)) - 0.5) * 1.2;
                    double u = std::pow(cascate::frazione(db, s.pavimento_, s.tetto_), 0.85);
                    if (fosforo) u = std::max(u, 0.07 * static_cast<double>(grana(x, r.numero, 78)));
                    const double ex = (BX + x + 0.5) / q.w * 2 - 1;
                    u *= (1.0 - 0.10 * ex * ex * ex * ex - 0.10 * ey * ey * ey * ey) * (y % 2 ? (fosforo ? 0.84 : 0.93) : 1.0);   // il bordo del tubo e le righe
                    cella = cascate::indice(std::clamp(u, 0.0, 1.0), px, py, SCALA, true);
                }
            }
        }
        for (int y = 0; y < BH; ++y)
            for (int x = 0; x < BL; ++x)
                if (const auto v = z.indici[static_cast<std::size_t>(y) * BL + static_cast<std::size_t>(x)]; v != VETRO) q.punto(BX + x, BY + y, v);
        if (righe.empty()) {   // niente da mostrare: lo dice, e dice cosa fare
            const std::string a = s.sensore_ == "tb16" && !st.schiera_fuori ? trc("sonar", "ANTENNA RIMORCHIATA A BORDO: 3 LA FILA") : trc("sonar", "IN ATTESA DEL SEGNALE");
            q.testo(f7, BX + (BL - largo(f7, a)) / 2, BY + BH / 2 - 5, a, 0.8);
        }
    }
    // la scala dei rilevamenti
    for (int g = 0; g <= 360; g += 5) {
        q.verticale(BX + g, BY - 1 - (g % 30 == 0 ? 6 : g % 10 == 0 ? 4 : 2), BY - 2, fosf(g % 30 == 0 ? 0.8 : 0.45));
        if (g % 30 == 0 && g < 360) {
            const std::string n = fmt("%03.0f", g);
            q.testo(f5, BX + g - largo(f5, n) / 2, BY - 15, n, 0.7);
        }
    }
    q.orizzontale(BX, BX + BL, BY - 1, fosf(0.5));
    q.verticale(BX - 1, BY, BY + BH - 1, fosf(0.32));
    q.verticale(BX + BL, BY, BY + BH - 1, fosf(0.32));
    if (!storia) {   // la griglia del tempo: ogni 1, 5 o 15 minuti
        const int minuti = s.scala_tempi_ == 1 ? 1 : s.scala_tempi_ == 4 ? 5 : 15;
        for (int m = 1; m * minuti * 60.0 / secondi < BH; ++m) {
            const int y = BY + static_cast<int>(std::lround(m * minuti * 60.0 / secondi));
            q.punti_o(BX, BX + BL, y, fosf(0.42), 4);
            const std::string n = std::to_string(m * minuti) + "'";
            q.testo(f5, BX - 8 - largo(f5, n), y - 3, n, 0.6);
        }
        const std::string ora = tr("ORA");
        q.testo(f5, std::max(0, BX - 8 - largo(f5, ora)), BY - 2, ora, 0.6);
    }
    const auto x_di = [&](double g) { return BX + static_cast<int>(normalizza_360(g)); };
    // gli echi dell'ultimo ping sotto il ghiaccio: tacche che si spengono, senza lettera
    for (const auto& e : s.echi_) {
        const double eta = (s.tempo_ - e.t) / SonarEnhanced::ECO_DURATA_S;
        if (eta >= 0.0 && eta < 1.0) q.pieno(x_di(e.rilevamento) - 1, BY, 3, 8 - static_cast<int>(eta * 6.0), fosf((e.eccesso_db > 6.0 ? 1.0 : 0.7) * (1.0 - 0.6 * eta)));
    }
    q.triangolo(x_di(s.rotta_), BY, static_cast<std::uint8_t>(colori::BIANCO), 4);   // la prua
    // il fascio puntato: due righe a puntini e le staffe
    const int bx = x_di(s.fascio_puntato());
    const auto giallo = static_cast<std::uint8_t>(colori::GIALLO);
    for (const int dx : {-6, 6}) q.punti_v(bx + dx, BY + 1, BY + BH - 1, 0, 2), q.punti_v(bx + dx, BY, BY + BH - 1, giallo, 2);   // sul nero, per staccare da un contatto forte
    q.orizzontale(bx - 6, bx - 3, BY + BH - 1, giallo);
    q.orizzontale(bx + 3, bx + 6, BY + BH - 1, giallo);
    // i contatti: la bandierina sulla scala, la traccia di dove sono passati; quello che il fascio segue e' pieno
    std::vector<const TrackerSonar*> ordinati;
    for (const auto& x : s.tracker_) ordinati.push_back(&x);
    std::sort(ordinati.begin(), ordinati.end(), [](const TrackerSonar* a, const TrackerSonar* b) { return normalizza_360(a->rilevamento) < normalizza_360(b->rilevamento); });
    int libero = BX;
    for (const TrackerSonar* c : ordinati) {
        const int cx = x_di(c->rilevamento);
        if (!storia)
            for (std::size_t i = 0; i < c->storia.size(); i += static_cast<std::size_t>(4 * s.scala_tempi_)) {
                const int y = static_cast<int>(i) / s.scala_tempi_, px = x_di(c->storia[i]);
                if (y >= BH) break;
                q.punto(px - 1, BY + y, 0), q.punto(px + 1, BY + y, 0);
                q.punto(px, BY + y, static_cast<std::uint8_t>(colori::BIANCO));
            }
        const auto [chiaro, scuro] = tono(*c, s.modo_);
        const std::string n = "S" + std::to_string(c->numero);
        const int lw = largo(f5, n) + 5, lx = std::min(std::max(cx - lw / 2, libero), BX + BL + 8 - lw);
        libero = lx + lw + 2;
        const bool seguito = c->numero == s.segue_tracker_ && !s.fascio_fisso_;
        q.pieno(lx, 16, lw, 10, seguito ? chiaro : scuro);
        q.orizzontale(lx, lx + lw - 1, 16, chiaro);
        q.colorato(f5, lx + 3, 18, n, static_cast<std::uint8_t>(seguito ? colori::NERO : colori::BIANCO));
        q.triangolo(cx, BY - 5, chiaro);
        area(q.ox + lx - 1, q.oy + 15, lw + 2, 12, "sonar_tracker_" + std::to_string(c->numero));
    }
    // la scala dei colori
    for (int y = 0; y < BH - 22; ++y)
        for (int x = 0; x < 6; ++x) q.punto(q.w - 14 + x, BY + 10 + y, cascate::indice(1.0 - static_cast<double>(y) / (BH - 23), x, y, SCALA, true));
    const std::string alto = fmt("%+.0f", s.tetto_), basso = fmt("%+.0f", s.pavimento_);
    q.testo(f5, q.w - 2 - largo(f5, alto), BY - 1, alto, 0.6);
    q.testo(f5, q.w - 2 - largo(f5, basso), BY + BH - 9, basso, 0.6);
    // il modo RIGHE: la lista sta qui, sulle righe piu' vecchie, cosi' il LOFAR con le sue marche resta tutto in vista
    if (lista_righe(s)) s.righe_auto_.disegna_lista(q.t, f5, {q.ox + BX, q.oy + LISTA_Y, BL, BY + BH - LISTA_Y}, s.rilevatore_.confermate(), s.tempo_, aree_);
    presentazione(q, s);
}

// Sotto la cascata: il fascio in chiaro e i valori della presentazione, quello scelto con Tab a colori invertiti
void SonarLargo::presentazione(Schermo& q, const SonarEnhanced& s) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    const int y = q.h - 11;
    const int xf = q.testo(f5, 2, y, trc("sonar", "FASCIO"), 0.6) + 4;
    int x = q.colorato(f7, xf, y - 2, fmt("%03.0f°", std::fmod(std::round(normalizza_360(s.fascio_puntato())), 360.0)), static_cast<std::uint8_t>(colori::GIALLO)) + 8;
    using Campo = SonarEnhanced::Campo;
    struct Voce { Campo campo; std::string testo; };
    std::vector<Voce> v{{Campo::pavimento, std::string(tr("PAV")) + fmt(" %+.0f", s.pavimento_)}, {Campo::tetto, std::string(tr("TETTO")) + fmt(" %+.0f", s.tetto_)},
                        {Campo::palette, nome_palette(s.palette_)}, {Campo::scala_tempi, "X" + std::to_string(s.scala_tempi_)}};
    if (s.sovrapposta_ || s.campo_ == Campo::doppler) v.push_back({Campo::doppler, "K " + fmt("%.4f", s.k_)});
    if (s.modo_ == ModoSonar::anni_89) v.push_back({Campo::persistenza, std::string(tr("PERS")) + fmt(" %.2f", cascate::coefficiente(s.persistenza_))});
    else v.push_back({Campo::colore_rilevamento, std::string(tr("RIL")) + " " + (s.colore_ril_ ? tr("SI") : "NO")});
    v.push_back({Campo::maschera, std::string(tr("MASCH")) + " " + (s.maschera_ ? tr("SI") : "NO")});
    int somma = 0;
    for (const auto& c : v) somma += largo(f5, c.testo);
    const int passo = std::clamp((q.w - 4 - x - somma) / static_cast<int>(v.size()), 4, 14);
    x = std::max(x, q.w - 4 - somma - passo * (static_cast<int>(v.size()) - 1));
    for (const auto& c : v) {
        const int w = largo(f5, c.testo);
        if (c.campo == s.campo_) {
            q.pieno(x - 2, y - 2, w + 4, 11, fosf(0.62));
            q.colorato(f5, x, y, c.testo, 0);
        } else {
            q.testo(f5, x, y, c.testo, 0.55);
        }
        area(q.ox + x - 2, q.oy + y - 3, w + 4, 13, "sonar_campo_" + std::to_string(static_cast<int>(c.campo)));
        x += w + passo;
    }
}

// --------------------------------------------------------------------------------- B: il LOFAR del fascio e il DEMON
std::string SonarLargo::testo_cursore(const SonarEnhanced& s) {
    const double secondi = SonarEnhanced::PASSO_S * s.scala_tempi_;
    const std::string verniero = s.riga_ ? tr("F SGANCIA") : tr("F VERNIERO");
    switch (s.cursore_) {
        case Cursore::spento: return {};
        case Cursore::lettura: return std::string(tr("CURSORE")) + fmt(" %.1f HZ  ", s.cursore_hz_) + tempo_indietro(s.cursore_riga_ * secondi) + "   " + verniero;
        case Cursore::delta:
            return fmt("DELTA %+.2f HZ  ", s.cursore_hz_ - s.riferimento_hz_) + tempo_indietro(std::abs(s.cursore_riga_ - s.riferimento_riga_) * secondi).substr(1) + "  (" + tr("RIF.") +
                   fmt(" %.1f HZ)", s.riferimento_hz_) + "   " + verniero;
        case Cursore::armonico: return std::string(tr("ARMONICHE DI")) + fmt(" %.2f HZ (K F)", s.cursore_hz_) + "   " + verniero;
        case Cursore::demon: return std::string(tr("DEMON: FRECCE ASSE E PALE")) + (s.modo_ == ModoSonar::moderno ? tr(", F AGGANCIA LA SERIE") : "");
        case Cursore::righe: return tr("RIGHE AUTOMATICHE: SU E GIU' LA RIGA, F IL VERNIERO");
        case Cursore::storia: return trf("STORIA: SU E GIU' IL TEMPO, {} LA RISOLUZIONE, F LA COMPARSA", tasti_valore());
    }
    return {};
}

void SonarLargo::analisi_fascio(Schermo& q, const SonarEnhanced& s) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    const auto [f0, f1] = s.vista_hz();
    const bool d89 = s.modo_ == ModoSonar::anni_89;
    const auto giallo = static_cast<std::uint8_t>(colori::GIALLO);
    q.testo(f7, 2, 1, "LOFAR", 0.95);
    const std::string chi = s.fascio_fisso_ ? trc("sonar", "A MANO") : s.segue_tracker_ ? "S" + std::to_string(s.segue_tracker_) : trc("sonar", "BERSAGLIO");
    const int xt = q.colorato(f7, 48, 1, fmt("%03.0f°", std::fmod(std::round(normalizza_360(s.fascio_puntato())), 360.0)) + "  " + chi, giallo);
    static constexpr const char* CUFFIA[] = {N_("IN CUFFIA"), N_("OTTAVA SU"), N_("CUFFIA X4"), N_("CUFFIA X16")};
    const std::string banda = fmt(s.zoom_ > 1 ? "%.1f-" : "%.0f-", f0) + fmt(s.zoom_ > 1 ? "%.1f HZ" : "%.0f HZ", f1);
    const std::string coda = banda + "   X" + std::to_string(s.zoom_) + "   " + tr(CUFFIA[static_cast<int>(s.modo_cuffia_)]);
    std::string stato = std::string(tr("* PROPRIA")) + "   " + coda;
    if (largo(f5, stato) > q.w - 10 - xt) stato = coda;
    q.testo(f5, q.w - 2 - largo(f5, stato), 3, stato, 0.66);
    q.orizzontale(0, q.w - 1, 13, fosf(0.32));
    if (s.zoom_ > 1) {   // lo zoom: la finestra nella banda intera, sulla riga sotto il titolo
        const double b0 = s.f_min(), b1 = F_MAX;
        const int xa = static_cast<int>((f0 - b0) / (b1 - b0) * q.w), xb = static_cast<int>((f1 - b0) / (b1 - b0) * q.w);
        q.pieno(xa, 14, std::max(4, xb - xa), 2, fosf(0.92));
    }
    ascan(q, s, f0, f1);

    const auto k = static_cast<std::size_t>(SonarEnhanced::indice_scala(s.scala_tempi_));
    const auto& righe = s.lofar_[k];
    const bool storia = s.cursore_ == Cursore::storia && s.storia_lofar_;
    if (storia) {
        StileStoria sl;
        sl.modo_1989 = d89;
        sl.scala = SCALA;
        sl.pavimento_db = s.pavimento_ - RIALZO_DB;
        sl.tetto_db = s.tetto_ - RIALZO_DB;
        sl.x0 = f0;
        sl.x1 = f1;
        s.vista_storia_.disegna(q.t, f5, {q.ox + LX, q.oy + LY, LL, LH}, *s.storia_lofar_, s.tempo_, sl);
    } else {
        Strato& z = strato_lofar_;
        const bool ril = s.colore_rilevamento() && s.scala_tempi_ == 1;
        std::vector<double> chiave{static_cast<double>(s.numero_lofar_[k]), static_cast<double>(righe.size()), static_cast<double>(k), s.pavimento_, s.tetto_, f0, f1, ril ? 1.0 : 0.0, d89 ? 1.0 : 0.0};
        if (z.chiave != chiave || z.indici.empty()) {
            z.chiave = std::move(chiave);
            z.indici.assign(static_cast<std::size_t>(LL) * LH, VETRO);
            const long ultima = s.numero_lofar_[k];
            const int quante = std::min(LH, static_cast<int>(righe.size()));
            lofar_.tieni(ultima - quante + 1);
            for (int y = 0; y < quante; ++y) {
                const auto& sp = righe[static_cast<std::size_t>(y)];
                const auto& px = lofar_.riga(sp, (ultima - y) * 4 + static_cast<long>(k), f0, f1);
                // il colore per rilevamento: le righe piu' forti in un fascio vicino, blu a sinistra e viola a dritta
                const std::vector<std::int8_t>* lati = ril && static_cast<std::size_t>(y) < s.lati_.size() && !s.lati_[static_cast<std::size_t>(y)].empty() ? &s.lati_[static_cast<std::size_t>(y)] : nullptr;
                const double ey = (LY + y + 0.5) / q.h * 2 - 1;
                for (int x = 0; x < LL; ++x) {
                    auto& cella = z.indici[static_cast<std::size_t>(y) * LL + static_cast<std::size_t>(x)];
                    const double db = static_cast<double>(px[static_cast<std::size_t>(x)]) + RIALZO_DB;
                    double u = std::pow(cascate::frazione(db, s.pavimento_, s.tetto_), 0.80);
                    if (lati && db > s.pavimento_ + 2.5 && sp.df_hz > 0.0) {
                        const auto bin = static_cast<long>((f0 + (x + 0.5) * (f1 - f0) / LL - sp.f0_hz) / sp.df_hz);
                        const int lato = bin >= 0 && static_cast<std::size_t>(bin) < lati->size() ? (*lati)[static_cast<std::size_t>(bin)] : 0;
                        if (lato != 0) {
                            cella = lato < 0 ? (u > 0.5 ? BLU_CHIARO : static_cast<std::uint8_t>(colori::BLU)) : (u > 0.5 ? VIOLA : VIOLA_SCURO);
                            continue;
                        }
                    }
                    if (d89) u = std::max(u, 0.07 * static_cast<double>(grana(x, ultima - y, 79)));
                    const double ex = (LX + x + 0.5) / q.w * 2 - 1;
                    u *= (1.0 - 0.10 * ex * ex * ex * ex - 0.10 * ey * ey * ey * ey) * (y % 2 ? (d89 ? 0.84 : 0.93) : 1.0);
                    cella = cascate::indice(std::clamp(u, 0.0, 1.0), q.ox + LX + x, q.oy + LY + y, SCALA, true);
                }
            }
        }
        for (int y = 0; y < LH; ++y)
            for (int x = 0; x < LL; ++x)
                if (const auto v = z.indici[static_cast<std::size_t>(y) * LL + static_cast<std::size_t>(x)]; v != VETRO) q.punto(LX + x, LY + y, v);
        const int minuti = s.scala_tempi_ == 1 ? 1 : s.scala_tempi_ == 4 ? 5 : 15;
        const double passo = minuti * 60.0 / (SonarEnhanced::PASSO_S * s.scala_tempi_);
        for (int m = 1; m * passo < LH; ++m) q.punti_o(LX, LX + LL - 1, LY + static_cast<int>(std::lround(m * passo)), fosf(0.36), 4);
    }
    q.verticale(LX - 1, LY, LY + LH - 1, fosf(0.32));
    q.verticale(LX + LL, LY, LY + LH - 1, fosf(0.32));
    // la scala delle frequenze: un passo tondo con al piu' 9 numeri
    const int yf = LY + LH;
    q.orizzontale(LX, LX + LL - 1, yf, fosf(0.5));
    double passo = 100.0;
    for (const double p : {0.5, 1.0, 2.0, 5.0, 10.0, 20.0, 50.0, 100.0})
        if ((f1 - f0) / p <= 9.0) { passo = p; break; }
    const auto x_di = [&, a = f0, b = f1](double hz) { return LX + static_cast<int>((hz - a) / (b - a) * LL); };
    for (double hz = std::ceil(f0 / (passo / 5)) * (passo / 5); hz <= f1 + 1e-6; hz += passo / 5) {
        const double quoto = hz / passo;
        const bool tondo = std::fabs(quoto - std::round(quoto)) < 1e-6;
        q.verticale(std::min(x_di(hz), LX + LL - 1), yf, yf + (tondo ? 4 : 2), fosf(0.5));
        if (!tondo) continue;
        const std::string n = fmt("%g", std::round(hz * 10.0) / 10.0);
        if (const int x = x_di(hz) - largo(f5, n) / 2; x >= 0 && x + largo(f5, n) < LX + LL - 22) q.testo(f5, x, yf + 6, n, 0.65);
    }
    q.testo(f5, LX + LL - largo(f5, "HZ"), yf + 6, "HZ", 0.65);
    segni_lofar(q, s, f0, f1);
    demon(q, s);
    if (s.riga_) {   // il riquadro del verniero, a destra sulla cascata
        SonarEnhanced::Disposizione d;
        d.lx = q.ox + LX;
        d.lw = LL;
        d.ly = q.oy + LY - 3;
        d.misura_w = 214;
        s.disegna_riga_misurata(q.t, f5, d);
    }
}

// Lo spettro di adesso: la griglia dei dB, il massimo tenuto a puntini, il pieno sfumato e la traccia. Con uno slot in
// confronto: affiancato (mezza altezza per uno), sovrapposto, o la differenza
void SonarLargo::ascan(Schermo& q, const SonarEnhanced& s, double f0, double f1) const {
    const auto& righe = s.lofar_[0];
    const bool d89 = s.modo_ == ModoSonar::anni_89;
    q.orizzontale(LX, LX + LL - 1, SY + SH, fosf(0.5));
    if (righe.empty()) return;
    const long ultima = s.numero_lofar_[0];
    const std::size_t quante = std::min<std::size_t>(30, righe.size());
    spettro_.tieni(ultima - 29);
    const double basso = s.pavimento_ - RIALZO_DB - 1.5, campo = s.tetto_ - s.pavimento_ + 5.0;
    const auto alto_px = [&](double db, int alto) { return static_cast<int>(std::lround(std::clamp((db - basso) / campo, 0.0, 1.0) * (alto - 2))); };
    std::vector<float> massimo(LL, -99.0f);
    for (std::size_t r = 0; r < quante; ++r) {
        const auto& px = spettro_.riga(righe[r], ultima - static_cast<long>(r), f0, f1);
        for (std::size_t x = 0; x < massimo.size(); ++x) massimo[x] = std::max(massimo[x], px[x]);
    }
    const std::vector<float>& ora = spettro_.riga(righe.front(), ultima, f0, f1);
    const auto& sl = s.slots_[static_cast<std::size_t>(s.slot_)];
    using Confronto = SonarEnhanced::Confronto;
    const bool con_slot = s.confronto_ != Confronto::spento && sl.pieno;
    const auto traccia = [&](const std::vector<float>& v, int base, int alto, std::uint8_t colore) {
        for (int x = 0; x < LL; ++x) {
            const int y1 = base - 1 - alto_px(static_cast<double>(v[static_cast<std::size_t>(x)]), alto);
            const int y0 = x ? base - 1 - alto_px(static_cast<double>(v[static_cast<std::size_t>(x - 1)]), alto) : y1;
            q.verticale(LX + x, std::min(y0, y1), std::max(y0, y1), colore);
        }
    };
    const int fondo = SY + SH;
    if (con_slot && s.confronto_ == Confronto::differenza) {
        const auto dif = pixel_lofar(differenza(righe.front(), sl.spettro), f0, f1, LL);
        const int zero = SY + SH / 2;
        q.punti_o(LX, LX + LL - 1, zero, fosf(0.5), 2);
        for (int x = 0; x < LL; ++x) {
            const double v = static_cast<double>(dif[static_cast<std::size_t>(x)]);
            const int y = zero - std::clamp(static_cast<int>(v / campo * SH), -SH / 2 + 1, SH / 2 - 1);
            if (y != zero) q.verticale(LX + x, std::min(y, zero), std::max(y, zero), v >= 0 ? fosf(0.85) : static_cast<std::uint8_t>(colori::ROSSO));
        }
    } else {
        const bool meta = con_slot && s.confronto_ == Confronto::affiancato;
        const int alto = meta ? SH / 2 : SH, base = meta ? SY + SH / 2 : fondo;
        for (double db = std::ceil((basso + 1.0) / 5.0) * 5.0; db < basso + campo - 1.0; db += 5.0) q.punti_o(LX, LX + LL - 1, base - 1 - alto_px(db, alto), fosf(0.28), 4);
        if (d89 && !con_slot && s.palette_ == PaletteSonar::fosforo) {   // la traccia resta sul fosforo e si spegne piano
            if (!traccia_) traccia_.emplace(LL, SH);
            traccia_->decadi(cascate::coefficiente(s.persistenza_));
            for (int x = 1; x < LL; ++x)
                traccia_->linea(x - 1, SH - 1 - alto_px(static_cast<double>(ora[static_cast<std::size_t>(x - 1)]), SH), x, SH - 1 - alto_px(static_cast<double>(ora[static_cast<std::size_t>(x)]), SH), 0.95);
            cascate::Fosforo::Effetti e;
            e.righe = 0.92;
            traccia_->componi(q.t, q.ox + LX, q.oy + SY, SCALA, e);
        } else {
            for (int x = 0; x < LL; ++x) {
                const auto i = static_cast<std::size_t>(x);
                for (int y = base - 1 - alto_px(static_cast<double>(ora[i]), alto); y < base; ++y) {
                    const double u = static_cast<double>(base - y) / alto;
                    if (u * 0.9 + 0.06 > cascate::soglia_bayer(q.ox + x, q.oy + y) * 0.8) q.punto(LX + x, y, fosf(0.16 + 0.34 * u));
                }
                if (x % 2 == 0) q.punto(LX + x, base - 1 - alto_px(static_cast<double>(massimo[i]), alto), fosf(0.5));
            }
            traccia(ora, base, alto, fosf(0.92));
        }
        if (con_slot) traccia(pixel_lofar(sl.spettro, f0, f1, LL), meta ? fondo : base, alto, static_cast<std::uint8_t>(d89 ? colori::GIALLO : ROSSO_CHIARO));
    }
}

// Sopra la cascata del fascio: le righe riconosciute, il band plan della libreria, le annotazioni, i cursori, i testi
void SonarLargo::segni_lofar(Schermo& q, const SonarEnhanced& s, double f0, double f1) const {
    const Font& f5 = c_.f57;
    const bool d89 = s.modo_ == ModoSonar::anni_89, storia = s.cursore_ == Cursore::storia;
    const auto giallo = static_cast<std::uint8_t>(colori::GIALLO), bianco = static_cast<std::uint8_t>(colori::BIANCO), ciano = static_cast<std::uint8_t>(colori::CIANO_CHIARO);
    const auto x_di = [&](double hz) { return LX + static_cast<int>((hz - f0) / (f1 - f0) * LL); };
    const auto dentro = [&](double hz) { return hz >= f0 && hz < f1; };
    const auto conf = s.rilevatore_.confermate();
    // le righe del proprio battello: una tacca sotto lo spettro (blu se la maschera le toglie dall'analisi)
    for (const auto& r : s.righe_proprie_)
        if (dentro(r.hz)) q.verticale(x_di(r.hz), SY + SH + 1, SY + SH + 4, d89 ? fosf(0.5) : s.maschera_ ? BLU_CHIARO : ciano);
    // il band plan: le righe attese della voce sovrapposta, col loro colore; nel 1989 solo le tacche di 50, 60 e 400 Hz
    if (s.sovrapposta_) {
        for (const auto& r : s.sovrapposta_->righe) {
            const std::uint8_t col = colore_riga(r.tipo);
            const double a = r.hz * s.k_, b = r.hz_fine * s.k_;
            if (r.hz_fine > 0.0) {
                const int xa = std::clamp(x_di(std::min(a, b)), LX, LX + LL - 1), xb = std::clamp(x_di(std::max(a, b)), LX, LX + LL - 1);
                if (xb > xa) q.orizzontale(xa, xb, LY + 1, col);
            } else if (dentro(a)) {
                q.pieno(x_di(a) - 1, SY + SH + 5, 3, 4, col);
                if (!storia) q.punti_v(x_di(a), LY, LY + LH - 1, col);
            }
        }
    } else if (d89) {
        for (const double hz : {50.0, 60.0, 400.0})
            if (dentro(hz)) q.verticale(x_di(hz), LY - 4, LY - 1, fosf(0.85));
    }
    // moderno: le righe che escono dal fondo, col triangolo e la frequenza, le piu' forti prima; gialle quelle che
    // l'analisi automatica ha confermato, con l'asterisco quelle del proprio battello
    if (!d89 && s.cursore_ != Cursore::righe && !s.lofar_[0].empty()) {
        const auto& righe = s.lofar_[0];
        const long ultima = s.numero_lofar_[0];
        std::vector<double> media(LL, 0.0);
        const std::size_t quante = std::min<std::size_t>(12, righe.size());
        for (std::size_t r = 0; r < quante; ++r) {
            const auto& px = spettro_.riga(righe[r], ultima - static_cast<long>(r), f0, f1);
            for (std::size_t x = 0; x < media.size(); ++x) media[x] += static_cast<double>(px[x]) / static_cast<double>(quante);
        }
        std::vector<int> picchi;
        for (int x = 3; x < LL - 3; ++x) {
            const double v = media[static_cast<std::size_t>(x)];
            bool cima = v > 3.0;
            for (int i = -3; i <= 3; ++i) cima = cima && v >= media[static_cast<std::size_t>(x + i)];
            if (cima) picchi.push_back(x);
        }
        std::sort(picchi.begin(), picchi.end(), [&](int a, int b) { return media[static_cast<std::size_t>(a)] > media[static_cast<std::size_t>(b)]; });
        const double per_px = (f1 - f0) / LL, vicino = std::max(1.6 * per_px, 0.3);
        std::vector<std::pair<int, int>> posti;
        const int decimali = per_px < 0.3 ? 1 : 0;
        for (const int x : picchi) {
            const double hz = f0 + (x + 0.5) * per_px;
            const bool propria = std::any_of(s.righe_proprie_.begin(), s.righe_proprie_.end(), [&](const RigaPropria& p) { return std::fabs(p.hz - hz) < vicino; });
            const auto it = std::find_if(conf.begin(), conf.end(), [&](const RigaAutomatica& r) { return std::fabs(r.hz - hz) < vicino; });
            const std::uint8_t col = propria ? fosf(0.55) : it != conf.end() ? giallo : fosf(0.78);
            q.triangolo(LX + x, LY - 4, col);
            const std::string n = num(it != conf.end() ? it->hz : hz, decimali) + (propria ? "*" : "");
            const int lw = largo(f5, n), lx = std::clamp(LX + x - lw / 2, LX, LX + LL - 1 - lw);
            if (posti.size() >= 14 || std::any_of(posti.begin(), posti.end(), [&](const auto& p) { return lx < p.first + p.second + 3 && p.first < lx + lw + 3; })) continue;
            posti.push_back({lx, lw});
            q.colorato(f5, lx, SY - 11, n, col);
            q.punti_v(LX + x, SY - 2, SY + 6, propria ? fosf(0.35) : it != conf.end() ? static_cast<std::uint8_t>(colori::MARRONE) : fosf(0.35), 2);
        }
    }
    if (!d89 && s.cursore_ == Cursore::righe) {   // il modo RIGHE: le marche coi numeri e la lista
        StileRighe sr;
        sr.f0_hz = f0;
        sr.f1_hz = f1;
        s.righe_auto_.disegna_marche(q.t, f5, {q.ox + LX, q.oy + LY, LL, LH}, conf, sr, aree_);
    }
    if (!storia) {
        for (const auto& a : s.annotazioni_) {   // le annotazioni scendono con la cascata
            const int r = static_cast<int>((s.tempo_ - a.tempo) / (SonarEnhanced::PASSO_S * s.scala_tempi_));
            if (r < 0 || r >= LH || !dentro(a.hz)) continue;
            const int x = x_di(a.hz), y = LY + r;
            q.orizzontale(x - 3, x + 3, y, bianco);
            q.verticale(x, y - 3, y + 3, bianco);
            q.ombra(f5, std::min(x + 5, LX + LL - 16), y - 3, "N" + std::to_string(a.numero), bianco);
        }
        // i cursori
        const auto croce = [&](double hz, int riga, std::uint8_t col) {
            if (!dentro(hz)) return;
            const int x = x_di(hz), y = LY + std::min(riga, LH - 1);
            q.punti_v(x, SY, LY + LH - 1, col, 2);
            for (const int dy : {-1, 1}) q.orizzontale(x - 5, x + 5, y + dy, 0);
            q.orizzontale(x - 5, x + 5, y, col);
        };
        if (s.cursore_ == Cursore::delta) croce(s.riferimento_hz_, s.riferimento_riga_, giallo);
        if (s.cursore_ == Cursore::lettura || s.cursore_ == Cursore::delta || s.cursore_ == Cursore::armonico) croce(s.cursore_hz_, s.cursore_riga_, bianco);
        if (s.cursore_ == Cursore::armonico) {
            const int passo = std::max(1, x_di(2.0 * s.cursore_hz_) - x_di(s.cursore_hz_)), ogni = std::max(1, (14 + passo - 1) / passo);
            for (int k = 2; s.cursore_hz_ * k < f1; ++k)
                if (dentro(s.cursore_hz_ * k)) {
                    q.punti_v(x_di(s.cursore_hz_ * k), LY, LY + LH - 1, giallo);
                    if (k % ogni == 0) q.ombra(f5, x_di(s.cursore_hz_ * k) + 2, LY + 2, std::to_string(k), giallo);
                }
        }
        if (s.colore_rilevamento() && s.scala_tempi_ == 1 && !s.riga_) {
            const std::string l = tr("RIL: SN BLU  DR VIOLA");
            q.ombra(f5, LX + LL - 3 - largo(f5, l), LY + LH - 10, l, fosf(0.55));
        }
    }
    // i testi sopra lo spettro, uno per riga: il cursore, la voce della libreria, le righe proprie, lo slot
    int y = SY + 1;
    const auto riga = [&](const std::string& x, std::uint8_t col) {
        if (x.empty() || y > SY + SH - 8) return;
        q.ombra(f5, LX + 3, y, entro(f5, x, LL - 6), col);
        y += 10;
    };
    riga(testo_cursore(s), giallo);
    if (s.sovrapposta_) riga(std::string(tr("VOCE")) + " " + s.nome_voce(s.sovrapposta_->id) + fmt("  K %.4f", s.k_) + fmt(" (%+.1f KN)", (s.k_ - 1.0) * C_SUONO / NODO), ciano);
    if (s.confronto_ != SonarEnhanced::Confronto::spento) {
        static constexpr const char* MODI[] = {"", N_("AFFIANCATO"), N_("SOVRAPPOSTO"), N_("DIFFERENZA")};
        const auto& sl = s.slots_[static_cast<std::size_t>(s.slot_)];
        riga("SLOT " + std::to_string(s.slot_ + 1) + " " + (sl.pieno ? sl.origine : std::string(trc("sonar", "VUOTO"))) + "  " + tr(MODI[static_cast<int>(s.confronto_)]),
             static_cast<std::uint8_t>(d89 ? colori::GIALLO : ROSSO_CHIARO));
    }
    if (s.campo_ == SonarEnhanced::Campo::maschera) {
        std::string cat = std::string(tr("RIGHE PROPRIE")) + (s.maschera_ ? " " + std::string(tr("(MASCHERATE):")) : std::string(":"));
        if (s.righe_proprie_.empty()) cat += " " + std::string(tr("NESSUNA NEL FASCIO"));
        for (std::size_t i = 0; i < s.righe_proprie_.size(); ++i) cat += "  " + num(s.righe_proprie_[i].hz, 1) + " " + maiuscolo(tr(s.righe_proprie_[i].macchina));
        riga(cat, d89 ? fosf(0.8) : BLU_CHIARO);
    } else if (s.tempo_ < s.riga_nuova_fino_) {
        riga(std::string(tr("RIGA PROPRIA NUOVA A")) + " " + num(s.riga_nuova_hz_, 1) + " HZ" + (s.maschera_ ? " " + std::string(tr("(MASCHERATA)")) : std::string()), giallo);
    }
}

void SonarLargo::demon(Schermo& q, const SonarEnhanced& s) const {
    const Font& f5 = c_.f57;
    const bool d89 = s.modo_ == ModoSonar::anni_89;
    q.orizzontale(0, q.w - 1, DY - 1, fosf(0.32));
    q.testo(f5, 2, DY + 3, "DEMON 0-40 HZ", 0.8);
    const auto k = static_cast<std::size_t>(CascataDemon::indice_scala(s.scala_tempi_));
    const auto& righe = s.demon_casc_.righe(s.scala_tempi_);
    Strato& z = strato_demon_;
    std::vector<double> chiave{static_cast<double>(s.numero_lofar_[0]), static_cast<double>(righe.size()), static_cast<double>(k), d89 ? 1.0 : 0.0};
    if (z.chiave != chiave || z.indici.empty()) {
        z.chiave = std::move(chiave);
        z.indici.assign(static_cast<std::size_t>(LL) * DH, VETRO);
        for (int y = 0; y < DH && y < static_cast<int>(righe.size()); ++y) {
            const Spettro& r = righe[static_cast<std::size_t>(y)];
            const double df = r.df_hz > 0.0 ? r.df_hz : 0.1;
            const long numero = s.numero_lofar_[0] / (k == 0 ? 1 : k == 1 ? 4 : 16) - y;
            for (int x = 0; x < LL; ++x) {
                float m = 0.0f;
                for (double hz = static_cast<double>(x) / DEMON_PX_HZ + 0.001; hz < static_cast<double>(x + 1) / DEMON_PX_HZ; hz += df)
                    if (const auto i = static_cast<std::size_t>(std::max(0.0, (hz - r.f0_hz) / df)); i < r.snr_db.size()) m = std::max(m, r.snr_db[i]);
                double u = std::pow(std::clamp((static_cast<double>(m) - 0.4 + static_cast<double>(grana(x, numero, 55)) * 1.6) / 11.0, 0.0, 1.0), 0.9);
                u *= y % 2 ? (d89 ? 0.84 : 0.93) : 1.0;
                z.indici[static_cast<std::size_t>(y) * LL + static_cast<std::size_t>(x)] = cascate::indice(u, q.ox + LX + x, q.oy + DC + y, SCALA, true);
            }
        }
    }
    for (int y = 0; y < DH; ++y)
        for (int x = 0; x < LL; ++x)
            if (const auto v = z.indici[static_cast<std::size_t>(y) * LL + static_cast<std::size_t>(x)]; v != VETRO) q.punto(LX + x, DC + y, v);
    // la serie: i cursori armonici messi a mano (o agganciati), se no nel moderno la prima serie letta nel fascio
    const auto cursori = s.demon_casc_.lettura();
    std::optional<LetturaDemon> l = cursori;
    if (!l && !d89) {
        if (const auto serie = s.demon_casc_.serie(); !serie.empty()) l = serie.front();
        else l = s.lettura_;
    }
    if (l && l->asse_hz > 0.0) {
        for (int i = 1; i <= std::max(1, l->pale) * 3; ++i) {
            const int x = LX + static_cast<int>(std::lround(l->asse_hz * i * DEMON_PX_HZ));
            if (x >= LX + LL) break;
            const bool pala = l->pale > 0 && i % l->pale == 0;
            if (!pala && i > 1 && l->asse_hz * DEMON_PX_HZ < 12.0) continue;   // un asse lento: solo la prima e le pale
            const auto col = static_cast<std::uint8_t>(pala ? ROSSO_CHIARO : colori::GIALLO);
            q.triangolo(x, DC - 4, col);
            if (cursori && (pala || i == 1)) q.punti_v(x, DC, DC + DH - 1, col, 2);
        }
        const std::string x = std::string(tr("ASSE")) + " " + num(l->asse_hz, 1) + " HZ  " + num(l->asse_hz * 60.0, 0) + " " + tr("GIRI") + "  " + std::to_string(l->pale) + " " + tr("PALE") + "  " +
                              tr("PALA") + " " + num(l->pala_hz, 1) + " HZ";
        q.colorato(f5, q.w - 4 - largo(f5, x), DY + 3, x, static_cast<std::uint8_t>(colori::GIALLO));
    } else {
        const std::string x = trc("sonar", "NESSUNA CAVITAZIONE LEGGIBILE");
        q.testo(f5, q.w - 4 - largo(f5, x), DY + 3, x, 0.5);
    }
    for (int hz = 0; hz <= 40; ++hz) {
        const int x = std::min(LX + hz * DEMON_PX_HZ, LX + LL - 1);
        q.verticale(x, DC + DH, DC + DH + (hz % 5 ? 0 : 1), fosf(0.5));
        if (hz % 5 == 0 && hz && hz < 40) q.testo(f5, x - largo(f5, std::to_string(hz)) / 2, q.h - 10, std::to_string(hz), 0.6);
    }
}

// ------------------------------------------------------- le pagine: l'analizzatore (4) e la libreria (B)
void SonarLargo::pagina_analizzatore(Schermo& q, const SonarEnhanced& s) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    const auto giallo = static_cast<std::uint8_t>(colori::GIALLO);
    q.testo(f7, 2, 1, tr("ANALIZZATORE"), 0.95);
    const std::string chiude = trf("FASCIO {}   4 CHIUDE", fmt("%03.0f°", normalizza_360(s.fascio_)));
    q.testo(f5, q.w - 2 - largo(f5, chiude), 3, chiude, 0.66);
    q.orizzontale(0, q.w - 1, 13, fosf(0.32));
    // il responso, e sotto le voci provate con quante righe spiegano, il fattore Doppler e la velocita' radiale
    int y = 19;
    if (!s.confronti_.empty()) {
        auto l = s.lettura_analisi(24);
        if (largo(f7, l.testo) > q.w - 4) l = s.lettura_analisi(24, true);
        if (l.nome) q.colorato(f7, 2, y, entro(f7, l.testo, q.w - 4), giallo);
        else q.testo(f7, 2, y, entro(f7, l.testo, q.w - 4), 0.85);
    } else {
        q.testo(f7, 2, y, entro(f7, tr("NESSUNA IPOTESI: POCHE RIGHE NEL FASCIO"), q.w - 4), 0.7);
    }
    y += 16;
    const int XV = 2, XR = 196, XK = 256, XN = 318, XB = 372;
    q.testo(f5, XV, y, trc("sonar", "VOCE PROVATA"), 0.6), q.testo(f5, XR, y, tr("RIGHE"), 0.6), q.testo(f5, XK, y, "K", 0.6), q.testo(f5, XN, y, tr("NODI"), 0.6), q.testo(f5, XB, y, trc("sonar", "MANCANO"), 0.6);
    y += 11;
    const auto rette = voci_rette(s.confronti_);
    const std::size_t lette = s.confronti_.empty() ? 0 : [&] {
        std::vector<double> visti;
        for (const auto& p : s.confronti_.front().concordi)
            if (std::find(visti.begin(), visti.end(), p.first.hz) == visti.end()) visti.push_back(p.first.hz);
        return visti.size() + s.confronti_.front().in_piu.size();
    }();
    for (std::size_t i = 0; i < std::min<std::size_t>(5, s.confronti_.size()); ++i, y += 10) {
        const auto& c = s.confronti_[i];
        const auto it = std::find_if(rette.begin(), rette.end(), [&](const VoceRetta& v) { return v.c == &c; });
        const double u = it != rette.end() ? 0.95 : 0.5;   // in ombra quelle che le righe non reggono
        std::vector<double> visti;
        for (const auto& p : c.concordi)
            if (std::find(visti.begin(), visti.end(), p.first.hz) == visti.end()) visti.push_back(p.first.hz);
        q.testo(f5, XV, y, entro(f5, s.nome_voce(c.id), XR - XV - 8), u);
        q.testo(f5, XR, y, std::to_string(visti.size()) + "/" + std::to_string(lette), u);
        q.testo(f5, XK, y, num(c.fattore_doppler, 4), u);
        q.testo(f5, XN, y, fmt("%+.0f", c.velocita_radiale_kn), u);
        q.testo(f5, XB, y, std::to_string(c.mancanti.size()), u);
    }
    if (s.confronti_.empty()) y += 10;
    // le famiglie armoniche e le righe lette
    y = 100;
    q.orizzontale(0, q.w - 1, y, fosf(0.28));
    y += 5;
    std::string fam = std::string(tr("FAMIGLIE:"));
    for (std::size_t i = 0; i < std::min<std::size_t>(3, s.famiglie_.size()); ++i) {
        const auto& x = s.famiglie_[i];
        fam += std::string(i ? "   " : " ") + maiuscolo(tr(x.indizio)) + " " +
               (x.pale_stimate ? num(x.pala_hz, 1) + " HZ " + std::to_string(x.pale_stimate) + " " + tr("PALE") : num(x.f1_hz, 1) + " HZ X" + std::to_string(x.armoniche.size()));
    }
    if (s.famiglie_.empty()) fam += std::string(" ") + trc("sonar", "NESSUNA");
    q.testo(f5, 2, y, entro(f5, fam, q.w - 4), 0.85);
    y += 11;
    if (!s.lofar_[0].empty()) {
        std::string v = trc("sonar", "RIGHE LETTE:");
        for (const auto& r : s.righe_per_analisi()) v += " " + num(r.hz, 1);
        q.testo(f5, 2, y, entro(f5, v, q.w - 4), 0.65);
    }
    // gli otto slot, con lo spettro salvato in miniatura
    y = 128;
    q.orizzontale(0, q.w - 1, y, fosf(0.28));
    const std::string sp = trf("SPETTRI SALVATI   {} SALVA   Y SCEGLIE   C CONFRONTA", "S");
    q.testo(f5, 2, y + 5, sp, 0.6);
    const auto [f0, f1] = s.vista_hz();
    constexpr int W = 101, HS = 57;
    for (int i = 0; i < SonarEnhanced::SLOT; ++i) {
        const int x = 2 + (i % 4) * (W + 4), ys = y + 17 + (i / 4) * (HS + 4);
        const auto& sl = s.slots_[static_cast<std::size_t>(i)];
        const bool scelto = i == s.slot_;
        q.bordo(x, ys, W, HS, scelto ? giallo : fosf(0.36));
        area(q.ox + x, q.oy + ys, W, HS, "sonar_slot_" + std::to_string(i));
        if (scelto) q.colorato(f5, x + 3, ys + 3, std::to_string(i + 1), giallo);
        else q.testo(f5, x + 3, ys + 3, std::to_string(i + 1), 0.6);
        if (!sl.pieno) {
            const std::string v = trc("sonar", "VUOTO");
            q.testo(f5, x + (W - largo(f5, v)) / 2, ys + HS / 2 - 3, v, 0.36);
            continue;
        }
        q.testo(f5, x + 12, ys + 3, entro(f5, sl.origine, W - 15), 0.6);
        const auto px = pixel_lofar(sl.spettro, f0, f1, W - 4);
        int prima = -1;
        for (int a = 0; a < W - 4; ++a) {
            const double u = cascate::frazione(static_cast<double>(px[static_cast<std::size_t>(a)]) + RIALZO_DB, s.pavimento_, s.tetto_);
            const int yy = ys + HS - 3 - static_cast<int>(u * (HS - 16));
            if (prima >= 0) q.verticale(x + 2 + a, std::min(prima, yy), std::max(prima, yy), fosf(0.8));
            prima = yy;
        }
    }
}

void SonarLargo::libreria_elenco(Schermo& q, const SonarEnhanced& s) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    q.testo(f7, 2, 1, tr("LIBRERIA"), 0.95);
    int x = 2 + largo(f7, tr("LIBRERIA")) + 14;
    for (int i = 0; i < 5; ++i) {
        const std::string n = maiuscolo(trc("acustica", SCHEDE[i]));
        const int w = largo(f5, n);
        if (i == s.scheda_) {
            q.pieno(x - 3, 1, w + 6, 11, fosf(0.62));
            q.colorato(f5, x, 3, n, 0);
        } else {
            q.testo(f5, x, 3, n, 0.55);
        }
        area(q.ox + x - 3, q.oy, w + 6, 13, "sonar_scheda_" + std::to_string(i));
        x += w + 9;
    }
    q.orizzontale(0, q.w - 1, 13, fosf(0.32));
    constexpr int VISIBILI = 23;
    const int totale = static_cast<int>(s.nomi_elenco_.size()), primo = std::clamp(s.voce_ - VISIBILI / 2, 0, std::max(0, totale - VISIBILI));
    for (int i = primo; i < std::min(totale, primo + VISIBILI); ++i) {
        const int y = 18 + (i - primo) * 10;
        const std::string n = entro(f5, s.nomi_elenco_[static_cast<std::size_t>(i)], q.w - 20);
        if (i == s.voce_) {
            q.pieno(0, y - 2, q.w - 8, 10, fosf(0.30));
            q.testo(f5, 6, y, n, 1.0);
        } else {
            q.testo(f5, 6, y, n, 0.70);
        }
        area(q.ox, q.oy + y - 2, q.w - 8, 10, "sonar_voce_" + std::to_string(i));
    }
    if (totale == 0) q.testo(f5, 6, 18, s.catalogo_ ? tr("NESSUNA VOCE") : tr("LIBRERIA NON DISPONIBILE"), 0.6);
    if (totale > VISIBILI) {   // la barra di scorrimento
        const int alto = VISIBILI * 10, h = std::max(8, alto * VISIBILI / totale), da = (alto - h) * primo / (totale - VISIBILI);
        q.verticale(q.w - 3, 16, 16 + alto - 1, fosf(0.25));
        q.pieno(q.w - 4, 16 + da, 3, h, fosf(0.62));
    }
    const std::string aiuto = tr("TAB SCHEDA  FRECCE VOCE  INVIO SOVRAPPONI AL LOFAR  B O ESC CHIUDE");
    q.testo(f5, 2, q.h - 10, entro(f5, aiuto, q.w - 4), 0.55);
}

void SonarLargo::libreria_scheda(Schermo& q, const SonarEnhanced& s) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    if (!s.scelta_) return;
    const VoceLibreria& v = *s.scelta_;
    q.colorato(f7, 2, 1, entro(f7, s.nome_voce(v.id), q.w - 4), static_cast<std::uint8_t>(colori::GIALLO));
    q.orizzontale(0, q.w - 1, 13, fosf(0.32));
    int y = 18;
    q.testo(f5, 2, y, entro(f5, maiuscolo(trc("acustica", v.categoria)) + "  " + maiuscolo(trc("acustica", v.nazionalita)) + "  " + maiuscolo(trc("acustica", v.tipo_unita)), q.w - 4), 0.9);
    y += 11;
    if (v.pale) {
        q.testo(f5, 2, y, trf("ELICA A {} PALE  {} GIRI AL MINUTO PER NODO", v.pale, num(v.giri_per_nodo, 1)), 0.9);
        y += 11;
    }
    constexpr int YG = 196, HG = 54;   // sotto, lo spettro di riferimento
    const auto paragrafo = [&](const std::string& titolo, const std::string& testo, double forza, bool in_giallo = false) {
        if (testo.empty()) return;
        std::string pulito = maiuscolo(titolo + testo);
        for (std::size_t k; (k = pulito.find("\xc2\xa7")) != std::string::npos;) pulito.replace(k, 2, "PAR. ");
        for (const auto& l : StazioneRadio::a_capo(f5, pulito, q.w - 4)) {
            if (y > YG - 14) break;
            if (in_giallo) q.colorato(f5, 2, y, l, static_cast<std::uint8_t>(colori::GIALLO));
            else q.testo(f5, 2, y, l, forza);
            y += 10;
        }
    };
    const auto unisci = [](const std::vector<std::string>& elenco) {
        std::string r;
        for (const auto& e : elenco) r += (r.empty() ? "" : ", ") + tr(e);
        return r;
    };
    std::string righe;
    for (const auto& r : v.righe) righe += (righe.empty() ? "" : "; ") + tr(r.etichetta);
    paragrafo(tr("RIGHE: "), righe, 0.95);
    paragrafo(tr("RITMO: "), tr(v.ritmo), 0.72);
    paragrafo(tr("INDIZI: "), unisci(v.indizi), 0.72);
    paragrafo(tr("SI CONFONDE CON: "), unisci(v.confonde_con), 0.72, true);
    paragrafo(tr("ALL'ASCOLTO: "), tr(v.aurale), 0.72);
    paragrafo(tr("FONTE: "), v.fonte + (v.confidenza.empty() ? "" : " (" + tr(v.confidenza) + ")"), 0.45);
    // le righe in altezza secondo il livello, le bande a retino, gli sweep come segmenti
    const auto xs = [&](double hz) { return LX + static_cast<int>((hz - F_MIN_BANDA) / (F_MAX - F_MIN_BANDA) * LL); };
    const int base = YG + HG;
    for (const auto& [lo, hi] : v.bande)
        if (hi > F_MIN_BANDA && lo < F_MAX) {
            const int xa = std::max(LX, xs(lo)), xb = std::min(LX + LL, xs(hi));
            for (int yy = base - 12; yy < base; ++yy)
                for (int x = xa; x < xb; ++x)
                    if ((x + yy) % 2 == 0) q.punto(x, yy, fosf(0.30));
        }
    double massimo_db = -1e9;
    for (const auto& r : v.righe) massimo_db = std::max(massimo_db, r.db_relativo);
    for (const auto& r : v.righe) {
        if (r.hz < F_MIN_BANDA || r.hz > F_MAX) continue;
        if (r.hz_fine > 0.0) {
            q.orizzontale(std::max(LX, std::min(xs(r.hz), xs(r.hz_fine))), std::min(LX + LL - 1, std::max(xs(r.hz), xs(r.hz_fine))), YG + 4, colore_riga(r.tipo));
            continue;
        }
        const int h = std::clamp(static_cast<int>(HG * (1.0 - (massimo_db - r.db_relativo) / 30.0)), 3, HG);
        q.verticale(xs(r.hz), base - h, base - 1, colore_riga(r.tipo));
    }
    q.orizzontale(LX, LX + LL - 1, base, fosf(0.5));
    for (int hz = 50; hz <= 400; hz += 50) {
        q.verticale(xs(hz), base, base + 3, fosf(0.5));
        const std::string n = std::to_string(hz) + (hz == 400 ? " HZ" : "");
        q.testo(f5, std::min(xs(hz) - largo(f5, n) / 2, LX + LL - largo(f5, n)), base + 6, n, 0.65);
    }
}

// -------------------------------------------------------------------------------------------- il plasma e i messaggi
void SonarLargo::contatti(Schermo& q, const SonarEnhanced& s) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    const larga::Rampa ambra = alfa_ ? verde : m688::ambra;   // sull'Alfa un tabellone verde azzurro
    const auto riga = [&](const Font& f, int x, int y, const std::string& t, double u) {
        f.scrivi_toni(q.t, q.ox + x, q.oy + y, t, {ambra(u * 0.28), ambra(u * 0.86), ambra(u)}, 1, f.spazio_predefinito());
    };
    for (int y = 1; y < q.h; y += 3) for (int x = 1; x < q.w; x += 3) q.punto(x, y, ambra(0.0));   // i punti del pannello
    riga(f5, 4, 3, tr("CONTATTO"), 0.62), riga(f5, 62, 3, tr("RIL."), 0.62), riga(f5, 107, 3, "DB", 0.62), riga(f5, 134, 3, "°/MIN", 0.62);
    riga(f5, 180, 3, trc("sonar", "PASSO"), 0.62), riga(f5, 242, 3, tr("CLASSE"), 0.62);
    q.orizzontale(3, q.w - 4, 13, ambra(0.4));
    // cinque righe: quella che il fascio segue resta sempre in vista
    constexpr int VISTE = 5;
    const int totale = static_cast<int>(s.tracker_.size());
    int seguito = -1;
    for (int i = 0; i < totale; ++i)
        if (!s.fascio_fisso_ && s.tracker_[static_cast<std::size_t>(i)].numero == s.segue_tracker_) seguito = i;
    const int primo = std::clamp(seguito - VISTE + 1, 0, std::max(0, totale - VISTE));
    int y = 17;
    for (int i = primo; i < std::min(totale, primo + VISTE); ++i, y += 13) {
        const auto& c = s.tracker_[static_cast<std::size_t>(i)];
        const bool scelto = i == seguito || (seguito < 0 && std::fabs(normalizza_180(c.rilevamento - s.fascio_puntato())) < 3.0);
        const double u = scelto ? 1.0 : c.perso ? 0.58 : 0.80;
        if (scelto) {
            for (int j = y - 2; j < y + 10; ++j)
                for (int x = 2; x < q.w - 2; ++x) if ((x + j) % 2 == 0) q.punto(x, j, ambra(0.22));
            for (int k = 0; k < 4; ++k) q.verticale(4 + k, y + k, y + 8 - k, ambra(1.0));
        }
        riga(f7, 14, y, "S" + std::to_string(c.numero), u);
        if (!c.automatico) riga(f5, 14 + largo(f7, "S" + std::to_string(c.numero)) + 5, y + 1, "M", u * 0.6);   // messo a mano
        riga(f7, 60, y, fmt("%03.0f°", std::fmod(std::round(normalizza_360(c.rilevamento)), 360.0)), u);
        riga(f7, 118 - largo(f7, fmt("%+.0f", c.livello_db)), y, fmt("%+.0f", c.livello_db), u);
        riga(f7, 132, y, fmt("%+.1f", c.rateo()), u);
        riga(f5, 180, y + 1, c.perso ? std::string(tr("PERSO")) : c.passo == PassoClassifica::nessuno ? std::string(trc("sonar", "ASCOLTO")) : std::string(nome_passo(c.passo)), u);
        const std::string classe = c.classe.empty() ? std::string(trc("sonar", "DA DEFINIRE")) : s.nome_voce(c.classe) + fmt(" %.0f", c.confidenza * 100.0) + "%";
        riga(f5, 242, y + 1, entro(f5, classe, q.w - 246), c.classe.empty() ? std::max(0.5, u * 0.7) : u);
        area(q.ox + 2, q.oy + y - 2, q.w - 4, 13, "sonar_tracker_" + std::to_string(c.numero));
    }
    if (totale == 0) riga(f5, 14, 18, entro(f5, s.modo_ == ModoSonar::moderno ? tr("NESSUN TRACKER (T SUL FASCIO, O AUTOMATICI)") : tr("NESSUN TRACKER (T SUL FASCIO)"), q.w - 18), 0.6);
    if (totale > VISTE) {
        const std::string piu = "+" + std::to_string(totale - VISTE);
        riga(f5, q.w - 4 - largo(f5, piu), 3, piu, 0.9);
    }
    q.orizzontale(3, q.w - 4, 84, ambra(0.4));
    const std::string nome = tr("ANALIZZATORE");
    riga(f5, 4, 88, nome, 0.62);
    const int xa = 4 + largo(f5, nome) + 8, posto = q.w - 4 - xa;
    if (!s.confronti_.empty()) {
        auto l = s.lettura_analisi(18);
        if (largo(f5, l.testo) > posto) l = s.lettura_analisi(18, true);
        riga(f5, xa, 88, entro(f5, l.testo, posto), l.nome ? 1.0 : 0.7);
    } else {
        riga(f5, xa, 88, trc("sonar", "PREMERE 4 SUL FASCIO"), 0.5);
    }
}

void SonarLargo::messaggi(Tela& t, const StatoSonarLargo& st) const {
    larga::striscia(t, c_, STRISCIA, {st.missione, st.messaggio, st.barra_titolo, st.barra_dati, trf("TAB {} VALORE   I O ZOOM   F1 SCHEDA   F11 COMANDI", tasti_valore()),
                                      trf("TAB {} VALORE   F11 COMANDI", tasti_valore()), st.scelte}, verde);
}

void SonarLargo::sopra(Tela& t, const SonarEnhanced&, const StatoSonarLargo& st) const {
    if (st.registro) larga::registro(t, c_, {60, 52, 840, 286}, *st.registro, fosf);   // sopra i due CRT
    if (st.allarme != Allarme::nessuno) {   // il siluro: una targa rossa fra i due CRT
        const bool preso = st.allarme == Allarme::siluro_in_acquisizione, acceso = static_cast<long>(st.lampeggio_s * (preso ? 4.0 : 2.0)) % 2 == 0;
        const std::string x = maiuscolo(nome_allarme(st.allarme)) + "   CTRL+W";
        const int w = largo(c_.f79, x) + 20, x0 = (LARGO - w) / 2;
        t.rettangolo_pieno(x0 - 2, 37, w + 4, 19, 0);
        t.rettangolo_pieno(x0, 39, w, 15, acceso ? (preso ? rosso(0.72) : static_cast<std::uint8_t>(colori::GIALLO)) : rosso(0.14));
        c_.f79.scrivi(t, x0 + 10, 42, x, acceso ? static_cast<std::uint8_t>(preso ? colori::BIANCO : colori::NERO) : rosso(0.80), 1, c_.f79.spazio_predefinito());
    }
}

void SonarLargo::disegna(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st, std::vector<AreaAttiva>* aree) const {
    if (t.larghezza() != LARGO || t.altezza() != ALTO) throw std::runtime_error("la postazione Sonar vuole una tela 960x540");
    aree_ = aree;
    t.togli_ritaglio();
    if (alfa_) {
        disegna_alfa(t, s, st);
        aree_ = nullptr;
        return;
    }
    base(t, s, st);
    architrave(t, s, st);
    tasti(t, s, st);
    sfera_e_manopole(t, s);
    blocco(t, s);
    {
        Schermo q(t, c_, A);
        if (s.libreria_aperta_) libreria_elenco(q, s);
        else if (s.pagina_analisi_) pagina_analizzatore(q, s);
        else rilevamenti(q, s, st);
    }
    {
        Schermo q(t, c_, B);
        if (s.libreria_aperta_) libreria_scheda(q, s);
        else analisi_fascio(q, s);
    }
    {
        Schermo q(t, c_, PLASMA);
        contatti(q, s);
    }
    messaggi(t, st);
    sopra(t, s, st);
    aree_ = nullptr;
}

// ------------------------------------------------------------------------------------------------------ il mouse
SonarLargo::Tocco SonarLargo::tocco(const SonarEnhanced& s, int x, int y) const {
    Tocco r;
    const auto dentro = [&](int x0, int y0, int w, int h) { return x >= x0 && y >= y0 && x < x0 + w && y < y0 + h; };
    const bool storia = s.cursore_ == Cursore::storia;
    const bool analisi = !s.libreria_aperta_ && !(alfa_ && s.pagina_analisi_);   // sull'Alfa l'analizzatore sta sul tubo B
    if (alfa_ && x < B.x) return tocco_alfa(s, x, y);
    if (!alfa_ && !s.libreria_aperta_ && !s.pagina_analisi_ && dentro(A.x + BX, A.y + BY - 16, BL, BH + 16)) {
        if (lista_righe(s) && y >= A.y + LISTA_Y) return r;   // la lista ha le sue aree
        r.zona = Zona::rilevamenti;
        r.valore = x - A.x - BX + 0.5;
        r.riga = std::max(0, y - A.y - BY);
        if (storia && s.storia_btr_) r.istante = s.vista_storia_.t_a({A.x + BX, A.y + BY, BL, BH}, *s.storia_btr_, y, s.tempo_);
    } else if (analisi && dentro(B.x + LX, B.y + SY - 12, LL, LY + LH - SY + 24)) {
        const auto [f0, f1] = s.vista_hz();
        r.zona = Zona::lofar;
        r.valore = f0 + (x - B.x - LX + 0.5) * (f1 - f0) / LL;
        r.riga = std::clamp(y - B.y - LY, 0, LH - 1);
        if (storia && s.storia_lofar_) r.istante = s.vista_storia_.t_a({B.x + LX, B.y + LY, LL, LH}, *s.storia_lofar_, y, s.tempo_);
    } else if (analisi && dentro(B.x + LX, B.y + DC - 6, LL, DH + 16)) {
        r.zona = Zona::demon;
        r.valore = (x - B.x - LX + 0.5) / DEMON_PX_HZ;
    } else if (alfa_) {
        return tocco_alfa(s, x, y);
    } else if (std::hypot(x - SFERA_X, y - SFERA_Y) <= SFERA_R + 6) {
        r.zona = Zona::sfera;
    } else {
        for (int k = 0; k < 3; ++k)
            if (const auto m = manopola(k); dentro(m.x - 6, m.y, m.w + 12, m.h)) {
                r.zona = Zona::manopola;
                r.riga = k;
                r.verso = x < MANOPOLA_X[static_cast<std::size_t>(k)] ? -1 : 1;
            }
    }
    return r;
}

}  // namespace m688
