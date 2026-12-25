// Lo sfondo della postazione Stato del 688 a 960x540 (roadmap 40), il quadro del controllo danni: la cornice del vetro
// retroilluminato con lo spaccato, la lente, i quattro quadranti; il pannello dei sistemi e i tasti; i tre compartimenti coi
// tubi di livello, le lampade delle squadre e le porte; lo schermo dei rapporti. Senza scritte (le mette il gioco, nella sua
// lingua) e coi pezzi che cambiano. Due file: la luce bianca di giorno e quella rossa di notte. I colori sono 115, sparsi fra
// quelli dello spaccato (stato_largo_posti.hpp).
// Uso: consolle_stato_688 <cartella di uscita>    (scrive stato_688_giorno.con e stato_688_notte.con)
//      consolle_stato_688 --prova <cartella>      (solo gli sfondi a colori pieni, in PPM, per guardarli in fretta)
#include <cstdio>
#include <fstream>
#include <thread>
#include <tuple>

#include "consolle_scrivi.hpp"
#include "pezzi_consolle.hpp"
#include "rilievo.hpp"
#include "stato_largo_posti.hpp"

using namespace m688;
using namespace m688::rilievo;
namespace po = m688::posti_stato;

namespace {

struct Stato {
    int tasti = 0;                 // la luce di tutti i tasti (0, 1 ciano, 2 ambra)
    bool premuti = false, luci = false;
    int nomi = 0, porte = 0, squadre = 0;   // i colori di tutti i nomi, di tutte le porte, di tutte le squadre
};
struct Luci {
    std::vector<Lampada> comuni;
    Gruppo tasti, spie, nomi, porte, squadre;
};

const C3 VERDE = rgb(74, 236, 122), AMBRA = rgb(255, 172, 48), ROSSA = rgb(255, 58, 40), CIANA = rgb(84, 222, 236), AZZURRA = rgb(70, 150, 255);

std::size_t i_(int k) { return static_cast<std::size_t>(k); }

void banco(Scena& s) {
    for (auto& q : s.p) { q.col = LAMIERA.col; q.lucido = LAMIERA.lucido; q.grana = LAMIERA.grana; }
    pezzo(s, -8, -8, W + 16, 41, 3, 5.0f, 3.0f, LAMIERA_CHIARA);
}
void architrave(Scena& s, const Stato& st, Luci& l) {
    targa(s, *scritte, po::TARGA_SISTEMA.x, po::TARGA_SISTEMA.y, po::TARGA_SISTEMA.w, "", po::TARGA_SISTEMA.h);
    l.spie.resize(po::SPIE);
    const C3 colori[po::SPIE] = {AZZURRA, ROSSA, AMBRA};
    for (int k = 0; k < po::SPIE; ++k) targa_luce(s, {po::spia(k).x + 2, po::spia(k).y + 2, po::spia(k).w - 4, po::spia(k).h - 4}, colori[k], st.luci, l.spie[i_(k)], 0.6f);
    for (const auto& r : po::DISPLAY) {
        pezzo(s, f(r.x), 7, f(r.w), 19, 2, -3.0f, 1.8f, CIFRE);
        l.comuni.push_back({f(r.x) + f(r.w) / 2, 16, 8, rgb(255, 50, 36), 0.35f, 20});
    }
    gemma(s, po::GEMMA_ACCESO_X, po::GEMME_Y, 5, rgb(80, 240, 130), true, l.comuni);
    for (const float x : {5.5f, 954.5f}) { vite(s, x, 8, static_cast<int>(x) + 3, 2.6f); vite(s, x, 25, static_cast<int>(x) + 9, 2.6f); }
}
// il vetro dello spaccato: una cassa d'acciaio con le cerniere e i chiavistelli, la gola, la luce che esce dai bordi
void vetro_grande(Scena& s, Luci& l) {
    const Rettangolo &m = po::MOBILE_SPACCATO, &v = po::VETRO;
    ombra(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 2, 5, 5, 0.5f);
    pezzo(s, f(m.x), f(m.y), f(m.w), f(m.h), 6, 6.0f, 4.0f, CORNICE, true);
    pezzo(s, f(v.x - 3), f(v.y - 3), f(v.w + 6), f(v.h + 6), 3, -6.0f, 3.0f, CORNICE_DENTRO);
    for (int y = v.y; y < v.y + v.h; ++y)
        for (int x = v.x; x < v.x + v.w; ++x) {
            Punto& p = s.at(x, y);
            p.vetro = true; p.nx = (f(x) + 0.5f - f(v.x)) / f(v.w) * 2 - 1; p.ny = (f(y) + 0.5f - f(v.y)) / f(v.h) * 2 - 1;
        }
    viti(s, m, 5, 21, 2.0f);
    for (int k = 1; k < 8; ++k) for (const float y : {f(m.y) + 3.8f, f(m.y + m.h) - 3.8f}) vite(s, f(m.x) + f(m.w * k) / 8.0f, y, 30 + k, 1.7f);
    for (const float y : {f(m.y) + 58, f(m.y + m.h) - 58})   // le cerniere a sinistra, i chiavistelli a destra
        for (const float x : {f(m.x) + 4.5f, f(m.x + m.w) - 4.5f}) {
            pezzo(s, x - 3, y - 11, 6, 22, 2.5f, 3.6f, 2.0f, ACCIAIO, true);
            for (const float q : {-4.0f, 4.0f}) pezzo(s, x - 3, y + q - 0.5f, 6, 1, 0, -1.4f, 0.5f, NERO_OPACO);
        }
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 16; ++i) l.comuni.push_back({f(v.x) + (f(i) + 0.5f) * f(v.w) / 16, f(v.y) + (f(j) + 0.5f) * f(v.h) / 4, 26, C3{0.010f, 0.042f, 0.085f}, 2.2f, 26});
}
void quadranti(Scena& s, Luci& l) {
    piastra(s, po::PIASTRA_QUADRANTI, 50);
    constexpr float R = po::QUADRANTE_R, CY = po::QUADRANTE_Y;
    const C3 verde = rgb(52, 168, 84), giallo = rgb(222, 176, 40), rosso = rgb(212, 44, 34);
    const auto arco = [&](float cx, double da, double a, C3 c) {
        for (double g = da; g <= a; g += 0.8) for (float q = R - 3.6f; q < R - 1.4f; q += 0.5f) punto_col(s, cx + std::sin(rad(static_cast<float>(g))) * q, CY - std::cos(rad(static_cast<float>(g))) * q, c, 0.95f);
    };
    for (int k = 0; k < po::QUADRANTI; ++k) {
        const auto cx = f(po::quadrante_x(k));
        quadrante(s, cx, CY, R, QUADRO, 5.0f);
        if (k == po::Q_QUOTA) {   // verde fino al collaudo, giallo fino al collasso previsto, poi rosso
            arco(cx, po::angolo_quota(0), po::angolo_quota(po::COLLAUDO_M), verde);
            arco(cx, po::angolo_quota(po::COLLAUDO_M), po::angolo_quota(po::COLLASSO_M), giallo);
            arco(cx, po::angolo_quota(po::COLLASSO_M), po::angolo_quota(po::FONDO_QUOTA_M), rosso);
            for (int m = 0; m <= 600; m += 50) {
                const auto g = static_cast<float>(po::angolo_quota(m));
                tacca(s, cx, CY, g, R - (m % 100 ? 5.5f : 7.0f), R - 3.0f, BIANCO_INCISO, m % 100 ? 0.6f : 1.0f);
                if (m % 200 == 0) numero(s, cx, CY, g, R - 6, std::to_string(m / 100), BIANCO_INCISO, 1.0f);
            }
        } else if (k == po::Q_ASSETTO) {   // l'inclinometro: zero in alto, trenta gradi per parte
            for (int a = -30; a <= 30; a += 5) {
                const auto g = static_cast<float>(po::angolo_assetto(a));
                tacca(s, cx, CY, g, R - (a % 15 ? 5.0f : 7.5f), R - 1.5f, std::abs(a) > 20 ? rosso : BIANCO_INCISO, a % 15 ? 0.7f : 1.1f);
                if (std::abs(a) == 15) numero(s, cx, CY, g, R - 7, std::to_string(std::abs(a)), BIANCO_INCISO, 1.0f);
            }
            riga(s, cx - R + 8, CY, cx - 7, CY, BIANCO_INCISO, 0.35f), riga(s, cx + 7, CY, cx + R - 8, CY, BIANCO_INCISO, 0.35f);
        } else {   // aria e batteria: quanto ne resta, il rosso sotto il quarto
            arco(cx, po::angolo_frazione(0), po::angolo_frazione(0.25), rosso);
            arco(cx, po::angolo_frazione(0.25), po::angolo_frazione(0.5), giallo);
            arco(cx, po::angolo_frazione(0.5), po::angolo_frazione(1), verde);
            for (int m = 0; m <= 10; ++m) {
                const auto g = static_cast<float>(po::angolo_frazione(m / 10.0));
                tacca(s, cx, CY, g, R - (m % 5 ? 5.5f : 7.0f), R - 3.0f, BIANCO_INCISO, m % 5 ? 0.6f : 1.0f);
                if (m % 5 == 0) numero(s, cx, CY, g, R - 6, m == 10 ? "100" : std::to_string(m * 10), BIANCO_INCISO, 1.0f);
            }
        }
        velo(s, cx, CY, R);
        l.comuni.push_back({cx, CY, 18, C3{0.046f, 0.042f, 0.032f}, 1.2f, 20});
    }
}
void sistemi(Scena& s, Luci& l) {
    piastra(s, po::PIASTRA_SISTEMI, 56);
    targa(s, *scritte, po::TARGA_SISTEMI.x, po::TARGA_SISTEMI.y, po::TARGA_SISTEMI.w, "", po::TARGA_SISTEMI.h);
    const Rettangolo& r = po::VETRO_SISTEMI;   // un pannello al plasma, piatto
    vetrino(s, r);
    for (int y = r.y; y < r.y + r.h; ++y)
        for (int x = r.x; x < r.x + r.w; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = (f(x) + 0.5f - f(r.x)) / f(r.w) * 2 - 1; q.ny = (f(y) + 0.5f - f(r.y)) / f(r.h) * 1.4f - 0.4f;
        }
    for (int k = 0; k < 6; ++k) l.comuni.push_back({f(r.x) + (f(k) + 0.5f) * f(r.w) / 6, f(r.y) + f(r.h) / 2, 30, C3{0.012f, 0.070f, 0.060f}, 2.0f, 26});
}
void tastiera(Scena& s, const Caratteri& c, const Stato& st, Luci& l) {
    const Rettangolo& v = po::VASCA_TASTI;
    pezzo(s, f(v.x), f(v.y), f(v.w), f(v.h), 4, -2.0f, 2.0f, {rgb(60, 66, 74), 0.16f, 0.05f});
    l.tasti.resize(po::TASTI);
    for (int k = 0; k < po::TASTI; ++k) {
        const Rettangolo r = po::tasto(k);
        tasto(s, c, r.x, r.y, r.w, r.h, {"", "", "", st.tasti}, l.tasti[i_(k)], st.premuti ? 4.5f : 8.0f);
    }
}
// un tubo di livello: i due bocchettoni d'ottone, il vetro, le tacche dei quarti a destra
void tubo_livello(Scena& s, Rettangolo r) {
    ombra(s, f(r.x - 1), f(r.y - 3), f(r.w + 2), f(r.h + 6), 2, 3, 3, 3, 0.4f);
    for (const float y : {f(r.y) - 5, f(r.y + r.h) + 1}) pezzo(s, f(r.x) - 1.5f, y, f(r.w) + 3, 4, 1.5f, 4.0f, 1.6f, OTTONE, true);
    pezzo(s, f(r.x - 1), f(r.y - 1), f(r.w + 2), f(r.h + 2), 1, 1.0f, 1.0f, ACCIAIO);
    pezzo(s, f(r.x), f(r.y), f(r.w), f(r.h), 0, -3.0f, 1.0f, {rgb(12, 15, 19), 0.5f, 0.0f});
    for (int k = 0; k <= 8; ++k) {
        const float y = f(r.y) + f(r.h - 1) * f(k) / 8 + 0.5f;
        riga(s, f(r.x + r.w) + 2.0f, y, f(r.x + r.w) + (k % 4 ? 3.5f : 5.5f), y, INCHIOSTRO, k % 4 ? 0.7f : 1.1f);
    }
}
void compartimenti(Scena& s, const Stato& st, Luci& l) {
    piastra(s, po::PIASTRA_COMPARTIMENTI, 62);
    targa(s, *scritte, po::TARGA_COMPARTIMENTI.x, po::TARGA_COMPARTIMENTI.y, po::TARGA_COMPARTIMENTI.w, "", po::TARGA_COMPARTIMENTI.h);
    l.nomi.resize(po::COMPARTIMENTI), l.porte.resize(po::COMPARTIMENTI), l.squadre.resize(po::COMPARTIMENTI * po::SQUADRE);
    for (int c = 0; c < po::COMPARTIMENTI; ++c) {
        if (c) for (int y = 276; y < 366; ++y) { const int x = po::modulo_x(c) - 4; s.at(x, y).col = s.at(x, y).col * 0.45f; s.at(x + 1, y).col = s.at(x + 1, y).col * 1.35f; }
        targa_luce(s, po::nome_compartimento(c), st.nomi ? ROSSA : CIANA, st.luci, l.nomi[i_(c)], 0.35f);
        targa_luce(s, po::porta(c), st.porte == 0 ? VERDE : st.porte == 1 ? AMBRA : ROSSA, st.luci, l.porte[i_(c)], 0.35f);
        for (int k = 0; k < po::LIVELLI; ++k) tubo_livello(s, po::livello(c, k));
        for (int k = 0; k < po::SQUADRE; ++k)
            spia_tonda(s, f(po::squadra(c, k).x), f(po::squadra(c, k).y), po::SQUADRA_R, st.squadre == 0 ? CIANA : st.squadre == 1 ? AMBRA : VERDE, st.luci, l.squadre[i_(c * po::SQUADRE + k)]);
    }
}
void striscia(Scena& s) {
    pezzo(s, 8, 512, 944, 24, 3, 3.0f, 2.4f, CORNICE, true);
    pezzo(s, 12, 515, 936, 18, 2, -4.0f, 1.5f, {rgb(5, 13, 10), 0.3f, 0});
    for (int y = 517; y < 531; ++y)
        for (int x = 14; x < 946; ++x) {
            Punto& q = s.at(x, y);
            q.vetro = true; q.nx = f(x - 480) / 700.0f; q.ny = 0.25f - f(y - 517) * 0.02f;
        }
}

