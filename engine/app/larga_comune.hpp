#pragma once
// Quello che le postazioni a 960x540 hanno in comune (roadmap 40): i caratteri, le rampe di colore, lo schermo su cui si
// scrive col fosforo, i display a sette segmenti, la striscia dei messaggi in basso, il registro. Usate da sonar_largo,
// carta_larga, periscopio_largo e manovra_larga
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "consolle_larga.hpp"
#include "grafica/font.hpp"
#include "grafica/palette.hpp"
#include "grafica/tela.hpp"

namespace m688 {

// Uno schermo a fosforo e' un foglio di righe: ogni voce col suo posto, la forza del fosforo o un colore suo, e se si
// clicca il suo comando. Le compone l'interfaccia (app/interfaccia_*_larga.cpp), che conosce la missione
struct VoceSchermo {
    int x = 0;                       // dal bordo del vetro; con `destra`, dove finisce
    std::string testo;
    double forza = 0.80;
    int colore = -1;                 // un indice della palette, o -1: il fosforo
    bool destra = false, grande = false, scelta = false;   // grande: 7x9; scelta: in negativo
    std::string comando;             // la voce si clicca
};
struct GraficoSchermo {              // pixel dall'angolo della riga
    struct Punto { int x, y, lato; std::uint8_t colore; };
    struct Linea { double x0, y0, x1, y1; std::uint8_t colore; };
    struct Scritta { int x, y; std::string testo; double forza; };
    std::vector<Linea> linee;
    std::vector<Punto> punti;
    std::vector<Scritta> scritte;
};
struct RigaSchermo {
    std::vector<VoceSchermo> voci;
    std::string comando;             // tutta la riga si clicca
    bool scelta = false;             // la barra piena
    int alta = 11;
    std::optional<GraficoSchermo> grafico;
    bool filo = false;               // solo una riga sottile
};

}  // namespace m688

namespace m688::larga {

struct Caratteri {
    Font f57, f79, i5, i7, c5, c6;   // fosforo, incisione, cifre a sette segmenti
    static Caratteri carica(const std::string& dati);   // <dati>/font; lancia std::runtime_error
};

struct Rampa {   // gli indici di una luce, dal buio al pieno
    int primo = 0, quanti = 1;
    std::uint8_t operator()(double u) const { return static_cast<std::uint8_t>(primo + std::clamp(static_cast<int>(std::lround(u * (quanti - 1))), 0, quanti - 1)); }
};

// Una rampa fra colori dati a passi uguali
template <std::size_t N>
void rampa_colori(Palette& p, int primo, int quanti, const int (&c)[N][3]) {
    for (int i = 0; i < quanti; ++i) {
        const double x = static_cast<double>(i) / (quanti - 1) * static_cast<double>(N - 1);
        const auto k = std::min(static_cast<std::size_t>(x), N - 2);
        const double u = x - static_cast<double>(k);
        const auto m = [&](int q) { return static_cast<std::uint8_t>(std::lround(c[k][q] + (c[k + 1][q] - c[k][q]) * u)); };
        p.imposta(primo + i, m(0), m(1), m(2));
    }
}

inline int largo(const Font& f, const std::string& s) { return f.larghezza(s, 1, f.spazio_predefinito()); }
std::string fmt(const char* formato, double v);
std::string entro(const Font& f, std::string s, int w);   // il testo che sta in w, tagliato alla parola e chiuso da «..»

// Un CRT o un plasma: si scrive nelle sue coordinate, il ritaglio lo tiene dentro il vetro
struct Schermo {
    Tela& t;
    const Caratteri& c;
    Rampa luce;
    int ox, oy, w, h;
    Schermo(Tela& tela, const Caratteri& car, Rettangolo r, Rampa fosforo) : t(tela), c(car), luce(fosforo), ox(r.x), oy(r.y), w(r.w), h(r.h), prima_(tela.ritaglio()) { t.imposta_ritaglio(r); }
    ~Schermo() { t.imposta_ritaglio(prima_); }
    Schermo(const Schermo&) = delete;
    Schermo& operator=(const Schermo&) = delete;
    void punto(int x, int y, std::uint8_t k) { t.pixel(ox + x, oy + y, k); }
    void pieno(int x, int y, int ww, int hh, std::uint8_t k) { t.rettangolo_pieno(ox + x, oy + y, ww, hh, k); }
    void orizzontale(int x0, int x1, int y, std::uint8_t k) { t.linea_orizzontale(ox + x0, ox + x1, oy + y, k); }
    void verticale(int x, int y0, int y1, std::uint8_t k) { t.linea_verticale(ox + x, oy + y0, oy + y1, k); }
    void bordo(int x, int y, int ww, int hh, std::uint8_t k) {
        orizzontale(x, x + ww - 1, y, k), orizzontale(x, x + ww - 1, y + hh - 1, k);
        verticale(x, y, y + hh - 1, k), verticale(x + ww - 1, y, y + hh - 1, k);
    }
    void punti_o(int x0, int x1, int y, std::uint8_t k, int passo = 3) { for (int x = x0; x <= x1; x += passo) punto(x, y, k); }
    void punti_v(int x, int y0, int y1, std::uint8_t k, int passo = 3) { for (int y = y0; y <= y1; y += passo) punto(x, y, k); }
    void linea(double x0, double y0, double x1, double y1, std::uint8_t k);
    // il fosforo: alone, tratto, nucleo
    int testo(const Font& f, int x, int y, const std::string& s, double forza) {
        return f.scrivi_toni(t, ox + x, oy + y, s, {luce(forza * 0.26), luce(forza * 0.84), luce(forza)}, 1, f.spazio_predefinito()) - ox;
    }
    int colorato(const Font& f, int x, int y, const std::string& s, std::uint8_t k) {
        return f.scrivi(t, ox + x, oy + y, s, k, 1, f.spazio_predefinito()) - ox;
    }
    void ombra(const Font& f, int x, int y, const std::string& s, std::uint8_t k) {   // sopra i dati: il contorno nero
        for (const auto& [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}}) colorato(f, x + dx, y + dy, s, 0);
        colorato(f, x, y, s, k);
    }
    void triangolo(int x, int y, std::uint8_t k, int alto = 3) { for (int q = 0; q < alto; ++q) orizzontale(x - alto + 1 + q, x + alto - 1 - q, y + q, k); }

private:
    Rettangolo prima_;
};

