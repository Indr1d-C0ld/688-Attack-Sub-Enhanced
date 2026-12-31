#include "periscopio_largo.hpp"

#include "periscopio_alfa_posti.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"

namespace m688 {

using namespace posti_periscopio;
using larga::largo;
using Rgb = ConsolleLarga::Rgb;

namespace {

constexpr larga::Rampa fosf{I_FOSFORO, N_FOSFORO}, rosso{I_ROSSO, N_ROSSO};
constexpr Rgb BIANCO{236, 238, 228}, ARANCIO{255, 120, 40}, ROSSO{214, 34, 26}, NERO{16, 16, 20}, OTTONE{212, 170, 92};

// le cifre grandi: il doppio dei display piccoli
void cifre_grandi(Tela& t, const larga::Caratteri& c, Rettangolo r, const std::string& valore) {
    const Font& f = c.c6;
    const int w = f.larghezza(valore, 2, f.spazio_predefinito());
    f.scrivi_toni(t, r.x + (r.w - w) / 2, r.y + (r.h - 2 * f.righe()) / 2, valore, {rosso(0.14), rosso(0.82), rosso(0.95)}, 2, f.spazio_predefinito());
}

// i passi del nastro, grandi e piccoli, per una scala
std::pair<double, double> passi_nastro(double px_grado) {
    static constexpr std::pair<double, double> PASSI[] = {{0.5, 0.1}, {1.0, 0.2}, {2.0, 0.5}, {5.0, 1.0}, {10.0, 2.0}};
    for (const auto& p : PASSI) if (p.first * px_grado >= 40.0) return p;
    return {10.0, 5.0};
}

}  // namespace

PeriscopioLargo::PeriscopioLargo(const std::string& dati, BattelloTema battello)
    : alfa_(battello == BattelloTema::alfa), po_(alfa_ ? posti_signal::POSTI : DEL_688), c_(larga::Caratteri::carica(dati)) {
    const std::vector<std::uint8_t> indici(COLORI_CONSOLLE.begin(), COLORI_CONSOLLE.begin() + (alfa_ ? posti_signal::N_CONSOLLE_ALFA : N_CONSOLLE));
    giorno_ = std::make_shared<ConsolleLarga>(ConsolleLarga::carica(dati + (alfa_ ? "/consolle/periscopio_alfa.con" : "/consolle/periscopio_688_giorno.con"), indici));
    notte_ = alfa_ ? giorno_ : std::make_shared<ConsolleLarga>(ConsolleLarga::carica(dati + "/consolle/periscopio_688_notte.con", indici));
    if (alfa_) stampino_ = Font::carica(dati + "/font/stampino_urss_7.fnt");
    for (const auto& k : {giorno_, notte_})
        if (k->larghezza() != LARGO || k->altezza() != ALTO) throw std::runtime_error("consolle del periscopio: misure inattese");
}

void PeriscopioLargo::area(Rettangolo r, std::string comando) const {
    if (aree_ && !comando.empty()) aree_->push_back({r.x, r.y, r.w, r.h, std::move(comando)});
}

void PeriscopioLargo::premi(int tasto) const {
    if (tasto < 0 || tasto >= TASTI) return;
    premuto_ = tasto;
    premuto_ancora_ = 7;
}

void PeriscopioLargo::cifre(Tela& t, Rettangolo r, const std::string& valore) const {
    if (alfa_) larga::lampade_a_cifre(t, c_, r, posti_signal::CIFRA_L, valore, rosso);
    else larga::sette_segmenti(t, c_, r, valore, rosso);
}

double PeriscopioLargo::x_nastro(double scarto, double ppr, const Posti& po_) {
    return std::fabs(scarto) < 80.0 ? po_.occhio_x + std::tan(radianti(scarto)) * ppr : scarto < 0 ? -1e6 : 1e6;
}

std::vector<Vec2> PeriscopioLargo::posti_cerchio(const std::vector<double>& polari, const Posti& po_) {
    std::vector<Vec2> v;
    for (const double g : polari) {
        const double a = radianti(g);
        Vec2 posto{};
        const double fuori = po_.cerchio_r - 29.0;
        for (const double r : {fuori, fuori - 11.0, fuori - 22.0}) {   // tre anelli: chi trova occupato va piu' dentro
            const Vec2 q{po_.cerchio_x + std::sin(a) * r, po_.cerchio_y - std::cos(a) * r};
            const bool libero = std::none_of(v.begin(), v.end(), [&](const Vec2& w) { return std::fabs(w.x - q.x) < 7.0 && std::fabs(w.y - q.y) < 9.0; });
            if (libero || r == fuori) posto = q;
            if (libero) break;
        }
        v.push_back(posto);
    }
    return v;
}

PeriscopioLargo::Tocco PeriscopioLargo::tocco(int x, int y, bool tv) const {
    const auto dentro = [&](const Rettangolo& r) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; };
    const auto da = [&](int cx, int cy) { return std::hypot(x + 0.5 - cx, y + 0.5 - cy); };
    Tocco q;
    if (dentro(po_.nastro)) { q.zona = Zona::nastro; return q; }
    if (tv ? dentro(po_.vista_tv) : da(po_.occhio_x, OCCHIO_Y) <= OCCHIO_R) { q.zona = Zona::vista; return q; }
    if (dentro(po_.schermo)) { q.zona = Zona::schermo; return q; }
    for (int k = 0; k < 2; ++k) {
        const Rettangolo &m = po_.maniglia[static_cast<std::size_t>(k)], v = po_.manopola(k);
        // la maniglia sinistra si gira: sopra l'asse alza la mira, sotto l'abbassa. La destra: verso il pomo ingrandisce
        if (dentro({m.x - 4, m.y - 3, m.w + 8, m.h + 6})) return {Zona::maniglia, k, k ? (x >= m.x + m.w / 2 ? 1 : -1) : (y < m.y + m.h / 2 ? 1 : -1), 0.0};
        if (dentro(v)) return {Zona::manopola, k, x < po_.manopola_x[static_cast<std::size_t>(k)] ? -1 : 1, 0.0};
    }
    if (da(po_.cerchio_x, po_.cerchio_y) <= po_.cerchio_r) return {Zona::cerchio, 0, 0, normalizza_360(gradi(std::atan2(x + 0.5 - po_.cerchio_x, po_.cerchio_y - y - 0.5)))};
    if (dentro(po_.display_stadimetro[0])) return {Zona::altezza, 0, x < po_.display_stadimetro[0].x + po_.display_stadimetro[0].w / 2 ? -1 : 1, 0.0};
    if (const double d = da(po_.stadimetro_x, po_.stadimetro_y); d <= po_.stadimetro_r + 3) {   // il disco d'avorio e' l'altezza, il resto l'angolo
        q.zona = d <= po_.disco_r && d > VOLANTINO_R + 2 ? Zona::altezza : Zona::stadimetro;
        q.verso = x < po_.stadimetro_x ? -1 : 1;
        return q;
    }
    if (const double d = da(po_.quadrante_x, po_.quadrante_y); d <= po_.quadrante_r && d > 10.0)
        if (const double a = gradi(std::atan2(po_.quadrante_y - y - 0.5, x + 0.5 - po_.quadrante_x)); a > po_.quadrante_min && a < po_.quadrante_max) return {Zona::quadrante, 0, 0, a};
    return q;
}

