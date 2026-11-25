#include "scena_lua.hpp"

#include "importatore/impronte.hpp"
#include "numeri_python.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <regex>
#include <sstream>
#include <stdexcept>

namespace m688::importatore::scena {

namespace {

constexpr double FT = 0.3048;
constexpr double ATTESA_S = 0.05;

std::string hex4(long long v) {
    char b[16];
    std::snprintf(b, sizeof b, "%04llx", v);
    return b;
}
std::string hex2(long long v) {
    char b[16];
    std::snprintf(b, sizeof b, "%02llx", v);
    return b;
}

// --- tabelle di missioni_lua.py ---

const std::map<long long, std::string>& classi() {
    static const std::map<long long, std::string> c{
        {0x00, "spruance"}, {0x01, "mercantile"}, {0x02, "cargo"}, {0x05, "kara"}, {0x06, "kirov"}, {0x07, "krivak2"},
        {0x08, "koni"}, {0x09, "slava"}, {0x0a, "nimitz"}, {0x0b, "iowa"}, {0x0c, "kidd"}, {0x0d, "perry"}, {0x0e, "sacramento"},
        {0x0f, "bqm74"}, {0x10, "petroliera"}, {0x11, "ka25"}, {0x12, "sh60b"}, {0x13, "mss"}, {0x14, "los_angeles"},
        {0x15, "alfa"}, {0x16, "mk48"}, {0x17, "victor3"}, {0x18, "p3c"}, {0x19, "biologico"}, {0x1a, "los_angeles"},
        {0x1b, "sturgeon"}, {0x1c, "oscar"}, {0x1d, "akula"}, {0x1e, "charlie2"}, {0x1f, "typhoon"}, {0x20, "kilo"},
        {0x21, "foxtrot"}, {0x22, "trafalgar"}, {0x23, "tomahawk"}, {0x24, "sea_lance"}, {0x25, "type53"}, {0x26, "type40"},
        {0x27, "spearfish"}, {0x28, "p700"}, {0x2b, "boa_marcatrice"}};
    return c;
}
std::optional<std::string> classe(std::optional<long long> t) {
    if (!t) return std::nullopt;
    const auto it = classi().find(*t);
    return it == classi().end() ? std::nullopt : std::optional<std::string>(it->second);
}

const char* titolo_it(int missione) {
    switch (missione) {
        case 0: case 10: return "Colpisci e fuggi";
        case 1: return "TORPEX '89";
        case 2: return "Scrollatevelo di dosso";
        case 3: return "Operazioni subacquee";
        case 4: return "Mumar Cadaver";
        case 5: return "Fuga";
        case 6: return "Gulasch";
        case 7: return "Passerella";
        case 8: return "Festa a sorpresa";
        case 9: return "Ritorno a casa";
    }
    throw std::runtime_error("missione sconosciuta");
}
const char* titolo_en(int k) {   // tok_schede.MISSIONI
    static const char* t[] = {"HIT AND RUN", "TORPEX '89", "SHAKE 'EM", "SUB OPS", "MUMAR CADAVER",
                              "ESCAPE", "GOULASH", "CAT WALK", "SURPRISE PARTY", "HOMECOMING"};
    return t[k];
}
const char* ARMI[] = {"mk48", "type53", "sea_lance", "tomahawk", "harpoon", "esca"};
const char* TEATRI[] = {"otranto", "baltico", "barents", "gibilterra", "kunashir", "celtica", "faroe"};

const std::map<std::string, std::string>& api() {
    static const std::map<std::string, std::string> a{
        {"POS", "posizione"}, {"DEPTH_NOW", "quota_ora"}, {"TYPE", "modello_tipo"}, {"FLAGS", "modello_flag"}, {"HEAD_NOW", "rotta_ora"},
        {"SPEED_NOW", "velocita_ora"}, {"P_DIVE", "modello_rateo_quota"}, {"P_TURN", "modello_virata"}, {"P_ACCEL", "modello_accelerazione"},
        {"P_VMAX", "modello_avanti_tutta"}, {"P_3A", "modello_rumore"}, {"P_3B", "modello_sonar"}, {"P_3C", "modello_3c"}, {"P_SKILL", "modello_difesa"},
        {"NEW_UNIT", "nuova_unita"}, {"CLEAR", "modello_azzera"}, {"GOTO_XY", "vai_a"}, {"P_4C", "modello_4c"}, {"AT", "dopo"}, {"STORE", "salva_modello"},
        {"SELECT_CUR", "seleziona_corrente"}, {"SET_24", "imposta_24"}, {"SET_2A", "imposta_2a"}, {"TURN_TO", "accosta_a"}, {"SPEED_STEP", "velocita_a_passi"},
        {"LOAD", "carica_modello"}, {"PURSUE", "insegui"}, {"PURSUE2", "insegui2"}, {"BEHAVIOR", "comportamento"}, {"TURN_RATE", "rateo_virata"},
        {"TELEGRAPH", "telegrafo"}, {"DEPTH_TO", "quota"}, {"MSG_IF_PLAYER", "messaggio_al_giocatore"}, {"HEAD_TO", "rotta"}, {"STOP_NAV", "ferma_navigazione"},
        {"UNIT_TYPE", "modello_classe"}, {"P_3C2", "modello_3c"}, {"PING", "impulso_sonar"}, {"CANCEL", "annulla_timer"}, {"CANCEL_ALL", "annulla_tutti_i_timer"},
        {"LAUNCH", "lancia"}, {"BREAK", "interrompi"}, {"F54_2", "periscopio"}, {"F54_1", "schiera_trainata"}, {"NO_BEHAVIOR", "nessun_comportamento"},
        {"LINK", "collega"}, {"SAVE_TARGET", "memorizza_bersaglio"}, {"DEPTH_MAX", "modello_quota_max"}, {"TARGET_ID", "bersaglio"},
        {"SELECT_LAST", "togli_unita"}, {"HEALTH", "modello_integrita"}, {"NAVFLAG", "navigazione"}, {"LAYERS", "termoclini"},
        {"ENGAGE", "ingaggia"}, {"IF_TRACK_LONG", "traccia_lunga"}, {"IF_TRACK_GOOD", "traccia_solida"}, {"IF_TGT_F20", "bersaglio_arma"},
        {"IF_TGT_ENEMY", "bersaglio_nemico"}, {"IF_TGT_F02", "bersaglio_nave"}, {"IF_TGT_NEUTRAL", "bersaglio_neutrale"},
        {"IF_TRACK_MED", "traccia_media"}, {"IF_RND", "caso"}, {"IF_ID", "unita_id"}, {"UFLAGS", "flag_scena"}, {"IF_UFLAGS", "flag_scena_uguale"},
        {"IF_EXISTS", "unita_esiste"}, {"UFLAGS_INC", "flag_scena_piu"}, {"IF_ID2", "unita_id"}, {"IF_TGT_ID", "bersaglio_id"},
        {"VAR_SET", "variabile"}, {"VAR_INC", "variabile_piu"}, {"IF_VAR_GT", "variabile_maggiore"}, {"IF_VAR_LT", "variabile_minore"},
        {"IF_VAR_EQ", "variabile_uguale"}, {"VAR_DEC", "variabile_meno"}, {"IF_HIT", "unita_colpita"}, {"IF_TGT_NEAR", "bersaglio_vicino"},
        {"ATTACK", "attacca"}, {"MSG", "messaggio"}, {"IF_TGT_LOCKED", "bersaglio_mi_punta"}, {"CONTACTS_MARK", "marca_contatti"},
        {"SELECT_TGT", "seleziona_bersaglio"}, {"MISSILE", "lancio_missile"}, {"RETARGET", "devia_riferimenti"}, {"F54_4", "antenna"},
        {"IF_IN_RECT", "in_rettangolo"}, {"IF_TGT_F03", "bersaglio_aereo"}, {"UFLAGS_DEC", "flag_scena_meno"}, {"RANDOM", "nuovo_caso"},
        {"TURN_TO_TGT", "accosta_verso_bersaglio"}, {"NAV_ON", "riprendi_navigazione"}, {"TURN_REL", "virata_relativa"},
        {"GOTO_TGT", "vai_al_bersaglio"}, {"IF_VARCMP", "confronta_variabili"}, {"MATCH_DEPTH", "uguaglia_quota"}, {"MATCH_SPEED", "uguaglia_velocita"},
        {"IF_PLAYER1", "giocatore_secondo"}, {"IF_STANDARD", "livello_standard"}, {"ATTACK_RND", "attacco_casuale"},
        {"SELECT_LINKED", "seleziona_collegata"}, {"IF_X_GT", "x_maggiore"}, {"IF_UFLAG_BIT", "flag_scena_bit"}, {"UFLAG_SET", "flag_scena_accendi"},
        {"UFLAG_CLR", "flag_scena_spegni"}, {"CLR_2C", "azzera_rateo_quota"}, {"TURN_AWAY", "accosta_opposto"}, {"JUMP_TO_TGT", "teletrasporta_al_bersaglio"},
        {"TRANSIENT", "rumore_transitorio"}, {"SELECT_ID", "seleziona"}, {"IF_TAMPERED", "manomesso"}};
    return a;
}
std::string nome_api(const std::string& n) {
    const auto it = api().find(n);
    if (it != api().end()) return it->second;
    std::string s = n;
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

// Gestori del giocatore con parametri: (indice dell'istruzione dall'etichetta, numero di parametri)
const std::map<std::string, std::pair<int, int>>& parametri_giocatore() {
    static const std::map<std::string, std::pair<int, int>> p{
        {"punto_di_rotta", {0, 2}}, {"telegrafo", {0, 1}}, {"quota", {0, 2}}, {"timone", {0, 1}}, {"periscopio", {0, 1}},
        {"antenna", {0, 1}}, {"designa_bersaglio", {0, 1}}, {"posizione", {0, 2}}, {"guida_e2", {1, 2}}};
    return p;
}

bool inizia(const std::string& s, const char* p) { return s.rfind(p, 0) == 0; }

std::string stringa(const std::string& s) {
    std::string o = "\"";
    for (char c : s) {
        if (c == '\\') o += "\\\\";
        else if (c == '"') o += "\\\"";
        else if (c == '\n') o += "\\n";
        else o += c;
    }
    return o + "\"";
}

// x % y fra float in Python
double pymod(double x, double y) {
    double m = std::fmod(x, y);
    if (m != 0) {
        if ((y < 0) != (m < 0)) m += y;
    } else {
        m = std::copysign(0.0, y);
    }
    return m;
}
double bussola(double r) { return pymod(90 - r * 360 / 9000, 360); }

using py::numero;

// --- Posa ---

class Posa {
public:
    Posa(const IngressiScena& in, const std::string& teatro, const std::string& mappa) : t_(in.teatri.at(teatro)) {
        const PosaMappa& a = in.mappe.at(mappa);
        bbox_ = a.bbox;
        aff_ = a.affidabilita;
        metodo_ = (aff_ == "alta" || aff_ == "media") ? "georef" : "scala_di_gioco";
        clat_ = (bbox_[0] + bbox_[1]) / 2;
        clon_ = (bbox_[2] + bbox_[3]) / 2;
        if (in.proiezione) proietta_ = in.proiezione(t_);
        if (metodo_ == "georef") {
            if (!proietta_) throw std::runtime_error("proiezione del teatro non disponibile");
            std::tie(cx_, cy_) = proietta_(clon_, clat_);
            mx_ = a.larghezza_nm * 1852 / 10240;
            my_ = a.altezza_nm * 1852 / 6400;
        } else if (a.ricollocata) {
            metodo_ = "ricollocata";
            aff_ = "media";
            jaccard_ = a.jaccard;
            mx_ = my_ = a.metri_per_unita;
            cx_ = a.centro_m.at(0); cy_ = a.centro_m.at(1);
            clat_ = a.centro_lat_lon.at(0); clon_ = a.centro_lat_lon.at(1);
        } else {
            mx_ = my_ = 1852.0 / 50;
            clat_ = t_.centro_lat; clon_ = t_.centro_lon;
            cx_ = cy_ = 0.0;
        }
    }

    std::pair<double, double> m(double x, double y) const {
        if (metodo_ == "georef") {
            const double la0 = bbox_[0], la1 = bbox_[1], lo0 = bbox_[2], lo1 = bbox_[3];
            return proietta_(lo0 + (lo1 - lo0) * x / 10240, la0 + (la1 - la0) * y / 6400);
        }
        return {cx_ + (x - 5120) * mx_, cy_ + (y - 3200) * my_};
    }

    std::optional<double> fondale(double x, double y) const {
        int row, col;
        if (!cella(x, y, row, col)) return std::nullopt;
        return z(row, col);
    }

    // (x, y) spostato nell'acqua piu' vicina con fondale >= minima
    std::pair<double, double> acqua(double x, double y, double minima, const std::string& cosa, double raggio = 10000.0) {
        const auto f0 = fondale(x, y);
        if (!f0) return {x, y};
        double f = *f0;
        const double c = t_.cella_m;
        const int R = static_cast<int>(py::floordiv(raggio, c));
        int row, col;
        cella(x, y, row, col);
        const bool unita = cosa == "unita";
        if (unita) {
            minimi();
            f = zmin_[indice(row, col)];
        }
        auto Z = [&](int r, int k) { return unita ? zmin_[indice(r, k)] : z(r, k); };
        if (f >= minima) return {x, y};
        const int r0 = std::max(0, row - R), c0 = std::max(0, col - R);
        const int r1 = std::min(t_.altezza, row + R + 1), c1 = std::min(t_.larghezza, col + R + 1);
        auto cerca = [&](double soglia, int& rr, int& cc) {
            long long migliore = -1;
            for (int r = r0; r < r1; ++r)
                for (int k = c0; k < c1; ++k)
                    if (Z(r, k) >= soglia) {
                        const long long d = static_cast<long long>(r - row) * (r - row) + static_cast<long long>(k - col) * (k - col);
                        if (migliore < 0 || d < migliore) { migliore = d; rr = r; cc = k; }
                    }
            return migliore >= 0;
        };
        int rr = 0, cc = 0;
        bool trovato = cerca(minima, rr, cc);
        if (!trovato && minima > 15 && f < 15) trovato = cerca(15, rr, cc);
        if (!trovato) { spostate_.emplace_back(cosa, std::nullopt); return {x, y}; }
        const double nx = (cc + 0.5) * c - t_.larghezza * c / 2;
        const double ny = t_.altezza * c / 2 - (rr + 0.5) * c;
        const double s = std::hypot(nx - x, ny - y);
        spostate_.emplace_back(cosa, s);
        ultimo = s;
        return {nx, ny};
    }

    std::string correzioni() const {
        int u = 0, p = 0, n = 0;
        std::optional<double> mx;
        for (const auto& [k, s] : spostate_) {
            if (!s) { ++n; continue; }
            (k == "unita" ? u : p) += 1;
            mx = mx ? std::max(*mx, *s) : *s;
        }
        return "correzioni = { unita = " + std::to_string(u) + ", punti = " + std::to_string(p) + ", spostamento_max_m = " +
               (mx ? numero(*mx) : std::string("0")) + ", non_risolte = " + std::to_string(n) + " }";
    }

    std::string lua() const {
        std::string nota;
        if (metodo_ == "georef") nota = "carta originale collocata sul riquadro trovato da georef_surf.py";
        else if (metodo_ == "ricollocata")
            nota = "terre emerse della carta originale sulle coste reali (ricolloca_surf.py, Jaccard " + py::fmt("%.2f", jaccard_) +
                   "); traslazione e scala, senza rotazione";
        else nota = "collocazione della carta poco affidabile: scala di gioco (1 nm = 50 unita) centrata sul centro del teatro; da ricollocare sui briefing";
        const double classico = 9.0 * 350 / 65536 * (mx_ + my_) / 2;
        return "{ metodo = \"" + metodo_ + "\", centro = { lat = " + py::fmt("%.4f", clat_) + ", lon = " + py::fmt("%.4f", clon_) +
               " }, metri_per_unita = { x = " + py::fmt("%.3f", mx_) + ", y = " + py::fmt("%.3f", my_) +
               " }, moto_classico_m_s_per_nodo = " + py::fmt("%.4f", classico) + ", affidabilita = \"" + aff_ + "\", nota = \"" + nota + "\" }";
    }

    std::optional<double> ultimo;

private:
    bool cella(double x, double y, int& row, int& col) const {
        const double c = t_.cella_m;
        col = static_cast<int>(py::floordiv(x + t_.larghezza * c / 2, c));
        row = static_cast<int>(py::floordiv(t_.altezza * c / 2 - y, c));
        return row >= 0 && row < t_.altezza && col >= 0 && col < t_.larghezza;
    }
    std::size_t indice(int r, int k) const { return static_cast<std::size_t>(r) * static_cast<std::size_t>(t_.larghezza) + static_cast<std::size_t>(k); }
    double z(int r, int k) const { return -(static_cast<double>(t_.valori[indice(r, k)]) * t_.scala + t_.offset); }
    void minimi() {   // scipy.ndimage.minimum_filter(size=5, mode='nearest')
        if (!zmin_.empty()) return;
        const int H = t_.altezza, W = t_.larghezza;
        std::vector<double> riga(static_cast<std::size_t>(H) * static_cast<std::size_t>(W));
        for (int r = 0; r < H; ++r)
            for (int k = 0; k < W; ++k) {
                double m = z(r, std::clamp(k - 2, 0, W - 1));
                for (int j = -1; j <= 2; ++j) m = std::min(m, z(r, std::clamp(k + j, 0, W - 1)));
                riga[indice(r, k)] = m;
            }
        zmin_.resize(riga.size());
        for (int r = 0; r < H; ++r)
            for (int k = 0; k < W; ++k) {
                double m = riga[indice(std::clamp(r - 2, 0, H - 1), k)];
                for (int j = -1; j <= 2; ++j) m = std::min(m, riga[indice(std::clamp(r + j, 0, H - 1), k)]);
                zmin_[indice(r, k)] = m;
            }
    }

    const Teatro& t_;
    std::vector<double> bbox_;
    std::string aff_, metodo_;
    double clat_ = 0, clon_ = 0, cx_ = 0, cy_ = 0, mx_ = 0, my_ = 0, jaccard_ = 0;
    Proiezione proietta_;
    std::vector<std::pair<std::string, std::optional<double>>> spostate_;
    std::vector<double> zmin_;
};

// --- Traduttore ---

class Traduttore {
public:
    Traduttore(const Byte& d, Posa& posa) : d_(d), posa_(posa) {}

    std::string arg(const std::string& name, int i, char c, int v) {
        if (c == 'L') { riferite.insert(v); return "\"L_" + hex4(v) + "\""; }
        if (c == 'V') return std::to_string(v);
        if (c == 'T') return numero(static_cast<double>((v & 0x7fff) * 2)) + ((v & 0x8000) ? ", \"assoluto\"" : "");
        const int w = (c == 'w' && v > 32767) ? v - 65536 : v;
        if (name == "IF_TGT_NEAR" || (name == "ATTACK" && i == 0)) return numero(v / 50.0);
        if (name == "TELEGRAPH") return v != 999 ? numero(v / 256.0) : "\"arresto_rapido\"";
        if (name == "DEPTH_NOW" || name == "DEPTH_MAX" || (name == "DEPTH_TO" && i == 0)) return numero(v / 8.0 * FT);
        if (name == "DEPTH_TO" && i == 1) return numero(v / 256.0);
        if (name == "HEAD_NOW" || name == "TURN_TO" || name == "HEAD_TO") return w == -1 ? "nil" : numero(bussola(w));
        if (name == "TURN_REL") return numero(static_cast<double>(-w * 360) / 9000);
        if (name == "SPEED_NOW" || name == "P_VMAX" || (name == "SPEED_STEP" && i == 0)) return numero(v / 350.0);
        if (name == "P_TURN") return numero(w * 0.36);
        if (name == "TURN_RATE") return numero(-w * 0.36);
        if (name == "P_ACCEL") return numero(static_cast<double>(v * 9) / 350);
        if (name == "P_DIVE") return numero(static_cast<double>(v * 9) / 8 * FT);
        if (name == "IF_RND") return numero((v + 1) / 256.0);
        if (name == "F54_1" || name == "F54_2" || name == "F54_4") return v ? "1" : "0";
        if (name == "UNIT_TYPE") return "\"" + classe(v).value_or("tipo_" + hex2(v)) + "\"";
        return std::to_string(w);
    }

    std::string chiamata(const std::string& name, const std::vector<Argomento>& args, int salta = -1, int n_parametri = 0) {
        const std::string a = nome_api(name);
        std::vector<std::string> parti;
        if (name == "POS" || name == "GOTO_XY" || name == "IF_IN_RECT") {
            std::vector<int> vv;
            for (const auto& x : args) vv.push_back(x.valore);
            if (name == "IF_IN_RECT") {
                const auto p = posa_.m(vv[0], vv[1]);
                const auto q = posa_.m(vv[2], vv[3]);
                parti = {numero(p.first), numero(p.second), numero(q.first), numero(q.second)};
            } else {
                auto p = posa_.m(vv[0], vv[1]);
                if (name == "GOTO_XY" && !(vv[0] == 0 && vv[1] == 6400)) p = posa_.acqua(p.first, p.second, 10.0, "script");
                parti = {numero(p.first), numero(p.second)};
                for (std::size_t i = 2; i < args.size(); ++i) parti.push_back(arg(name, static_cast<int>(i), args[i].tipo, args[i].valore));
            }
        } else if (name == "IF_X_GT") {
            parti = {numero(posa_.m(args[0].valore, 3200).first)};
        } else {
            for (std::size_t i = 0; i < args.size(); ++i)
                if (static_cast<int>(i) != salta) parti.push_back(arg(name, static_cast<int>(i), args[i].tipo, args[i].valore));
        }
        std::string o = "m688." + a + "(u";
        for (std::size_t i = 0; i < parti.size(); ++i)
            o += ", " + (static_cast<int>(i) < n_parametri ? "par(p, " + std::to_string(i + 1) + ", " + parti[i] + ")" : parti[i]);
        return o + ")";
    }

    std::vector<std::string> funzione(int lab) {
        std::map<int, Istruzione> vis;
        std::vector<int> pila{lab};
        while (!pila.empty()) {
            int pc = pila.back();
            pila.pop_back();
            while (!vis.count(pc) && pc >= 0 && static_cast<std::size_t>(pc) < d_.size()) {
                const auto r = decodifica(d_, pc);
                if (!r) break;
                vis[pc] = *r;
                const std::string name = r->nome;
                if (name == "GOTO") { pila.push_back(r->arg[0].valore); break; }
                if (inizia(name, "IF_")) {
                    if (name != "IF_VARCMP") {
                        int ultima = -1;
                        for (const auto& x : r->arg) if (x.tipo == 'L') ultima = x.valore;
                        pila.push_back(ultima);
                    } else {
                        pila.push_back(r->arg[2].valore);
                    }
                }
                if (name == "IF_VARCMP") pila.push_back(r->arg[3].valore);
                if (termina(r->op)) break;
                pc = r->prossima;
            }
        }
        std::set<int> destinazioni{lab};
        for (const auto& [pc, r] : vis) {
            const std::string name = r.nome;
            if (name == "GOTO" || inizia(name, "IF_"))
                for (const auto& x : r.arg) if (x.tipo == 'L') destinazioni.insert(x.valore);
            if (name == "IF_VARCMP") destinazioni.insert(r.arg[2].valore + 2);
        }
        std::vector<std::string> righe;
        bool prec_fine = false;
        std::set<int> definite;
        for (const auto& [pc, r] : vis) {
            const std::string name = r.nome;
            if (destinazioni.count(pc)) { righe.push_back("  ::L_" + hex4(pc) + "::"); definite.insert(pc); }
            prec_fine = false;
            if (name == "END") { righe.push_back("  do return end"); prec_fine = true; }
            else if (name == "GOTO") { righe.push_back("  goto L_" + hex4(r.arg[0].valore)); prec_fine = true; }
            else if (name == "CALL") { riferite.insert(r.arg[0].valore); righe.push_back("  script.L_" + hex4(r.arg[0].valore) + "(u)"); }
            else if (name == "IF_VARCMP") {
                const int a = r.arg[0].valore, b = r.arg[1].valore, l1 = r.arg[2].valore, l2 = r.arg[3].valore;
                righe.push_back("  do local c = m688.confronta_variabili(u, " + std::to_string(a) + ", " + std::to_string(b) +
                                ") if c > 0 then goto L_" + hex4(l2) + " elseif c == 0 then goto L_" + hex4(l1 + 2) +
                                " end end  -- difetto originale: uguali -> etichetta + 2");
            } else if (inizia(name, "IF_")) {
                int k = -1;
                for (std::size_t i = 0; i < r.arg.size(); ++i) if (r.arg[i].tipo == 'L') k = static_cast<int>(i);
                const int dest = r.arg[static_cast<std::size_t>(k)].valore;
                if (dest == pc) {
                    riferite.insert(pc);
                    righe.push_back("  if " + chiamata(name, r.arg, k) + " then m688.dopo(u, " + py::repr(ATTESA_S) + ", \"L_" + hex4(pc) +
                                    "\") do return end end  -- attesa: si riprova al passo successivo");
                } else {
                    righe.push_back("  if " + chiamata(name, r.arg, k) + " then goto L_" + hex4(dest) + " end");
                }
            } else if (inizia(name, "HANDLERS")) {
                righe.push_back("  -- " + name + " (gestori del giocatore: vedi gestori_giocatore)");
            } else {
                const auto par = parametri.find(lab);
                const int n = (par != parametri.end() && par->second.first == pc) ? par->second.second : 0;
                righe.push_back("  " + chiamata(name, r.arg, -1, n));
                if (termina(r.op)) { righe.push_back("  do return end"); prec_fine = true; }
            }
        }
        if (!prec_fine) righe.push_back("  do return end");
        for (int dst : destinazioni)
            if (!definite.count(dst)) righe.push_back("  ::L_" + hex4(dst) + ":: do return end  -- destinazione fuori dal flusso");
        return righe;
    }

    std::set<int> riferite;
    std::map<int, std::pair<int, int>> parametri;   // etichetta -> (pc dell'istruzione, numero di parametri)

private:
    const Byte& d_;
    Posa& posa_;
};

std::string opt_int(const std::optional<long long>& v, const char* nulla = "None") { return v ? std::to_string(*v) : nulla; }
std::string opt_repr(const std::optional<double>& v) { return v ? py::repr(*v) : "None"; }

std::string unita_lua(const Modello& u, Posa& posa, long long giocatore_id, const Byte& d, const IngressiScena& in) {
    const auto t = u.get("tipo");
    const long long fl = u.get("flag", 0);
    std::string cat;
    switch (fl & 3) {
        case 0: cat = (fl & 0x20) ? "arma" : "nessuna"; break;
        case 1: cat = "sottomarino"; break;
        case 2: cat = "nave"; break;
        default: cat = "aereo";
    }
    if (fl & 0x20) cat = "arma";
    const long long sb = fl & 0x18;
    const std::string lato = sb == 0x08 ? "usa" : (sb == 0x10 || sb == 0x18) ? "urss" : "neutrale";
    const Leggibile m = leggibile(u);
    const long long ux = u.get("x", 0), uy = u.get("y", 0);
    auto [x, y] = posa.m(static_cast<double>(ux), static_cast<double>(uy));
    double q = static_cast<double>(u.get("quota", 0)) / 8 * FT;
    std::optional<double> q_orig, spost;
    const std::string cl = classe(t).value_or("");
    auto pescaggio = [&](const std::string& c) {
        const auto it = in.pescaggi.find(c);
        return it == in.pescaggi.end() ? 7.0 : it->second;
    };
    if ((cat == "nave" || cat == "sottomarino") && !(fl & 0x80) && !(ux == 0 && uy == 6400)) {
        const double minima = cat == "nave" ? std::max(10.0, pescaggio(cl) + 3.0) : 25.0;
        posa.ultimo.reset();
        std::tie(x, y) = posa.acqua(x, y, minima, "unita");
        spost = posa.ultimo;
        const auto f = posa.fondale(x, y);
        if (cat == "sottomarino" && f && q > *f - 10) { q_orig = q; q = std::max(0.0, *f - 10); }
    }
    const double minima_rotta = cat == "nave" ? std::max(10.0, pescaggio(cl) + 3.0) : 10.0;
    auto [punti, ciclica] = rotta(d, u.get("arrivo"));
    if (u.destinazione) punti.insert(punti.begin(), *u.destinazione);
    std::vector<std::string> altri;
    if (fl & 0x40) altri.push_back("non_combattente");
    if (fl & 0x80) altri.push_back("falso_bersaglio");
    auto g = [&](const char* k) { const auto v = u.get(k); return v ? "\"L_" + hex4(*v) + "\"" : std::string("nil"); };
    const auto nav = u.get("nav").value_or(0);
    const auto p4c = u.get("p4c");
    const std::string modello =
        "{ massima_kn = " + opt_repr(m.massima_kn) + ", virata_gradi_s = " + opt_repr(m.virata_gradi_s) + ", accel_kn_s = " + opt_repr(m.accel_kn_s) +
        ", quota_m_s = " + (m.quota_ft_s ? numero(*m.quota_ft_s * FT) : "nil") +
        ", quota_max_m = " + (m.quota_max_ft && *m.quota_max_ft ? numero(static_cast<double>(*m.quota_max_ft) * FT) : "nil") +
        ", integrita = " + opt_int(m.integrita) + ", rumore = " + opt_int(m.rumore_3a, "nil") + ", sonar = " + opt_int(m.sensibilita_3b, "nil") +
        ", difesa = " + opt_int(m.danno_3d, "nil") + ", schiera_trainata = " + (m.schiera_trainata ? "true" : "false") +
        ", controllo_fondale = " + ((nav & 1) ? "true" : "false") + ", periodo_controlli = " + (p4c && *p4c ? std::to_string(*p4c) : "nil") + " }";
    std::string pp;
    for (const auto& [px, py_] : punti) {
        auto p = posa.m(static_cast<double>(px), static_cast<double>(py_));
        if ((cat == "nave" || cat == "sottomarino") && !(fl & 0x80)) p = posa.acqua(p.first, p.second, minima_rotta, "rotta");
        pp += (pp.empty() ? "" : ", ") + std::string("{ x = ") + numero(p.first) + ", y = " + numero(p.second) + " }";
    }
    const auto nome_tipo = [&]() -> std::string {
        if (!t) return "?";
        const auto it = in.tipi.find(*t);
        return it == in.tipi.end() ? "?" : it->second;
    }();
    std::string attr;
    if (!altri.empty()) {
        attr = " attributi = { ";
        for (std::size_t i = 0; i < altri.size(); ++i) attr += (i ? ", " : "") + ("\"" + altri[i] + "\"");
        attr += " },";
    }
    std::string o = "      { id = " + std::to_string(u.id) + ", classe = \"" + classe(t).value_or(t ? "tipo_" + hex2(*t) : "sconosciuta") + "\", " +
                    "tipo_originale = " + (t ? std::to_string(*t) : "nil") + ", nome_originale = " + stringa(nome_tipo) + ", " +
                    "categoria = \"" + cat + "\", schieramento = \"" + lato + "\", flag = " + std::to_string(fl) + "," +
                    (u.get("p04") ? " tipo = " + std::to_string(*u.get("p04")) + "," : "") + attr +
                    (u.id == giocatore_id ? " giocatore = true," : "") + "\n" +
                    "        posizione = { x = " + numero(x) + ", y = " + numero(y) + " }, originale = { x = " + std::to_string(ux) + ", y = " +
                    std::to_string(uy) + " }," + (spost && *spost != 0 ? " spostamento_m = " + numero(*spost) + "," : "") + "\n" +
                    "        quota_m = " + numero(q) + "," + (q_orig ? " quota_originale_m = " + numero(*q_orig) + "," : "") +
                    " rotta = " + numero(bussola(static_cast<double>(u.get("rotta", 0)))) + ", velocita_kn = " +
                    numero(static_cast<double>(u.get("velocita", 0)) / 350) + ",\n" + "        modello = " + modello + ",\n" +
                    (!punti.empty() ? "        rotta_punti = { " + pp + " }, rotta_ciclica = " + (ciclica ? "true" : "false") + ",\n" : "") +
                    "        gestori = { bersaglio = " + g("comportamento") + ", reazione = " + g("reazione") + ", arrivo = " + g("arrivo") + " } },";
    return o;
}

// --- testi del .LZA (lza_testi.py) ---

std::vector<std::string> righe_lza(const Byte& d, std::size_t a, std::size_t b) {
    std::vector<std::string> out;
    b = std::min(b, d.size());
    for (std::size_t p = a; p + 2 <= b;) {
        if (d[p] == 0x1d && d[p + 1] == 0x00) {
            std::size_t q = p + 2;
            while (q < b && d[q] >= 0x20 && d[q] <= 0x7e) ++q;
            if (q < b && d[q] == 0x00) {
                std::string s(d.begin() + static_cast<std::ptrdiff_t>(p + 2), d.begin() + static_cast<std::ptrdiff_t>(q));
                while (!s.empty() && s.back() == ' ') s.pop_back();
                out.push_back(s);
                p = q + 1;
                continue;
            }
        }
        ++p;
    }
    return out;
}

std::string spazi_singoli(const std::string& s) {
    std::string o;
    bool sp = false;
    for (char c : s) {
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v') { sp = true; continue; }
        if (sp) o += ' ';
        sp = false;
        o += c;
    }
    if (sp) o += ' ';
    return o;
}
std::string strip(const std::string& s) {
    const auto a = s.find_first_not_of(" \t\n\r\f\v");
    if (a == std::string::npos) return {};
    const auto b = s.find_last_not_of(" \t\n\r\f\v");
    return s.substr(a, b - a + 1);
}

std::vector<Paragrafo> paragrafi(const std::vector<std::string>& rr) {
    static const std::regex INTEST(R"(^\s*(FM:|TO:|INFO:|SUBJ:|CODE:|\([A-Z ]+\)$|\*{3,}|MISSION ORDERS|(RADM|VADM|ADM|VITSE ADMIRAL|KONTR ADMIRAL|ADMIRAL) [A-Z]\.))");
    std::vector<Paragrafo> out;
    std::vector<std::string> cur;
    auto chiudi = [&] {
        if (cur.empty()) return;
        std::string t;
        for (std::size_t i = 0; i < cur.size(); ++i) t += (i ? " " : "") + cur[i];
        out.push_back({"testo", t, ""});
        cur.clear();
    };
    for (const auto& r : rr) {
        const std::string s = strip(r);
        if (s.empty()) { chiudi(); continue; }
        if (std::regex_search(s, INTEST, std::regex_constants::match_continuous)) {
            chiudi();
            out.push_back({"intestazione", spazi_singoli(s), ""});
            continue;
        }
        cur.push_back(spazi_singoli(s));
    }
    chiudi();
    for (auto& p : out) p.id = impronta_testo(p.en);
    return out;
}

int u16(const Byte& d, std::size_t p) {
    if (p + 2 > d.size()) throw std::runtime_error("LZA: lettura oltre i dati");
    return d[p] | (d[p + 1] << 8);
}

}  // namespace

std::vector<Pagina> pagine_lza(const Byte& d) {
    if (d.empty()) throw std::runtime_error("LZA vuoto");
    const int n = d[0];
    std::vector<int> offs;
    for (int i = 0; i < n; ++i) offs.push_back(u16(d, 1 + 2 * static_cast<std::size_t>(i)));
    const std::size_t base = static_cast<std::size_t>(offs.back());
    std::vector<int> ptr;
    for (std::size_t i = 0; i + 1 < offs.size(); ++i) ptr.push_back(u16(d, static_cast<std::size_t>(offs[i]) + 1));
    std::vector<Pagina> pagine{{"ordini", 0, paragrafi(righe_lza(d, base, base + static_cast<std::size_t>(ptr.at(0))))}};
    for (std::size_t k = 0; k < ptr.size(); ++k) {
        const std::size_t fine = k + 1 < ptr.size() ? base + static_cast<std::size_t>(ptr[k + 1]) : d.size();
        auto pp = paragrafi(righe_lza(d, base + static_cast<std::size_t>(ptr[k]), fine));
        if (pp.empty()) continue;
        if (k <= 18) pagine.push_back({"esito", static_cast<int>(k) + 1, std::move(pp)});
        else pagine.push_back({"rapporto", 0, std::move(pp)});
    }
    return pagine;
}

std::map<int, int> configurazione_lza(const Byte& b) {
    // re.findall(rb'(?:\x0b\x00[\x00-\x0f].){8,}', b, re.S): la serie piu' lunga (la prima a parita')
    std::size_t migliore_pos = 0, migliore_n = 0;
    for (std::size_t p = 0; p < b.size();) {
        std::size_t n = 0;
        while (p + 4 * n + 3 < b.size() && b[p + 4 * n] == 0x0b && b[p + 4 * n + 1] == 0x00 && b[p + 4 * n + 2] <= 0x0f) ++n;
        if (n >= 8) {
            if (n > migliore_n) { migliore_n = n; migliore_pos = p; }
            p += 4 * n;
        } else {
            ++p;
        }
    }
    std::map<int, int> cfg;
    for (std::size_t i = 0; i < migliore_n; ++i) cfg[b[migliore_pos + 4 * i + 2]] = b[migliore_pos + 4 * i + 3];
    return cfg;
}

std::map<long long, std::string> tipi_unita(const Byte& img) {
    constexpr std::size_t DS = 0x13060;
    std::map<long long, std::string> t;
    for (int i = 0; i < 0x2e; ++i) {
        const std::size_t p = static_cast<std::size_t>(u16(img, DS + 0x19a + 2 * static_cast<std::size_t>(i)));
        const std::size_t a = DS + p;
        if (a >= img.size()) throw std::runtime_error("GAME.EXE: nome del tipo d'unita' oltre l'immagine");
        const auto* fine = static_cast<const std::uint8_t*>(std::memchr(img.data() + a, 0, img.size() - a));
        if (!fine) throw std::runtime_error("GAME.EXE: nome del tipo d'unita' senza fine");
        t[i] = strip(std::string(img.begin() + static_cast<std::ptrdiff_t>(a), img.begin() + (fine - img.data())));
    }
    return t;
}

std::string converti_scena(const IngressiScena& in) {
    const std::string sc = in.id;
    const Byte& d = in.tok;
    const auto cfg = configurazione_lza(in.lza);
    const auto cget = [&](int k) -> std::optional<int> { const auto it = cfg.find(k); return it == cfg.end() ? std::nullopt : std::optional<int>(it->second); };
    const auto mappa_i = cget(14);
    if (!mappa_i || *mappa_i >= 7) throw std::runtime_error(sc + ": mappa sconosciuta nella configurazione");
    const std::string mappa = std::string("SURF") + "ABCDEFG"[*mappa_i];
    const std::string teatro = TEATRI[*mappa_i];
    const int n = sc[5] - '0';
    const int missione = n ? n : 10;
    Posa posa(in, teatro, mappa);
    Traduttore tr(d, posa);
    auto percorsi = esegui_init(d);
    std::stable_sort(percorsi.begin(), percorsi.end(), [](const Percorso& a, const Percorso& b) { return b.prob < a.prob; });
    Razionale tot(0), cop(0);
    for (const auto& p : percorsi) tot = tot + p.prob;
    const std::size_t tenuti = std::min<std::size_t>(50, percorsi.size());
    for (std::size_t i = 0; i < tenuti; ++i) cop = cop + percorsi[i].prob;
    const long long giocatore = 0;
    const char lato = sc.at(6);
    std::vector<std::string> L = {
        "-- " + sc + ": missione originale convertita da tools/re/missioni_lua.py (non modificare a mano).",
        "-- Formato: docs/09_schema_missioni.md. Comportamenti al livello classico (API m688 = operazioni della VM).", "",
        "local script = {}", "",
        "-- parametro i del comando del giocatore (p), oppure il valore scritto nello script originale",
        "local function par(p, i, predefinito) if p ~= nil and p[i] ~= nil then return p[i] end return predefinito end", "",
        "local missione = {", "  formato = 1,", "  id = \"" + sc + "\",", "  missione = " + std::to_string(missione) + ",",
        "  titolo = { it = " + stringa(titolo_it(missione)) + ", en = " + stringa(titolo_en(missione % 10)) + " },",
        std::string("  lato = \"") + (lato == 'A' ? "usa" : lato == 'B' ? "urss" : lato == 'C' ? "due_giocatori" : throw std::runtime_error("lato")) + "\",",
        "  teatro = \"" + teatro + "\",", "  posa = " + posa.lua() + ",", "  data = nil, ora_utc = nil,"};
    std::optional<std::vector<double>> term;
    for (const auto& p : percorsi)
        if (p.termoclini_ft && !p.termoclini_ft->empty()) { term = p.termoclini_ft; break; }
    if (term) {
        std::string s;
        for (std::size_t i = 0; i < term->size(); ++i) s += (i ? ", " : "") + numero((*term)[i] * FT);
        L.push_back("  ambiente = { termoclini_m = { " + s + " } },");
    } else {
        L.push_back("  ambiente = {},");
    }
    {
        std::string s;
        for (int i = 0; i < 6; ++i)
            if (const auto v = cget(i + 1); v && *v) s += (s.empty() ? "" : ", ") + std::string(ARMI[i]) + " = " + std::to_string(*v);
        L.push_back("  dotazione = { " + s + " },");
        std::string t;
        for (int i = 0; i < 7; ++i) {
            const auto v = cget(7 + i);
            t += (i ? ", " : "") + std::string("\"") + (v && *v >= 0 && *v < 6 ? ARMI[*v] : "?") + "\"";
        }
        L.push_back("  tubi = { " + t + " },");
    }
    // armi dai gestori di lancio
    std::map<std::string, std::vector<int>> gest;
    for (int pc = 0; pc < 0x60;) {
        const auto x = decodifica(d, pc);
        if (!x) break;
        const std::string nm = x->nome;
        if (inizia(nm, "HANDLERS")) gest[nm] = x->valori();
        if (!inizia(nm, "HANDLERS_") || nm.size() != 10) break;
        pc = x->prossima;
    }
    std::vector<std::string> armi;
    if (gest.count("HANDLERS_C")) {
        const auto& gc = gest["HANDLERS_C"];
        for (std::size_t i = 0; i < gc.size(); ++i) {
            const int lab = gc[i];
            const auto dot = cget(static_cast<int>(i) + 1);
            if (!dot || !*dot) continue;
            const Gestore g = gestore(d, lab);
            const Modello& m = g.modello;
            const auto vmax = m.get("vmax");
            if (vmax && *vmax && g.tipo) {
                const double corsa = static_cast<double>(*vmax * m.get("telegrafo", 256)) / 256 / 350;
                std::optional<long long> filo;
                for (const auto& e : g.eventi) {
                    bool link0 = false;
                    for (const auto& s : e.istruzioni) if (s.find("LINK 0") != std::string::npos) link0 = true;
                    if (link0) { filo = e.tick * 2; break; }
                }
                const auto pv = m.get("p_virata");
                const auto qm = m.get("quota_max");
                armi.push_back("    " + std::string(ARMI[i]) + " = { classe = \"" + classe(g.tipo).value_or("?") + "\", velocita_kn = " + numero(corsa) + ", " +
                               "corsa_s = " + std::to_string(g.fine_corsa_tick.value_or(0) * 2) + ", filo_s = " + (filo && *filo ? std::to_string(*filo) : "nil") + ", " +
                               "danno = " + opt_int(m.get("p3d"), "nil") + ", rumore = " + opt_int(m.get("p3a"), "nil") + ", testa = " + opt_int(m.get("p3b"), "nil") + ", " +
                               "virata_gradi_s = " + (pv && *pv ? numero(static_cast<double>(*pv) * 0.36) : "nil") + ", " +
                               "quota_max_m = " + (qm && *qm ? numero(static_cast<double>(*qm) / 8 * FT) : "nil") + ", gestore = \"L_" + hex4(lab) + "\" },");
            } else {
                armi.push_back("    " + std::string(ARMI[i]) + " = { gestore = \"L_" + hex4(lab) + "\" },   -- senza modello di corsa (missile o esca: vedi lo script)");
            }
            tr.riferite.insert(lab);
        }
    }
    L.push_back("  armi = {");
    L.insert(L.end(), armi.begin(), armi.end());
    L.push_back("  },");
    const std::vector<std::pair<std::string, std::vector<std::string>>> nomi_g = {
        {"HANDLERS_A", {"punto_di_rotta", "telegrafo", "quota", "timone", "pilota_automatico_off", "periscopio"}},
        {"HANDLERS_B", {"carica_tubo_1", "carica_tubo_2", "carica_tubo_3", "carica_tubo_4", "carica_tubo_5", "carica_tubo_6", "carica_tubo_7"}},
        {"HANDLERS_D", {"schiera_cala", "schiera_recupera", "schiera_persa", "designa_bersaglio", "posizione", "antenna"}},
        {"HANDLERS_E", {"guida_e0", "guida_e1", "guida_e2"}}, {"HANDLERS_F", {"f0", "f1"}}};
    L.push_back("  gestori_giocatore = {");
    for (const auto& [h, nn] : nomi_g) {
        const auto it = gest.find(h);
        if (it == gest.end()) continue;
        for (std::size_t i = 0; i < nn.size() && i < it->second.size(); ++i) {
            const int lab = it->second[i];
            L.push_back("    " + nn[i] + " = \"L_" + hex4(lab) + "\",");
            tr.riferite.insert(lab);
            if (const auto p = parametri_giocatore().find(nn[i]); p != parametri_giocatore().end()) {
                int pc = lab;
                for (int k = 0; k < p->second.first; ++k) pc = decodifica(d, pc).value().prossima;
                tr.parametri[lab] = {pc, p->second.second};
            }
        }
    }
    L.push_back("  },");
    L.push_back("  copertura = " + py::fmt("%.12g", (cop / tot).in_double()) + ",");
    L.push_back("  varianti = {");
    for (std::size_t i = 0; i < tenuti; ++i) {
        const Percorso& p = percorsi[i];
        L.push_back("    { probabilita = " + py::fmt("%.12g", (p.prob / cop).in_double()) + ", probabilita_originale = \"" + p.prob.str() + "\", unita = {");
        for (const auto& u : p.unita) {
            L.push_back(unita_lua(u, posa, giocatore, d, in));
            for (const char* k : {"comportamento", "reazione", "arrivo"})
                if (const auto v = u.get(k)) tr.riferite.insert(static_cast<int>(*v));
        }
        L.push_back("      },");
        std::string tm;
        for (std::size_t k = 0; k < p.timer.size(); ++k) {
            const Timer& t = p.timer[k];
            tm += (k ? ", " : "") + std::string("{ dopo_s = ") + numero(static_cast<double>((t.tempo & 0x7fff) * 2)) + "," +
                  ((t.tempo & 0x8000) ? " assoluto = true," : "") + " unita = " + (t.unita ? std::to_string(*t.unita) : "nil") +
                  ", gestore = \"L_" + hex4(t.etichetta) + "\" }";
            tr.riferite.insert(static_cast<int>(t.etichetta));
        }
        L.push_back("      timer = { " + tm + " },");
        std::string vv;
        for (const auto& [k, v] : p.var) vv += (vv.empty() ? "" : ", ") + ("[" + std::to_string(k) + "] = " + std::to_string(v));
        L.push_back("      variabili = { " + vv + " },");
        L.push_back("    },");
    }
    L.push_back("  },");
    // briefing ed esiti: l'inglese dal .LZA del giocatore, l'italiano dalla traduzione legata al suo id
    std::vector<Paragrafo> brief;
    std::map<int, std::vector<Paragrafo>> esiti;
    for (const auto& pg : pagine_lza(in.lza)) {
        if (pg.ruolo == "ordini") brief = pg.paragrafi;
        else if (pg.ruolo == "esito") esiti[pg.esito] = pg.paragrafi;
    }
    auto it_di = [&](const Paragrafo& p) -> const std::string& {
        const auto t = in.traduzioni.find(p.id);
        if (t == in.traduzioni.end()) throw std::runtime_error(sc + ": manca la traduzione del paragrafo " + p.id);
        return t->second;
    };
    L.push_back("  briefing = {");
    {
        std::string a, b;
        for (std::size_t i = 0; i < brief.size(); ++i) {
            a += (i ? ", " : "") + stringa(it_di(brief[i]));
            b += (i ? ", " : "") + stringa(brief[i].en);
        }
        L.push_back("    it = { " + a + " },");
        L.push_back("    en = { " + b + " },");
    }
    L.push_back("  },");
    L.push_back("  esiti = {");
    for (const auto& [k, pp] : esiti) {
        std::string a, b;
        for (std::size_t i = 0; i < pp.size(); ++i) {
            a += (i ? "\n" : "") + it_di(pp[i]);
            b += (i ? "\n" : "") + pp[i].en;
        }
        L.push_back("    [" + std::to_string(k) + "] = { it = " + stringa(a) + ", en = " + stringa(b) + " },");
    }
    L.push_back("  },");
    {
        std::set<std::string> usate;
        static const std::regex CL(R"(classe = "([a-z0-9_]+)\")");
        for (const auto& r : L)
            for (std::sregex_iterator it(r.begin(), r.end(), CL), fine; it != fine; ++it) usate.insert((*it)[1].str());
        std::string s;
        for (const auto& c : usate)
            if (!in.classi_note.count(c)) s += (s.empty() ? "" : ", ") + ("\"" + c + "\"");
        L.push_back("  classi_mancanti = { " + s + " },");
    }
    L.push_back("  @@CORREZIONI@@");
    L.insert(L.end(), {"  script = script,", "}", ""});
    std::set<int> fatte;
    for (;;) {
        int lab = -1;
        for (int r : tr.riferite)
            if (!fatte.count(r)) { lab = r; break; }
        if (lab < 0) break;
        fatte.insert(lab);
        L.push_back(tr.parametri.count(lab) ? "script.L_" + hex4(lab) + " = function(u, p)" : "script.L_" + hex4(lab) + " = function(u)");
        const auto righe = tr.funzione(lab);
        L.insert(L.end(), righe.begin(), righe.end());
        L.push_back("end");
        L.push_back("");
    }
    L.push_back("return missione");
    L.push_back("");
    std::string testo;
    for (std::size_t i = 0; i < L.size(); ++i) testo += (i ? "\n" : "") + L[i];
    const std::string segnaposto = "@@CORREZIONI@@";
    const auto pos = testo.find(segnaposto);
    testo.replace(pos, segnaposto.size(),
                  "-- punti spostati nell'acqua piu' vicina (fondale >= 10 m, sottomarini 25 m) e quote ridotte a fondale - 10 m\n  " + posa.correzioni() + ",");
    return testo;
}

}  // namespace m688::importatore::scena
