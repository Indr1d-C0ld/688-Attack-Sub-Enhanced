// La schermata di prova a 960x540, 16:9, 256 colori (roadmap 40): la postazione Sonar del 688 (BQQ-5, sala sonar), coi
// dati veri di una partita registrati da bozza_960_dati. E' una bozza da far approvare: il gioco non la usa.
//
// Come nasce l'immagine:
// - la consolle (lamiera, cornici dei CRT, tasti, manopole, sfera, tazza, blocco) e' un rilievo: ogni pezzo scrive quota,
//   colore del materiale e lucentezza; una passata sola calcola la luce (il neon blu della sala, il bagliore degli
//   schermi e delle lampade, le ombre portate, gli angoli scuri) e una seconda la porta su 144 colori scelti per lei;
// - gli schermi si disegnano a indici sopra il vetro, coi colori riservati: 64 per le cascate, 12 per il fosforo, 10 per
//   il plasma ambra, 8 e 8 per il verde e il rosso dei display, 8 per i contatti. In tutto 256.
// Uso: bozza_960 <dati.bin> <uscita.bmp>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#include "grafica/font.hpp"
#include "grafica/palette.hpp"
#include "grafica/scala_cascata.hpp"
#include "grafica/tela.hpp"
#include "rilievo.hpp"

using namespace m688;
using namespace m688::rilievo;

namespace {

// ---------------------------------------------------------------------------------------------------------- i dati
struct Riga {
    double ril0 = 0, passo = 2;
    std::vector<float> btr, cieco;
    double lf0 = 0, ldf = 0.1;
    std::vector<float> lofar;
    double df0 = 0, ddf = 0.1;
    std::vector<float> demon;
};
struct Contatto {
    int numero = 0;
    double ril = 0, db = 0, rateo = 0;
    std::string passo, classe;
    int perso = 0;
    std::vector<float> storia;
};
struct Confronto {
    std::string id;
    double confidenza = 0, vr = 0;
    std::vector<float> righe;
};
struct Dati {
    double tempo = 0, rotta = 0, nodi = 0, quota = 0, fascio = 0;
    std::string sensore;
    std::vector<Riga> righe;
    std::vector<Contatto> contatti;
    double asse = 0, pala = 0;
    int pale = 0;
    std::vector<Confronto> confronti;
    std::vector<float> proprie;
};
template <class T> T leggi(std::ifstream& i) {
    T v{};
    i.read(reinterpret_cast<char*>(&v), sizeof v);
    return v;
}
std::string leggi_s(std::ifstream& i) {
    std::string s(static_cast<std::size_t>(leggi<std::int32_t>(i)), ' ');
    i.read(s.data(), static_cast<std::streamsize>(s.size()));
    return s;
}
std::vector<float> leggi_v(std::ifstream& i) {
    std::vector<float> v(static_cast<std::size_t>(leggi<std::int32_t>(i)));
    i.read(reinterpret_cast<char*>(v.data()), static_cast<std::streamsize>(v.size() * sizeof(float)));
    return v;
}
Dati carica(const std::string& p) {
    std::ifstream i(p, std::ios::binary);
    if (!i) throw std::runtime_error("dati: " + p);
    Dati d;
    d.tempo = leggi<double>(i); d.rotta = leggi<double>(i); d.nodi = leggi<double>(i); d.quota = leggi<double>(i); d.fascio = leggi<double>(i);
    d.sensore = leggi_s(i);
    d.righe.resize(static_cast<std::size_t>(leggi<std::int32_t>(i)));
    for (auto& r : d.righe) {
        r.ril0 = leggi<double>(i); r.passo = leggi<double>(i); r.btr = leggi_v(i); r.cieco = leggi_v(i);
        r.lf0 = leggi<double>(i); r.ldf = leggi<double>(i); r.lofar = leggi_v(i);
        r.df0 = leggi<double>(i); r.ddf = leggi<double>(i); r.demon = leggi_v(i);
    }
    d.contatti.resize(static_cast<std::size_t>(leggi<std::int32_t>(i)));
    for (auto& c : d.contatti) {
        c.numero = leggi<std::int32_t>(i); c.ril = leggi<double>(i); c.db = leggi<double>(i); c.rateo = leggi<double>(i);
        c.passo = leggi_s(i); c.classe = leggi_s(i); c.perso = leggi<std::int32_t>(i); c.storia = leggi_v(i);
    }
    d.asse = leggi<double>(i); d.pala = leggi<double>(i); d.pale = leggi<std::int32_t>(i);
    d.confronti.resize(static_cast<std::size_t>(leggi<std::int32_t>(i)));
    for (auto& c : d.confronti) { c.id = leggi_s(i); c.confidenza = leggi<double>(i); c.vr = leggi<double>(i); c.righe = leggi_v(i); }
    d.proprie = leggi_v(i);
    return d;
}

// ------------------------------------------------------------------------------------------- gli indici riservati
constexpr int I_CASCATA = 1, N_CASCATA = 64;
constexpr int I_FOSFORO = 65, N_FOSFORO = 12;   // ciano verde degli schermi
constexpr int I_AMBRA = 77, N_AMBRA = 10;       // plasma dei contatti
constexpr int I_VERDE = 87, N_VERDE = 8;        // display dei messaggi
constexpr int I_ROSSO = 95, N_ROSSO = 8;        // cifre a sette segmenti
constexpr int I_SEGNI = 103, N_SEGNI = 8;       // contatti: giallo, arancio, magenta, bianco, e gli stessi in ombra
constexpr int I_FONDO = 111;                    // da qui a 255 i colori della consolle
std::uint8_t fosf(double u) { return static_cast<std::uint8_t>(I_FOSFORO + std::clamp(static_cast<int>(std::lround(u * (N_FOSFORO - 1))), 0, N_FOSFORO - 1)); }
std::uint8_t ambra(double u) { return static_cast<std::uint8_t>(I_AMBRA + std::clamp(static_cast<int>(std::lround(u * (N_AMBRA - 1))), 0, N_AMBRA - 1)); }
std::uint8_t verde(double u) { return static_cast<std::uint8_t>(I_VERDE + std::clamp(static_cast<int>(std::lround(u * (N_VERDE - 1))), 0, N_VERDE - 1)); }
std::uint8_t rosso(double u) { return static_cast<std::uint8_t>(I_ROSSO + std::clamp(static_cast<int>(std::lround(u * (N_ROSSO - 1))), 0, N_ROSSO - 1)); }

void riservati(Palette& p) {
    p.imposta(0, 0, 0, 0);
    for (int i = 0; i < N_CASCATA; ++i) {
        const double t = static_cast<double>(i) / (N_CASCATA - 1);
        auto c = cascate::colore(cascate::Tinta::viridis, 0.04 + 0.96 * t);
        const double s = std::min(1.0, 0.18 + 2.6 * t);   // il fondo della cascata scende verso il nero del vetro
        p.imposta(I_CASCATA + i, static_cast<std::uint8_t>(c[0] * s), static_cast<std::uint8_t>(c[1] * s), static_cast<std::uint8_t>(c[2] * s));
    }
    rampa<5>(p, I_FOSFORO, N_FOSFORO, {{{5, 16, 20}, {10, 62, 68}, {26, 146, 142}, {92, 226, 204}, {226, 255, 244}}});
    rampa<5>(p, I_AMBRA, N_AMBRA, {{{26, 9, 3}, {84, 30, 6}, {190, 84, 14}, {255, 152, 40}, {255, 226, 160}}});
    rampa<4>(p, I_VERDE, N_VERDE, {{{4, 20, 14}, {12, 84, 52}, {60, 214, 126}, {206, 255, 214}}});
    rampa<4>(p, I_ROSSO, N_ROSSO, {{{26, 4, 6}, {92, 12, 14}, {238, 44, 34}, {255, 178, 150}}});
    const int s[N_SEGNI][3] = {{255, 224, 84}, {255, 142, 58}, {244, 110, 216}, {244, 248, 246}, {124, 100, 30}, {118, 58, 22}, {104, 44, 98}, {120, 132, 136}};
    for (int i = 0; i < N_SEGNI; ++i) p.imposta(I_SEGNI + i, static_cast<std::uint8_t>(s[i][0]), static_cast<std::uint8_t>(s[i][1]), static_cast<std::uint8_t>(s[i][2]));
}

void quantizza(const std::vector<C3>& img, Tela& t, Palette& pal) {
    constexpr int N = 256 - I_FONDO;
    std::vector<Lab> lab(img.size());
    std::map<std::uint32_t, std::pair<Lab, float>> isto;
    for (std::size_t i = 0; i < img.size(); ++i) {
        lab[i] = oklab(img[i]);
        const auto q = [](float v, float k) { return static_cast<std::uint32_t>(std::clamp(v * k + 512.0f, 0.0f, 1023.0f)); };
        auto& e = isto[(q(lab[i].L, 190) << 20) | (q(lab[i].a, 160) << 10) | q(lab[i].b, 160)];
        e.first = lab[i];
        e.second += 1;
    }
    std::vector<std::pair<Lab, float>> u;
    for (const auto& [k, v] : isto) u.push_back({v.first, std::pow(v.second, 0.42f)});   // i colori rari contano: spie, rosso, ottone
    // centri iniziali: sempre il piu' lontano dai gia' scelti, pesato
    std::vector<Lab> c{u.front().first};
    std::vector<float> d(u.size(), 1e9f);
    while (static_cast<int>(c.size()) < N) {
        std::size_t meglio = 0;
        float m = -1;
        for (std::size_t i = 0; i < u.size(); ++i) {
            d[i] = std::min(d[i], dist(u[i].first, c.back()));
            const float v = d[i] * u[i].second;
            if (v > m) m = v, meglio = i;
        }
        c.push_back(u[meglio].first);
    }
    std::vector<int> di(u.size());
    for (int giro = 0; giro < 24; ++giro) {
        std::vector<std::array<double, 4>> somma(c.size());
        for (std::size_t i = 0; i < u.size(); ++i) {
            float m = 1e9f;
            for (std::size_t k = 0; k < c.size(); ++k)
                if (const float v = dist(u[i].first, c[k]); v < m) m = v, di[i] = static_cast<int>(k);
            auto& s = somma[static_cast<std::size_t>(di[i])];
            const double p = static_cast<double>(u[i].second);
            s[0] += static_cast<double>(u[i].first.L) * p; s[1] += static_cast<double>(u[i].first.a) * p; s[2] += static_cast<double>(u[i].first.b) * p; s[3] += p;
        }
        for (std::size_t k = 0; k < c.size(); ++k)
            if (somma[k][3] > 0) c[k] = {static_cast<float>(somma[k][0] / somma[k][3]), static_cast<float>(somma[k][1] / somma[k][3]), static_cast<float>(somma[k][2] / somma[k][3])};
    }
    std::sort(c.begin(), c.end(), [](Lab a, Lab b) { return a.L < b.L; });
    for (std::size_t k = 0; k < c.size(); ++k) {
        const C3 v = da_oklab(c[k]);
        const auto f = [](float x) { return static_cast<std::uint8_t>(std::lround(std::pow(std::clamp(x, 0.0f, 1.0f), 1 / 2.2f) * 255.0f)); };
        pal.imposta(I_FONDO + static_cast<int>(k), f(v.r), f(v.g), f(v.b));
    }
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            Lab v = lab[static_cast<std::size_t>(y) * W + static_cast<std::size_t>(x)];
            v.L += (static_cast<float>(cascate::soglia_bayer(x, y)) - 0.5f) * 0.016f;   // un velo di retino, non di piu'
            float m = 1e9f;
            int meglio = 0;
            for (std::size_t k = 0; k < c.size(); ++k)
                if (const float q = dist(v, c[k]); q < m) m = q, meglio = static_cast<int>(k);
            t.pixel(x, y, static_cast<std::uint8_t>(I_FONDO + meglio));
        }
}

