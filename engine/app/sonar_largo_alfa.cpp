// Il pulto «Okean» dell'Alfa a 960x540 (roadmap 40; docs/ricerca/19 §3.3, §3.5 e §6.6): lo stesso stato del Sonar e lo
// stesso tubo dell'analisi, un'altra stazione attorno. I rilevamenti sono la cascata polare di Enisej in fondo alla cappa:
// la prua in alto, l'adesso sul bordo, il passato verso il centro; il settore cieco di poppa porta le scritte.
#include "sonar_interni.hpp"
#include "sonar_alfa_posti.hpp"
#include "sonar_largo.hpp"
#include "stazione_radio.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

using namespace sonar_interni;
using larga::entro, larga::fmt, larga::largo;
using Cursore = SonarEnhanced::Cursore;
namespace po = posti_okean;
namespace ps = posti_sonar;

namespace {

constexpr larga::Rampa fosf{ps::I_FOSFORO, ps::N_FOSFORO}, arancio{ps::I_AMBRA, ps::N_AMBRA}, tabella{ps::I_VERDE, ps::N_VERDE};
constexpr cascate::Scala SCALA{ps::I_CASCATA, ps::N_CASCATA};
constexpr double RIALZO_DB = 1.5, SETTORE = 120.0;
constexpr int C = po::ENISEJ_R, LATO = 2 * C + 1, DATI = 121, DENTRO = 9;   // l'anello dei dati, in pixel dal centro
constexpr Rettangolo TONDO{po::ENISEJ_X - C, po::ENISEJ_Y - C, LATO, LATO};
constexpr Rettangolo FOGLIO{po::ENISEJ_X - 112, po::ENISEJ_Y - 90, 224, 180};   // il rettangolo che sta nel tondo
constexpr Rettangolo LISTA{po::ENISEJ_X - 132, po::ENISEJ_Y - 49, 264, 98};
constexpr ConsolleLarga::Rgb NERO{30, 31, 26}, AVORIO{240, 232, 208};

double relativo(double g, double rotta) { return normalizza_180(g - rotta); }
std::pair<int, int> polare(double rel, double rho) {
    const double a = radianti(rel);
    return {static_cast<int>(std::lround(C + rho * std::sin(a))), static_cast<int>(std::lround(C - rho * std::cos(a)))};
}
float grana(long x, long y, std::uint32_t seme) {
    std::uint32_t h = static_cast<std::uint32_t>(x) * 374761393u + static_cast<std::uint32_t>(y) * 668265263u + seme * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return static_cast<float>(h & 0xffffffu) / 16777216.0f;
}
std::string nome_breve(const std::string& id) {   // sulla spia: Enisej e' la stazione passiva di Okean
    if (id.rfind("intercett", 0) == 0) return trc("sonar", "INTERCETT.");
    return id.rfind("sovietico", 0) == 0 ? "ENISEJ" : maiuscolo(id_mostrato(id, "sensore"));
}

}  // namespace

