#include "grafica/pixellab.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>

#include "grafica/cerimonia.hpp"

#include <toml.hpp>

namespace m688::pixellab {

namespace {

const Grafica* g_attiva = nullptr;
double g_luce = 1.0;

[[noreturn]] void errore(const std::string& dove, const std::string& cosa) {
    throw std::runtime_error("pixellab.toml, " + dove + ": " + cosa);
}

Rgb da_esadecimale(const std::string& s, const std::string& dove) {
    if (s.size() != 6 || s.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos) errore(dove, "colore non valido «" + s + "»");
    const unsigned long v = std::stoul(s, nullptr, 16);
    return {static_cast<std::uint8_t>(v >> 16), static_cast<std::uint8_t>((v >> 8) & 0xff), static_cast<std::uint8_t>(v & 0xff)};
}

std::vector<Rgb> colori(const toml::node_view<const toml::node>& n, const std::string& dove) {
    const auto* a = n.as_array();
    if (!a) errore(dove, "mancano i colori");
    std::vector<Rgb> v;
    for (const auto& c : *a) {
        const auto s = c.value<std::string>();
        if (!s) errore(dove, "colore non testuale");
        v.push_back(da_esadecimale(*s, dove));
    }
    return v;
}

int intero(const toml::table& t, const char* k, const std::string& dove) {
    const auto v = t[k].value<std::int64_t>();
    if (!v) errore(dove, std::string("manca «") + k + "»");
    return static_cast<int>(*v);
}
double reale(const toml::table& t, const char* k, double predefinito) {
    if (const auto v = t[k].value<double>()) return *v;
    if (const auto v = t[k].value<std::int64_t>()) return static_cast<double>(*v);
    return predefinito;
}
Rettangolo rettangolo(const toml::table& t, const std::string& dove) {
    return {intero(t, "x", dove), intero(t, "y", dove), intero(t, "w", dove), intero(t, "h", dove)};
}

Pulto pulto_da(const std::string& s, const std::string& dove) {
    static const std::map<std::string, Pulto> NOMI = {
        {"governo", Pulto::governo}, {"bcp", Pulto::bcp}, {"periscopio_attacco", Pulto::periscopio_attacco},
        {"periscopio_ricerca", Pulto::periscopio_ricerca}, {"tiro_mk81", Pulto::tiro_mk81}, {"wcp", Pulto::wcp},
        {"sonar", Pulto::sonar}, {"esm", Pulto::esm}, {"radio", Pulto::radio}, {"carteggio", Pulto::carteggio},
        {"locale_siluri", Pulto::locale_siluri}, {"boksit", Pulto::boksit}, {"tan", Pulto::tan}, {"ritm", Pulto::ritm},
        {"molnija", Pulto::molnija}, {"akkord", Pulto::akkord}, {"sargan", Pulto::sargan}, {"okean", Pulto::okean},
        {"signal", Pulto::signal}, {"tv1", Pulto::tv1}, {"navigatore", Pulto::navigatore}, {"sozh", Pulto::sozh},
        {"ubz", Pulto::ubz}};
    const auto it = NOMI.find(s);
    if (it == NOMI.end()) errore(dove, "posto sconosciuto «" + s + "»");
    return it->second;
}

ColoreLampada lampada_da(const std::string& s, const std::string& dove) {
    if (s == "rossa") return ColoreLampada::rossa;
    if (s == "ambra") return ColoreLampada::ambra;
    if (s == "verde") return ColoreLampada::verde;
    errore(dove, "colore di spia sconosciuto «" + s + "»");
}

void controlla_indici(const ImmagineIndicizzata& im, std::size_t n, const std::string& dove) {
    for (const std::uint8_t c : im.pix)
        if (c >= n) errore(dove, "l'immagine usa l'indice " + std::to_string(c) + " ma i colori sono " + std::to_string(n));
}

Centrale centrale_da(const toml::table& t, const std::string& cartella, const std::string& dove) {
    Centrale c;
    const auto nome = t["immagine"].value<std::string>();
    if (!nome) errore(dove, "manca «immagine»");
    c.sfondo = ImmagineIndicizzata::carica(cartella + "/" + *nome + ".img");
    if (c.sfondo.w != LARGHEZZA_TELA || c.sfondo.h != 360) errore(dove, "lo sfondo dev'essere 640 x 360");
    c.colori = colori(t["colori"], dove);
    if (c.colori.empty() || static_cast<int>(c.colori.size()) > N_SFONDO) errore(dove, "da 1 a 48 colori");
    controlla_indici(c.sfondo, c.colori.size(), dove);
    if (const auto* a = t["targhetta"].as_array())
        for (const auto& n : *a) {
            const auto* q = n.as_table();
            if (!q) errore(dove, "targhetta non valida");
            Targhetta x;
            x.testo = (*q)["testo"].value_or(std::string{});
            if (x.testo.empty()) errore(dove, "targhetta senza testo");
            x.r = rettangolo(*q, dove + ", targhetta " + x.testo);
            x.piastra = (*q)["piastra"].value_or(false);
            c.targhette.push_back(x);
        }
    if (const auto* a = t["spia"].as_array())
        for (const auto& n : *a) {
            const auto* q = n.as_table();
            if (!q) errore(dove, "spia non valida");
            Spia s;
            s.r = rettangolo(*q, dove + ", spia");
            s.colore = lampada_da((*q)["colore"].value_or(std::string("verde")), dove);
            s.periodo_s = reale(*q, "periodo", 0.0);
            s.fase = reale(*q, "fase", 0.0);
            c.spie.push_back(s);
        }
    if (const auto* a = t["schermo_tondo"].as_array())
        for (const auto& n : *a) {
            const auto* q = n.as_table();
            if (!q) errore(dove, "schermo tondo non valido");
            c.tondi.push_back({intero(*q, "cx", dove), intero(*q, "cy", dove), intero(*q, "r", dove), reale(*q, "giro", 4.0)});
        }
    if (const auto* a = t["schermo"].as_array())
        for (const auto& n : *a) {
            const auto* q = n.as_table();
            if (!q) errore(dove, "schermo non valido");
            c.schermi.push_back(rettangolo(*q, dove + ", schermo"));
        }
    if (const auto* a = t["area"].as_array())
        for (const auto& n : *a) {
            const auto* q = n.as_table();
            if (!q) errore(dove, "area non valida");
            AreaCentrale x;
            x.pulto = pulto_da((*q)["pulto"].value_or(std::string{}), dove);
            x.r = rettangolo(*q, dove + ", area");
            x.comando = (*q)["comando"].value_or(std::string{});
            c.aree.push_back(x);
        }
    if (c.aree.empty()) errore(dove, "nessuna area cliccabile");
    return c;
}

Spallina spallina_da(const toml::node_view<const toml::node>& n, const std::string& dove) {
    const auto* a = n.as_array();
    if (!a) return {};
    if (a->size() < 4) errore(dove, "la spallina vuole ax, ay, bx, by (e la mezza larghezza)");
    double v[5] = {0, 0, 0, 0, 6.0};
    for (std::size_t i = 0; i < std::min<std::size_t>(5, a->size()); ++i) {
        if (const auto x = (*a)[i].value<double>()) v[i] = *x;
        else errore(dove, "spallina non numerica");
    }
    return {v[0], v[1], v[2], v[3], v[4]};
}

bool coppia(const toml::table& t, const char* k, double& x, double& y, const std::string& dove) {
    const auto* a = t[k].as_array();
    if (!a) return false;
    const auto vx = a->size() == 2 ? (*a)[0].value<double>() : std::nullopt;
    const auto vy = a->size() == 2 ? (*a)[1].value<double>() : std::nullopt;
    if (!vx || !vy) errore(dove, std::string("«") + k + "» vuole [x, y]");
    x = *vx;
    y = *vy;
    return true;
}

std::uint32_t mescola(std::uint32_t s) {   // i semi delle carriere sono spesso vicini: si mescolano prima del modulo
    s ^= s >> 16;
    s *= 0x7feb352dU;
    s ^= s >> 15;
    s *= 0x846ca68bU;
    s ^= s >> 16;
    return s;
}

}  // namespace

Grafica carica(const std::string& cartella) {
    const std::string percorso = cartella + "/pixellab.toml";
    toml::table letta;
    try {
        letta = toml::parse_file(percorso);
    } catch (const toml::parse_error& e) {
        throw std::runtime_error("pixellab.toml non valido: " + std::string(e.description()));
    }
    const toml::table& t = letta;
    Grafica g;
    const auto* c688 = t["centrale"]["usa688"].as_table();
    const auto* calfa = t["centrale"]["alfa"].as_table();
    if (!c688 || !calfa) errore("centrale", "servono [centrale.usa688] e [centrale.alfa]");
    g.centrale_688 = centrale_da(*c688, cartella, "centrale del 688");
    g.centrale_alfa = centrale_da(*calfa, cartella, "centrale dell'Alfa");

    g.colori_ritratti = colori(t["ritratti"]["colori"], "ritratti");
    if (g.colori_ritratti.empty() || g.colori_ritratti.size() > slot_ritratti().size())
        errore("ritratti", "da 1 a " + std::to_string(slot_ritratti().size()) + " colori");
    if (const auto* a = t["ritratto"].as_array())
        for (const auto& n : *a) {
            const auto* q = n.as_table();
            if (!q) errore("ritratto", "voce non valida");
            RitrattoPL r;
            r.nome = (*q)["file"].value_or(std::string{});
            const std::string dove = "ritratto " + r.nome;
            if (r.nome.empty()) errore("ritratto", "manca «file»");
            const std::string m = (*q)["marina"].value_or(std::string{});
            if (m != "usn" && m != "vmf") errore(dove, "marina usn o vmf");
            r.marina = m == "usn" ? Marina::usn : Marina::vmf;
            r.volto = (*q)["volto"].value_or(std::string{});
            if (r.volto.empty()) errore(dove, "manca «volto»");
            r.eta = intero(*q, "eta", dove);
            r.foglie = (*q)["foglie"].value_or(false);
            r.im = ImmagineIndicizzata::carica(cartella + "/" + r.nome + ".img");
            if (r.im.w != 176 || r.im.h != 232) errore(dove, "il ritratto dev'essere 176 x 232");
            controlla_indici(r.im, g.colori_ritratti.size(), dove);
            coppia(*q, "barretta", r.a.barretta_x, r.a.barretta_y, dove);
            coppia(*q, "petto_destro", r.a.destro_x, r.a.destro_y, dove);
            r.a.spalla_sx = spallina_da((*q)["spalla_sx"], dove);
            r.a.spalla_dx = spallina_da((*q)["spalla_dx"], dove);
            g.ritratti.push_back(std::move(r));
        }
    for (const Marina m : {Marina::usn, Marina::vmf})
        if (std::none_of(g.ritratti.begin(), g.ritratti.end(), [&](const RitrattoPL& r) { return r.marina == m; }))
            errore("ritratti", m == Marina::usn ? "nessun ritratto USN" : "nessun ritratto VMF");
    return g;
}

std::optional<Grafica> carica_se_c_e(const std::string& cartella, std::string* errore) {
    try {
        return carica(cartella);
    } catch (const std::exception& e) {
        if (errore) *errore = e.what();
        return std::nullopt;
    }
}

const Grafica* attiva() { return g_attiva; }
void attiva(const Grafica* g) { g_attiva = g; }

const std::vector<int>& slot_ritratti() {
    static const std::vector<int> s = [] {
        using namespace cerimonia;
        std::vector<int> v;
        for (int i = PELLE; i < CAPELLI + N_CAPELLI; ++i) v.push_back(i);   // 16-31
        v.push_back(OCCHI);                                                   // 79
        for (int i = SFONDO; i < KAKI + N_KAKI; ++i) v.push_back(i);       // 112-127
        for (int i = LABBRA; i < GUANCE + N_GUANCE; ++i) v.push_back(i);   // 235-247
        return v;
    }();
    return s;
}

namespace {
// emissivi, che di notte non si spengono (come le lampade del tema): i verdi dei fosfori e delle spie, anche il vetro scuro
// degli schermi (non il verde grigio della vernice); le spie rosse e ambra molto sature (non la pelle, che lo e' meno)
bool emissivo(Rgb c) {
    const int r = c[0], g = c[1], b = c[2];
    const int mx = std::max({r, g, b}), mn = std::min({r, g, b});
    const bool verde = g == mx && (g - std::max(r, b)) * 10 >= g * 2;
    const bool rosso_ambra = r == mx && mx >= 110 && (mx - mn) * 10 >= mx * 6;
    return verde || rosso_ambra;
}
std::uint8_t q8(double v) { return static_cast<std::uint8_t>(std::clamp(std::lround(v), 0L, 255L)); }
}  // namespace

Rgb notte(Rgb c) {
    const int r = c[0], g = c[1], b = c[2];
    if (emissivo(c)) return c;
    // il resto prende la luce rossa della sala, morbida: un rosso scuro che tende al bruno, coi chiari che non bruciano
    const double y = (0.30 * r + 0.55 * g + 0.15 * b) / 255.0;
    const double l = std::pow(y, 0.9);
    return {q8(18 + 205 * l), q8(6 + 62 * l * l), q8(10 + 48 * l * l)};
}

Rgb notte_alfa(Rgb c) {   // l'Alfa senza luce rossa: la sala attenuata, i toni bassi e un po' freddi (la principale, 17/11/2026)
    if (emissivo(c)) return c;
    return {q8(c[0] * 0.36), q8(c[1] * 0.40), q8(c[2] * 0.50 + 6)};
}

void luce_vista(double l) { g_luce = l; }
double luce_vista() { return g_luce; }

void applica_centrale(Palette& p, const Grafica& g, BattelloTema b, bool di_notte) {
    const Centrale& c = g.centrale(b);
    for (std::size_t i = 0; i < c.colori.size(); ++i) {
        const Rgb v = !di_notte ? c.colori[i] : b == BattelloTema::alfa ? notte_alfa(c.colori[i]) : notte(c.colori[i]);
        p.imposta(PRIMO_SFONDO + static_cast<int>(i), v[0], v[1], v[2]);
    }
}

void applica_ritratti(Palette& p, const Grafica& g) {
    const auto& s = slot_ritratti();
    for (std::size_t i = 0; i < g.colori_ritratti.size() && i < s.size(); ++i) {
        const Rgb& v = g.colori_ritratti[i];
        p.imposta(s[i], v[0], v[1], v[2]);
    }
}

const RitrattoPL* scegli_ritratto(const Grafica& g, Marina m, std::uint32_t seme, int eta, int grado) {
    std::vector<std::string> volti;   // le serie della marina, in ordine di nome (stabile al variare del file)
    for (const auto& r : g.ritratti)
        if (r.marina == m && std::find(volti.begin(), volti.end(), r.volto) == volti.end()) volti.push_back(r.volto);
    if (volti.empty()) return nullptr;
    std::sort(volti.begin(), volti.end());
    const std::string& v = volti[mescola(seme) % volti.size()];
    // l'eta' piu' vicina (a parita' la piu' giovane), poi la visiera del grado; se manca, l'altra
    const bool foglie = grado >= 5;
    const RitrattoPL* meglio = nullptr;
    int d_meglio = 1 << 30;
    for (const auto& r : g.ritratti) {
        if (r.marina != m || r.volto != v) continue;
        const int d = std::abs(r.eta - eta) * 4 + (r.eta > eta ? 1 : 0) + (r.foglie != foglie ? 1000 : 0);
        if (d < d_meglio) { d_meglio = d; meglio = &r; }
    }
    return meglio;
}

}  // namespace m688::pixellab