// -------------------------------------------------------------------------------------------------- gli schermi
// Lo schermo e' una tela a parte, col 255 come trasparente (il vetro): cosi' il suo colore illumina anche la cornice
constexpr std::uint8_t VUOTO = 255;
constexpr double PAV = 0.5, TETTO = 14.0;   // la scala dei colori delle cascate, dB sopra il fondo
struct Schermo {
    Tela t;
    const Caratteri* c;
    int w, h;
    Schermo(int ww, int hh, const Caratteri& cc) : t(ww, hh), c(&cc), w(ww), h(hh) { t.riempi(VUOTO); }
    void testo(const Font& f, int x, int y, const std::string& s, double forza) {   // alone, tratto, nucleo
        f.scrivi_toni(t, x, y, s, {fosf(forza * 0.26), fosf(forza * 0.84), fosf(forza)}, 1, f.spazio_predefinito());
    }
    void testo_ombra(const Font& f, int x, int y, const std::string& s, std::uint8_t col) {
        for (const auto& [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}}) f.scrivi(t, x + dx, y + dy, s, 0, 1, f.spazio_predefinito());
        f.scrivi(t, x, y, s, col, 1, f.spazio_predefinito());
    }
    void punti_o(int x0, int x1, int y, std::uint8_t col, int passo = 3) { for (int x = x0; x <= x1; x += passo) t.pixel(x, y, col); }
    void punti_v(int x, int y0, int y1, std::uint8_t col, int passo = 3) { for (int y = y0; y <= y1; y += passo) t.pixel(x, y, col); }
    // un punto di cascata: retino Bayer fra i 64 gradini, una riga su due appena piu' scura, i bordi del tubo che calano
    void cascata(int x, int y, double u) {
        const double ex = (x + 0.5) / w * 2 - 1, ey = (y + 0.5) / h * 2 - 1;
        u *= (1.0 - 0.10 * ex * ex * ex * ex - 0.10 * ey * ey * ey * ey) * (y % 2 ? 0.93 : 1.0);
        t.pixel(x, y, cascate::indice(std::clamp(u, 0.0, 1.0), x, y, {I_CASCATA, N_CASCATA}, true));
    }
};
std::string f(const char* formato, double v) {
    char b[48];
    std::snprintf(b, sizeof b, formato, v);
    return b;
}
double giro(double g) { g = std::fmod(g, 360.0); return g < 0 ? g + 360.0 : g; }
double scarto(double a, double b) { return std::remainder(a - b, 360.0); }
std::uint8_t segno(const Contatto& c, bool ombra = false) {   // il colore della classificazione
    const int k = c.perso ? 3 : c.passo == "PROBSUB" || c.passo == "CERTSUB" ? 1 : c.passo == "POSSUB" ? 0 : c.passo == "NONSUB" ? 3 : 0;
    return static_cast<std::uint8_t>(I_SEGNI + k + (ombra ? 4 : 0));
}

