// Tappa C dell'importatore: la musica dei titoli del 1989 dal sequencer di CALLS.EXE, nelle tre versioni che il gioco
// suonava. Porta tools/re/adlib_musica.py (con il render di tools/ymfm/examples/vgmrender), covox_musica.py e
// tandy_musica.py (emulazione dello SN76496 e filtro di scipy.signal.resample_poly: confronto a tolleranza, D4).

#include "importatore/produttori_musica.hpp"

#include "ymfm_opl.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <stdexcept>

namespace m688::importatore {

namespace {

constexpr double PIT = 1193182;
constexpr int HZ = 44100;

// L'immagine di CALLS.EXE con il segmento dati a DS = 00D3h (offset 0D30h)
class Immagine {
public:
    explicit Immagine(Byte m) : m_(std::move(m)) {}
    int b(long o) const {
        const long a = 0xd30 + o;
        if (a < 0 || static_cast<std::size_t>(a) >= m_.size()) throw std::runtime_error("CALLS.EXE: lettura oltre l'immagine");
        return m_[static_cast<std::size_t>(a)];
    }
    int w(long o) const { return b(o) | (b(o + 1) << 8); }
    int sb(long o) const { const int v = b(o); return v > 127 ? v - 256 : v; }

private:
    Byte m_;
};

Byte wav(const std::vector<std::uint8_t>& pcm, int canali, int byte_campione, int hz) {
    const std::uint32_t n = static_cast<std::uint32_t>(pcm.size());
    Byte o;
    auto u32 = [&](std::uint32_t v) { for (int i = 0; i < 4; ++i) o.push_back(static_cast<std::uint8_t>(v >> (8 * i))); };
    auto u16 = [&](std::uint32_t v) { for (int i = 0; i < 2; ++i) o.push_back(static_cast<std::uint8_t>(v >> (8 * i))); };
    auto tag = [&](const char* s) { o.insert(o.end(), s, s + 4); };
    tag("RIFF"); u32(36 + n); tag("WAVE"); tag("fmt "); u32(16); u16(1); u16(static_cast<std::uint32_t>(canali));
    u32(static_cast<std::uint32_t>(hz)); u32(static_cast<std::uint32_t>(hz * canali * byte_campione));
    u16(static_cast<std::uint32_t>(canali * byte_campione)); u16(static_cast<std::uint32_t>(byte_campione * 8));
    tag("data"); u32(n);
    o.insert(o.end(), pcm.begin(), pcm.end());
    return o;
}

Byte wav16(const std::vector<std::int16_t>& s) {
    std::vector<std::uint8_t> b;
    b.reserve(2 * s.size());
    for (auto v : s) { b.push_back(static_cast<std::uint8_t>(v & 0xff)); b.push_back(static_cast<std::uint8_t>((v >> 8) & 0xff)); }
    return wav(b, 1, 2, HZ);
}

// --- AdLib (adlib_musica.py) ---

struct VoceAdlib {
    int inizio = 0, voce_lista = 0, trasp = 0, pc = 0, cont = 1, vib = 0, freq = 0, base = 0, blocco = 0, tab = 0, tabpos = 0;
    int rilascio = 0, dur = 0, slide = 0, slide_on = 0, keyon = 0, modo = 0;
};

class SequencerAdlib {
public:
    explicit SequencerAdlib(const Immagine& im) : im_(im) {
        bd = im.b(0xa27);
        tempo = im.b(0xadc);
        for (int c = 0; c < 9; ++c) {
            VoceAdlib v;
            const int lista = im.w(0xade + 2 * c);
            v.inizio = v.voce_lista = lista;
            v.trasp = im.b(lista);
            v.pc = im.w(lista + 1);
            voci.push_back(v);
        }
        azzera();
    }