struct Disegno {
    Scena s;
    Luci l;
};
Disegno costruisci(const Caratteri& c, const Stato& st) {
    Disegno d;
    banco(d.s);
    architrave(d.s, st, d.l);
    vetro_grande(d.s, d.l);
    monitor(d.s, po::MOBILE_LENTE, po::LENTE, d.l.comuni, 44);
    quadranti(d.s, d.l);
    sistemi(d.s, d.l);
    tastiera(d.s, c, st, d.l);
    compartimenti(d.s, st, d.l);
    monitor(d.s, po::MOBILE, po::SCHERMO, d.l.comuni, 70);
    striscia(d.s);
    usura(d.s, 0, 0, W, 34, 0.55f, 31);
    return d;
}

void consolle(const Caratteri& c, bool notte, const std::string& file) {
    std::vector<Ritaglio> v;
    const Sala luce = sala(notte);
    const auto aggiungi = [&](const std::string& nome, const Disegno& d, Rettangolo r, const std::vector<const std::vector<Lampada>*>& sue = {}) {
        v.push_back({nome, r, illumina(d.s, d.l.comuni, r, sue, luce), {}});
    };
    const auto n = [](int k) { return std::to_string(k); };
    aggiungi("sfondo", costruisci(c, {}), {0, 0, W, H});
    for (int q = 0; q < 3; ++q) {   // le luci accese, un colore alla volta
        Stato x;
        x.luci = true;
        x.nomi = std::min(q, 1), x.porte = x.squadre = q;
        const Disegno d = costruisci(c, x);
        if (q == 0) for (int k = 0; k < po::SPIE; ++k) aggiungi("spia" + n(k), d, largo_di(po::spia(k), 1), {&d.l.spie[i_(k)]});
        for (int k = 0; k < po::COMPARTIMENTI; ++k) {
            if (q < 2) aggiungi("nome" + n(k) + "_" + n(q), d, largo_di(po::nome_compartimento(k), 2), {&d.l.nomi[i_(k)]});
            aggiungi("porta" + n(k) + "_" + n(q), d, largo_di(po::porta(k), 2), {&d.l.porte[i_(k)]});
            for (int j = 0; j < po::SQUADRE; ++j) aggiungi("squadra" + n(k) + n(j) + "_" + n(q), d, {po::squadra(k, j).x - 8, po::squadra(k, j).y - 8, 16, 16}, {&d.l.squadre[i_(k * po::SQUADRE + j)]});
        }
    }
    for (const auto& [nome, quale, premuti] : {std::tuple{"acceso", 1, false}, {"ambra", 2, false}, {"premuto", 0, true}}) {
        Stato x;
        x.tasti = quale;
        x.premuti = premuti;
        const Disegno d = costruisci(c, x);
        for (int k = 0; k < po::TASTI; ++k) aggiungi("tasto" + n(k) + "_" + nome, d, largo_di(po::tasto(k), po::MARGINE_TASTO - 1), {&d.l.tasti[i_(k)]});
    }
    scrivi(file, v, 256 - po::N_CONSOLLE);
    std::printf("%s: %d ritagli\n", file.c_str(), static_cast<int>(v.size()));
}