// Le righe una sotto l'altra da y in giu', finche' ce ne stanno; `area` riceve in coordinate della tela quello che si clicca
void scrivi_righe(Schermo& q, const std::vector<RigaSchermo>& righe, int y, const std::function<void(Rettangolo, std::string)>& area);
// Il foglio: le linguette in alto (cliccate, `prefisso` e il numero), sotto le righe finche' ce ne stanno. `area` riceve in
// coordinate della tela quello che si clicca
void foglio(Schermo& q, const std::vector<std::pair<std::string, bool>>& linguette, const std::vector<RigaSchermo>& righe, const std::string& prefisso,
            const std::function<void(Rettangolo, std::string)>& area);

// Le lampade a cifre dell'Alfa: ogni carattere nel suo palloncino largo `passo`, a destra, col gas acceso attorno
void lampade_a_cifre(Tela& t, const Caratteri& c, Rettangolo r, int passo, const std::string& valore, Rampa arancio);
void sette_segmenti(Tela& t, const Caratteri& c, Rettangolo r, const std::string& valore, Rampa rosso);

// Una lancetta tinta sulla consolle, a `gradi` dall'alto in senso orario, da `da` a `a` pixel dal centro: la punta e' piu' sottile
void lancetta(Tela& t, const ConsolleLarga& k, double cx, double cy, double gradi, double da, double a, ConsolleLarga::Rgb col, double mezza);
// Le scritte di un cappuccio: la lettera del tasto nell'angolo, il nome al centro, sotto lo stato. `tre_righe`: la lettera
// sta sopra il nome, non accanto (lo fanno sempre i cappucci stretti). `inchiostro`: per i cappucci neri e rossi dell'Alfa
void cappuccio(Tela& t, const ConsolleLarga& k, const Caratteri& c, Rettangolo r, const std::string& lettera, const std::string& nome, const std::string& sotto,
               bool acceso, bool giu, bool tre_righe = false, std::optional<ConsolleLarga::Rgb> inchiostro = std::nullopt);

// La striscia in basso: la scelta del bersaglio, l'ultimo messaggio, o il bersaglio delle armi e la missione; a destra i
// tasti che non stanno sui cappucci (`breve` accanto a un messaggio)
struct Messaggi {
    std::string missione, messaggio, barra_titolo, barra_dati, aiuto, breve;
    std::vector<std::pair<std::string, bool>> scelte;         // la scelta del bersaglio: le lettere, e quale e' la scelta
};
void striscia(Tela& t, const Caratteri& c, Rettangolo r, const Messaggi& m, Rampa verde);

// Ctrl+L: il registro dei messaggi in un riquadro sopra la postazione, gli ultimi in fondo, i critici in giallo
void registro(Tela& t, const Caratteri& c, Rettangolo r, const std::vector<std::pair<double, std::string>>& voci, Rampa fosforo);

}  // namespace m688::larga
