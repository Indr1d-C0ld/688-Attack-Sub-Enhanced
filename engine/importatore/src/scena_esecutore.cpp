#include "scena_esecutore.hpp"

#include "numeri_python.hpp"

#include <algorithm>
#include <set>

namespace m688::importatore::scena {

namespace {

// tok_schede.SEMPLICI: opcode -> campo del modello
const char* semplice(int op) {
    switch (op) {
        case 0x03: return "quota";     case 0x04: return "p04";       case 0x05: return "flag";
        case 0x06: return "rotta";     case 0x07: return "velocita";  case 0x08: return "p_quota";
        case 0x09: return "p_virata";  case 0x0a: return "p_accel";   case 0x0b: return "vmax";
        case 0x0c: return "p3a";       case 0x0d: return "p3b";       case 0x0e: return "p3c";
        case 0x0f: return "p3d";       case 0x13: return "p4c";       case 0x28: return "tipo";
        case 0x29: return "p3c";       case 0x35: return "quota_max"; case 0x38: return "integrita";
        case 0x39: return "nav";       case 0x46: return "uflag";     case 0x1e: return "comportamento";
        case 0x21: return "telegrafo"; case 0x24: return "rotta_ordinata";
        default: return nullptr;
    }
}

Modello nuovo_modello() {
    Modello m;
    m.v = {{"flag", 0}, {"integrita", 10}, {"p54", 0}};
    return m;
}

void clear(Modello& m) {
    for (const char* k : {"comportamento", "arrivo", "reazione", "telegrafo", "nav"}) m.v.erase(k);
    m.destinazione.reset();
    m.v["flag"] = 0;
    m.v["integrita"] = 10;
    m.v["p54"] = 0;
}

// indice di una lista di Python (anche negativo)
std::size_t indice(long long i, std::size_t n) {
    const long long k = i < 0 ? static_cast<long long>(n) + i : i;
    if (k < 0 || static_cast<std::size_t>(k) >= n) throw std::out_of_range("scena: indice d'unita' fuori dalla lista");
    return static_cast<std::size_t>(k);
}

bool ha_etichetta(const Istruzione& i) {
    for (const auto& a : i.arg)
        if (a.tipo == 'L') return true;
    return false;
}

}  // namespace

std::vector<Percorso> esegui_init(const Byte& d) {
    std::vector<Percorso> risultati;
    Percorso inizio;
    inizio.m = nuovo_modello();
    std::vector<Percorso> pila{inizio};
    while (!pila.empty()) {
        Percorso s = std::move(pila.back());
        pila.pop_back();
        for (;;) {
            ++s.passi;
            if (s.passi > 20000 || risultati.size() > 100000) {
                s.note.push_back("percorso troncato");
                risultati.push_back(std::move(s));
                break;
            }
            const auto r = decodifica(d, s.pc);
            if (!r) {
                s.note.push_back("opcode non decodificabile");
                risultati.push_back(std::move(s));
                break;
            }
            const int op = r->op;
            const auto a = r->valori();
            const int nxt = r->prossima;
            Modello& m = s.m;
            s.pc = nxt;
            if (op == 0x00) {
                if (!s.pila.empty()) { s.pc = s.pila.back(); s.pila.pop_back(); continue; }
                risultati.push_back(std::move(s));
                break;
            }
            if (op == 0x01) { s.pila.push_back(nxt); s.pc = a[0]; continue; }
            if (op == 0x43) { s.pc = a[0]; continue; }
            if (const char* k = semplice(op)) {
                m.v[k] = a[0];
            } else if (op == 0x02) {
                m.v["x"] = a[0]; m.v["y"] = a[1];
            } else if (op == 0x11) {
                clear(m);
            } else if (op == 0x12) {
                m.destinazione = std::make_pair(static_cast<long long>(a[0]), static_cast<long long>(a[1]));
                m.v["arrivo"] = a[3];
            } else if (op == 0x1c || op == 0x1d || op == 0x2d) {
                m.v["arrivo"] = a[a.size() - 2]; m.v["reazione"] = a[a.size() - 1];
            } else if (op == 0x3b) {
                m.v["comportamento"] = a[1]; m.v["reazione"] = a[2];
            } else if (op == 0x2f) {
                m.v["p54"] = (m.v.at("p54") & ~2LL) | a[0];
            } else if (op == 0x30) {
                m.v["p54"] = (m.v.at("p54") & ~1LL) | a[0];
            } else if (op == 0x5c) {
                m.v["p54"] = (m.v.at("p54") & ~4LL) | a[0];
            } else if (op == 0x10) {
                Modello u = m;
                u.id = static_cast<long long>(s.unita.size());
                s.unita.push_back(u);
                s.cur = u.id;
            } else if (op == 0x15 && s.cur) {
                const std::size_t j = indice(*s.cur, s.unita.size());
                const long long tieni = s.unita[j].id;
                s.unita[j] = m;
                s.unita[j].id = tieni;
            } else if (op == 0x74) {
                if (a[0] < static_cast<long long>(s.unita.size())) s.cur = a[0];
            } else if (op == 0x14) {
                s.timer.push_back({s.cur, a[0], a[1]});
            } else if (op == 0x3a) {
                std::vector<double> t;
                for (int v : a)
                    if (v) t.push_back(static_cast<double>(v) / 8.0);
                s.termoclini_ft = t;
            } else if (op == 0x4c) {
                s.var[a[0]] = a[1];
            } else if (op == 0x4d) {
                s.var[a[0]] = (s.var.count(a[0]) ? s.var[a[0]] : 0) + 1;
            } else if (op == 0x51) {
                s.var[a[0]] = (s.var.count(a[0]) ? s.var[a[0]] : 0) - 1;
            } else if (op == 0x60) {
                s.r = {0, 255};
            } else if (op == 0x44) {   // IF_RND p, L: salta se p >= casuale
                const int p = a[0], lab = a[1];
                const auto [lo, hi] = s.r;
                const int n = hi - lo + 1;
                const std::pair<int, int> sj{lo, std::min(hi, p)}, sf{std::max(lo, p + 1), hi};
                const Razionale pj(std::max(0, sj.second - sj.first + 1), n);
                const Razionale pf = Razionale(1) - pj;
                if (pj.positivo()) {
                    Percorso t = s;
                    t.pc = lab;
                    t.r = sj;
                    t.prob = t.prob * pj;
                    pila.push_back(std::move(t));
                }
                if (pf.zero()) break;   // il percorso finisce tutto nel salto
                s.r = sf;
                s.prob = s.prob * pf;
            } else if (op == 0x69) {
                s.pc = a[0];
                s.note.push_back("livello STANDARD (salto IF_STANDARD)");
            } else if (op == 0x68) {
                s.note.push_back("giocatore = id 0 (IF_PLAYER1 non preso)");
            } else if (op == 0x75) {
                // IF_TAMPERED: si assume memoria integra
            } else if (op == 0x4e || op == 0x4f || op == 0x50) {
                const long long v = s.var.count(a[0]) ? s.var[a[0]] : 0;
                if ((op == 0x4e && v > a[1]) || (op == 0x4f && v < a[1]) || (op == 0x50 && v == a[1])) s.pc = a[2];
            } else if (op == 0x48) {
                if (a[0] < static_cast<long long>(s.unita.size())) s.pc = a[1];
            } else if (ha_etichetta(*r) && op != 0x14 && op != 0x2b && op != 0x12 && op != 0x1c && op != 0x1d && op != 0x2d &&
                       op != 0x3b && op != 0x1e && op != 0x64) {
                s.note.push_back(std::string("condizione dinamica ") + r->nome + " considerata falsa");
            }
            if (termina(op)) break;
        }
    }
    return risultati;
}

std::map<int, Istruzione> flusso(const Byte& d, int inizio, int max_istr) {
    std::map<int, Istruzione> vis;
    std::vector<int> pila{inizio};
    while (!pila.empty() && static_cast<int>(vis.size()) < max_istr) {
        int pc = pila.back();
        pila.pop_back();
        while (!vis.count(pc) && pc >= 0 && static_cast<std::size_t>(pc) < d.size()) {
            const auto r = decodifica(d, pc);
            if (!r) break;
            vis[pc] = *r;
            const int op = r->op;
            for (const auto& a : r->arg)
                if (a.tipo == 'L' && op != 0x12 && op != 0x1c && op != 0x1d && op != 0x2d && op != 0x3b && op != 0x1e && op != 0x64 &&
                    op != 0x14 && op != 0x2b)
                    pila.push_back(a.valore);
            if (op == 0x01) pila.push_back(r->arg[0].valore);
            if (termina(op)) break;
            pc = r->prossima;
        }
    }
    return vis;
}

std::pair<std::vector<std::pair<long long, long long>>, bool> rotta(const Byte& d, std::optional<long long> lab) {
    std::vector<std::pair<long long, long long>> punti;
    std::set<long long> visti;
    while (lab && !visti.count(*lab)) {
        visti.insert(*lab);
        std::optional<long long> prossimo;
        for (const auto& [pc, i] : flusso(d, static_cast<int>(*lab), 40)) {
            if (i.op == 0x12) {
                punti.emplace_back(i.arg[0].valore, i.arg[1].valore);
                prossimo = i.arg[3].valore;
                break;
            }
        }
        lab = prossimo;
    }
    return {punti, lab ? visti.count(*lab) != 0 : false};
}

Gestore gestore(const Byte& d, int pc0) {
    Gestore g;
    std::vector<int> pila;
    int pc = pc0, passi = 0;
    std::optional<long long> arrivo;   // lancio['arrivo']
    while (passi < 300) {
        ++passi;
        const auto r = decodifica(d, pc);
        if (!r) break;
        const int op = r->op;
        const auto a = r->valori();
        pc = r->prossima;
        if (op == 0x00) {
            if (!pila.empty()) { pc = pila.back(); pila.pop_back(); continue; }
            break;
        }
        if (op == 0x01) { pila.push_back(r->prossima); pc = a[0]; continue; }
        if (op == 0x43) { pc = a[0]; continue; }
        if (const char* k = semplice(op)) g.modello.v[k] = a[0];
        else if (op == 0x2f) g.modello.v["p54"] = (g.modello.get("p54", 0) & ~2LL) | a[0];
        else if (op == 0x30) g.modello.v["p54"] = (g.modello.get("p54", 0) & ~1LL) | a[0];
        else if (op == 0x2d) arrivo = a[0];
        else if (op == 0x14) g.timer.emplace_back(a[0], a[1]);
        if (op == 0x28) g.tipo = a[0];
        if (termina(op)) break;
    }
    for (const auto& [t, l] : g.timer)
        if (arrivo && l == *arrivo) g.fine_corsa_tick = g.fine_corsa_tick ? std::max(*g.fine_corsa_tick, t) : t;
    for (const auto& [t, l] : g.timer) {
        if (arrivo && l == *arrivo) continue;
        Gestore::Evento e{t, {}};
        int q = static_cast<int>(l);
        for (int k = 0; k < 8; ++k) {
            const auto r = decodifica(d, q);
            if (!r || r->op == 0x00) break;
            std::string s = r->nome;
            std::string resto;
            for (const auto& x : r->arg)
                if (x.tipo != 'L') resto += (resto.empty() ? "" : " ") + std::to_string(x.valore);
            s += " " + resto;
            while (!s.empty() && s.back() == ' ') s.pop_back();   // .strip()
            e.istruzioni.push_back(s);
            q = r->prossima;
        }
        g.eventi.push_back(e);
    }
    return g;
}

Leggibile leggibile(const Modello& m) {
    Leggibile l;
    const auto vmax = m.get("vmax");
    if (vmax && *vmax) l.massima_kn = py::round(static_cast<double>(*vmax * 280) / 256.0 / 350.0, 1);
    if (const auto v = m.get("p_virata")) l.virata_gradi_s = py::round(static_cast<double>(*v) * 0.36, 2);
    if (const auto v = m.get("p_accel")) l.accel_kn_s = py::round(static_cast<double>(*v * 9) / 350.0, 3);
    if (const auto v = m.get("p_quota")) l.quota_ft_s = py::round(static_cast<double>(*v * 9) / 8.0, 1);
    if (const auto v = m.get("quota_max"); v && *v) l.quota_max_ft = py::round_intero(static_cast<double>(*v) / 8.0);
    l.integrita = m.get("integrita");
    l.rumore_3a = m.get("p3a");
    l.sensibilita_3b = m.get("p3b");
    l.danno_3d = m.get("p3d");
    l.schiera_trainata = (m.get("p54", 0) & 1) != 0;
    return l;
}

}  // namespace m688::importatore::scena
