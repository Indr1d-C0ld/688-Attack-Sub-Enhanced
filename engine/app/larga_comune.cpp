#include "larga_comune.hpp"

#include <cstdio>

#include "nucleo/geometria.hpp"
#include "nucleo/lingua.hpp"
#include "stazione_radio.hpp"

namespace m688::larga {

Caratteri Caratteri::carica(const std::string& dati) {
    return {Font::carica(dati + "/font/fosforo688_5x7.fnt"),   Font::carica(dati + "/font/fosforo688_7x9.fnt"),
            Font::carica(dati + "/font/incisione960_5.fnt"),   Font::carica(dati + "/font/incisione688_7.fnt"),
            Font::carica(dati + "/font/cifre_5x9.fnt"),        Font::carica(dati + "/font/cifre_6x11.fnt")};
}

std::string fmt(const char* formato, double v) {
    char b[64];
    std::snprintf(b, sizeof b, formato, v);
    return b;
}

std::string entro(const Font& f, std::string s, int w) {
    if (largo(f, s) <= w) return s;
    while (!s.empty() && largo(f, s + "..") > w) {
        while (s.size() > 1 && (static_cast<unsigned char>(s.back()) & 0xC0) == 0x80) s.pop_back();
        s.pop_back();
    }
    while (!s.empty() && s.back() == ' ') s.pop_back();
    return s + "..";
}

void Schermo::linea(double x0, double y0, double x1, double y1, std::uint8_t k) {
    const int passi = static_cast<int>(std::max(std::fabs(x1 - x0), std::fabs(y1 - y0))) + 1;
    for (int i = 0; i <= passi && i < 4000; ++i) {
        const double u = static_cast<double>(i) / passi;
        punto(static_cast<int>(std::lround(x0 + (x1 - x0) * u)), static_cast<int>(std::lround(y0 + (y1 - y0) * u)), k);
    }
}

void scrivi_righe(Schermo& q, const std::vector<RigaSchermo>& righe, int y, const std::function<void(Rettangolo, std::string)>& area) {
    const Font& f = q.c.f57;
    const Rampa& fosf = q.luce;
    for (const auto& r : righe) {
        if (y + 9 > q.h) break;
        if (r.filo) { q.punti_o(4, q.w - 5, y + 1, fosf(0.30), 2); y += 5; continue; }
        if (r.scelta) q.pieno(2, y, q.w - 4, r.alta, fosf(0.30));
        if (r.grafico) {
            for (const auto& l : r.grafico->linee) q.linea(l.x0, y + l.y0, l.x1, y + l.y1, l.colore);
            for (const auto& p : r.grafico->punti) q.pieno(p.x - p.lato / 2, y + p.y - p.lato / 2, p.lato, p.lato, p.colore);
            for (const auto& z : r.grafico->scritte) q.testo(f, z.x, y + z.y, z.testo, z.forza);
        }
        for (const auto& v : r.voci) {
            const Font& g = v.grande ? q.c.f79 : f;
            const int w = largo(g, v.testo), vx = v.destra ? v.x - w : v.x;
            if (v.scelta) q.pieno(vx - 2, y, w + 4, g.righe() + 1, v.colore >= 0 ? static_cast<std::uint8_t>(v.colore) : fosf(0.66)), q.colorato(g, vx, y, v.testo, 0);
            else if (v.colore >= 0) q.colorato(g, vx, y, v.testo, static_cast<std::uint8_t>(v.colore));
            else q.testo(g, vx, y, v.testo, v.forza);
            area({q.ox + vx - 2, q.oy + y, w + 4, r.alta}, v.comando);
        }
        area({q.ox + 2, q.oy + y, q.w - 4, r.alta}, r.comando);
        y += r.alta;
    }
}

void foglio(Schermo& q, const std::vector<std::pair<std::string, bool>>& linguette, const std::vector<RigaSchermo>& righe, const std::string& prefisso,
            const std::function<void(Rettangolo, std::string)>& area) {
    const Font& f = q.c.f57;
    const Rampa& fosf = q.luce;
    // le linguette: larghe quanto il nome, il resto diviso fra tutte
    int libero = q.w - 6;
    for (const auto& [nome, _] : linguette) libero -= largo(f, nome);
    const int n = static_cast<int>(linguette.size()), aria = n ? libero / n : 0;
    int x = 3;
    for (int i = 0; i < n; ++i) {
        const auto& [nome, scelta] = linguette[static_cast<std::size_t>(i)];
        const int w = largo(f, nome) + aria;
        if (scelta) q.pieno(x, 2, w - 1, 12, fosf(0.62)), q.colorato(f, x + (w - largo(f, nome)) / 2, 3, nome, 0);
        else q.bordo(x, 2, w - 1, 12, fosf(0.24)), q.testo(f, x + (w - largo(f, nome)) / 2, 3, nome, 0.62);
        area({q.ox + x, q.oy + 1, w, 14}, prefisso + std::to_string(i));
        x += w;
    }
    q.orizzontale(3, q.w - 4, 15, fosf(0.45));
    scrivi_righe(q, righe, 19, area);
}

void sette_segmenti(Tela& t, const Caratteri& c, Rettangolo r, const std::string& valore, Rampa rosso) {
    const Font& f = largo(c.c6, valore) <= r.w - 2 ? c.c6 : c.c5;
    f.scrivi_toni(t, r.x + (r.w - largo(f, valore)) / 2, r.y + (r.h - f.righe()) / 2, valore, {rosso(0.14), rosso(0.82), rosso(0.95)}, 1, f.spazio_predefinito());
}

void lancetta(Tela& t, const ConsolleLarga& k, double cx, double cy, double g, double da, double a, ConsolleLarga::Rgb col, double mezza) {
    const double ux = std::sin(radianti(g)), uy = -std::cos(radianti(g)), m = std::max(std::fabs(da), std::fabs(a)) + 2.0;
    for (int y = static_cast<int>(cy - m); y <= static_cast<int>(cy + m); ++y)
        for (int x = static_cast<int>(cx - m); x <= static_cast<int>(cx + m); ++x) {
            const double dx = x + 0.5 - cx, dy = y + 0.5 - cy, u = dx * ux + dy * uy, v = std::fabs(-dx * uy + dy * ux);
            if (u < da || u > a) continue;
            const double w = std::clamp(mezza * (1.0 - 0.45 * std::max(0.0, u) / std::max(a, 1.0)) + 0.5 - v, 0.0, 1.0);
            if (w > 0.1) k.tingi(t, x, y, col, w);
        }
}

void lampade_a_cifre(Tela& t, const Caratteri& c, Rettangolo r, int passo, const std::string& valore, Rampa arancio) {
    const int vuote = r.w / passo - static_cast<int>(valore.size());
    for (std::size_t i = 0; i < valore.size(); ++i) {
        const std::string l(1, valore[i]);
        const int x = r.x + (vuote + static_cast<int>(i)) * passo + (passo - 1 - largo(c.f79, l)) / 2, y = r.y + 6;
        for (const auto& [dx, dy] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) c.f79.scrivi(t, x + dx, y + dy, l, arancio(0.26), 1, c.f79.spazio_predefinito());
        c.f79.scrivi_toni(t, x, y, l, {arancio(0.40), arancio(0.80), arancio(0.92)}, 1, c.f79.spazio_predefinito());
    }
}

void cappuccio(Tela& t, const ConsolleLarga& k, const Caratteri& c, Rettangolo r, const std::string& lettera, const std::string& nome, const std::string& sotto,
               bool acceso, bool giu, bool tre_righe, std::optional<ConsolleLarga::Rgb> inchiostro) {
    if (nome.empty()) return;
    const int dy = giu ? 1 : 0;
    const ConsolleLarga::Rgb ink = inchiostro ? *inchiostro : acceso && !giu ? ConsolleLarga::Rgb{6, 16, 18} : ConsolleLarga::Rgb{18, 14, 18};
    const bool tre = !sotto.empty() && (tre_righe || (!lettera.empty() && r.w < 60));
    if (!lettera.empty()) k.incidi(t, c.i5, r.x + 4, r.y + (tre ? 2 : 3) + dy, lettera, ink, 0.75);
    const Font& fn = largo(c.i7, nome) <= r.w - 6 ? c.i7 : c.i5;
    const int yn = tre ? r.y + 8 : sotto.empty() ? r.y + (r.h - fn.righe()) / 2 + (lettera.empty() ? 0 : 1) : r.y + 5;
    const int xn = r.w >= 60 && !lettera.empty() && !tre ? r.x + 10 + (r.w - 14 - largo(fn, nome)) / 2 : r.x + (r.w - largo(fn, nome)) / 2;
    k.incidi(t, fn, xn, yn + dy + (&fn == &c.i5 && !sotto.empty() ? (tre ? 1 : 2) : 0), nome, ink, 1.0);
    if (sotto.empty()) return;
    const std::string y = entro(c.i5, sotto, r.w - 4);
    k.incidi(t, c.i5, r.x + (r.w - largo(c.i5, y)) / 2, r.y + r.h - 10 + dy, y, ink, 0.80);
}

void striscia(Tela& t, const Caratteri& c, Rettangolo r, const Messaggi& m, Rampa verde) {
    const auto scrivi = [&](const Font& f, int x, int y, const std::string& s, double u) {
        f.scrivi_toni(t, x, y, s, {verde(u * 0.4), verde(u * 0.86), verde(u)}, 1, f.spazio_predefinito());
    };
    if (!m.scelte.empty()) {   // la lettera scelta piena
        int x = r.x + 6;
        const std::string n = trc("sonar", "BERSAGLIO:");
        scrivi(c.f79, x, r.y + 3, n, 0.9);
        x += largo(c.f79, n) + 10;
        for (const auto& [lettera, scelta] : m.scelte) {
            if (scelta) t.rettangolo_pieno(x - 3, r.y + 1, largo(c.f79, lettera) + 6, 14, verde(0.86));
            if (scelta) c.f79.scrivi(t, x, r.y + 3, lettera, 0, 1, c.f79.spazio_predefinito());
            else scrivi(c.f79, x, r.y + 3, lettera, 0.8);
            x += largo(c.f79, lettera) + 12;
        }
        return;
    }
    if (!m.messaggio.empty()) {
        const int w = r.w - 12;
        if (const int l = largo(c.f79, m.messaggio); l <= w) {
            scrivi(c.f79, r.x + 6, r.y + 3, m.messaggio, 1.0);
            if (l + largo(c.f57, m.breve) + 40 <= w) scrivi(c.f57, r.x + r.w - 6 - largo(c.f57, m.breve), r.y + 5, m.breve, 0.55);
            return;
        }
        if (largo(c.f57, m.messaggio) <= w) { scrivi(c.f57, r.x + 6, r.y + 5, m.messaggio, 1.0); return; }
        const auto righe = StazioneRadio::a_capo(c.f57, m.messaggio, w);
        for (std::size_t i = 0; i < std::min<std::size_t>(2, righe.size()); ++i) scrivi(c.f57, r.x + 6, r.y + 1 + static_cast<int>(i) * 8, righe[i], 1.0);
        return;
    }
    const int xa = r.x + r.w - 6 - largo(c.f57, m.aiuto);
    scrivi(c.f57, xa, r.y + 5, m.aiuto, 0.55);
    const std::string chi = m.barra_titolo.empty() ? m.missione : m.barra_dati.empty() ? m.barra_titolo : m.barra_titolo + "   " + m.barra_dati;
    const Font& f = largo(c.f79, chi) <= xa - r.x - 18 ? c.f79 : c.f57;
    scrivi(f, r.x + 6, r.y + (&f == &c.f79 ? 3 : 5), entro(f, chi, xa - r.x - 18), 0.72);
}

void registro(Tela& t, const Caratteri& c, Rettangolo r, const std::vector<std::pair<double, std::string>>& voci, Rampa fosf) {
    t.rettangolo_pieno(r.x, r.y, r.w, r.h, 0);
    for (int k = 0; k < 2; ++k) {
        const std::uint8_t q = fosf(k ? 0.25 : 0.6);
        t.linea_orizzontale(r.x + k, r.x + r.w - 1 - k, r.y + k, q), t.linea_orizzontale(r.x + k, r.x + r.w - 1 - k, r.y + r.h - 1 - k, q);
        t.linea_verticale(r.x + k, r.y + k, r.y + r.h - 1 - k, q), t.linea_verticale(r.x + r.w - 1 - k, r.y + k, r.y + r.h - 1 - k, q);
    }
    const Font& f = c.f79;
    const auto scrivi = [&](int x, int y, const std::string& s, double u) { f.scrivi_toni(t, x, y, s, {fosf(u * 0.26), fosf(u * 0.84), fosf(u)}, 1, f.spazio_predefinito()); };
    scrivi(r.x + 10, r.y + 8, tr("REGISTRO DEI MESSAGGI   (CTRL+L O ESC CHIUDE)"), 0.95);
    t.linea_orizzontale(r.x + 8, r.x + r.w - 9, r.y + 22, fosf(0.32));
    const int righe = (r.h - 34) / 13, n = static_cast<int>(voci.size());
    for (int i = std::max(0, n - righe), y = r.y + 28; i < n; ++i, y += 13) {
        const auto& [quando, testo] = voci[static_cast<std::size_t>(i)];
        const int q = static_cast<int>(quando);
        char ora[16];
        std::snprintf(ora, sizeof ora, "%02d:%02d:%02d", q / 3600, q / 60 % 60, q % 60);
        scrivi(r.x + 10, y, ora, 0.5);
        const bool stretto = largo(f, testo) > r.w - 96;
        const Font& g = stretto ? c.f57 : f;
        const std::string x = entro(g, testo, r.w - 96);
        if (testo.find('!') != std::string::npos) g.scrivi(t, r.x + 84, y + (stretto ? 1 : 0), x, colori::GIALLO, 1, g.spazio_predefinito());
        else g.scrivi_toni(t, r.x + 84, y + (stretto ? 1 : 0), x, {fosf(0.2), fosf(0.7), fosf(0.84)}, 1, g.spazio_predefinito());
    }
}

}  // namespace m688::larga