// ------------------------------------------------------------------------------------------------- i 256 colori
void PeriscopioLargo::palette(Palette& p, bool notte) const {
    larga::rampa_colori(p, I_FOSFORO, N_FOSFORO, {{5, 16, 20}, {10, 62, 68}, {26, 146, 142}, {92, 226, 204}, {226, 255, 244}});
    larga::rampa_colori(p, I_ROSSO, N_ROSSO, {{26, 4, 6}, {92, 12, 14}, {238, 44, 34}, {255, 178, 150}});
    if (alfa_) palette_alfa(p);
    consolle(notte).applica(p);
}

void PeriscopioLargo::rifinisci_vista(Tela& t, const Palette& colori, bool tv, double rollio, const Posti& po_) {
    const Rettangolo r = po_.posto(tv).tela;
    const std::size_t w = static_cast<std::size_t>(r.w);
    if (std::fabs(rollio) > 0.2) {   // l'oculare gira col battello: il cerchio resta un cerchio, il mare s'inclina
        std::vector<std::uint8_t> copia(w * static_cast<std::size_t>(r.h));
        for (int y = 0; y < r.h; ++y) std::memcpy(copia.data() + static_cast<std::size_t>(y) * w, t.riga(r.y + y) + r.x, w);
        const double c = std::cos(radianti(rollio)), q = std::sin(radianti(rollio)), mx = r.w / 2.0, my = r.h / 2.0;
        for (int y = 0; y < r.h; ++y)
            for (int x = 0; x < r.w; ++x) {
                const double dx = x + 0.5 - mx, dy = y + 0.5 - my;
                const int sx = static_cast<int>(std::floor(mx + dx * c + dy * q)), sy = static_cast<int>(std::floor(my - dx * q + dy * c));
                t.riga(r.y + y)[r.x + x] = sx < 0 || sy < 0 || sx >= r.w || sy >= r.h ? 0 : copia[static_cast<std::size_t>(sy) * w + static_cast<std::size_t>(sx)];
            }
    }
    // il bordo del campo: la penombra. Ogni colore scende verso il nero lungo i colori della vista che gli somigliano (niente
    // consolle e niente schermi, che non cambiano con la luce), a retino fra l'uno e l'altro
    constexpr int LIVELLI = 48;
    struct Passo { std::uint8_t scuro = 0, chiaro = 0, quanto = 0; };   // quanti sedicesimi del chiaro
    static thread_local std::array<std::array<Passo, LIVELLI + 1>, 256> buio;
    std::array<bool, 256> usato{};
    const auto profondita = [&](int x, int y) {   // 0 al bordo, in pixel verso l'interno
        const double dx = std::fabs(x + 0.5 - r.w / 2.0), dy = std::fabs(y + 0.5 - r.h / 2.0);
        if (!tv) return OCCHIO_R - std::hypot(dx, dy);
        constexpr double RT = 28.0;   // gli angoli tondi del tubo
        const double ax = dx - (r.w / 2.0 - RT), ay = dy - (r.h / 2.0 - RT);
        return -(std::hypot(std::max(ax, 0.0), std::max(ay, 0.0)) + std::min(std::max(ax, ay), 0.0) - RT);
    };
    const double largo_bordo = tv ? 18.0 : 30.0;
    for (int y = 0; y < r.h; ++y)
        for (int x = 0; x < r.w; ++x)
            if (profondita(x, y) < largo_bordo) usato[t.riga(r.y + y)[r.x + x]] = true;
    for (int i = 1; i < 256; ++i) {
        if (!usato[static_cast<std::size_t>(i)]) continue;
        const auto c = colori.rgb(i);
        const bool rampa = i >= 160 && i < 175;   // i modi notte e la TV: una tinta sola
        const double cc = c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
        std::vector<std::pair<double, int>> scala{{0.0, 0}, {1.0, i}};
        for (int j = 96; j < 248 && cc > 1.0; ++j) {
            if (j == 159 || j == i || (rampa && (j < 160 || j >= 175))) continue;
            const auto q = colori.rgb(j);
            const double k = (q[0] * c[0] + q[1] * c[1] + q[2] * c[2]) / cc;
            if (k < 0.08 || k > 0.94) continue;
            const double e0 = q[0] - k * c[0], e1 = q[1] - k * c[1], e2 = q[2] - k * c[2];
            if (std::sqrt(e0 * e0 + e1 * e1 + e2 * e2) < 9.0 + 0.06 * std::sqrt(cc)) scala.emplace_back(k, j);
        }
        std::sort(scala.begin(), scala.end());
        for (int l = 0; l <= LIVELLI; ++l) {
            const double k = static_cast<double>(l) / LIVELLI;
            std::size_t su = 1;
            while (su + 1 < scala.size() && scala[su].first < k) ++su;
            const auto &x0 = scala[su - 1], &x1 = scala[su];
            const double q = x1.first > x0.first ? std::clamp((k - x0.first) / (x1.first - x0.first), 0.0, 1.0) : 1.0;
            buio[static_cast<std::size_t>(i)][static_cast<std::size_t>(l)] = {static_cast<std::uint8_t>(x0.second), static_cast<std::uint8_t>(x1.second), static_cast<std::uint8_t>(std::lround(q * 16.0))};
        }
    }
    static constexpr int BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    for (int y = 0; y < r.h; ++y) {
        std::uint8_t* riga = t.riga(r.y + y) + r.x;
        for (int x = 0; x < r.w; ++x) {
            const double d = profondita(x, y);
            if (d >= largo_bordo) continue;
            if (d < 0.0 || riga[x] == 0) { riga[x] = 0; continue; }
            const double u = d / largo_bordo, k = u * (2.0 - u);   // in fretta vicino al bordo, poi piano
            const Passo& q = buio[riga[x]][static_cast<std::size_t>(std::lround(k * LIVELLI))];
            riga[x] = BAYER[y & 3][x & 3] < q.quanto ? q.chiaro : q.scuro;
        }
    }
}