void SonarLargo::base_alfa(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const {
    std::string chiave = std::string(inglese() ? "en" : "it") + (s.modo() == ModoSonar::anni_89 ? "89" : "mod") + (st.orologio_missione ? "m" : "z");
    for (const auto& x : s.sensori_) chiave += " " + x;
    if (!base_ || base_chiave_ != chiave) {
        base_chiave_ = chiave;
        base_.emplace(LARGO, ALTO);
        const ConsolleLarga& k = consolle(s);
        k.posa(*base_, "sfondo");
        const Font& grande = *stampino_;
        const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(grande, x) <= w ? grande : largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        const auto scrivi = [&](int x, int y, const std::string& n, int w, ConsolleLarga::Rgb col = NERO) { const Font& f = sceglie(n, w); k.incidi(*base_, f, x, y + (7 - std::min(7, f.righe())) / 2, entro(f, n, w), col, 0.95); };
        const auto centrata = [&](int cx, int y, const std::string& n, int w, ConsolleLarga::Rgb col = NERO) { scrivi(cx - std::min(w, largo(sceglie(n, w), n)) / 2, y, n, w, col); };
        centrata(po::TARGA_SISTEMA.x + po::TARGA_SISTEMA.w / 2, 13, "MGK OKEAN", po::TARGA_SISTEMA.w - 18, AVORIO);
        for (int i = 0; i < po::SPIE; ++i) {
            const auto r = po::spia(i);
            const std::string n = i == po::SPIE - 1 ? std::string(tr("ATTIVO")) : i < static_cast<int>(s.sensori_.size()) ? nome_breve(s.sensori_[static_cast<std::size_t>(i)]) : std::string();
            scrivi(r.x + 19, 13, n, r.w - 20);
        }
        const std::string nomi[] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), st.orologio_missione ? tr("MISSIONE") : trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (int i = 0; i < static_cast<int>(po::CIFRE.size()); ++i) {
            const int prima = i == 0 ? po::spia(po::SPIE - 1).x + po::spia(po::SPIE - 1).w : po::cifre(i - 1).x + po::cifre(i - 1).w + 6, posto = po::cifre(i).x - 7 - prima;
            const std::string& n = nomi[static_cast<std::size_t>(i)];
            scrivi(po::cifre(i).x - 7 - std::min(posto, largo(sceglie(n, posto), n)), 13, n, posto);
        }
        const std::string allarme = tr("SILURI");
        scrivi(883 - largo(sceglie(allarme, 44), allarme), 13, allarme, 44);
        scrivi(933 - largo(sceglie("LUCH", 30), "LUCH"), 13, "LUCH", 30);
        scrivi(26, 42, "ENISEJ", 70);
        const std::string rel = trc("sonar", "RIL. RELATIVI");
        scrivi(323 - std::min(78, largo(sceglie(rel, 78), rel)), 42, rel, 78);
        centrata(po::STRUMENTO_X, 131, tr("RILEVAMENTO"), 130);
        centrata(po::STRUMENTO_X, 230, trc("sonar", "LIVELLO"), 130);
        const std::string spie[] = {trc("sonar", "SEGUE"), trc("sonar", "IGNOTO"), trc("sonar", "SOTTOM.")};
        for (std::size_t i = 0; i < 3; ++i) centrata(po::LAMPADA_X[i], po::LAMPADA_Y + 12, spie[i], 43);
        centrata(po::STRUMENTO_X, 275, trc("sonar", "PRESENTAZIONE"), 124);
        centrata(po::TUBO_B.x + po::TUBO_B.w / 2, 343, trc("sonar", "ANALISI DEL FASCIO"), 300, {196, 190, 168});
        centrata(po::TABELLONE.x + po::TABELLONE.w / 2, 494, trc("sonar", "CONTATTI E CLASSIFICAZIONE"), 320, {196, 190, 168});
        centrata(po::VOLANTE_X, 496, trc("sonar", "CURSORE"), 100);
        const char* manopole[] = {trc("sonar", "GUADAGNO"), trc("sonar", "FASCIO"), trc("sonar", "CUFFIA")};
        for (std::size_t i = 0; i < po::MANOPOLA_X.size(); ++i) scrivi(po::MANOPOLA_X[i] + 26, po::MANOPOLA_Y - 3, manopole[i], 70);
    }
    for (int y = 0; y < ALTO; ++y) std::memcpy(t.riga(y), base_->dati() + static_cast<std::size_t>(y) * LARGO, LARGO);
}

