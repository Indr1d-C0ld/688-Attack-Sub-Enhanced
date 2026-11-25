#pragma once
// Analisi del bytecode degli scenari, portata da tools/re/tok_schede.py (esegui_init, flusso, rotta) e
// tools/re/prestazioni.py (gestore, leggibile): l'esecuzione simbolica dello script d'inizio con le probabilita' esatte
// dei rami IF_RND, e la lettura statica degli script delle unita' e dei gestori di lancio.

#include "razionale.hpp"
#include "scena_tok.hpp"

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace m688::importatore::scena {

using Byte = std::vector<std::uint8_t>;

// Il modello corrente (dict di Python): una chiave assente e una a None valgono lo stesso (u.get(k) is None)
struct Modello {
    std::map<std::string, long long> v;
    std::optional<std::pair<long long, long long>> destinazione;
    std::optional<long long> get(const std::string& k) const {
        const auto it = v.find(k);
        return it == v.end() ? std::nullopt : std::optional<long long>(it->second);
    }
    long long get(const std::string& k, long long predefinito) const { return get(k).value_or(predefinito); }
    long long id = -1;   // le unita' create
};

struct Timer { std::optional<long long> unita; long long tempo; long long etichetta; };

struct Percorso {
    int pc = 0;
    std::vector<int> pila;
    Modello m;
    std::vector<Modello> unita;
    std::optional<long long> cur;
    std::vector<Timer> timer;
    std::map<long long, long long> var;
    std::optional<std::vector<double>> termoclini_ft;   // glob['termoclini_ft']
    std::pair<int, int> r{0, 255};
    Razionale prob{1};
    std::vector<std::string> note;
    int passi = 0;
};

// esegui_init: i percorsi nell'ordine in cui Python li trova
std::vector<Percorso> esegui_init(const Byte& d);

// flusso: istruzioni raggiungibili da un'etichetta (offset -> istruzione), al piu' max_istr
std::map<int, Istruzione> flusso(const Byte& d, int inizio, int max_istr = 400);

// rotta: la catena di GOTO_XY dallo script all'arrivo; (punti, ciclica)
std::pair<std::vector<std::pair<long long, long long>>, bool> rotta(const Byte& d, std::optional<long long> etichetta);

// gestore di lancio (prestazioni.gestore)
struct Gestore {
    std::optional<long long> tipo;
    Modello modello;
    std::vector<std::pair<long long, long long>> timer;
    std::optional<long long> fine_corsa_tick;
    struct Evento { long long tick; std::vector<std::string> istruzioni; };
    std::vector<Evento> eventi;
};
Gestore gestore(const Byte& d, int pc0);

// leggibile: le prestazioni del modello in unita' comode (None = std::nullopt)
struct Leggibile {
    std::optional<double> massima_kn, virata_gradi_s, accel_kn_s, quota_ft_s;
    std::optional<long long> quota_max_ft, integrita, rumore_3a, sensibilita_3b, danno_3d;
    bool schiera_trainata = false;
};
Leggibile leggibile(const Modello& m);

}  // namespace m688::importatore::scena