// la riga dei rilevamenti in dB sopra il fondo dei fasci vicini (il normalizzatore della stazione: i fasci fra 10 e 30
// gradi ai due lati, senza i ciechi), portata su 360 punti veri
std::vector<float> btr_vero(const Riga& r, std::vector<bool>& cieco) {
    const int n = static_cast<int>(r.btr.size());
    const auto buio = [&](int i) { return !r.cieco.empty() && r.cieco[static_cast<std::size_t>(i)] > 0.5f; };
    std::vector<float> v0(r.btr.size(), 0.0f);
    const int da = static_cast<int>(10 / r.passo), a = static_cast<int>(30 / r.passo);
    for (int i = 0; i < n; ++i) {
        if (buio(i)) continue;
        std::vector<float> vicini;
        for (int k = da; k <= a; ++k)
            for (const int j : {(i + k) % n, (i - k + n) % n}) if (!buio(j)) vicini.push_back(r.btr[static_cast<std::size_t>(j)]);
        std::sort(vicini.begin(), vicini.end());   // la meta' bassa: un contatto accanto non scava un'ombra
        float s = 0;
        for (std::size_t k = 0; k < vicini.size() / 2; ++k) s += vicini[k];
        v0[static_cast<std::size_t>(i)] = r.btr[static_cast<std::size_t>(i)] - (vicini.size() > 1 ? s / static_cast<float>(vicini.size() / 2) : 0.0f);
    }
    std::vector<float> v(360);
    cieco.assign(360, false);
    for (int g = 0; g < 360; ++g) {
        const double p = giro(g + 0.5 - r.ril0) / r.passo;
        const int i = static_cast<int>(p) % n, j = (i + 1) % n;
        const float q = liscio(static_cast<float>(p - std::floor(p)));
        v[static_cast<std::size_t>(g)] = v0[static_cast<std::size_t>(i)] * (1 - q) + v0[static_cast<std::size_t>(j)] * q;
        cieco[static_cast<std::size_t>(g)] = buio(i);
    }
    return v;
}

// Il normalizzatore a finestra divisa del LOFAR, come nella stazione (app/sonar_enhanced.cpp): via il continuo, restano le righe
std::vector<float> finestra_divisa(const std::vector<float>& px) {
    const int n = static_cast<int>(px.size());
    std::vector<float> out(px.size());
    for (int x = 0; x < n; ++x) {
        float s = 0;
        int k = 0;
        for (int d = 4; d <= 24; ++d)
            for (const int j : {x - d, x + d})
                if (j >= 0 && j < n) s += px[static_cast<std::size_t>(j)], ++k;
        out[static_cast<std::size_t>(x)] = px[static_cast<std::size_t>(x)] - (k ? s / static_cast<float>(k) : 0.0f);
    }
    return out;
}

void schermo_rilevamenti(Schermo& s, const Dati& d) {
    const Font &f7 = s.c->f79, &f5 = s.c->f57;
    const int X = 32, Y = 44, LARGO = 360, ALTO = s.h - Y - 18;
    s.testo(f7, 2, 1, "CASCATA RILEVAMENTI", 0.95);
    const std::string stato = "SFERA   INTEGR. 4   2 S A RIGA";
    s.testo(f5, s.w - 2 - largo(f5, stato), 3, stato, 0.66);
    s.t.linea_orizzontale(0, s.w - 1, 13, fosf(0.32));
    // la cascata, con la grana del dato vero; il cieco di poppa a tratteggio
    for (int y = 0; y < ALTO; ++y) {
        std::vector<bool> ciechi;
        if (y >= static_cast<int>(d.righe.size())) break;
        const auto v = btr_vero(d.righe[static_cast<std::size_t>(y)], ciechi);
        for (int x = 0; x < LARGO; ++x) {
            if (ciechi[static_cast<std::size_t>(x)]) {
                if ((x + y) % 6 == 0) s.t.pixel(X + x, Y + y, fosf(0.24));
                continue;
            }
            const double u = (static_cast<double>(v[static_cast<std::size_t>(x)]) - PAV + (static_cast<double>(hash(x, y, 77)) - 0.5) * 1.2) / (TETTO - PAV);
            s.cascata(X + x, Y + y, std::pow(std::clamp(u, 0.0, 1.0), 0.85));
        }
    }
    // la scala dei rilevamenti
    for (int g = 0; g <= 360; g += 5) {
        const int l = g % 30 == 0 ? 6 : g % 10 == 0 ? 4 : 2;
        s.t.linea_verticale(X + g, Y - 1 - l, Y - 2, fosf(g % 30 == 0 ? 0.8 : 0.45));
        if (g % 30 == 0 && g < 360) {
            const std::string n = f("%03.0f", g);
            s.testo(f5, X + g - largo(f5, n) / 2, Y - 15, n, 0.7);
        }
    }
    s.t.linea_orizzontale(X, X + LARGO, Y - 1, fosf(0.5));
    // la griglia dei minuti
    for (int m = 1; m * 30 < ALTO; ++m) {
        s.punti_o(X, X + LARGO, Y + m * 30, fosf(0.42), 4);
        s.testo(f5, X - 8 - largo(f5, f("%.0f'", m)), Y + m * 30 - 3, f("%.0f'", m), 0.6);
    }
    s.testo(f5, 2, Y - 2, "ORA", 0.6);
    s.t.linea_verticale(X - 1, Y, Y + ALTO - 1, fosf(0.32));
    s.t.linea_verticale(X + LARGO, Y, Y + ALTO - 1, fosf(0.32));
    // la prua: il triangolo sotto la scala
    for (int k = 0; k < 4; ++k) s.t.linea_orizzontale(X + static_cast<int>(giro(d.rotta)) - 3 + k, X + static_cast<int>(giro(d.rotta)) + 3 - k, Y + k, static_cast<std::uint8_t>(I_SEGNI + 3));
    // il fascio puntato: due righe a puntini e le staffe
    const int bx = X + static_cast<int>(giro(d.fascio));
    for (const int dx : {-6, 6}) s.punti_v(bx + dx, Y, Y + ALTO - 1, static_cast<std::uint8_t>(I_SEGNI + 0), 2);
    s.t.linea_orizzontale(bx - 6, bx - 3, Y + ALTO - 1, static_cast<std::uint8_t>(I_SEGNI + 0));
    s.t.linea_orizzontale(bx + 3, bx + 6, Y + ALTO - 1, static_cast<std::uint8_t>(I_SEGNI + 0));
    // i contatti: la bandierina sulla scala e la traccia di dove sono passati
    std::vector<std::pair<int, int>> occupati;
    for (const auto& c : d.contatti) {
        const int cx = X + static_cast<int>(giro(c.ril));
        for (std::size_t k = 0; k < c.storia.size() && static_cast<int>(k) < ALTO; k += 4) {
            const int px = X + static_cast<int>(giro(static_cast<double>(c.storia[k])));
            for (const int dx : {-1, 1}) s.t.pixel(px + dx, Y + static_cast<int>(k), 0);
            s.t.pixel(px, Y + static_cast<int>(k), static_cast<std::uint8_t>(I_SEGNI + 3));
        }
        const std::string n = "S" + std::to_string(c.numero);
        const int lw = largo(f5, n) + 5;
        int lx = std::clamp(cx - lw / 2, X, X + LARGO - lw);
        for (const auto& [ox, ow] : occupati) if (lx < ox + ow + 1 && ox < lx + lw + 1) lx = ox + ow + 2;
        occupati.push_back({lx, lw});
        s.t.rettangolo_pieno(lx, 16, lw, 10, segno(c, true));
        s.t.linea_orizzontale(lx, lx + lw - 1, 16, segno(c));
        f5.scrivi(s.t, lx + 3, 18, n, static_cast<std::uint8_t>(I_SEGNI + 3), 1, f5.spazio_predefinito());
        for (int k = 0; k < 3; ++k) s.t.linea_orizzontale(cx - 2 + k, cx + 2 - k, Y - 5 + k, segno(c));
    }
    // la scala dei colori
    const int bx0 = s.w - 14;
    for (int y = 0; y < ALTO - 22; ++y)
        for (int x = 0; x < 6; ++x) {
            const double u = 1.0 - static_cast<double>(y) / (ALTO - 23);
            s.t.pixel(bx0 + x, Y + 10 + y, cascate::indice(u, x, y, {I_CASCATA, N_CASCATA}, true));
        }
    s.testo(f5, s.w - 20, Y - 1, "+14", 0.6);
    s.testo(f5, s.w - 14, Y + ALTO - 9, "0", 0.6);
    // sotto: il fascio in chiaro
    s.testo(f5, 2, s.h - 11, "FASCIO", 0.6);
    f7.scrivi(s.t, 44, s.h - 13, f("%03.0f°", giro(d.fascio)), static_cast<std::uint8_t>(I_SEGNI + 0), 1, f7.spazio_predefinito());
    s.testo(f5, 88, s.h - 11, "PRUA", 0.6);
    s.testo(f7, 116, s.h - 13, f("%03.0f°", giro(d.rotta)), 0.9);
    const std::string sotto = "PAVIMENTO 0   TETTO +14   VIRIDIS   X1";
    s.testo(f5, s.w - 2 - largo(f5, sotto), s.h - 11, sotto, 0.5);
}