void prova(const Caratteri& c, const std::string& cartella) {   // gli sfondi a colori pieni, senza passare dalla palette
    std::vector<std::thread> t;
    for (const bool notte : {false, true})
        for (const bool acceso : {false, true})
            t.emplace_back([&c, &cartella, notte, acceso] {
                Stato st;
                if (acceso) st.luci = true, st.tasti = 1, st.squadre = 1, st.porte = 2;
                const Disegno d = costruisci(c, st);
                const auto px = illumina(d.s, d.l.comuni, {0, 0, W, H}, tutte({&d.l.tasti, &d.l.spie, &d.l.nomi, &d.l.porte, &d.l.squadre}), sala(notte));
                std::ofstream o(cartella + "/" + (notte ? "notte" : "giorno") + (acceso ? "_acceso" : "") + ".ppm", std::ios::binary);
                o << "P6\n" << W << " " << H << "\n255\n";
                for (const C3& p : px)
                    for (const float y : {p.r, p.g, p.b}) o.put(static_cast<char>(static_cast<unsigned char>(std::lround(std::pow(std::clamp(y, 0.0f, 1.0f), 1 / 2.2f) * 255.0f))));
            });
    for (auto& x : t) x.join();
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string FO = std::string(M688_DATI) + "/font/", D = argv[1];
    const Caratteri c{Font::carica(FO + "fosforo688_5x7.fnt"), Font::carica(FO + "fosforo688_7x9.fnt"), Font::carica(FO + "incisione960_5.fnt"),
                      Font::carica(FO + "incisione688_7.fnt"), Font::carica(FO + "cifre_5x9.fnt"), Font::carica(FO + "cifre_6x11.fnt")};
    scritte = &c.i7;
    piccole = &c.i5;
    if (D == "--prova") { prova(c, argc > 2 ? argv[2] : "."); return 0; }
    std::thread a([&] { consolle(c, false, D + "/stato_688_giorno.con"); });
    consolle(c, true, D + "/stato_688_notte.con");
    a.join();
    return 0;
}
