#pragma once
// Conversione di uno scenario del 1989 (SCENE*.TOK + SCENE*.LZA) nella missione Lua del motore, portata da
// tools/re/missioni_lua.py: il file deve uscire identico a data/missioni/<SCENA>.lua. Le parti del progetto (posa sulle
// carte, fondali, classi, traduzioni) arrivano dalle ricette in data/motore/importazione e dai dati del pacchetto.

#include "scena_esecutore.hpp"

#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace m688::importatore::scena {

// associazione_surf.json (una mappa SURF*) e ricollocazione.json
struct PosaMappa {
    std::vector<double> bbox;   // lat0, lat1, lon0, lon1
    std::string affidabilita;
    double larghezza_nm = 0, altezza_nm = 0;
    bool ricollocata = false;
    double jaccard = 0, metri_per_unita = 0;
    std::vector<double> centro_m, centro_lat_lon;
};
// heightmap.json di un teatro e la sua griglia (u16 dal .fdl del pacchetto)
struct Teatro {
    double lat_0 = 0, lon_0 = 0, centro_lat = 0, centro_lon = 0;
    int larghezza = 0, altezza = 0;
    double cella_m = 0, scala = 0, offset = 0;
    std::vector<std::uint16_t> valori;   // riga 0 = nord
};
// lon, lat (gradi) -> metri sulla proiezione azimutale equidistante del teatro (pyproj, always_xy)
using Proiezione = std::function<std::pair<double, double>(double lon, double lat)>;

struct IngressiScena {
    std::string id;                       // SCENE1A
    Byte tok, lza;                        // il bytecode e il .LZA decompresso
    std::map<std::string, PosaMappa> mappe;
    std::map<std::string, Teatro> teatri;
    std::map<std::string, std::string> traduzioni;   // id del paragrafo inglese -> italiano
    std::map<long long, std::string> tipi;           // tabella dei tipi d'unita' di GAME.EXE (DS:019A)
    std::set<std::string> classi_note;               // chiavi di data/motore/classi.toml
    std::map<std::string, double> pescaggi;          // pescaggio_m delle classi
    std::function<Proiezione(const Teatro&)> proiezione;   // vuota: solo le mappe senza georeferenza
};

std::string converti_scena(const IngressiScena& in);

// I paragrafi di una pagina del .LZA (tools/re/lza_testi.py): (tipo, inglese, id)
struct Paragrafo { std::string tipo, en, id; };
struct Pagina { std::string ruolo; int esito = 0; std::vector<Paragrafo> paragrafi; };
std::vector<Pagina> pagine_lza(const Byte& lza);

// La configurazione della scena nel .LZA (tok_schede.briefing): indice -> valore
std::map<int, int> configurazione_lza(const Byte& lza);

// La tabella dei tipi d'unita' di GAME.EXE (re/tok/tipi_unita.txt): indice -> nome
std::map<long long, std::string> tipi_unita(const Byte& immagine_game_exe);

// I kit delle missioni rapide (tools/rapide/estrai_kit.py) dalle missioni convertite SCENE1A e SCENE3B
std::string kit_usa(const std::string& scene1a);
std::string kit_urss(const std::string& scene3b);

}  // namespace m688::importatore::scena