void schermo_lofar(Schermo& s, const Dati& d) {
    const Font &f7 = s.c->f79, &f5 = s.c->f57;
    const int X = (s.w - 400) / 2, YS = 30, HS = 46, Y = YS + HS + 12, YD = s.h - 72;
    const int ALTO = YD - 16 - Y;
    const auto& r0 = d.righe.front();
    // chi c'e' nel fascio
    std::string chi = "FASCIO A MANO";
    for (const auto& c : d.contatti) if (std::fabs(scarto(c.ril, d.fascio)) < 6) chi = "S" + std::to_string(c.numero);
    s.testo(f7, 2, 1, "LOFAR", 0.95);
    f7.scrivi(s.t, 48, 1, f("%03.0f°", giro(d.fascio)) + "  " + chi, static_cast<std::uint8_t>(I_SEGNI + 0), 1, f7.spazio_predefinito());
    const std::string stato = "* PROPRIA   10-410 HZ   X1   IN CUFFIA";
    s.testo(f5, s.w - 2 - largo(f5, stato), 3, stato, 0.66);
    s.t.linea_orizzontale(0, s.w - 1, 13, fosf(0.32));
    std::vector<std::vector<float>> norma(d.righe.size());   // il massimo dei dieci bin del punto, poi il normalizzatore
    for (std::size_t q = 0; q < d.righe.size(); ++q) {
        std::vector<float> px(400, 0.0f);
        for (std::size_t i = 0; i < std::min<std::size_t>(4000, d.righe[q].lofar.size()); ++i) px[i / 10] = std::max(px[i / 10], d.righe[q].lofar[i]);
        norma[q] = finestra_divisa(px);
    }
    const auto valore = [&](std::size_t q, int x) { return static_cast<double>(norma[q][static_cast<std::size_t>(x)]); };
    std::vector<double> ora(400), massimo(400), media(400);
    for (int x = 0; x < 400; ++x) {
        ora[static_cast<std::size_t>(x)] = valore(0, x);
        for (std::size_t k = 0; k < std::min<std::size_t>(30, d.righe.size()); ++k) massimo[static_cast<std::size_t>(x)] = std::max(massimo[static_cast<std::size_t>(x)], valore(k, x));
        for (std::size_t k = 0; k < std::min<std::size_t>(12, d.righe.size()); ++k) media[static_cast<std::size_t>(x)] += valore(k, x) / 12.0;
    }
    // lo spettro: griglia dei dB, il massimo tenuto a puntini, il pieno sfumato e la traccia
    const auto ys = [&](double db) { return YS + HS - 1 - static_cast<int>(std::lround(std::clamp((db + 1.0) / 19.0, 0.0, 1.0) * (HS - 2))); };
    for (const int db : {5, 10, 15}) s.punti_o(X, X + 399, ys(db), fosf(0.28), 4);
    for (int x = 0; x < 400; ++x) {
        const int y1 = ys(ora[static_cast<std::size_t>(x)]);
        for (int y = y1; y < YS + HS; ++y) {
            const double u = static_cast<double>(YS + HS - y) / HS;
            if (u * 0.9 + 0.06 > cascate::soglia_bayer(x, y) * 0.8) s.t.pixel(X + x, y, fosf(0.16 + 0.34 * u));
        }
        if (x % 2 == 0) s.t.pixel(X + x, ys(massimo[static_cast<std::size_t>(x)]), fosf(0.5));
        const int y0 = x ? ys(ora[static_cast<std::size_t>(x - 1)]) : y1;
        s.t.linea_verticale(X + x, std::min(y0, y1), std::max(y0, y1), fosf(0.92));
    }
    s.t.linea_orizzontale(X, X + 399, YS + HS, fosf(0.5));
    // le righe riconosciute: il triangolo e la frequenza, le piu' forti prima
    std::vector<int> picchi;
    for (int x = 3; x < 397; ++x) {
        const double v = media[static_cast<std::size_t>(x)];
        bool cima = v > 3.0;
        for (int k = -3; k <= 3; ++k) cima = cima && v >= media[static_cast<std::size_t>(x + k)];
        if (cima) picchi.push_back(x);
    }
    std::sort(picchi.begin(), picchi.end(), [&](int a, int b) { return media[static_cast<std::size_t>(a)] > media[static_cast<std::size_t>(b)]; });
    std::vector<std::pair<int, int>> posti;
    int scritti = 0;
    for (const int x : picchi) {
        const double hz = r0.lf0 + x + 0.5;
        const bool propria = std::any_of(d.proprie.begin(), d.proprie.end(), [&](float p) { return std::fabs(static_cast<double>(p) - hz) < 1.6; });
        const std::uint8_t col = propria ? fosf(0.55) : static_cast<std::uint8_t>(I_SEGNI + 0);
        for (int k = 0; k < 3; ++k) s.t.linea_orizzontale(X + x - 2 + k, X + x + 2 - k, Y - 4 + k, col);
        const std::string n = f("%.0f", hz) + (propria ? "*" : "");
        const int lw = largo(f5, n), lx = std::clamp(X + x - lw / 2, X, X + 399 - lw);
        if (scritti >= 14 || std::any_of(posti.begin(), posti.end(), [&](auto p) { return lx < p.first + p.second + 3 && p.first < lx + lw + 3; })) continue;
        posti.push_back({lx, lw});
        ++scritti;
        f5.scrivi(s.t, lx, YS - 11, n, col, 1, f5.spazio_predefinito());
        s.punti_v(X + x, YS - 2, ys(ora[static_cast<std::size_t>(x)]) - 2, propria ? fosf(0.35) : static_cast<std::uint8_t>(I_SEGNI + 4), 2);
    }
    // la cascata del fascio
    for (int y = 0; y < ALTO; ++y) {
        if (y >= static_cast<int>(d.righe.size())) break;
        for (int x = 0; x < 400; ++x) {
            const double u = (valore(static_cast<std::size_t>(y), x) - PAV) / (TETTO - PAV);
            s.cascata(X + x, Y + y, std::pow(std::clamp(u, 0.0, 1.0), 0.80));
        }
    }
    for (int m = 1; m * 30 < ALTO; ++m) s.punti_o(X, X + 399, Y + m * 30, fosf(0.36), 4);
    s.t.linea_verticale(X - 1, Y, Y + ALTO - 1, fosf(0.32));
    s.t.linea_verticale(X + 400, Y, Y + ALTO - 1, fosf(0.32));
    // la scala delle frequenze
    const int yf = Y + ALTO;
    s.t.linea_orizzontale(X, X + 399, yf, fosf(0.5));
    for (int hz = 20; hz <= 400; hz += 10) {
        const bool ultima = hz == 400;
        const int x = X + hz - 10;
        s.t.linea_verticale(x, yf, yf + (hz % 50 == 0 ? 4 : 2), fosf(0.5));
        if (hz % 50 == 0 && !ultima) s.testo(f5, x - largo(f5, std::to_string(hz)) / 2, yf + 6, std::to_string(hz), 0.65);
    }
    s.testo(f5, X + 400 - largo(f5, "400 HZ"), yf + 6, "400 HZ", 0.65);
    // il DEMON sotto: 0-40 Hz, dieci punti per hertz
    s.t.linea_orizzontale(0, s.w - 1, YD - 1, fosf(0.32));
    s.testo(f5, 2, YD + 3, "DEMON 0-40 HZ", 0.8);
    const int YC = YD + 17, HC = s.h - 13 - YC;
    const auto dem = [&](const Riga& r, int x) {
        float m = 0;
        const double a = x / 10.0 + 0.001, b = (x + 1) / 10.0;
        for (double hz = a; hz < b; hz += r.ddf > 0 ? r.ddf : 0.1) {
            const auto i = static_cast<std::size_t>((hz - r.df0) / (r.ddf > 0 ? r.ddf : 0.1));
            if (i < r.demon.size()) m = std::max(m, r.demon[i]);
        }
        return static_cast<double>(m);
    };
    for (int y = 0; y < HC; ++y)
        for (int x = 0; x < 400; ++x) {
            if (y >= static_cast<int>(d.righe.size())) break;
            const double u = (dem(d.righe[static_cast<std::size_t>(y)], x) - 0.4 + static_cast<double>(hash(x, y, 55)) * 1.6) / 11.0;
            s.cascata(X + x, YC + y, std::pow(std::clamp(u, 0.0, 1.0), 0.9));
        }
    if (d.asse > 0) {
        for (int k = 1; k <= d.pale * 2; ++k) {
            const int x = X + static_cast<int>(std::lround(d.asse * k * 10));
            if (x > X + 399) break;
            const bool pala = d.pale && k % d.pale == 0;
            for (int q = 0; q < 3; ++q) s.t.linea_orizzontale(x - 2 + q, x + 2 - q, YC - 4 + q, static_cast<std::uint8_t>(I_SEGNI + (pala ? 1 : 0)));
        }
        const std::string l = "ASSE " + f("%.1f HZ", d.asse) + "  " + f("%.0f GIRI", d.asse * 60) + "  " + std::to_string(d.pale) + " PALE  PALA " + f("%.1f HZ", d.pala);
        f5.scrivi(s.t, s.w - 4 - largo(f5, l), YD + 3, l, static_cast<std::uint8_t>(I_SEGNI + 0), 1, f5.spazio_predefinito());
    } else {
        s.testo(f5, s.w - 4 - largo(f5, "NESSUNA CAVITAZIONE LEGGIBILE"), YD + 3, "NESSUNA CAVITAZIONE LEGGIBILE", 0.5);
    }
    for (int hz = 0; hz <= 40; ++hz) {
        const int x = std::min(X + hz * 10, X + 399);
        s.t.linea_verticale(x, YC + HC, YC + HC + (hz % 5 ? 0 : 1), fosf(0.5));
        if (hz % 5 == 0 && hz && hz < 40) s.testo(f5, x - largo(f5, std::to_string(hz)) / 2, s.h - 10, std::to_string(hz), 0.6);
    }
}

