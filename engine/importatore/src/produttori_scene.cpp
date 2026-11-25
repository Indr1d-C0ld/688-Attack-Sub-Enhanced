// Tappa B dell'importatore: i 22 scenari SCENE*.lua (dai .TOK e .LZA di DISK1.MLB) e i due kit delle missioni rapide.
// I dati del progetto vengono dalle ricette (posa_scene.toml, scene_traduzioni.tsv) e dal pacchetto (classi.toml, i
// fondali dei teatri in teatri/*.fdl).

#include "importatore/produttori_scene.hpp"

#include "importatore/produttori_base.hpp"
#include "nucleo/inflate.hpp"
#include "scena_lua.hpp"

#include <toml.hpp>

#include <fstream>
#include <iterator>
#include <mutex>
#include <stdexcept>

namespace fs = std::filesystem;

namespace m688::importatore {

namespace {

Byte leggi(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) throw std::runtime_error("non si legge " + p.string());
    return Byte(std::istreambuf_iterator<char>(f), {});
}

std::uint32_t u32(const Byte& d, std::size_t p) {
    if (p + 4 > d.size()) throw std::runtime_error("fdl troncato");
    return d[p] | (d[p + 1] << 8) | (d[p + 2] << 16) | (std::uint32_t{d[p + 3]} << 24);
}

// I valori u16 di un .fdl (tools/pipeline/carta_epoca.py, scrivi_fdl): scarti dalla predizione a piano, byte bassi e alti
std::vector<std::uint16_t> valori_fdl(const fs::path& p, int larghezza, int altezza) {
    const Byte d = leggi(p);
    if (d.size() < 22 || std::string(d.begin(), d.begin() + 4) != "FDL2") throw std::runtime_error(p.string() + ": non e' un FDL2");
    const int w = d[4] | (d[5] << 8), h = d[6] | (d[7] << 8);
    if (w != larghezza || h != altezza) throw std::runtime_error(p.string() + ": griglia diversa da quella della ricetta");
    const std::size_t n = static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
    const std::uint32_t compressi = u32(d, 20);
    if (24 + std::size_t{compressi} > d.size()) throw std::runtime_error(p.string() + ": dati troncati");
    const auto r = interno::inflate(d.data() + 24, compressi, 2 * n);
    std::vector<std::uint16_t> v(n);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const std::size_t i = static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x);
            const int a = x > 0 ? v[i - 1] : 0, b = y > 0 ? v[i - static_cast<std::size_t>(w)] : 0;
            const int dd = (x > 0 && y > 0) ? v[i - static_cast<std::size_t>(w) - 1] : 0;
            const int res = r[i] | (r[n + i] << 8);
            v[i] = static_cast<std::uint16_t>((res + a + b - dd) & 0xffff);
        }
    return v;
}

std::vector<double> lista(const toml::node_view<const toml::node>& n) {
    std::vector<double> v;
    if (const auto* a = n.as_array())
        for (const auto& x : *a) v.push_back(x.value<double>().value());
    return v;
}

// Gli ingressi comuni a tutte le scene, letti una volta per importazione
struct Contesto {
    scena::IngressiScena base;
    std::map<std::string, Byte> disco1;
    std::map<std::string, std::string> fatte;   // SCENE1A -> testo, per i kit
    std::mutex m;
};