    void passo() {
        if (fine) return;
        for (int ch = 0; ch < 9; ++ch) {
            VoceAdlib& v = voci[static_cast<std::size_t>(ch)];
            v.cont = (v.cont - 1) & 0xffff;
            if (v.cont == 0) {
                v.slide_on = 0;
                int pc = v.pc, a;
                for (;;) {
                    a = im_.b(pc); ++pc;
                    if (!(a & 0x80)) break;
                    if (a == 0x85) { const int n = im_.b(pc); ++pc; strumento(ch, im_.w(0xa28 + 2 * n)); v.modo = 0; }
                    else if (a == 0x87) { const int n = im_.b(pc); ++pc; strumento(6, im_.w(0xaac + 2 * n)); v.modo = 1; }
                    else if (a == 0x88) { const int n = im_.b(pc); ++pc; const int p = im_.w(0xac7 + 2 * n); v.modo = im_.b(p + 4); operatore(v.modo, p); }
                    else if (a == 0x81) { v.slide = im_.sb(pc); ++pc; v.slide_on = 1; }
                    else if (a == 0x82) { v.tab = im_.w(0x8e3 + 2 * im_.b(pc)); v.vib = im_.b(pc + 1); pc += 2; }
                    else if (a == 0x83) v.vib = 0;
                    else if (a == 0x84) { fine = true; azzera(); azzera(); return; }
                    else if (a == 0x86) { v.rilascio = im_.b(pc); ++pc; }
                    else if (a == 0xff) {
                        int e = v.voce_lista + 3;
                        if (im_.w(e) == 0x8080) {
                            e = v.inizio;
                            if (giri[static_cast<std::size_t>(ch)] < 0) giri[static_cast<std::size_t>(ch)] = tick;
                        }
                        v.trasp = im_.b(e); pc = im_.w(e + 1); v.voce_lista = e;
                    } else v.dur = a & 0x3f;
                }
                v.pc = pc;
                if (a == 0x60) v.keyon = 0;
                else {
                    const int f = im_.w(0x821 + 2 * ((a + v.trasp) & 0xff));
                    v.freq = v.base = f; v.blocco = f & 0x1c00; v.keyon = 0x20;
                }
                scrivi_freq(ch, v);
                v.tabpos = v.tab;
                v.cont = (v.dur * tempo) & 0xffff;
            } else {
                if (v.cont < v.rilascio && v.keyon) v.keyon = 0;
                if (v.slide_on) { v.freq = (((v.freq & 0x3ff) + v.slide) & 0xffff) | v.blocco; v.base = v.freq; }
                if (v.vib) {
                    const int base = v.base & 0x3ff;
                    int q = (base / v.vib) & 0xff;
                    if (q > 127) q -= 256;
                    int t = im_.sb(v.tabpos);
                    if (im_.b(v.tabpos) == 0x80) { v.tabpos = v.tab; t = im_.sb(v.tabpos); }
                    ++v.tabpos;
                    v.freq = ((q * t + base) & 0xffff) | v.blocco;
                }
                scrivi_freq(ch, v);
            }
        }
        out(0xbd, bd);
        ++tick;
    }

    std::vector<std::pair<int, int>> scritture;
    bool fine = false;
    int tick = 0, tempo = 0, bd = 0;
    std::vector<int> giri = std::vector<int>(9, -1);

    bool manca_un_giro() const { return std::find(giri.begin(), giri.end(), -1) != giri.end(); }

private:
    void out(int reg, int val) { scritture.emplace_back(reg & 0xff, val & 0xff); }
    void azzera() {
        for (int i = 0x65; i >= 0; --i) out(im_.b(0x7a9 + i), 0);
        for (int i = 0x11; i >= 0; --i) out(im_.b(0x80f + i), 0x3f);
    }
    void strumento(int ch, int p) {
        const int mod = im_.b(0xa06 + ch), car = im_.b(0xa0f + ch);
        const int r[] = {0x20, 0x40, 0x60, 0x80};
        for (int k = 0; k < 4; ++k) out(mod + r[k], im_.b(p + k));
        for (int k = 0; k < 4; ++k) out(car + r[k], im_.b(p + 4 + k));
        out(0xc0 + ch, im_.b(p + 8));
    }
    void operatore(int op, int p) {
        const int r[] = {0x20, 0x40, 0x60, 0x80};
        for (int k = 0; k < 4; ++k) out(op + r[k], im_.b(p + k));
    }
    void scrivi_freq(int ch, const VoceAdlib& v) {
        if (v.modo == 0) {
            out(0xa0 + ch, v.freq & 0xff); out(0xb0 + ch, (v.freq >> 8) | v.keyon);
        } else if (v.modo == 1) {
            out(0xa6, v.freq & 0xff); out(0xb6, v.freq >> 8);
            bd = v.keyon ? (bd | 0x10) : (bd & 0xef);
        } else {
            const int i = v.modo - 0x11, c = im_.b(0xa1d + i), bit = im_.b(0xa18 + i);
            out(0xa0 + c, v.freq & 0xff); out(0xb0 + c, v.freq >> 8);
            bd = v.keyon ? (bd | bit) : (bd & ~bit & 0xff);
        }
    }