// il plasma ambra dei contatti: punti separati, un'idea di griglia
void schermo_plasma(Schermo& s, const Dati& d, const std::map<std::string, std::string>& nomi) {
    const Font &f7 = s.c->f79, &f5 = s.c->f57;
    const auto riga = [&](const Font& fo, int x, int y, const std::string& t, double u) {
        fo.scrivi_toni(s.t, x, y, t, {ambra(u * 0.28), ambra(u * 0.86), ambra(u)}, 1, fo.spazio_predefinito());
    };
    for (int y = 1; y < s.h; y += 3) for (int x = 1; x < s.w; x += 3) s.t.pixel(x, y, ambra(0.0));
    riga(f5, 4, 3, "CONTATTO", 0.62); riga(f5, 62, 3, "RIL.", 0.62); riga(f5, 107, 3, "DB", 0.62); riga(f5, 138, 3, "°/MIN", 0.62);
    riga(f5, 186, 3, "PASSO", 0.62); riga(f5, 242, 3, "CLASSE", 0.62);
    s.t.linea_orizzontale(3, s.w - 4, 13, ambra(0.4));
    int y = 17, k = 0;
    for (const auto& c : d.contatti) {
        if (k++ >= 5) break;
        const bool scelto = std::fabs(scarto(c.ril, d.fascio)) < 6;
        const double u = scelto ? 1.0 : c.perso ? 0.45 : 0.78;
        if (scelto) {
            for (int j = y - 2; j < y + 10; ++j)
                for (int i = 2; i < s.w - 2; ++i) if ((i + j) % 2 == 0) s.t.pixel(i, j, ambra(0.22));
            for (int q = 0; q < 4; ++q) s.t.linea_verticale(4 + q, y + q, y + 8 - q, ambra(1.0));
        }
        riga(f7, 14, y, "S" + std::to_string(c.numero), u);
        riga(f7, 60, y, f("%03.0f°", giro(c.ril)), u);
        riga(f7, 118 - largo(f7, f("%+.0f", c.db)), y, f("%+.0f", c.db), u);
        riga(f7, 136, y, f("%+.1f", c.rateo), u);
        const auto it = nomi.find(c.classe);
        riga(f5, 186, y + 1, c.perso ? "PERSO" : c.passo.empty() || c.passo == "-" ? "ASCOLTO" : c.passo, u);
        std::string cl = c.classe.empty() || c.classe == "-" ? "" : it != nomi.end() ? it->second : c.classe;
        std::transform(cl.begin(), cl.end(), cl.begin(), [](unsigned char x) { return static_cast<char>(std::toupper(x)); });
        riga(f5, 242, y + 1, cl.empty() ? "DA DEFINIRE" : cl.substr(0, 16), cl.empty() ? u * 0.6 : u);
        y += 13;
    }
    y = 84;
    s.t.linea_orizzontale(3, s.w - 4, y, ambra(0.4));
    riga(f5, 4, y + 4, "ANALIZZATORE", 0.62);
    if (!d.confronti.empty()) {
        int x = 84;
        for (std::size_t i = 0; i < std::min<std::size_t>(2, d.confronti.size()); ++i) {
            if (i && d.confronti[i].confidenza < 0.05) break;
            const auto it = nomi.find(d.confronti[i].id);
            std::string n = it != nomi.end() ? it->second : d.confronti[i].id;
            std::transform(n.begin(), n.end(), n.begin(), [](unsigned char q) { return static_cast<char>(std::toupper(q)); });
            n = n.substr(0, 14) + f(" %.0f", d.confronti[i].confidenza * 100) + "% " + std::to_string(d.confronti[i].righe.size()) + (d.confronti[i].righe.size() == 1 ? " RIGA" : " RIGHE");
            if (x + largo(f5, n) > s.w - 4) break;
            riga(f5, x, y + 4, n, i ? 0.6 : 1.0);
            x += largo(f5, n) + 14;
        }
    } else riga(f5, 84, y + 4, "PREMERE 4 SUL FASCIO", 0.5);
}