// ------------------------------------------------------------------------------------------------- lo sfondo e le scritte
void PeriscopioLargo::base(Tela& t, const StatoPeriscopioLargo& s) const {
    const std::string chiave = std::string(inglese() ? "en" : "it") + (s.notte ? "n" : "g") + (s.tv ? s.telecamera_in_testa ? "v" : "t" : "o") + s.nomi[0] + "|" + s.nomi[1] + "|" + s.nome + "|" + s.ruolo;
    const bool nuova = !base_ || base_chiave_ != chiave;
    if (nuova) {
        base_chiave_ = chiave;
        base_.emplace(LARGO, ALTO);
        const ConsolleLarga& k = consolle(s.notte);
        k.posa(*base_, "sfondo");
        if (s.tv) {   // la testa col monitor: dove il pezzo e' trasparente si apre la finestra della TV
            const Rettangolo& v = po_.vista_tv;
            k.posa(*base_, "testa_tv");
            base_->rettangolo_pieno(v.x, v.y, v.w, v.h, 0);
        }
        if (alfa_) base_alfa(k, s);
    }
    if (nuova && !alfa_) {
        const ConsolleLarga& k = consolle(s.notte);
        const auto centrata = [&](const Font& f, int cx, int y, const std::string& x, Rgb col, double forza) { k.incidi(*base_, f, cx - largo(f, x) / 2, y, x, col, forza); };
        const auto sceglie = [&](const std::string& x, int w) -> const Font& { return largo(c_.i7, x) <= w ? c_.i7 : c_.i5; };
        const Rgb scuro = s.notte ? Rgb{20, 8, 8} : Rgb{28, 32, 38}, chiaro = s.notte ? Rgb{255, 150, 120} : Rgb{226, 228, 220}, sul_nero = s.notte ? Rgb{220, 110, 90} : Rgb{206, 210, 206};
        // l'architrave
        const std::string titolo = trc("periscopio", "PERISCOPI");
        const Font& ft = sceglie(titolo, TARGA_SISTEMA.w - 18);
        centrata(ft, TARGA_SISTEMA.x + TARGA_SISTEMA.w / 2, TARGA_SISTEMA.y + (TARGA_SISTEMA.h - ft.righe()) / 2 + 1, titolo, chiaro, 0.95);
        const std::string spie[SPIE] = {s.nomi[0], s.nomi[1], "ESM"};
        for (int i = 0; i < SPIE; ++i) {
            const Font& f = sceglie(spie[i], spia(i).w - 6);
            centrata(f, spia(i).x + spia(i).w / 2, spia(i).y + (19 - f.righe()) / 2, spie[i], s.notte ? Rgb{190, 96, 80} : Rgb{150, 168, 156}, 1.0);
        }
        const std::string nomi[MOSTRE] = {trc("sonar", "PRUA"), tr("NODI"), tr("QUOTA M"), tr("MARE"), trc("periscopio", "VISIBILITÀ KM"), trc("sonar", "ORA Z"), trc("sonar", "TEMPO X")};
        for (std::size_t i = 0; i < DISPLAY.size(); ++i) {
            const int prima = i == 0 ? spia(SPIE - 1).x + spia(SPIE - 1).w : DISPLAY[i - 1].x + DISPLAY[i - 1].w, posto = DISPLAY[i].x - 5 - prima - 3;
            const Font& f = sceglie(nomi[i], posto);
            k.incidi(*base_, f, DISPLAY[i].x - 5 - largo(f, nomi[i]), 7 + (19 - f.righe()) / 2, nomi[i], scuro, 0.95);
        }
        // la testa: il nome e il ruolo sulla targa, le manopole, il monitor
        centrata(c_.i7, po_.targa_nome.x + po_.targa_nome.w / 2, po_.targa_nome.y + 5, larga::entro(c_.i7, s.nome, po_.targa_nome.w - 8), chiaro, 1.0);
        centrata(c_.i5, po_.targa_nome.x + po_.targa_nome.w / 2, po_.targa_nome.y + 15, s.ruolo, chiaro, 0.85);
        k.incidi(*base_, c_.i7, po_.scritta_manopola[0], MANOPOLA_Y - 8, trc("periscopio", "FILTRO"), scuro, 0.95);   // accanto, verso l'oculare
        const std::string vista = trc("periscopio", "VISTA");
        k.incidi(*base_, c_.i7, po_.scritta_manopola[1] - largo(c_.i7, vista), MANOPOLA_Y - 8, vista, scuro, 0.95);
        if (s.tv) centrata(c_.i7, po_.occhio_x, po_.vista_tv.y + po_.vista_tv.h + 27, trc("periscopio", "TV DEL PERISCOPIO"), chiaro, 0.95);
        // a sinistra
        centrata(c_.i7, po_.mobile.x + po_.mobile.w / 2, po_.mobile.y + po_.mobile.h - 14, trc("periscopio", "SORVEGLIANZA"), sul_nero, 0.85);
        const std::string sotto[2][2] = {{trc("periscopio", "VIBRA-"), trc("periscopio", "ZIONE")}, {trc("periscopio", "TESTA"), "M"}};
        for (std::size_t i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j) centrata(c_.i5, po_.strumento[i].x + po_.strumento[i].w / 2, po_.strumento[i].y + po_.strumento[i].h + 8 + j * 7, sotto[i][j], scuro, 0.95);
        const std::string ev = trc("periscopio", "ELEVAZIONE"), in = trc("periscopio", "INGRAND.");
        k.incidi(*base_, sceglie(ev, 54), po_.display_elevazione.x - 5 - largo(sceglie(ev, 54), ev), po_.display_elevazione.y + 7, ev, scuro, 0.95);
        k.incidi(*base_, sceglie(in, 54), po_.display_ingrandimento.x + po_.display_ingrandimento.w + 6, po_.display_ingrandimento.y + 7, in, scuro, 0.95);
        k.incidi(*base_, c_.i7, DISPLAY_RILEVAMENTO.x + 8, DISPLAY_RILEVAMENTO.y - 12, trc("periscopio", "RILEVAMENTO"), scuro, 0.95);
        k.incidi(*base_, c_.i5, DISPLAY_RELATIVO.x, DISPLAY_RELATIVO.y - 9, trc("periscopio", "DALLA PRUA"), scuro, 0.95);
        k.incidi(*base_, c_.i5, DISPLAY_CAMPO.x, DISPLAY_CAMPO.y - 9, trc("periscopio", "CAMPO °"), scuro, 0.95);
        // a destra: l'esposizione
        k.incidi(*base_, c_.i7, DISPLAY_ESPOSTI.x + 8, DISPLAY_ESPOSTI.y - 12, trc("periscopio", "TESTA FUORI"), scuro, 0.95);
        const std::string giri = trc("periscopio", "GIRI D'ORIZZONTE"), aria = trc("periscopio", "RICERCA AEREA");
        k.incidi(*base_, c_.i5, luce_guardata(0).x - 6 - largo(c_.i5, giri), luce_guardata(0).y + 1, giri, scuro, 0.95);
        k.incidi(*base_, c_.i5, luce_guardata(3).x - 6 - largo(c_.i5, aria), luce_guardata(3).y + 1, aria, scuro, 0.95);
        for (int j = 0; j <= 30; j += 5) {
            const int x = luce_barra(std::min(j, LUCI_BARRA - 1)).x + (j == 30 ? 5 : 0);
            centrata(c_.i5, x, BARRA_ESPOSTI.y + BARRA_ESPOSTI.h + 5, std::to_string(j) + (j == 30 ? " S" : ""), scuro, 0.9);
        }
        // lo stadimetro
        centrata(c_.i7, TARGA_STADIMETRO.x + TARGA_STADIMETRO.w / 2, TARGA_STADIMETRO.y + 3, trc("periscopio", "STADIMETRO"), chiaro, 0.95);
        const std::string mostre[] = {trc("periscopio", "ALTEZZA M"), trc("periscopio", "ANGOLO °"), trc("periscopio", "DISTANZA M")};
        for (std::size_t i = 0; i < po_.display_stadimetro.size(); ++i) {
            const Rettangolo& r = po_.display_stadimetro[i];
            k.incidi(*base_, c_.i5, std::min(r.x + r.w / 2 - largo(c_.i5, mostre[i]) / 2, r.x + r.w - largo(c_.i5, mostre[i]) + 1), r.y - 9, mostre[i], scuro, 0.95);
        }
        const std::string fonti[] = {trc("periscopio", "PRESUNTA"), trc("periscopio", "A MANO"), trc("periscopio", "TAVOLA")};
        for (int i = 0; i < 3; ++i) k.incidi(*base_, c_.i5, 907, 276 + i * 11, fonti[i], scuro, 0.95);
    }
    for (int y = 0; y < ALTO; ++y) {   // dove il fondo e' trasparente resta la vista
        const std::uint8_t* da = base_->dati() + static_cast<std::size_t>(y) * LARGO;
        std::uint8_t* a = t.riga(y);
        if (y < OCCHIO_Y - OCCHIO_R || y >= OCCHIO_Y + OCCHIO_R) { std::memcpy(a, da, LARGO); continue; }
        std::memcpy(a, da, static_cast<std::size_t>(po_.occhio_x - TV_MEZZA_L));
        for (int x = po_.occhio_x - TV_MEZZA_L; x < po_.occhio_x + TV_MEZZA_L; ++x) if (da[x]) a[x] = da[x];
        std::memcpy(a + po_.occhio_x + TV_MEZZA_L, da + po_.occhio_x + TV_MEZZA_L, static_cast<std::size_t>(LARGO - po_.occhio_x - TV_MEZZA_L));
    }
}