    const Immagine& im_;
    std::vector<VoceAdlib> voci;
};

class InterfacciaOpl : public ymfm::ymfm_interface {};

Byte adlib(const Immagine& im) {
    SequencerAdlib sq(im);
    std::vector<std::vector<std::pair<int, int>>> per_tick{sq.scritture};
    sq.scritture.clear();
    while (!sq.fine && sq.tick < 72 * 60 * 10 && sq.manca_un_giro()) {
        sq.passo();
        per_tick.push_back(sq.scritture);
        sq.scritture.clear();
    }
    // il VGM di adlib_musica.vgm reso come vgmrender: una scrittura per campione d'uscita, chip al suo passo
    constexpr std::uint32_t CLOCK = 3579545;
    InterfacciaOpl intf;
    ymfm::ym3812 chip(intf);
    chip.reset();
    ymfm::ym3812::output_data o{};
    const std::int64_t passo_chip = static_cast<std::int64_t>(0x100000000ull / chip.sample_rate(CLOCK));
    const std::int64_t passo_uscita = static_cast<std::int64_t>(0x100000000ull / HZ);
    std::int64_t pos_chip = 0, pos_uscita = 0;
    std::vector<std::int32_t> uscita;
    std::vector<std::pair<int, int>> coda;
    std::size_t testa = 0;
    const double passo = static_cast<double>(HZ) * 0x4000 / PIT;
    double resto = 0.0;
    for (const auto& ww : per_tick) {
        coda.insert(coda.end(), ww.begin(), ww.end());
        resto += passo;
        const int n = static_cast<int>(resto);
        resto -= n;
        for (int k = 0; k < n; ++k) {
            if (testa < coda.size()) {
                chip.write(0, static_cast<std::uint8_t>(coda[testa].first));
                chip.write(1, static_cast<std::uint8_t>(coda[testa].second));
                ++testa;
            }
            for (; pos_chip <= pos_uscita; pos_chip += passo_chip) chip.generate(&o);
            uscita.push_back(o.data[0]);
            pos_uscita += passo_uscita;
        }
    }
    std::int32_t massimo = 0;
    for (auto v : uscita) massimo = std::max(massimo, std::abs(v));
    if (massimo == 0) massimo = 1;
    std::vector<std::int16_t> s(uscita.size());
    for (std::size_t i = 0; i < uscita.size(); ++i) s[i] = static_cast<std::int16_t>(static_cast<std::int32_t>(uscita[i] * 26000 / massimo));
    return wav16(s);
}

// --- Covox (covox_musica.py) ---

Byte covox(const Immagine& im) {
    constexpr double VSYNC = 70.086;
    const int tempo = im.b(0x6e4), lista = im.w(0x6e6);
    int voce = lista, pc = im.w(lista);
    long long cont = 1;
    int dur = 0, strum = 0, div = 0, ritardo = 0, passo_slide = 0, ptr = 0, ripeti = 0, flag_rip = 0;
    bool slide = false, attivo = false, fine = false;
    long long parita = 0;
    std::uint8_t dac = 0x80;
    std::vector<std::uint8_t> out;
    double t_irq = 0.0, t = 0.0;
    int tick = 0;
    auto riempi = [&](double tt) {
        const long long n = static_cast<long long>(tt * HZ) - static_cast<long long>(out.size());
        if (n > 0) out.insert(out.end(), static_cast<std::size_t>(n), dac);
    };
    while (!fine && tick < 70 * 600) {
        --cont;
        if (cont == 0) {
            slide = false;
            int a;
            for (;;) {
                a = im.b(pc); ++pc;
                if (!(a & 0x80)) break;
                if (a == 0xff) {
                    voce += 2;
                    if (im.w(voce) == 0) voce = lista;
                    pc = im.w(voce);
                } else if (a == 0x81) { strum = im.b(pc); ++pc; }
                else if (a == 0x82) { slide = true; ritardo = im.b(pc); passo_slide = (im.w(pc + 1) & 0xff) | (im.b(0x6b6) << 8); pc += 2; }
                else if (a == 0x84) { fine = true; break; }
                else dur = a & 0x3f;
            }
            if (fine) break;
            if (a == 0x60) attivo = false;
            else {
                div = (a << 8) | im.b(pc); ++pc;
                ptr = im.w(0x6b8 + 8 * strum); ripeti = im.w(0x6ba + 8 * strum); flag_rip = im.b(0x6bc + 8 * strum);
                attivo = true;
            }
            cont = static_cast<long long>(dur) * tempo;
        } else if (cont == 1) {
            attivo = false;
        } else if (slide) {
            if (ritardo == 0) div = (div + passo_slide) & 0xffff;
            else --ritardo;
        }
        const double t_fine = t + 1 / VSYNC;
        if (attivo && div) {
            const double periodo = div / PIT;
            if (t_irq < t) t_irq = t;
            while (t_irq < t_fine && attivo) {
                riempi(t_irq);
                const int b = im.b(ptr);
                if (b == 0x0f) {
                    if (flag_rip) ptr = ripeti;
                    else attivo = false;
                } else {
                    if (parita & 1) { dac = static_cast<std::uint8_t>((b & 0x0f) << 4); ++ptr; }
                    else dac = static_cast<std::uint8_t>(b & 0xf0);
                }
                ++parita;
                t_irq += periodo;
            }
        }
        t = t_fine;
        ++tick;
        riempi(t);
    }
    // tools/pipeline/musica.py: in data/ a 16 bit con segno, (b - 128) << 8
    std::vector<std::int16_t> s(out.size());
    for (std::size_t k = 0; k < out.size(); ++k) s[k] = static_cast<std::int16_t>((out[k] - 128) * 256);
    return wav16(s);
}

// --- Tandy (tandy_musica.py) ---

struct VoceTandy {
    int inizio = 0, voce = 0, trasp = 0, pc = 0, cont = 1, freq = 0, env = 0, envpos = 0, envvel = 0, envcnt = 0, envon = 0;
    int vol = 15, vol0 = 15, slide = 0, slide_on = 0, vib = 0, tab = 0, tabpos = 0, dur = 0;
};

std::pair<std::vector<std::pair<double, int>>, double> sequenza_tandy(const Immagine& im) {
    constexpr double VSYNC = 59.92;
    const int tempo = im.b(0x3c2);
    std::vector<std::pair<double, int>> scr;
    std::vector<VoceTandy> voci(3);
    for (int c = 0; c < 3; ++c) {
        VoceTandy& v = voci[static_cast<std::size_t>(c)];
        const int l = im.w(0x3c6 + 2 * c);
        v.inizio = v.voce = l; v.trasp = im.b(l); v.pc = im.w(l + 1);
    }
    int slot[3][2] = {{0, 15}, {0, 15}, {0, 15}};
    const int plista = im.w(0x3c4);
    int pvoce = plista, ppc = im.w(plista), pdur = 0, pstrum = 0, pdiv = 0, prit = 0, ppasso = 0, ptr = 0, rip = 0, flag = 0;
    long long pcont = 1, parita = im.b(0x390);
    bool pslide = false, attivo = false, fine = false;
    double t = 0.0, t_irq = 0.0;
    int tick = 0;
    while (!fine && tick < 60 * 600) {
        for (int c = 0; c < 3; ++c) {
            VoceTandy& v = voci[static_cast<std::size_t>(c)];
            v.cont = (v.cont - 1) & 0xffff;
            if (v.cont == 0) {
                v.slide_on = 0;
                int pc = v.pc, a;
                for (;;) {
                    a = im.b(pc); ++pc;
                    if (!(a & 0x80)) break;
                    if (a == 0xff) {
                        int e = v.voce + 3;
                        if (im.w(e) == 0) e = v.inizio;
                        v.trasp = im.b(e); pc = im.w(e + 1); v.voce = e;
                    } else if (a == 0x80) {
                        const int p = im.w(0x233 + 2 * im.b(pc)); ++pc;
                        v.env = p; v.envvel = im.b(p - 1); v.vol0 = im.b(p);
                    } else if (a == 0x81) { v.slide = im.b(pc); ++pc; v.slide_on = 1; }
                    else if (a == 0x82) { v.tab = im.w(0x276 + 2 * im.b(pc)); v.vib = im.b(pc + 1); pc += 2; }
                    else if (a == 0x83) v.vib = 0;
                    else if (a == 0x84) { fine = true; break; }
                    else v.dur = a & 0x3f;
                }
                if (fine) break;
                v.pc = pc;
                if (a == 0x60) {
                    v.vol = 15; slot[c][1] = 15; v.envon = 0;
                } else {
                    v.freq = im.w(0x290 + 2 * ((a + v.trasp) & 0xff)); slot[c][0] = v.freq;
                    v.envpos = v.env; v.envcnt = v.envvel; v.envon = 1; v.tabpos = v.tab;
                    slot[c][1] = v.vol0;
                }
                v.cont = (v.dur * tempo) & 0xffff;
            } else {
                if (v.envon) {
                    v.envcnt = (v.envcnt - 1) & 0xff;
                    if (v.envcnt == 0) {
                        v.envcnt = v.envvel;
                        const int b = im.b(v.envpos);
                        if (b != 0xff) { v.envpos = (v.envpos & 0xff00) | ((v.envpos + 1) & 0xff); v.vol = b; slot[c][1] = b; }
                    }
                }
                if (v.slide_on) { v.freq = (v.freq + v.slide) & 0xffff; slot[c][0] = v.freq; }
                if (v.vib) {
                    int q = (v.freq / v.vib) & 0xff;
                    if (q > 127) q -= 256;
                    int d = im.b(v.tabpos);
                    if (d == 0x80) { v.tabpos = v.tab; d = im.b(v.tabpos); }
                    if (d > 127) d -= 256;
                    slot[c][0] = (q * d + v.freq) & 0xffff;
                    ++v.tabpos;
                }
            }
        }
        if (fine) {
            for (int b : {0x9f, 0xbf, 0xdf, 0xff}) scr.emplace_back(t, b);
            break;
        }
        const int lat[2] = {0xa0, 0xc0}, vol[2] = {0xb0, 0xd0};
        for (int k = 0; k < 2; ++k) {
            const int n = slot[k][0];
            scr.emplace_back(t, lat[k] | (n & 0x0f));
            scr.emplace_back(t, (n >> 4) & 0x3f);
            scr.emplace_back(t, vol[k] | (slot[k][1] & 0x0f));
        }
        scr.emplace_back(t, slot[2][0] & 0xff);
        scr.emplace_back(t, 0xf0 | (slot[2][1] & 0x0f));
        --pcont;
        if (pcont == 0) {
            pslide = false;
            int a;
            for (;;) {
                a = im.b(ppc); ++ppc;
                if (!(a & 0x80)) break;
                if (a == 0xff) {
                    pvoce += 2;
                    if (im.w(pvoce) == 0) pvoce = plista;
                    ppc = im.w(pvoce);
                } else if (a == 0x81) { pstrum = im.b(ppc); ++ppc; }
                else if (a == 0x82) { pslide = true; prit = im.b(ppc); ppasso = im.b(ppc + 1) | (im.b(0x394) << 8); ppc += 2; }
                else pdur = a & 0x3f;
            }
            if (a == 0x60) attivo = false;
            else {
                pdiv = (a << 8) | im.b(ppc); ++ppc;
                ptr = im.w(0x396 + 8 * pstrum); rip = im.w(0x398 + 8 * pstrum); flag = im.b(0x39a + 8 * pstrum);
                attivo = true;
            }
            pcont = static_cast<long long>(pdur) * tempo;
        } else if (pcont == 1) {
            attivo = false;
        } else if (pslide) {
            if (prit) --prit;
            else pdiv = (pdiv + ppasso) & 0xffff;
        }
        const double t_fine = t + 1 / VSYNC;
        if (attivo && pdiv) {
            if (t_irq < t) t_irq = t;
            while (t_irq < t_fine && attivo) {
                const int b = im.b(ptr);
                if (b == 0x0f) {
                    if (flag) ptr = rip;
                    else attivo = false;
                } else {
                    if (parita & 1) scr.emplace_back(t_irq, 0x90 | (b >> 4));
                    else { scr.emplace_back(t_irq, 0x90 | (b & 0x0f)); ++ptr; }
                }
                ++parita;
                t_irq += pdiv / PIT;
            }
        }
        t = t_fine;
        ++tick;
    }
    return {scr, t};
}

double bessel_i0(double x) {   // serie di potenze (come la precisione di scipy.special.i0 per |x| <= 5)
    double s = 1, termine = 1;
    for (int k = 1; k < 200; ++k) {
        termine *= (x / (2 * k)) * (x / (2 * k));
        s += termine;
        if (termine < 1e-20 * s) break;
    }
    return s;
}

// firwin(81, 0.25, window=('kaiser', 5.0)) di scipy, normalizzato a guadagno 1 in continua
std::vector<double> filtro_resample() {
    constexpr int N = 81;
    constexpr double alfa = 0.5 * (N - 1), beta = 5.0, taglio = 0.25;
    std::vector<double> h(N);
    double somma = 0;
    for (int i = 0; i < N; ++i) {
        const double m = i - alfa, x = taglio * m;
        const double sinc = x == 0 ? 1.0 : std::sin(M_PI * x) / (M_PI * x);
        const double r = (i - alfa) / alfa;
        const double finestra = bessel_i0(beta * std::sqrt(std::max(0.0, 1 - r * r))) / bessel_i0(beta);
        h[static_cast<std::size_t>(i)] = taglio * sinc * finestra;
        somma += h[static_cast<std::size_t>(i)];
    }
    for (auto& x : h) x /= somma;
    return h;
}

Byte tandy(const Immagine& im) {
    constexpr int OS = 4;
    constexpr double CLOCK = 3579545;
    auto [scr, durata] = sequenza_tandy(im);
    const int R = HZ * OS;
    const long long n_tot = static_cast<long long>(durata * R) + 1;
    std::vector<float> out(static_cast<std::size_t>(n_tot), 0.0f);
    int per[4] = {0x400, 0x400, 0x400, 0}, att[4] = {15, 15, 15, 15}, ctrl = 0, latch = 0;
    double fase[3] = {0, 0, 0}, passi_rumore = 0.0;
    float amp[16];
    for (int v = 0; v < 15; ++v) amp[v] = static_cast<float>(std::pow(10.0, -2.0 * v / 20));
    amp[15] = 0.0f;
    std::vector<std::int8_t> lfsr(65535);
    {
        unsigned r = 0x8000;
        for (int i = 0; i < 65535; ++i) {
            lfsr[static_cast<std::size_t>(i)] = static_cast<std::int8_t>(r & 1);
            const unsigned fb = ((r >> 1) ^ (r >> 2)) & 1;
            r = (r >> 1) | (fb << 15);
        }
    }
    const double cyc = CLOCK / 16 / R;
    std::stable_sort(scr.begin(), scr.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    long long i = 0;
    for (std::size_t k = 0; k <= scr.size(); ++k) {
        const double t_ev = k < scr.size() ? scr[k].first : durata;
        const long long j = std::min(n_tot, static_cast<long long>(t_ev * R));
        if (j > i) {
            const long long n = j - i;
            for (long long s = 0; s < n; ++s) {
                float seg = 0.0f;
                for (int c = 0; c < 3; ++c) {
                    if (att[c] == 15) continue;
                    if (c == 0) { seg += amp[att[0]]; continue; }
                    const int N = per[c] ? per[c] : 0x400;
                    if (N <= 1) { seg += amp[att[c]]; continue; }
                    const double f = fase[c] + cyc * static_cast<double>(s);
                    seg += static_cast<float>(amp[att[c]] * ((static_cast<long long>(std::floor(f / N)) & 1) == 0 ? 1.0 : -1.0));
                }
                if (att[3] != 15) {
                    const int r = ctrl & 3;
                    const int N = r < 3 ? (0x10 << r) : (per[2] ? per[2] : 0x400);
                    const double sr = passi_rumore + cyc * static_cast<double>(s) / N;
                    const long long st = static_cast<long long>(std::floor(sr));
                    const int bit = (ctrl & 4) ? lfsr[static_cast<std::size_t>(((st % 65535) + 65535) % 65535)] : (st % 16 == 0 ? 1 : 0);
                    seg += amp[att[3]] * static_cast<float>(bit * 2 - 1);
                }
                out[static_cast<std::size_t>(i + s)] = seg;
            }
            for (int c = 0; c < 3; ++c)   // come Python: la fase non avanza per il tono 0 acceso e per N <= 1
                if (att[c] == 15 || (c != 0 && (per[c] ? per[c] : 0x400) > 1)) fase[c] += cyc * static_cast<double>(n);
            if (att[3] != 15) {
                const int r = ctrl & 3;
                const int N = r < 3 ? (0x10 << r) : (per[2] ? per[2] : 0x400);
                passi_rumore += cyc * static_cast<double>(n) / N;
            }
            i = j;
        }
        if (k == scr.size()) break;
        const int b = scr[k].second;
        if (b & 0x80) {
            latch = (b >> 4) & 7;
            const int ch = latch >> 1;
            if (latch & 1) att[ch] = b & 0x0f;
            else if (ch < 3) per[ch] = (per[ch] & 0x3f0) | (b & 0x0f);
            else { ctrl = b & 7; passi_rumore = 0.0; }
        } else {
            const int ch = latch >> 1;
            if (latch & 1) att[ch] = b & 0x0f;
            else if (ch < 3) per[ch] = (per[ch] & 0x0f) | ((b & 0x3f) << 4);
            else ctrl = b & 7;
        }
    }
    // resample_poly(out, 1, 4): y[j] = sum_k h[k] x[4j + 40 - k]
    const auto h = filtro_resample();
    const long long n_out = (n_tot + OS - 1) / OS;
    std::vector<double> y(static_cast<std::size_t>(n_out));
    double massimo = 0;
    for (long long jj = 0; jj < n_out; ++jj) {
        double s = 0;
        for (int k = 0; k < 81; ++k) {
            const long long idx = 4 * jj + 40 - k;
            if (idx >= 0 && idx < n_tot) s += h[static_cast<std::size_t>(k)] * static_cast<double>(out[static_cast<std::size_t>(idx)]);
        }
        y[static_cast<std::size_t>(jj)] = s;
        massimo = std::max(massimo, std::fabs(s));
    }
    std::vector<std::int16_t> pcm(y.size());
    const double scala = std::max(1e-9, massimo);
    for (std::size_t k = 0; k < y.size(); ++k) {
        const double v = std::clamp(y[k] / scala * 0.89 * 32767, -32768.0, 32767.0);
        pcm[k] = static_cast<std::int16_t>(v);   // astype: verso lo zero
    }
    return wav16(pcm);
}

}  // namespace

std::vector<Produttore> produttori_musica() {
    return {{"musica dei titoli",
             {"motore/musica/titolo_adlib.wav", "motore/musica/titolo_covox.wav", "motore/musica/titolo_tandy.wav"},
             [](const CopiaOriginale& c, const Ricette&) {
                 const Immagine im(immagine_exe(c["CALLS.EXE"]));
                 Prodotti p;
                 p["motore/musica/titolo_adlib.wav"] = adlib(im);
                 p["motore/musica/titolo_covox.wav"] = covox(im);
                 p["motore/musica/titolo_tandy.wav"] = tandy(im);
                 return p;
             }}};
}

}  // namespace m688::importatore