void SonarLargo::strumenti_alfa(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const {
    const ConsolleLarga& k = consolle(s);
    for (int i = 0; i < po::SPIE - 1 && i < static_cast<int>(s.sensori_.size()); ++i) {
        if (s.sensori_[static_cast<std::size_t>(i)] == s.sensore_) k.posa(t, "spia" + std::to_string(i));
        const auto r = po::spia(i);
        area(r.x, r.y, r.w, r.h, "sonar_sensore_" + std::to_string(i));
    }
    if (st.impulso) k.posa(t, "spia" + std::to_string(po::SPIE - 1));
    if (st.allarme != Allarme::nessuno && static_cast<long>(st.lampeggio_s * (st.allarme == Allarme::siluro_in_acquisizione ? 4.0 : 2.0)) % 2 == 0) k.posa(t, "allarme");
    area(836, 5, 74, 24, "intercettazione");
    // le lampade a cifre: ogni carattere nel suo palloncino, col gas che gli si accende attorno
    const long sec = std::lround(std::floor(st.orologio_missione ? st.missione_s : st.ora_utc_s));
    char ora[16];
    std::snprintf(ora, sizeof ora, "%02ld:%02ld:%02ld", sec / 3600 % (st.orologio_missione ? 100 : 24), sec / 60 % 60, sec % 60);
    const std::string valori[] = {fmt("%03.0f", std::fmod(std::round(normalizza_360(st.prua)), 360.0)), fmt("%04.1f", std::min(std::fabs(st.nodi), 99.9)),
                                  fmt("%03.0f", std::clamp(st.quota_m, 0.0, 999.0)), ora, fmt("%.0f", std::min(st.compressione, 99.0))};
    for (int i = 0; i < static_cast<int>(po::CIFRE.size()); ++i) larga::lampade_a_cifre(t, c_, po::cifre(i), po::CIFRA_L, valori[i], arancio);
    area(po::cifre(3).x - 40, 5, 124, 24, "sonar_orologio");
    // i due strumenti: il fascio (nera) e la prua (rossa); il livello del contatto nel fascio
    const TrackerSonar* nel_fascio = nullptr;
    bool ignoti = false, sottomarino = false;
    for (const auto& c : s.tracker_) {
        if (std::fabs(normalizza_180(c.rilevamento - s.fascio_puntato())) < 3.0 && (!nel_fascio || c.livello_db > nel_fascio->livello_db)) nel_fascio = &c;
        if (c.perso) continue;
        sottomarino = sottomarino || c.passo == PassoClassifica::certsub || c.passo == PassoClassifica::probsub;
        ignoti = ignoti || c.passo == PassoClassifica::nessuno || c.passo == PassoClassifica::possub;
    }
    const double X = po::STRUMENTO_X + 0.5, R = po::STRUMENTO_R;
    larga::lancetta(t, k, X, po::PELENG_Y + 0.5, s.rotta_, -8.0, R - 13.0, {176, 26, 20}, 1.0);
    larga::lancetta(t, k, X, po::PELENG_Y + 0.5, s.fascio_puntato(), -10.0, R - 6.0, {16, 16, 14}, 1.5);
    larga::lancetta(t, k, X, po::LIVELLO_Y + 0.5, -110.0 + 5.5 * std::clamp((nel_fascio ? nel_fascio->livello_db : -10.0) + 10.0, 0.0, 40.0), -9.0, R - 7.0, {16, 16, 14}, 1.4);
    for (const int y : {po::PELENG_Y, po::LIVELLO_Y})   // il perno
        for (int dy = -3; dy <= 3; ++dy)
            for (int dx = -3; dx <= 3; ++dx)
                if (dx * dx + dy * dy <= 10) k.tingi(t, po::STRUMENTO_X + dx, y + dy, dx + dy < -2 ? ConsolleLarga::Rgb{150, 146, 132} : ConsolleLarga::Rgb{24, 24, 22}, 1.0);
    if (s.segue_tracker_ && !s.fascio_fisso_) k.posa(t, "lampada0");
    if (ignoti) k.posa(t, "lampada1");
    if (sottomarino) k.posa(t, "lampada2");
    // il volantino e le manopole
    const int giro = static_cast<int>(std::floor(s.cursore_hz_ * 0.6 + s.cursore_riga_ * 0.35)) % po::GIRI_VOLANTE;
    k.posa(t, "volante" + std::to_string((giro + po::GIRI_VOLANTE) % po::GIRI_VOLANTE));
    const double frazioni[] = {1.0 - (s.tetto_ - 5.0) / 35.0, normalizza_360(s.fascio_puntato()) / 360.0, static_cast<double>(s.modo_cuffia_) / 3.0};
    for (int i = 0; i < 3; ++i) k.posa(t, "manopola" + std::to_string(i) + "_" + std::to_string(std::clamp(static_cast<int>(std::lround(frazioni[i] * (po::SCATTI - 1))), 0, po::SCATTI - 1)));
}

// I valori della presentazione sul tabellino, due colonne; quello scelto con Tab a colori invertiti
void SonarLargo::valori_alfa(Schermo& q, const SonarEnhanced& s) const {
    using Campo = SonarEnhanced::Campo;
    const Font& f5 = c_.f57;
    std::vector<std::pair<Campo, std::string>> v{{Campo::pavimento, std::string(tr("PAV")) + fmt(" %+.0f", s.pavimento_)}, {Campo::tetto, std::string(tr("TETTO")) + fmt(" %+.0f", s.tetto_)},
                                                 {Campo::palette, nome_palette(s.palette_)}, {Campo::scala_tempi, "X" + std::to_string(s.scala_tempi_)}};
    if (s.modo_ == ModoSonar::anni_89) v.emplace_back(Campo::persistenza, std::string(tr("PERS")) + fmt(" %.2f", cascate::coefficiente(s.persistenza_)));
    else v.emplace_back(Campo::colore_rilevamento, std::string(tr("RIL")) + " " + (s.colore_ril_ ? tr("SI") : "NO"));
    v.emplace_back(Campo::maschera, std::string(tr("MASCH")) + " " + (s.maschera_ ? tr("SI") : "NO"));
    if (s.sovrapposta_ || s.campo_ == Campo::doppler) v.emplace_back(Campo::doppler, "K " + fmt("%.4f", s.k_));
    for (std::size_t i = 0; i < v.size(); ++i) {
        const int x = 5 + static_cast<int>(i % 2) * 63, y = 2 + static_cast<int>(i / 2) * 13;
        const auto& [campo, testo] = v[i];
        if (campo == s.campo_) q.pieno(x - 2, y - 1, 60, 12, tabella(0.72)), q.colorato(f5, x, y + 1, testo, 0);
        else f5.scrivi_toni(q.t, q.ox + x, q.oy + y + 1, testo, {tabella(0.25), tabella(0.62), tabella(0.75)}, 1, f5.spazio_predefinito());
        area(q.ox + x - 2, q.oy + y - 1, 60, 12, "sonar_campo_" + std::to_string(static_cast<int>(campo)));
    }
}

void SonarLargo::enisej(Schermo& q, const SonarEnhanced& s, const StatoSonarLargo&) const {
    const Font &f5 = c_.f57, &f7 = c_.f79;
    const bool fosforo = s.modo_ == ModoSonar::anni_89;
    const auto k = static_cast<std::size_t>(SonarEnhanced::indice_scala(s.scala_tempi_));
    const auto& righe = s.btr_fine_[k];
    Strato& z = strato_btr_;
    const double prua = std::round(s.rotta_ * 2.0) / 2.0;
    std::vector<double> chiave{static_cast<double>(righe.empty() ? 0 : righe.front().numero), static_cast<double>(righe.size()), static_cast<double>(k), s.pavimento_, s.tetto_, fosforo ? 1.0 : 0.0, prua};
    if (z.chiave != chiave || z.indici.empty()) {
        z.chiave = std::move(chiave);
        z.indici.assign(static_cast<std::size_t>(LATO) * LATO, 0);
        for (int y = 0; y < LATO; ++y)
            for (int x = 0; x < LATO; ++x) {
                const double dx = x - C, dy = y - C, rho = std::hypot(dx, dy);
                if (rho >= DATI || rho < DENTRO) continue;
                const double rel = gradi(std::atan2(dx, -dy));
                const auto riga = static_cast<std::size_t>(DATI - rho);
                if (std::fabs(rel) > SETTORE || riga >= righe.size()) continue;
                const auto& r = righe[riga];
                const auto g = static_cast<std::size_t>(normalizza_360(rel + prua)) % 360;
                auto& cella = z.indici[static_cast<std::size_t>(y) * LATO + static_cast<std::size_t>(x)];
                if (r.cieco[g]) {
                    if ((x + y) % 6 == 0) cella = fosf(0.24);
                    continue;
                }
                const double db = static_cast<double>(r.db[g]) + RIALZO_DB + (static_cast<double>(grana(static_cast<long>(g) * 3 + x % 3, r.numero, 77)) - 0.5) * 1.2;
                double u = std::pow(cascate::frazione(db, s.pavimento_, s.tetto_), 0.85);
                if (fosforo) u = std::max(u, 0.07 * static_cast<double>(grana(x, y + r.numero, 78)));
                cella = cascate::indice(std::clamp(u * (riga % 2 ? 0.90 : 1.0), 0.0, 1.0), q.ox + x, q.oy + y, SCALA, true);
            }
    }
    for (int y = 0; y < LATO; ++y)
        for (int x = 0; x < LATO; ++x)
            if (const auto v = z.indici[static_cast<std::size_t>(y) * LATO + static_cast<std::size_t>(x)]) q.punto(x, y, v);
    const auto punto = [&](double rel, double rho, std::uint8_t col) { const auto [x, y] = polare(rel, rho); q.punto(x, y, col); };
    // i cerchi del tempo, coi minuti sul lato di sinistra del settore cieco
    const int minuti = s.scala_tempi_ == 1 ? 1 : s.scala_tempi_ == 4 ? 5 : 15;
    const double passo = minuti * 60.0 / (SonarEnhanced::PASSO_S * s.scala_tempi_);
    for (int m = 1; DATI - m * passo > DENTRO + 4; ++m) {
        const double rho = DATI - m * passo;
        for (double g = -SETTORE; g <= SETTORE; g += 200.0 / rho) punto(g, rho, fosf(0.46));
        const auto [x, y] = polare(-SETTORE, rho);
        const std::string n = std::to_string(m * minuti) + "'";
        if (rho > 66) q.testo(f5, x + 2, y + 4, n, 0.55);
    }
    for (const double g : {-SETTORE, SETTORE}) for (int r = DENTRO; r < DATI; r += 2) punto(g, r, fosf(0.42));
    // la scala: tacche ogni 5 gradi, i numeri ogni 30, L a sinistra e P a dritta
    for (double g = -180; g < 180; g += 0.25) punto(g, DATI + 1, fosf(std::fabs(g) > SETTORE ? 0.24 : 0.52));
    for (int g = -180; g < 180; g += 5) {
        const bool fuori = std::abs(g) > SETTORE;
        for (int r = 2; r <= (g % 30 == 0 ? 7 : g % 10 == 0 ? 5 : 3); ++r) punto(g, DATI + r, fosf(fuori ? 0.28 : g % 30 == 0 ? 0.85 : 0.55));
        if (g % 30) continue;
        const std::string n = g == 0 ? "0" : g == -180 ? "180" : std::string(g < 0 ? trc("enisej", "L") : trc("enisej", "P")) + std::to_string(std::abs(g));
        const auto [x, y] = polare(g, DATI + 14);
        q.testo(f5, x - largo(f5, n) / 2, y - 3, n, fuori ? 0.40 : 0.75);
    }
    if (righe.empty()) {
        const std::string a = trc("sonar", "IN ATTESA DEL SEGNALE");
        q.testo(f5, C - largo(f5, a) / 2, C - 50, a, 0.8);
    }
    for (const auto& e : s.echi_) {   // gli echi dell'ultimo ping sotto il ghiaccio, sul bordo
        const double eta = (s.tempo_ - e.t) / SonarEnhanced::ECO_DURATA_S, rel = relativo(e.rilevamento, s.rotta_);
        if (eta < 0.0 || eta >= 1.0 || std::fabs(rel) > SETTORE) continue;
        for (int r = 1; r < 9 - static_cast<int>(eta * 6.0); ++r) for (const double d : {-0.5, 0.0, 0.5}) punto(rel + d, DATI - r, fosf((e.eccesso_db > 6.0 ? 1.0 : 0.7) * (1.0 - 0.6 * eta)));
    }
    // il fascio: due raggi a puntini sul nero, le staffe sul bordo
    const auto giallo = static_cast<std::uint8_t>(colori::GIALLO), bianco = static_cast<std::uint8_t>(colori::BIANCO);
    const double fascio = relativo(s.fascio_puntato(), s.rotta_);
    for (const double lato : {-5.0, 5.0}) {
        for (int r = 26; r < DATI; ++r) punto(fascio + lato, r, r % 3 ? 0 : giallo);
        for (double g = 0; g < 3.0; g += 0.2) punto(fascio + lato * (1 - g / 8), DATI, giallo), punto(fascio + lato * (1 - g / 8), DATI - 1, giallo);
    }
    // i contatti: dove sono passati, la tacca sul bordo, la targhetta; due vicini su due cerchi
    std::vector<std::pair<double, const TrackerSonar*>> v;
    for (const auto& c : s.tracker_) if (const double rel = relativo(c.rilevamento, s.rotta_); std::fabs(rel) <= SETTORE + 2.0) v.emplace_back(rel, &c);
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    double prima = -999.0;
    int cerchio = 0;
    for (const auto& [rel, c] : v) {
        for (std::size_t i = 0; i < c->storia.size(); i += static_cast<std::size_t>(5 * s.scala_tempi_)) {
            const int r = DATI - 1 - static_cast<int>(i) / s.scala_tempi_;
            if (r <= DENTRO + 8) break;
            const auto [x, y] = polare(relativo(c->storia[i], s.rotta_), r);
            q.pieno(x - 1, y - 1, 3, 3, 0);
            q.punto(x, y, bianco);
        }
        cerchio = rel - prima < 13.0 ? (cerchio + 1) % 3 : 0;
        prima = rel;
        const auto [chiaro, scuro] = tono(*c, s.modo_);
        for (int r = 0; r < 6; ++r) for (double d = -0.35 * (6 - r); d <= 0.35 * (6 - r); d += 0.3) punto(rel + d, DATI + 6 - r, chiaro);
        const std::string n = "S" + std::to_string(c->numero);
        const int lw = largo(f5, n) + 5;
        const auto [x, y] = polare(rel, DATI - 14 - 14 * cerchio);
        const bool seguito = c->numero == s.segue_tracker_ && !s.fascio_fisso_;
        q.pieno(x - lw / 2 - 1, y - 6, lw + 2, 13, 0);
        q.pieno(x - lw / 2, y - 5, lw, 11, seguito ? chiaro : scuro);
        q.colorato(f5, x - lw / 2 + 3, y - 3, n, static_cast<std::uint8_t>(seguito ? colori::NERO : colori::BIANCO));
        area(q.ox + x - lw / 2 - 1, q.oy + y - 7, lw + 2, 14, "sonar_tracker_" + std::to_string(c->numero));
    }
    // il proprio battello al centro, la prua in alto
    static constexpr int MEZZA[] = {0, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 2, 0};
    for (int i = 0; i < 14; ++i) q.orizzontale(C - MEZZA[i], C + MEZZA[i], C - 7 + i, fosf(i == 5 || i == 6 ? 0.45 : 0.95));
    // nel settore cieco di poppa: il fascio in chiaro e come si guarda
    const auto centro = [&](const Font& f, int y, const std::string& n, double u) { q.testo(f, C - largo(f, n) / 2, y, n, u); };
    const std::string nome = trc("sonar", "FASCIO"), gradi_ = fmt("%03.0f°", std::fmod(std::round(normalizza_360(s.fascio_puntato())), 360.0));
    const int w = largo(f5, nome) + 5 + largo(f7, gradi_);
    q.testo(f5, C - w / 2, C + 36, nome, 0.65);
    q.colorato(f7, C + w / 2 - largo(f7, gradi_), C + 34, gradi_, giallo);
    const std::string lato = std::fabs(fascio) < 0.5 ? "0" : std::string(fascio < 0 ? trc("enisej", "L") : trc("enisej", "P")) + fmt(" %.0f", std::fabs(fascio));
    centro(f5, C + 49, trf("REL. {}", lato), 0.75);
    centro(f5, C + 64, trf("INTEGR. {}", s.integrazione_), 0.60);
    centro(f5, C + 76, trf("{} S A RIGA", static_cast<int>(SonarEnhanced::PASSO_S * s.scala_tempi_)), 0.60);
    centro(f5, C + 91, fmt("%+.0f", s.pavimento_) + " / " + fmt("%+.0f DB", s.tetto_), 0.45);
}

// La libreria sta nel tondo: la scheda scelta fra due frecce, sotto le voci; la voce aperta e' sul tubo dell'analisi
void SonarLargo::libreria_alfa(Schermo& q, const SonarEnhanced& s) const {
    const Font &f7 = c_.f79, &f5 = c_.f57;
    const std::string titolo = tr("LIBRERIA"), n = maiuscolo(trc("acustica", SCHEDE[static_cast<std::size_t>(s.scheda_)]));
    q.testo(f7, 2, 1, titolo, 0.95);
    const int w = largo(f5, n), x = q.w - 16 - w;
    q.pieno(x - 3, 1, w + 6, 12, fosf(0.62));
    q.colorato(f5, x, 3, n, 0);
    q.testo(f5, x - 12, 3, "<", 0.8);
    q.testo(f5, q.w - 9, 3, ">", 0.8);
    area(q.ox + x - 17, q.oy, 13, 13, "sonar_scheda_" + std::to_string((s.scheda_ + 4) % 5));
    area(q.ox + q.w - 13, q.oy, 13, 13, "sonar_scheda_" + std::to_string((s.scheda_ + 1) % 5));
    q.orizzontale(0, q.w - 1, 14, fosf(0.32));
    constexpr int VISIBILI = 14;
    const int totale = static_cast<int>(s.nomi_elenco_.size()), primo = std::clamp(s.voce_ - VISIBILI / 2, 0, std::max(0, totale - VISIBILI));
    for (int i = primo; i < std::min(totale, primo + VISIBILI); ++i) {
        const int y = 19 + (i - primo) * 10;
        if (i == s.voce_) q.pieno(0, y - 2, q.w - 7, 10, fosf(0.30));
        q.testo(f5, 4, y, entro(f5, s.nomi_elenco_[static_cast<std::size_t>(i)], q.w - 16), i == s.voce_ ? 1.0 : 0.70);
        area(q.ox, q.oy + y - 2, q.w - 7, 10, "sonar_voce_" + std::to_string(i));
    }
    if (totale == 0) q.testo(f5, 4, 19, s.catalogo_ ? tr("NESSUNA VOCE") : tr("LIBRERIA NON DISPONIBILE"), 0.6);
    if (totale > VISIBILI) {
        const int alto = VISIBILI * 10, h = std::max(8, alto * VISIBILI / totale), da = (alto - h) * primo / (totale - VISIBILI);
        q.verticale(q.w - 3, 17, 17 + alto - 1, fosf(0.25));
        q.pieno(q.w - 4, 17 + da, 3, h, fosf(0.62));
    }
    const auto aiuto = StazioneRadio::a_capo(f5, tr("TAB SCHEDA  FRECCE VOCE  INVIO SOVRAPPONI AL LOFAR  B O ESC CHIUDE"), q.w - 4);
    for (std::size_t i = 0; i < std::min<std::size_t>(2, aiuto.size()); ++i) q.testo(f5, 2, q.h - 19 + static_cast<int>(i) * 10, aiuto[i], 0.55);
}

void SonarLargo::disegna_alfa(Tela& t, const SonarEnhanced& s, const StatoSonarLargo& st) const {
    base_alfa(t, s, st);
    strumenti_alfa(t, s, st);
    tasti(t, s, st);
    blocco(t, s);
    if (s.libreria_aperta_) {
        Schermo q(t, c_, FOGLIO);
        libreria_alfa(q, s);
    } else {
        Schermo q(t, c_, TONDO);
        enisej(q, s, st);
        if (lista_righe(s)) s.righe_auto_.disegna_lista(q.t, c_.f57, LISTA, s.rilevatore_.confermate(), s.tempo_, aree_);
    }
    {
        Schermo q(t, c_, po::VALORI);
        valori_alfa(q, s);
    }
    {
        Schermo q(t, c_, po::B);
        if (s.libreria_aperta_) libreria_scheda(q, s);
        else if (s.pagina_analisi_) pagina_analizzatore(q, s);
        else analisi_fascio(q, s);
    }
    {
        Schermo q(t, c_, po::TABELLONE);
        contatti(q, s);
    }
    messaggi(t, st);
    sopra(t, s, st);
}

// Dove cade un clic fuori dal tubo dell'analisi, che e' quello del 688
SonarLargo::Tocco SonarLargo::tocco_alfa(const SonarEnhanced& s, int x, int y) const {
    Tocco r;
    const double dx = x - po::ENISEJ_X, dy = y - po::ENISEJ_Y, rho = std::hypot(dx, dy);
    if (!s.libreria_aperta_ && rho < C && rho > DENTRO) {
        const double rel = gradi(std::atan2(dx, -dy));
        const bool lista = lista_righe(s) && x >= LISTA.x && x < LISTA.x + LISTA.w && y >= LISTA.y && y < LISTA.y + LISTA.h;
        if (lista || std::fabs(rel) > SETTORE) return r;
        r.zona = Zona::rilevamenti;
        r.valore = normalizza_360(rel + s.rotta_);
        r.riga = std::max(0, static_cast<int>(DATI - rho));
    } else if (std::hypot(x - po::VOLANTE_X, y - po::VOLANTE_Y) <= po::VOLANTE_R + 4) {
        r.zona = Zona::sfera;
    } else {
        for (int k = 0; k < 3; ++k)
            if (const auto m = po::manopola(k); x >= m.x - 6 && x < m.x + m.w + 6 && y >= m.y && y < m.y + m.h) {
                r.zona = Zona::manopola;
                r.riga = k;
                r.verso = x < po::MANOPOLA_X[static_cast<std::size_t>(k)] ? -1 : 1;
            }
    }
    return r;
}

}  // namespace m688