void PeriscopioLargo::architrave(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const std::string nomi[SPIE] = {s.nomi[0], s.nomi[1], "ESM"};
    static constexpr const char* COMANDI[SPIE] = {"peri_scegli_0", "peri_scegli_1", "peri_pagina_2"};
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
    const double km = s.visibilita_m / 1000.0;
    const std::string valori[MOSTRE] = {larga::fmt("%03.0f", std::fmod(std::round(normalizza_360(s.prua)), 360.0)), larga::fmt("%04.1f", std::min(std::fabs(s.nodi), 99.9)),
                                        larga::fmt("%03.0f", std::max(0.0, s.quota_m)), s.mare < 0 ? "-" : std::to_string(s.mare),
                                        s.visibilita_m < 0.0 ? "--" : larga::fmt(km < 10.0 ? "%.1f" : "%.0f", std::min(km, 99.0)), ora, larga::fmt("%.0f", s.compressione)};
    for (std::size_t i = 0; i < DISPLAY.size(); ++i) larga::sette_segmenti(t, c_, DISPLAY[i], valori[i], rosso);
}

// ------------------------------------------------------------------------------------------------- la testa
void PeriscopioLargo::nastro(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const Rettangolo& r = po_.nastro;
    const double ppr = s.pixel_per_radiante, px_grado = ppr * PI / 180.0;
    const auto [grande, piccolo] = passi_nastro(px_grado);
    const double mezzo = std::min(gradi(std::atan(r.w / 2.0 / ppr)), 60.0);
    // il tamburo gira via verso i lati: le tacche vi si spengono
    const auto luce = [&](double x) { const double u = (x - po_.occhio_x) / (r.w / 2.0); return std::clamp(1.05 - 0.75 * u * u, 0.0, 1.0); };
    const Rgb segno = alfa_ ? Rgb{26, 24, 22} : s.notte ? Rgb{255, 150, 120} : BIANCO;   // il tamburo dell'Alfa e' d'avorio
    const long primo = std::lround(std::ceil((s.rilevamento - mezzo) / piccolo)), ultimo = std::lround(std::floor((s.rilevamento + mezzo) / piccolo));
    const long per_grande = std::lround(grande / piccolo);
    for (long i = primo; i <= ultimo; ++i) {
        const double g = static_cast<double>(i) * piccolo, x = x_nastro(g - s.rilevamento, ppr, po_);
        const int xi = static_cast<int>(std::floor(x));
        if (xi < r.x + 1 || xi >= r.x + r.w - 1) continue;
        const bool maggiore = i % per_grande == 0;
        for (int y = r.y + NASTRO_NUMERI - (maggiore ? 7 : 4); y < r.y + NASTRO_NUMERI - 1; ++y) k.tingi(t, xi, y, segno, luce(x) * (maggiore ? 1.0 : 0.65));
        if (!maggiore) continue;
        const double v = normalizza_360(g);
        const std::string n = grande < 1.0 ? larga::fmt("%05.1f", std::fmod(std::round(v * 10.0) / 10.0, 360.0)) : larga::fmt("%03.0f", std::fmod(std::round(v), 360.0));
        const int w = largo(c_.i7, n);
        if (xi - w / 2 > r.x && xi + w / 2 < r.x + r.w - 1) k.incidi(t, c_.i7, xi - w / 2, r.y + 3, n, segno, luce(x));
    }
    // la linea di fede sul numero
    for (int y = r.y + 1; y < r.y + NASTRO_NUMERI; ++y) k.tingi(t, po_.occhio_x, y, alfa_ ? ROSSO : ARANCIO, y < r.y + 11 ? 0.45 : 0.9);
    // i contatti sotto il tamburo; quelli fuori dal nastro in fila ai due capi, il piu' vicino all'interno
    const int yc = r.y + NASTRO_NUMERI + 2;
    const Font& f = c_.f57;
    const Rettangolo prima = t.ritaglio();
    t.imposta_ritaglio({r.x, r.y + NASTRO_NUMERI, r.w, r.h - NASTRO_NUMERI});
    std::vector<const StatoPeriscopioLargo::Segno*> lati[2];
    for (const auto& c : s.contatti) {
        const double d = normalizza_180(c.rilevamento - s.rilevamento), x = x_nastro(d, ppr, po_);
        if (x < r.x + 22 || x >= r.x + r.w - 22) { if (!c.specchio) lati[d > 0].push_back(&c); continue; }
        const int xi = static_cast<int>(x), w = largo(f, c.lettera);
        if (c.bersaglio) t.rettangolo_pieno(xi - w / 2 - 3, yc - 1, w + 5, 10, c.colore), f.scrivi(t, xi - w / 2, yc, c.lettera, 0, 1, f.spazio_predefinito());
        else f.scrivi(t, xi - w / 2, yc, c.lettera, c.specchio ? static_cast<std::uint8_t>(8) : c.colore, 1, f.spazio_predefinito());
    }
    for (int lato = 0; lato < 2; ++lato) {
        auto& v = lati[lato];
        if (v.empty()) continue;
        std::sort(v.begin(), v.end(), [&](const auto* a, const auto* b) {
            if (a->bersaglio != b->bersaglio) return a->bersaglio;   // il bersaglio si vede sempre
            return std::fabs(normalizza_180(a->rilevamento - s.rilevamento)) < std::fabs(normalizza_180(b->rilevamento - s.rilevamento));
        });
        const int xf = lato ? r.x + r.w - 4 : r.x + 3, verso = lato ? -1 : 1;
        for (int q = 0; q < 4; ++q) t.linea_verticale(xf + verso * q, yc + 3 - q, yc + 3 + q, fosf(0.6));
        const int w = largo(f, v.front()->lettera);
        f.scrivi(t, lato ? xf - 7 - w : xf + 7, yc, v.front()->lettera, v.front()->colore, 1, f.spazio_predefinito());
    }
    t.imposta_ritaglio(prima);
}

