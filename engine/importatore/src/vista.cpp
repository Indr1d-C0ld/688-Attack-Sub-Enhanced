#include "importatore/vista.hpp"

#include "importatore/importatore.hpp"
#include "nucleo/sistema.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <random>
#include <sstream>
#include <set>
#include <system_error>
#include <thread>

namespace fs = std::filesystem;

namespace m688::importatore {

const std::vector<std::string>& file_fondamentali() {
    // palette, font e messaggi servono a ogni schermata; i kit delle rapide li carica anche il menu (carica_dati_scenario)
    static const std::vector<std::string> f{"motore/palette/giorno.pal", "motore/palette/notte.pal", "motore/font/originale.fnt",
                                            "motore/testi/messaggi_bordo.tsv", "motore/missioni_rapide/kit_usa.lua",
                                            "motore/missioni_rapide/kit_urss.lua"};
    return f;
}

bool StatoOriginale::giocabile() const {
    for (const auto& f : file_fondamentali())
        if (std::find(mancanti.begin(), mancanti.end(), f) != mancanti.end()) return false;
    return true;
}

StatoOriginale stato_originale(const fs::path& dati_pacchetto, const fs::path& importati) {
    StatoOriginale s;
    std::error_code ec;
    const fs::path ricette = dati_pacchetto / "motore" / "importazione";
    std::vector<std::string> attesi;
    if (fs::exists(ricette / "attesi.toml", ec)) {
        try {
            for (const auto& a : carica_ricette(ricette).attesi) attesi.push_back(a.percorso);
            s.ricette = true;
        } catch (const std::exception&) {
            s.ricette = false;
        }
    }
    if (!s.ricette) attesi = file_fondamentali();   // pacchetto senza ricette: si guarda almeno l'essenziale
    for (const auto& a : attesi) {
        if (fs::is_regular_file(dati_pacchetto / a, ec)) s.nel_pacchetto.push_back(a);
        else if (!importati.empty() && fs::is_regular_file(importati / a, ec)) s.importati.push_back(a);
        else s.mancanti.push_back(a);
    }
    return s;
}

namespace {

// Un elemento della vista che rimanda a `origine`. Linux: un collegamento simbolico (file o cartella). Windows
// (docs/32_windows.md): i collegamenti simbolici vogliono i diritti d'amministratore o la modalita' sviluppatore, quindi
// le cartelle si rifanno vere e i file sono collegamenti fisici (hard link), o copie se l'origine e' su un altro disco
void collega(const fs::path& origine, const fs::path& destinazione) {
#ifdef _WIN32
    if (fs::is_directory(origine)) {
        fs::create_directories(destinazione);
        for (const auto& e : fs::directory_iterator(origine)) collega(e.path(), destinazione / e.path().filename());
        return;
    }
    std::error_code ec;
    fs::create_hard_link(origine, destinazione, ec);
    if (ec) fs::copy_file(origine, destinazione, fs::copy_options::overwrite_existing);
#else
    fs::create_symlink(origine, destinazione);
#endif
}

// Specchia `sorgente` in `destinazione`: le cartelle che contengono un file importato si rifanno vere, il resto e'
// un collegamento. `importati` sono i percorsi relativi a `base` dei file da prendere da `cartella_importati`
void specchia(const fs::path& sorgente, const fs::path& destinazione, const fs::path& rel, const std::set<std::string>& importati,
              const fs::path& cartella_importati) {
    fs::create_directories(destinazione);
    std::set<std::string> fatti;
    std::error_code ec;
    if (fs::is_directory(sorgente, ec))
        for (const auto& e : fs::directory_iterator(sorgente)) {
            const std::string nome = e.path().filename().string();
            const fs::path r = rel / nome;
            const std::string rs = r.generic_string();
            fatti.insert(nome);
            bool contiene = false;
            for (const auto& i : importati)
                if (i.size() > rs.size() && i.compare(0, rs.size(), rs) == 0 && i[rs.size()] == '/') { contiene = true; break; }
            if (contiene && e.is_directory()) specchia(e.path(), destinazione / nome, r, importati, cartella_importati);
            else collega(fs::absolute(e.path()), destinazione / nome);
        }
    // i file e le cartelle importati di questo livello che il pacchetto non ha
    for (const auto& i : importati) {
        const std::string rs = rel.generic_string();
        const std::string pref = rs.empty() ? std::string{} : rs + "/";
        if (i.compare(0, pref.size(), pref) != 0) continue;
        const std::string resto = i.substr(pref.size());
        const auto barra = resto.find('/');
        const std::string nome = resto.substr(0, barra);
        if (fatti.count(nome)) continue;
        fatti.insert(nome);
        if (barra == std::string::npos) collega(fs::absolute(cartella_importati / i), destinazione / nome);
        else specchia(sorgente / nome, destinazione / nome, rel / nome, importati, cartella_importati);
    }
}

// Che cosa c'e' nei dati del pacchetto: nome, misura e data di ogni file. Chi estrae la versione nuova sopra la vecchia,
// nella stessa cartella, deve avere una vista nuova: le cartelle miste sono elenchi fatti una volta, e su Windows i file
// collegati (hard link) restano quelli di prima. La somma non dipende dall'ordine in cui il disco elenca i file
std::string impronta_dati(const fs::path& dati) {
    std::uint64_t somma = 0, quanti = 0;
    std::error_code ec;
    for (fs::recursive_directory_iterator i(dati, fs::directory_options::skip_permission_denied, ec), fine; !ec && i != fine; i.increment(ec)) {
        std::error_code e1, e2, e3;
        if (!i->is_regular_file(e1)) continue;
        const auto misura = i->file_size(e2);
        const auto data = i->last_write_time(e3);
        std::uint64_t h = 14695981039346656037ULL;   // FNV-1a a 64 bit
        const auto mescola = [&h](std::uint64_t v) { for (int b = 0; b < 8; ++b, v >>= 8) h = (h ^ (v & 0xff)) * 1099511628211ULL; };
        for (const char c : i->path().lexically_relative(dati).generic_string()) h = (h ^ static_cast<unsigned char>(c)) * 1099511628211ULL;
        mescola(e2 ? 0 : static_cast<std::uint64_t>(misura));
        mescola(e3 ? 0 : static_cast<std::uint64_t>(data.time_since_epoch().count()));
        somma += h;
        ++quanti;
    }
    return std::to_string(quanti) + " " + std::to_string(somma);
}

}  // namespace

std::optional<fs::path> prepara_vista(const fs::path& dati_pacchetto, const fs::path& importati, std::string* errore) {
    const StatoOriginale s = stato_originale(dati_pacchetto, importati);
    if (s.importati.empty()) return std::nullopt;   // niente da aggiungere: il pacchetto basta (o manca tutto)
    const fs::path vista = importati / "vista";
    try {
        std::error_code ec;
        // la firma: da dove viene la vista. Uguale: si riusa (piu' processi insieme, come le serie della sandbox, non la
        // rifanno). Diversa (pacchetto spostato o aggiornato, nuova importazione): si rifa' a parte e si scambia con una rinomina
        std::ostringstream f;
        f << fs::absolute(dati_pacchetto).lexically_normal().string() << "\n" << impronta_dati(dati_pacchetto) << "\n";
        const auto t = fs::last_write_time(importati / "importazione.toml", ec);
        f << (ec ? 0LL : static_cast<long long>(t.time_since_epoch().count())) << "\n";
        for (const auto& i : s.importati) f << i << "\n";
        const std::string firma = f.str();
        const auto pronta = [&] {
            std::ifstream in(vista / ".firma");
            const std::string scritta((std::istreambuf_iterator<char>(in)), {});
            return in && scritta == firma;
        };
        if (pronta()) return vista;
        const std::string pid = std::to_string(id_processo()) + "." + std::to_string(std::random_device{}());
        const fs::path nuova = importati / ("vista.nuova." + pid), vecchia = importati / ("vista.vecchia." + pid);
        fs::remove_all(nuova, ec);   // i collegamenti si tolgono senza toccare cio' a cui puntano
        const std::set<std::string> imp(s.importati.begin(), s.importati.end());
        specchia(dati_pacchetto, nuova, fs::path{}, imp, importati);
        std::ofstream(nuova / ".firma") << firma;
        if (pronta()) {   // mentre si preparava, un altro processo l'ha rifatta uguale: vale la sua, senza scambi inutili
            fs::remove_all(nuova, ec);
            return vista;
        }
        fs::rename(vista, vecchia, ec);
        fs::rename(nuova, vista, ec);
        if (ec) fs::remove_all(nuova, ec);
        fs::remove_all(vecchia, ec);
        // un altro processo puo' essere fra le sue due rinomine, e per un istante la vista non c'e': si aspetta la sua
        for (int k = 0; k < 100; ++k) {
            if (pronta()) return vista;
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        throw std::runtime_error("vista non pronta");
    } catch (const std::exception& e) {
        if (errore) *errore = e.what();
        return std::nullopt;
    }
}

}  // namespace m688::importatore
