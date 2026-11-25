# Il prototipo della stazione: P3 (l'analizzatore senza le frange) e il LOFAR ai raggi, su una copia della sonda
import sys
src, dst = sys.argv[1:3]
t = open(src).read()
def sub(a, b):
    global t
    assert t.count(a) == 1, a
    t = t.replace(a, b)
decl = '''namespace m688 {
Spettro spettro_fascio_raggi(const std::vector<Sorgente>& sorgenti, const Ricevitore& r, const Ambiente& amb, double rilevamento_fascio,
                             double f_min, double f_max, double bin, bool coerente, const std::vector<const CampoPerdita*>* campi);
static std::deque<Spettro> g_analisi_misure;
static Spettro g_analisi;
static bool g_analisi_c_e = false;
static bool g_demon_sub = false;
static Casuale g_grana_analisi(0x5A11Aull);
}
'''
i = t.index("namespace m688 {")
t = t[:i] + decl + t[i:]
sub('''    Spettro sp = std::move(spettri.front());''', '''    static const bool vecchia = std::getenv("PROTO_STAZ_VECCHIA") != nullptr;
    if (!vecchia) spettri.front() = spettro_fascio_raggi(scena.sorgenti, scena.ricevitore, scena.ambiente, fascio_, f_min(), F_MAX, BIN_HZ, true, &scena.campi);
    if (!vecchia) {   // P3: lo spettro dell'analizzatore senza le frange, con la stessa grana e la stessa integrazione
        Spettro a = spettro_fascio_raggi(scena.sorgenti, scena.ricevitore, scena.ambiente, fascio_, f_min(), F_MAX, BIN_HZ, false, &scena.campi);
        for (auto& v : a.snr_db) {
            const double u1 = std::max(g_grana_analisi.uniforme(), 1e-12), u2 = g_grana_analisi.uniforme();
            v = static_cast<float>(std::max(0.0, v + GRANA_LOFAR_DB * std::sqrt(-2.0 * std::log(u1)) * std::cos(2.0 * PI * u2)));
        }
        if (!g_analisi_misure.empty() && (g_analisi_misure.front().f0_hz != a.f0_hz || std::fabs(normalizza_180(fascio_ - fascio_misure_)) > 10.0))
            g_analisi_misure.clear();
        g_analisi_misure.push_front(std::move(a));
        while (g_analisi_misure.size() > 8) g_analisi_misure.pop_back();
        g_analisi = media(g_analisi_misure, integrazione_, &Spettro::snr_db);
        g_analisi_c_e = true;
    }
    Spettro sp = std::move(spettri.front());''')
sub('''    std::vector<RigaOsservata> r = righe_osservate(lofar_[0].front());''', '''    std::vector<RigaOsservata> r = righe_osservate(g_analisi_c_e ? g_analisi : lofar_[0].front());''')
# la sonda svuota anche le misure dell'analizzatore quando sposta il fascio
sub('''                lofar_misure_.clear();
                integrazione_ = 8;''', '''                lofar_misure_.clear();
                g_analisi_misure.clear();
                integrazione_ = 8;''')
# il passo con NONSUB e CERTSUB (prototipo): NONSUB se nessuna delle due voci e' un sottomarino; CERTSUB con il DEMON
sub('''    return sub == 0 ? PassoClassifica::nessuno : sub == mostrate ? PassoClassifica::probsub : PassoClassifica::possub;''',
    '''    static const bool vecchio = std::getenv("PROTO_PASSO_VECCHIO") != nullptr;
    if (vecchio) return sub == 0 ? PassoClassifica::nessuno : sub == mostrate ? PassoClassifica::probsub : PassoClassifica::possub;
    if (mostrate == 0) return PassoClassifica::nessuno;
    if (sub == 0) return PassoClassifica::nonsub;
    if (sub < mostrate) return PassoClassifica::possub;
    const bool unica = rette.size() == 1 || rette[0].spiegate > rette[1].spiegate;
    return g_demon_sub && unica && rette[0].spiegate >= 5 ? PassoClassifica::certsub : PassoClassifica::probsub;''')
sub('''    const std::optional<int> pale = ld ? std::optional<int>(ld->pale) : std::nullopt;''',
    '''    const std::optional<int> pale = ld ? std::optional<int>(ld->pale) : std::nullopt;
    if (ld) { const ClassificazioneUdito u = classifica_a_orecchio({*ld}); g_demon_sub = u.valida && u.sottomarino; } else g_demon_sub = false;''')
open(dst, "w").write(t)