void PeriscopioLargo::testa(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const std::string tv = s.tv ? "_tv_" : "_";
    k.posa(t, "manopola0" + tv + std::to_string(std::clamp(s.filtro, 0, SCATTI - 1)));
    k.posa(t, "manopola1" + tv + std::to_string(std::clamp(s.modo, 0, SCATTI - 1)));
    const Rgb scuro = s.notte ? Rgb{20, 8, 8} : Rgb{28, 32, 38};
    for (std::size_t i = 0; i < 2; ++i) {
        const std::string& x = i ? s.nome_modo : s.nome_filtro;
        k.incidi(t, c_.i5, po_.scritta_manopola[i] - (i ? largo(c_.i5, x) : 0), MANOPOLA_Y + 2, x, scuro, 0.85);
    }
    if (s.testa_fuori) k.posa(t, s.tv ? "lampada_tv" : "lampada");
    // le maniglie: quella dell'elevazione gira coi gradi, quella dell'ingrandimento a scatti
    const auto giro = [](double u) { const int g = static_cast<int>(std::floor(u)) % GIRI_MANIGLIA; return std::to_string(g < 0 ? g + GIRI_MANIGLIA : g); };
    k.posa(t, "maniglia0_" + giro(s.elevazione * 1.5));
    k.posa(t, "maniglia1_" + giro(std::log2(std::max(s.ingrandimento, 1.0)) * 3.0));
    cifre(t, po_.display_elevazione, larga::fmt("%.1f", std::fabs(s.elevazione) < 0.05 ? 0.0 : s.elevazione));
    cifre(t, po_.display_ingrandimento, larga::fmt("%.1f", s.ingrandimento));
    if (!s.allarme.empty()) {   // la targa dell'allarme, in alto dentro la vista
        const Font& f = c_.f79;
        const int w = largo(f, s.allarme) + 20, x = po_.occhio_x - w / 2, y = s.tv ? po_.vista_tv.y + 10 : OCCHIO_Y - OCCHIO_R + 34;
        const std::uint8_t col = s.allarme_rosso ? 12 : 14;
        t.rettangolo_pieno(x - 1, y - 1, w + 2, 17, 0);
        if (s.allarme_acceso) t.rettangolo_pieno(x, y, w, 15, col);
        f.scrivi(t, x + 10, y + 3, s.allarme, s.allarme_acceso ? std::uint8_t{0} : col, 1, f.spazio_predefinito());
    }
}