std::shared_ptr<Contesto> contesto(const CopiaOriginale& c, const Ricette& r) {
    auto x = std::make_shared<Contesto>();
    const fs::path dati = r.cartella.parent_path();   // data/motore
    const auto t = toml::parse_file((r.cartella / "posa_scene.toml").string());
    if (const auto* mappe = t["mappe"].as_table())
        for (const auto& [k, v] : *mappe) {
            const toml::node_view<const toml::node> n{v};
            scena::PosaMappa p;
            p.bbox = lista(n["bbox"]);
            p.affidabilita = n["affidabilita"].value_or(std::string{});
            p.larghezza_nm = n["larghezza_nm"].value_or(0.0);
            p.altezza_nm = n["altezza_nm"].value_or(0.0);
            if (n["ricollocazione"]) {
                p.ricollocata = true;
                p.jaccard = n["ricollocazione"]["jaccard"].value_or(0.0);
                p.metri_per_unita = n["ricollocazione"]["metri_per_unita"].value_or(0.0);
                p.centro_m = lista(n["ricollocazione"]["centro_m"]);
                p.centro_lat_lon = lista(n["ricollocazione"]["centro_lat_lon"]);
            }
            x->base.mappe[std::string(k.str())] = p;
        }
    if (const auto* teatri = t["teatri"].as_table())
        for (const auto& [k, v] : *teatri) {
            const toml::node_view<const toml::node> n{v};
            scena::Teatro te;
            te.lat_0 = n["lat_0"].value_or(0.0);
            te.lon_0 = n["lon_0"].value_or(0.0);
            te.centro_lat = n["centro_lat"].value_or(0.0);
            te.centro_lon = n["centro_lon"].value_or(0.0);
            te.larghezza = static_cast<int>(n["larghezza"].value_or(std::int64_t{0}));
            te.altezza = static_cast<int>(n["altezza"].value_or(std::int64_t{0}));
            te.cella_m = n["cella_m"].value_or(0.0);
            te.scala = n["scala"].value_or(0.0);
            te.offset = n["offset"].value_or(0.0);
            const std::string nome(k.str());
            te.valori = valori_fdl(dati / "teatri" / (nome + ".fdl"), te.larghezza, te.altezza);
            x->base.teatri[nome] = std::move(te);
        }
    {
        std::ifstream f(r.cartella / "scene_traduzioni.tsv");
        if (!f) throw std::runtime_error("manca la ricetta scene_traduzioni.tsv");
        std::string riga;
        while (std::getline(f, riga)) {
            if (riga.empty() || riga[0] == '#') continue;
            const auto tab = riga.find('\t');
            if (tab == std::string::npos) throw std::runtime_error("scene_traduzioni.tsv: riga senza TAB");
            x->base.traduzioni[riga.substr(0, tab)] = riga.substr(tab + 1);
        }
    }
    const auto classi = toml::parse_file((dati / "classi.toml").string());
    for (const auto& [k, v] : classi) {
        x->base.classi_note.insert(std::string(k.str()));
        if (const auto* tb = v.as_table())
            if (const auto p = (*tb)["pescaggio_m"].value<double>()) x->base.pescaggi[std::string(k.str())] = *p;
    }
    x->base.tipi = scena::tipi_unita(immagine_game_exe(c));
    x->base.proiezione = proiezione_teatro();
    x->disco1 = leggi_mlb(c["DISK1.MLB"]);
    return x;
}

std::string converti(Contesto& x, const std::string& sc) {
    {
        std::lock_guard<std::mutex> l(x.m);
        if (const auto it = x.fatte.find(sc); it != x.fatte.end()) return it->second;
    }
    scena::IngressiScena in = x.base;
    in.id = sc;
    const auto tok = x.disco1.find(sc + ".TOK"), lza = x.disco1.find(sc + ".LZA");
    if (tok == x.disco1.end() || lza == x.disco1.end()) throw std::runtime_error("manca " + sc + " in DISK1.MLB");
    in.tok = tok->second;
    in.lza = decomprimi_lzw(lza->second);
    std::string testo = scena::converti_scena(in);
    std::lock_guard<std::mutex> l(x.m);
    x.fatte[sc] = testo;
    return testo;
}

}  // namespace

const std::vector<std::string>& scene_originali() {
    static const std::vector<std::string> s{"SCENE0A", "SCENE1A", "SCENE1B", "SCENE1C", "SCENE2A", "SCENE2B", "SCENE2C", "SCENE3B",
                                            "SCENE4A", "SCENE5A", "SCENE5B", "SCENE5C", "SCENE6A", "SCENE7A", "SCENE7B", "SCENE7C",
                                            "SCENE8A", "SCENE8B", "SCENE8C", "SCENE9A", "SCENE9B", "SCENE9C"};
    return s;
}

std::vector<Produttore> produttori_scene() {
    // il contesto si legge al primo passo che lo usa e vale per tutta l'importazione (la lista si rifa' a ogni importa)
    auto cache = std::make_shared<std::shared_ptr<Contesto>>();
    auto ctx = [cache](const CopiaOriginale& c, const Ricette& r) -> Contesto& {
        if (!*cache) *cache = contesto(c, r);
        return **cache;
    };
    std::vector<Produttore> p;
    for (const auto& sc : scene_originali()) {
        const std::string u = "missioni/" + sc + ".lua";
        p.push_back({"scenario " + sc, {u}, [ctx, sc, u](const CopiaOriginale& c, const Ricette& r) {
                         const std::string t = converti(ctx(c, r), sc);
                         return Prodotti{{u, Byte(t.begin(), t.end())}};
                     }});
    }
    p.push_back({"kit delle missioni rapide", {"motore/missioni_rapide/kit_usa.lua", "motore/missioni_rapide/kit_urss.lua"},
                 [ctx](const CopiaOriginale& c, const Ricette& r) {
                     Contesto& x = ctx(c, r);
                     const std::string a = scena::kit_usa(converti(x, "SCENE1A")), b = scena::kit_urss(converti(x, "SCENE3B"));
                     return Prodotti{{"motore/missioni_rapide/kit_usa.lua", Byte(a.begin(), a.end())},
                                     {"motore/missioni_rapide/kit_urss.lua", Byte(b.begin(), b.end())}};
                 }});
    return p;
}

}  // namespace m688::importatore