void cifre(Tela& t, const Font& fo, int x, int y, const std::string& s) {
    fo.scrivi_toni(t, x, y, s, {rosso(0.14), rosso(0.82), rosso(0.95)}, 1, fo.spazio_predefinito());
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    const Dati d = carica(argv[1]);
    const std::string FO = std::string(M688_DATI) + "/font/";
    const Caratteri c{Font::carica(FO + "fosforo688_5x7.fnt"), Font::carica(FO + "fosforo688_7x9.fnt"), Font::carica(FO + "incisione688_5.fnt"),
                      Font::carica(FO + "incisione688_7.fnt"), Font::carica(FO + "cifre_5x9.fnt"), Font::carica(FO + "cifre_6x11.fnt")};
    std::map<std::string, std::string> nomi;   // [sorgenti.x] nome_breve
    {
        std::ifstream i(std::string(M688_DATI) + "/acustica.toml");
        std::string riga, chi;
        while (std::getline(i, riga)) {
            if (riga.rfind("[sorgenti.", 0) == 0) chi = riga.substr(10, riga.find(']') - 10);
            else if (riga.rfind("nome_breve = \"", 0) == 0 && !chi.empty()) nomi[chi] = riga.substr(14, riga.rfind('"') - 14);
        }
    }
    Palette pal;
    riservati(pal);
    Scena s;
    std::vector<Lampada> luci;

    // --- la struttura: architrave, frontale, banco ---
    for (auto& q : s.p) { q.col = LAMIERA.col; q.lucido = LAMIERA.lucido; q.grana = LAMIERA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, LAMIERA_CHIARA);            // l'architrave coi display
    pezzo(s, -8, 35, W + 16, 325, 2, 1.0f, 2.0f, LAMIERA);                  // il frontale
    for (int y = 360; y < H; ++y)                                            // il banco, inclinato verso il neon
        for (int x = 0; x < W; ++x) {
            Punto& q = s.at(x, y);
            q.inclina = 0.42f; q.col = BANCO.col; q.lucido = BANCO.lucido; q.grana = BANCO.grana; q.z = 0;
            if (y < 364) q.z = -static_cast<float>(4 - (y - 360));
        }

    // --- architrave: targa, sensori, display ---
    targa(s, c.i7, 12, 9, 104, "AN/BQQ-5  SONAR", 15);
    const struct { const char* nome; bool su; } SENSORI[] = {{"SFERA", true}, {"FIANCO", false}, {"TB-16", false}, {"BQS-15", false}};
    for (int k = 0; k < 4; ++k) {
        const int x = 134 + k * 58;
        pezzo(s, static_cast<float>(x), 7, 52, 19, 2.5f, -2.0f, 1.2f, NERO_OPACO);
        const bool su = SENSORI[k].su;
        const C3 l = rgb(96, 232, 150);
        pezzo(s, static_cast<float>(x) + 2, 9, 48, 15, 1.5f, 3.0f, 1.5f, {su ? l * 0.6f : rgb(44, 62, 54), 0.5f, 0.02f});
        if (su) {
            for (int y = 10; y < 23; ++y) for (int i = x + 3; i < x + 49; ++i) s.at(i, y).emette = l * (0.55f - 0.02f * std::fabs(static_cast<float>(y) - 16.0f));
            luci.push_back({static_cast<float>(x) + 26, 16, 8, l, 0.6f, 24});
        }
        maschera(c.i7, x + 26 - largo(c.i7, SENSORI[k].nome) / 2, 13, SENSORI[k].nome, [&](int px, int py, float v) {
            Punto& q = s.at(px, py);
            q.col = mix(q.col, su ? rgb(4, 24, 14) : rgb(150, 168, 156), v);
            q.emette = q.emette * (1 - v * 0.95f);
        });
    }
    struct Display { int w; std::string nome, val; int x = 0; };
    const int ore = static_cast<int>(d.tempo / 3600), minuti = static_cast<int>(d.tempo / 60) % 60, sec = static_cast<int>(d.tempo) % 60;
    char ora[40];
    std::snprintf(ora, sizeof ora, "%02d:%02d:%02d", ore % 24, minuti % 60, sec % 60);
    Display DISPLAY[] = {{34, "PRUA", f("%03.0f", giro(d.rotta))}, {42, "NODI", f("%04.1f", d.nodi)}, {34, "QUOTA M", f("%03.0f", d.quota)}, {76, "MISSIONE", ora}, {18, "TEMPO X", "1"}};
    int xd = 374;
    for (auto& q : DISPLAY) {
        const int lw = largo(c.i7, q.nome);
        q.x = xd;
        xd += lw + 5 + q.w + 11;
        stampa(s, c.i7, q.x, 13, q.nome, rgb(28, 32, 38), 0.95f, 0.4f);
        pezzo(s, static_cast<float>(q.x + lw + 5), 7, static_cast<float>(q.w), 19, 2, -3.0f, 1.8f, {rgb(20, 6, 8), 0.7f, 0});
        luci.push_back({static_cast<float>(q.x + lw + 5) + static_cast<float>(q.w) / 2, 16, 8, rgb(255, 50, 36), 0.35f, 20});
    }
    // l'allarme del WLR-9: una gemma rossa spenta sotto la sua targhetta
    targa(s, c.i7, 840, 9, 48, "WLR-9", 15);
    gemma(s, 902, 16.5f, 5, rgb(255, 40, 30), false, luci);
    gemma(s, 922, 16.5f, 5, rgb(80, 240, 130), true, luci);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 8, static_cast<int>(x) + 3, 2.6f); vite(s, x, 25, static_cast<int>(x) + 9, 2.6f); }

    // --- i due tubi ---
    const Rettangolo A = tubo(s, 8, 40, 464, 312, 11), B = tubo(s, 488, 40, 464, 312, 31);
    stampa_c(s, c.i7, 240, 343, "A   RILEVAMENTI", rgb(206, 210, 206), 0.85f, 0.3f);
    stampa_c(s, c.i7, 720, 343, "B   ANALISI DEL FASCIO", rgb(206, 210, 206), 0.85f, 0.3f);
    for (const float x : {446.0f, 926.0f}) gemma(s, x, 346.0f, 2.2f, rgb(96, 240, 140), true, luci);
    for (int y = 60; y < 340; y += 9) pezzo(s, 475, static_cast<float>(y), 10, 4, 2, -3.0f, 1.3f, NERO_OPACO);   // le feritoie fra i tubi

    // --- il banco: i tasti ---
    pezzo(s, 8, 371, 280, 134, 4, -2.0f, 2.0f, {rgb(60, 66, 74), 0.16f, 0.05f});
    const Tasto TASTI[12] = {{"1", "FILTRO", "BANDA", 1}, {"2", "IMPULSO", "ATTIVO", -1}, {"3", "FILA", "TB-16", 0}, {"4", "ANALIZZA", "", 2},
                             {"6", "FASCIO", "TRACKER", 1}, {"7", "INTEGR.", "4", 0}, {"8", "AUTO", "SCALA", 0}, {"9", "CURSORE", "", 0},
                             {"B", "LIBRERIA", "", 0}, {"S", "SPETTRO", "SALVA", 0}, {"T", "TRACKER", "NUOVO", 0}, {"K", "TRACKER", "TOGLI", 0}};
    for (int k = 0; k < 12; ++k) tasto(s, c, 16 + (k % 4) * 67, 381 + (k / 4) * 41, 60, 34, TASTI[k], luci);

    // --- il plasma dei contatti ---
    pezzo(s, 296, 369, 368, 138, 5, 5.0f, 3.5f, CORNICE, true);
    pezzo(s, 305, 378, 350, 110, 3, -6.0f, 4.0f, {rgb(22, 18, 20), 0.35f, 0});
    for (int y = 381; y < 485; ++y)
        for (int x = 308; x < 652; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = static_cast<float>(x - 480) / 172.0f; q.ny = 0.2f + static_cast<float>(y - 433) / 90.0f;
        }
    for (int k = 0; k < 4; ++k) vite(s, k % 2 ? 658.5f : 301.5f, k / 2 ? 500.5f : 375.5f, 60 + k, 2.4f);
    stampa_c(s, c.i7, 480, 493, "CONTATTI E CLASSIFICAZIONE", rgb(214, 216, 208), 0.9f, 0.3f);
    const Rettangolo P{308, 381, 344, 104};

    // --- la sfera e le manopole ---
    pezzo(s, 672, 371, 120, 134, 6, 2.5f, 2.5f, LAMIERA_CHIARA);
    disco(s, 732, 432, 43, 2.5f, 2.0f, CORNICE);
    disco(s, 732, 432, 36, -5.0f, 3.0f, NERO_OPACO);
    for (int k = 0; k < 6; ++k) vite(s, 732 + 39.5f * std::cos(static_cast<float>(k) * 1.0472f + 0.5f), 432 + 39.5f * std::sin(static_cast<float>(k) * 1.0472f + 0.5f), 80 + k, 1.8f);
    for (int y = 398; y <= 466; ++y)
        for (int x = 698; x <= 766; ++x) {
            const float u = (static_cast<float>(x) + 0.5f - 732) / 31, v = (static_cast<float>(y) + 0.5f - 432) / 31, q = u * u + v * v;
            if (q > 1) { if (q < 1.25f) s.at(x, y).ombra *= 0.55f; continue; }
            Punto& p = s.at(x, y);
            p.a_mano = true; p.nx = u; p.ny = v; p.nz = std::sqrt(1 - q); p.inclina = 0; p.z = 9 + 16 * p.nz;
            p.col = mix(rgb(94, 20, 26), rgb(132, 30, 34), 0.5f + 0.5f * rumore(u * 5 + 9, v * 5 + 9, 4)); p.lucido = 0.95f; p.grana = 0.03f;
        }
    stampa_c(s, c.i7, 732, 484, "CURSORE", rgb(24, 28, 34), 0.95f, 0.4f);
    manopola(s, c.i7, 828, 396, 14, -38, "GUADAGNO");
    manopola(s, c.i7, 880, 396, 14, 62, "FASCIO");
    manopola(s, c.i7, 931, 396, 14, 14, "CUFFIA");

    // --- il blocco del sonarista e la matita ---
    pezzo(s, 803, 434, 78, 74, 1.5f, 2.4f, 1.0f, CARTA);
    for (int y = 446; y < 508; y += 8) for (int x = 804; x < 880; ++x) s.at(x, y).col = mix(s.at(x, y).col, rgb(120, 160, 190), 0.55f);
    for (int y = 436; y < 507; ++y) s.at(814, y).col = mix(s.at(814, y).col, rgb(200, 80, 70), 0.6f);
    for (int k = 0; k < 9; ++k) disco(s, 809.0f + static_cast<float>(k) * 8.2f, 435, 1.9f, 1.8f, 1.8f, ACCIAIO, true);
    {
        int y = 439;
        const C3 mina = rgb(44, 46, 58);
        for (std::size_t k = 0; k < std::min<std::size_t>(5, d.contatti.size()); ++k, y += 8) {
            const auto& q = d.contatti[k];
            const std::string t = "S" + std::to_string(q.numero) + " " + f("%03.0f", giro(q.ril)) + (std::fabs(q.rateo) < 0.6 ? " =" : q.rateo > 0 ? " DR" : " SN");
            int x = 818;
            for (std::size_t i = 0; i < t.size(); ++i) {   // la mano: ogni lettera un po' fuori riga
                const std::string l(1, t[i]);
                stampa(s, c.i7, x, y - 1 + static_cast<int>(hash(static_cast<int>(i), static_cast<int>(k), 41) * 1.5f), l, mina, 0.9f);
                x += t[i] == ' ' ? 4 : largo(c.i7, l) + 1;
            }
        }
    }
    for (int y = 486; y < 512; ++y)   // l'ombra della matita, a destra e sotto
        for (int x = 812; x < 884; ++x) {
            const float asse = 503.0f - static_cast<float>(x - 814) * 0.215f, sotto = static_cast<float>(y) - asse;
            if (sotto > 1.5f && sotto < 5.5f) s.at(x, y).ombra *= sotto > 4.5f ? 0.8f : 0.55f;
        }
    for (int k = 0; k < 74; ++k) {   // la matita, di traverso
        const float x = 812.0f + static_cast<float>(k) * 0.93f, y = 503.0f - static_cast<float>(k) * 0.20f;
        for (int j = -3; j <= 3; ++j) {
            const int px = static_cast<int>(x), py = static_cast<int>(y) + j;
            const float r = k < 8 ? static_cast<float>(k) * 0.36f : 2.6f;
            if (!Scena::dentro(px, py) || std::fabs(static_cast<float>(j)) > r) continue;
            Punto& p = s.at(px, py);
            p.col = k < 3 ? rgb(30, 30, 34) : k < 9 ? rgb(222, 182, 130) : k > 69 ? rgb(196, 92, 84) : k > 64 ? rgb(180, 178, 160) : j == 0 ? rgb(232, 176, 40) : j < 0 ? rgb(244, 200, 72) : rgb(178, 118, 24);
            p.a_mano = true; p.ny = static_cast<float>(j) * 0.34f; p.nz = 1; p.lucido = 0.3f; p.grana = 0;
        }
    }
    // --- la tazza ---
    {
        const float cx = 917, cy = 452, rx = 25, ry = 11, alto = 40;
        for (int y = 436; y < 512; ++y)   // l'ombra sul banco
            for (int x = 870; x < 960; ++x) {
                const float u = (static_cast<float>(x) - cx - 12) / 38, v = (static_cast<float>(y) - cy - alto + 1) / 15;
                if (const float q = u * u + v * v; q < 1) s.at(x, y).ombra *= 0.35f + 0.65f * q;
            }
        const Materiale CERAMICA{rgb(206, 204, 192), 0.55f, 0.02f};
        for (int y = 452; y < 486; ++y)   // il manico
            for (int x = 936; x < 958; ++x) {
                const float u = (static_cast<float>(x) + 0.5f - 940) / 14, v = (static_cast<float>(y) + 0.5f - 468) / 13, q = std::sqrt(u * u + v * v);
                if (q > 1 || q < 0.62f) continue;
                Punto& p = s.at(x, y);
                const float k = (q - 0.81f) / 0.19f;
                p = {}; p.z = 24; p.col = CERAMICA.col; p.lucido = 0.5f; p.a_mano = true;
                p.nx = u / q * k * 0.8f; p.ny = v / q * k * 0.8f; p.nz = std::sqrt(std::max(0.05f, 1 - k * k * 0.64f));
            }
        for (int y = 438; y < 508; ++y)
            for (int x = static_cast<int>(cx - rx); x <= static_cast<int>(cx + rx); ++x) {
                const float u = (static_cast<float>(x) + 0.5f - cx) / rx;
                if (std::fabs(u) > 1) continue;
                const float orlo = ry * std::sqrt(1 - u * u), fy = static_cast<float>(y) + 0.5f;
                if (fy < cy - orlo || fy > cy + alto + orlo * 0.9f) continue;
                Punto& p = s.at(x, y);
                const float v = (fy - cy) / ry, q = u * u + v * v;
                p = {}; p.a_mano = true; p.grana = 0.02f;
                if (q < 0.70f) {   // il caffe', con la schiuma al bordo
                    p.col = q > 0.60f ? rgb(122, 78, 44) : rgb(52, 28, 16); p.lucido = q > 0.5f || (u + v < -0.62f) ? 0.5f : 0.05f; p.z = 26; p.nx = u * 0.10f; p.ny = -0.42f + v * 0.1f; p.nz = 1;
                } else if (q < 0.86f) {   // la parete interna
                    p.col = CERAMICA.col * (v < 0 ? 0.55f : 0.9f); p.lucido = 0.3f; p.z = 28; p.nx = -u; p.ny = -v; p.nz = 0.6f;
                } else if (q <= 1.0f) {   // l'orlo
                    p.col = rgb(232, 230, 220); p.lucido = 0.8f; p.z = 32; p.nx = u * 0.3f; p.ny = -0.55f; p.nz = 1;
                } else {   // il corpo, con la fascia blu e lo stemma
                    p.col = CERAMICA.col; p.lucido = 0.5f; p.z = 30; p.nx = u; p.ny = 0.10f; p.nz = std::sqrt(std::max(0.02f, 1 - u * u));
                    const float giu = fy - cy - orlo;
                    if (giu > 5 && giu < 8) p.col = rgb(28, 54, 112);
                }
            }
        maschera(c.i7, static_cast<int>(cx) - largo(c.i7, "688") / 2, 474, "688", [&](int px, int py, float v) { s.at(px, py).col = mix(s.at(px, py).col, rgb(28, 54, 112), v); });
        maschera(c.i5, static_cast<int>(cx) - largo(c.i5, "SONAR") / 2, 484, "SONAR", [&](int px, int py, float v) { s.at(px, py).col = mix(s.at(px, py).col, rgb(28, 54, 112), v); });
    }

    // --- la striscia dei messaggi ---
    pezzo(s, 8, 512, 944, 24, 3, 3.0f, 2.4f, CORNICE, true);
    pezzo(s, 12, 515, 936, 18, 2, -4.0f, 1.5f, {rgb(5, 13, 10), 0.3f, 0});
    for (int y = 517; y < 531; ++y)
        for (int x = 14; x < 946; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = static_cast<float>(x - 480) / 700.0f; q.ny = 0.25f - static_cast<float>(y - 517) * 0.02f;
        }
    usura(s, 0, 0, W, 354, 0.55f, 21);
    usura(s, 0, 368, W, H, 1.0f, 22);
    nastro(s, c.i7, 682, 374, "NIENTE CAFFE' QUI", rgb(150, 26, 30));

    // --- gli schermi ---
    Schermo sa(A.w, A.h, c), sb(B.w, B.h, c), sp(P.w, P.h, c);
    schermo_rilevamenti(sa, d);
    schermo_lofar(sb, d);
    schermo_plasma(sp, d, nomi);
    // la loro luce sulla consolle: ogni schermo diviso in riquadri, il colore medio di ognuno
    const auto illumina = [&](const Schermo& q, Rettangolo r, int nx, int ny, float forza, float raggio) {
        for (int j = 0; j < ny; ++j)
            for (int i = 0; i < nx; ++i) {
                C3 m{};
                int n = 0;
                for (int y = q.h * j / ny; y < q.h * (j + 1) / ny; ++y)
                    for (int x = q.w * i / nx; x < q.w * (i + 1) / nx; ++x, ++n)
                        if (const int v = q.t.at(x, y); v != VUOTO) {
                            const auto k = pal.rgb(v);
                            m = m + rgb(k[0], k[1], k[2]);
                        }
                luci.push_back({static_cast<float>(r.x) + (static_cast<float>(i) + 0.5f) * static_cast<float>(r.w) / static_cast<float>(nx),
                                static_cast<float>(r.y) + (static_cast<float>(j) + 0.5f) * static_cast<float>(r.h) / static_cast<float>(ny), 34.0f, m * (1.0f / static_cast<float>(n)) + C3{0.004f, 0.012f, 0.014f},
                                forza, raggio});
            }
    };
    illumina(sa, A, 14, 9, 2.5f, 30);
    illumina(sb, B, 14, 9, 2.5f, 30);
    illumina(sp, P, 10, 3, 2.6f, 20);

    // --- la luce, i colori, il montaggio ---
    std::vector<C3> img(static_cast<std::size_t>(W) * H);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            C3 v = luce_sala(s, x, y, luci);
            const auto tono = [](float k) { return k / (1.0f + k * 0.42f); };
            img[static_cast<std::size_t>(y) * W + static_cast<std::size_t>(x)] = {tono(v.r), tono(v.g), tono(v.b)};
        }
    Tela t(W, H);
    quantizza(img, t, pal);
    const auto monta = [&](const Schermo& q, Rettangolo r) {
        for (int y = 0; y < q.h; ++y)
            for (int x = 0; x < q.w; ++x)
                if (const auto v = q.t.at(x, y); v != VUOTO) t.pixel(r.x + x, r.y + y, v);
    };
    monta(sa, A);
    monta(sb, B);
    monta(sp, P);
    for (const auto& q : DISPLAY) cifre(t, c.c6, q.x + largo(c.i7, q.nome) + 5 + (q.w - largo(c.c6, q.val)) / 2, 11, q.val);
    // il messaggio dell'equipaggio sul display verde
    std::string msg = "CENTRALE, SONAR: ";
    for (const auto& q : d.contatti)
        if (std::fabs(scarto(q.ril, d.fascio)) < 6) msg += "SIERRA " + std::to_string(q.numero) + " AL " + f("%03.0f", giro(q.ril)) + (q.rateo > 0.6 ? ", DERIVA A DRITTA." : q.rateo < -0.6 ? ", DERIVA A SINISTRA." : ", RILEVAMENTO COSTANTE.");
    c.f79.scrivi_toni(t, 20, 519, msg, {verde(0.4), verde(0.86), verde(1.0)}, 1, c.f79.spazio_predefinito());
    const std::string aiuto = "TAB VALORE   T K TRACKER   B LIBRERIA";
    c.f57.scrivi_toni(t, 940 - largo(c.f57, aiuto), 520, aiuto, {verde(0.2), verde(0.5), verde(0.55)}, 1, c.f57.spazio_predefinito());
    t.salva_bmp(argv[2], pal);
    std::array<bool, 256> usati{};
    for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) usati[t.at(x, y)] = true;
    std::printf("%dx%d, colori usati %d\n", W, H, static_cast<int>(std::count(usati.begin(), usati.end(), true)));
    return 0;
}