// ------------------------------------------------------------------------------------------------- a sinistra
void PeriscopioLargo::lancetta(Tela& t, const StatoPeriscopioLargo& s, double cx, double cy, double g, double da, double a, Rgb col, double mezza) const {
    larga::lancetta(t, consolle(s.notte), cx, cy, g, da, a, col, mezza);
}

void PeriscopioLargo::cerchio(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const double CX = po_.cerchio_x, CY = po_.cerchio_y;
    const double rel = normalizza_180(s.rilevamento - s.prua), mezzo = std::max(s.campo_gradi / 2.0, 0.9);
    // il campo della vista: uno spicchio appena schiarito
    for (int y = po_.cerchio_y - po_.cerchio_r; y < po_.cerchio_y + po_.cerchio_r; ++y)
        for (int x = po_.cerchio_x - po_.cerchio_r; x < po_.cerchio_x + po_.cerchio_r; ++x) {
            const double dx = x + 0.5 - CX, dy = y + 0.5 - CY, d = std::hypot(dx, dy);
            if (d < 9.0 || d > po_.cerchio_r - 10.0) continue;
            if (std::fabs(normalizza_180(gradi(std::atan2(dx, -dy)) - rel)) <= mezzo && (x + y) % 2 == 0) k.tingi(t, x, y, ARANCIO, 0.55);
        }
    lancetta(t, s, CX, CY, rel, 6.0, po_.cerchio_r - 3.0, ARANCIO, 1.3);
    // i contatti al loro rilevamento polare: il bersaglio cerchiato
    const Font& f = c_.f57;
    for (const auto& c : s.contatti) {
        const int x = static_cast<int>(std::lround(c.sul_cerchio.x)), y = static_cast<int>(std::lround(c.sul_cerchio.y));
        const int w = largo(f, c.lettera);
        if (c.bersaglio) t.rettangolo_pieno(x - w / 2 - 2, y - 5, w + 3, 10, c.colore);
        f.scrivi(t, x - w / 2, y - 4, c.lettera, c.bersaglio ? std::uint8_t{0} : c.specchio ? std::uint8_t{8} : c.colore, 1, f.spazio_predefinito());
    }
    // i due strumenti a nastro: la vibrazione (0-1) e la testa sull'acqua calma, con l'altezza dell'onda in blu
    const auto riga = [&](std::size_t i, double u) { const Rettangolo& r = po_.strumento[i]; return r.y + r.h - 5 - static_cast<int>(std::lround(std::clamp(u, 0.0, 1.0) * (r.h - 10))); };
    const Rettangolo& r1 = po_.strumento[1];
    const Rgb mare{40, 92, 168};
    for (int y = riga(1, s.onda_m / 3.0); y <= r1.y + r1.h - 5; ++y) for (int x = r1.x + 2; x < r1.x + r1.w - 9; ++x) k.tingi(t, x, y, mare, 0.45);
    for (const std::size_t i : {std::size_t{0}, std::size_t{1}}) {
        const Rettangolo& r = po_.strumento[i];
        const int y = riga(i, i ? s.altezza_testa_m / 3.0 : s.tremolio);
        for (int q = -4; q <= 4; ++q)   // l'indice: il cuneo nero, la riga rossa
            for (int x = r.x + 1; x < r.x + 8 - std::abs(q); ++x) k.tingi(t, x, y + q, NERO, 1.0);
        for (int x = r.x + 1; x < r.x + r.w - 1; ++x) k.tingi(t, x, y, ROSSO, 1.0);
    }
}

void PeriscopioLargo::mira(Tela& t, const StatoPeriscopioLargo& s) const {
    const double v = std::fmod(std::round(normalizza_360(s.rilevamento) * 10.0) / 10.0, 360.0), rel = normalizza_180(s.rilevamento - s.prua);
    cifre_grandi(t, c_, DISPLAY_RILEVAMENTO, larga::fmt("%05.1f", v));
    const int a = static_cast<int>(std::lround(std::fabs(rel)));
    larga::sette_segmenti(t, c_, {DISPLAY_RELATIVO.x, DISPLAY_RELATIVO.y, DISPLAY_RELATIVO.w - 12, DISPLAY_RELATIVO.h}, larga::fmt("%03.0f", a), rosso);
    c_.f79.scrivi(t, DISPLAY_RELATIVO.x + DISPLAY_RELATIVO.w - 13, DISPLAY_RELATIVO.y + 3, a == 0 || a == 180 ? " " : rel > 0 ? trc("periscopio", "D") : trc("periscopio", "S"), rosso(0.9), 1, c_.f79.spazio_predefinito());
    larga::sette_segmenti(t, c_, DISPLAY_CAMPO, larga::fmt("%.0f", s.campo_gradi), rosso);
    lancetta(t, s, po_.quadrante_x, po_.quadrante_y, 90.0 - s.elevazione, 7.0, po_.quadrante_r - 4.0, ARANCIO, 1.5);
}

// ------------------------------------------------------------------------------------------------- a destra
void PeriscopioLargo::esposizione(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const int q = static_cast<int>(std::floor(std::clamp(s.esposto_s, 0.0, 5999.0)));
    char b[16];
    std::snprintf(b, sizeof b, "%02d:%02d", q / 60, q % 60);
    cifre_grandi(t, c_, DISPLAY_ESPOSTI, b);
    for (int i = 0; i < std::min(LUCI_BARRA, static_cast<int>(std::ceil(s.esposto_s))); ++i) k.posa(t, "barra" + std::to_string(i));
    for (int i = 0; i < 3; ++i) if (s.giri > i) k.posa(t, "guardata" + std::to_string(i));
    if (s.aria) k.posa(t, "guardata3");
}

void PeriscopioLargo::stadimetro(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    const double CX = po_.stadimetro_x, CY = po_.stadimetro_y;
    // un regolo circolare: due scale logaritmiche, quella delle distanze fuori e delle altezze dentro. In alto si legge il valore
    const auto disco = [&](double valore, double minimo, double massimo, double giro, double r_tacche, double lunga, bool dentro_, Rgb col, const std::vector<std::pair<double, std::string>>& numeri, const std::vector<double>& fitte) {
        const double log_giro = std::log(massimo / minimo), a0 = std::log(std::clamp(valore, minimo, massimo) / minimo) / log_giro * giro;
        const auto angolo = [&](double v) { return std::log(v / minimo) / log_giro * giro - a0; };
        const auto tacca = [&](double v, double l, double forza) {
            const double a = radianti(angolo(v)), ux = std::sin(a), uy = -std::cos(a);
            for (double u = 0.0; u <= l; u += 0.5) {
                const double q = r_tacche - u;
                k.tingi(t, static_cast<int>(std::floor(CX + ux * q)), static_cast<int>(std::floor(CY + uy * q)), col, forza);
            }
        };
        for (const double v : fitte) if (v >= minimo && v <= massimo) tacca(v, lunga * 0.5, 0.7);
        for (const auto& [v, nome] : numeri) {
            if (v < minimo * 0.999 || v > massimo * 1.001) continue;
            tacca(v, lunga, 1.0);
            const double a = radianti(angolo(v)), q = r_tacche - lunga - (dentro_ ? 6.0 : 6.5);
            k.incidi(t, c_.i5, static_cast<int>(std::lround(CX + std::sin(a) * q)) - largo(c_.i5, nome) / 2, static_cast<int>(std::lround(CY - std::cos(a) * q)) - 2, nome, col, 1.0);
        }
    };
    static const std::vector<std::pair<double, std::string>> DISTANZE = {{500, "500"}, {700, "700"}, {1000, "1K"}, {1500, "1.5"}, {2000, "2K"}, {3000, "3K"}, {4000, "4K"}, {5000, "5K"}, {7000, "7K"}, {10000, "10K"}, {15000, "15"}, {20000, "20K"}};
    static const std::vector<std::pair<double, std::string>> ALTEZZE = {{5, "5"}, {7, "7"}, {10, "10"}, {15, "15"}, {20, "20"}, {30, "30"}, {40, "40"}};
    static const std::vector<double> FITTE_D = [] { std::vector<double> v; for (double x = 500; x < 1000; x += 50) v.push_back(x); for (double x = 1000; x < 3000; x += 100) v.push_back(x); for (double x = 3000; x < 10000; x += 500) v.push_back(x); for (double x = 10000; x <= 20000; x += 1000) v.push_back(x); return v; }();
    static const std::vector<double> FITTE_H = [] { std::vector<double> v; for (double x = 5; x < 20; x += 1) v.push_back(x); for (double x = 20; x <= 40; x += 2) v.push_back(x); return v; }();
    const double d = s.distanza_m > 0.0 ? s.distanza_m : 3000.0;
    disco(d, 500.0, 20000.0, 320.0, po_.stadimetro_r - 2.0, 6.0, false, s.notte ? Rgb{255, 150, 120} : Rgb{232, 226, 206}, DISTANZE, FITTE_D);
    disco(s.altezza_m, 5.0, 40.0, 300.0, po_.disco_r - 2.0, 6.0, true, {24, 22, 26}, ALTEZZE, FITTE_H);
    const double u = s.angolo_gradi > 0.0 ? std::log(s.angolo_gradi / 0.01) * 6.0 : 0.0;   // il volantino gira col logaritmo dell'angolo
    const int g = static_cast<int>(std::floor(u)) % GIRI_VOLANTINO;
    k.posa(t, "volantino_" + std::to_string(g < 0 ? g + GIRI_VOLANTINO : g));
    larga::sette_segmenti(t, c_, po_.display_stadimetro[0], larga::fmt("%.0f", s.altezza_m), rosso);
    larga::sette_segmenti(t, c_, po_.display_stadimetro[1], s.angolo_gradi > 0.0 ? larga::fmt(s.angolo_gradi < 1.0 ? "%.3f" : "%.2f", s.angolo_gradi) : "----", rosso);
    larga::sette_segmenti(t, c_, po_.display_stadimetro[2], s.distanza_m > 0.0 ? larga::fmt("%.0f", std::min(s.distanza_m, 99999.0)) : "-----", rosso);
    for (int i = 0; i < 3; ++i) {   // da dove viene l'altezza
        const bool si = static_cast<int>(s.fonte) == i;
        t.rettangolo_pieno(899, 275 + i * 11, 5, 7, 0);
        t.rettangolo_pieno(900, 276 + i * 11, 3, 5, si ? static_cast<std::uint8_t>(i ? 10 : 14) : fosf(0.12));
    }
}

void PeriscopioLargo::tasti(Tela& t, const StatoPeriscopioLargo& s) const {
    const ConsolleLarga& k = consolle(s.notte);
    if (premuto_ancora_ > 0) --premuto_ancora_;
    for (int i = 0; i < TASTI; ++i) {
        const Rettangolo r = po_.tasto(i);
        const auto& x = s.tasti[static_cast<std::size_t>(i)];
        const bool giu = premuto_ancora_ > 0 && premuto_ == i;
        const char* stato = giu ? "_premuto" : x.luce == StatoPeriscopioLargo::acceso ? "_acceso" : x.luce == StatoPeriscopioLargo::avviso ? "_ambra" : nullptr;
        if (stato) k.posa(t, "tasto" + std::to_string(i) + stato);
        if (alfa_) {   // sui cappucci neri e su quello rosso le scritte sono chiare
            const bool nero = (i >= 6 && i <= 12) && (x.luce == StatoPeriscopioLargo::spento || giu);
            larga::cappuccio(t, k, c_, r, x.lettera, x.nome, x.sotto, x.luce != StatoPeriscopioLargo::spento, giu, false, nero ? Rgb{244, 236, 224} : x.luce != StatoPeriscopioLargo::spento && !giu ? Rgb{6, 16, 18} : Rgb{18, 14, 18});
        } else larga::cappuccio(t, k, c_, r, x.lettera, x.nome, x.sotto, x.luce != StatoPeriscopioLargo::spento, giu);
        if (!x.nome.empty()) area({r.x - 1, r.y - 1, r.w + 2, r.h + 2}, x.comando);
    }
}

void PeriscopioLargo::disegna(Tela& t, const StatoPeriscopioLargo& s, std::vector<AreaAttiva>* aree) const {
    if (t.larghezza() != LARGO || t.altezza() != ALTO) throw std::runtime_error("la postazione Periscopio vuole una tela 960x540");
    aree_ = aree;
    t.togli_ritaglio();
    base(t, s);
    if (alfa_) architrave_alfa(t, s);
    else architrave(t, s);
    nastro(t, s);
    testa(t, s);
    cerchio(t, s);
    if (alfa_) {
        mira_alfa(t, s);
        orologio_alfa(t, s);
        telemetro_alfa(t, s);
        tv1_alfa(t, s);
    } else {
        mira(t, s);
        esposizione(t, s);
        stadimetro(t, s);
    }
    tasti(t, s);
    {
        larga::Schermo q(t, c_, po_.schermo, fosf);
        larga::foglio(q, s.linguette, s.righe, "peri_pagina_", [this](Rettangolo r, std::string c) { area(r, std::move(c)); });
    }
    larga::striscia(t, c_, STRISCIA, s.messaggi, fosf);
    if (s.registro) larga::registro(t, c_, {po_.occhio_x - 350, 110, 700, 300}, *s.registro, fosf);
    aree_ = nullptr;
}

}  // namespace m688
