#include "importatore/copia_originale.hpp"
#include "nucleo/sistema.hpp"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iterator>
#include <set>
#include <stdexcept>
#include <system_error>

namespace fs = std::filesystem;

namespace m688::importatore {

namespace {

std::string maiuscolo(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

Byte leggi_file(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) throw std::runtime_error("non si legge " + p.string());
    return Byte(std::istreambuf_iterator<char>(f), {});
}

bool e_zip(const fs::path& p) {
    std::error_code ec;
    return fs::is_regular_file(p, ec) && maiuscolo(p.extension().string()) == ".ZIP";
}

// La cartella (sotto `c`, fino a `profondita` livelli) che contiene GAME.EXE; vuota se non c'e'
fs::path cartella_con_gioco(const fs::path& c, int profondita) {
    std::error_code ec;
    std::vector<fs::path> sotto;
    for (fs::directory_iterator it(c, fs::directory_options::skip_permission_denied, ec), fine; !ec && it != fine; it.increment(ec)) {
        std::error_code e2;
        if (it->is_regular_file(e2) && maiuscolo(it->path().filename().string()) == "GAME.EXE") return c;
        if (it->is_directory(e2) && !it->is_symlink(e2)) sotto.push_back(it->path());
    }
    if (profondita <= 0) return {};
    std::sort(sotto.begin(), sotto.end());
    for (const auto& s : sotto)
        if (auto t = cartella_con_gioco(s, profondita - 1); !t.empty()) return t;
    return {};
}

std::optional<CopiaOriginale> da_cartella(const fs::path& cartella) {
    const fs::path c = cartella_con_gioco(cartella, 3);
    if (c.empty()) return std::nullopt;
    CopiaOriginale copia;
    copia.origine = c;
    std::map<std::string, fs::path> nomi;
    std::error_code ec;
    for (fs::directory_iterator it(c, ec), fine; !ec && it != fine; it.increment(ec)) nomi[maiuscolo(it->path().filename().string())] = it->path();
    for (const auto& n : file_necessari()) {
        if (auto it = nomi.find(n); it != nomi.end()) copia.file[n] = leggi_file(it->second);
        else copia.mancanti.push_back(n);
    }
    return copia;
}

std::optional<CopiaOriginale> da_zip(const fs::path& zip) {
    const auto voci = leggi_zip(leggi_file(zip));
    // la cartella nello zip: quella di GAME.EXE (la meno profonda)
    std::optional<std::string> dentro;
    for (const auto& [nome, _] : voci) {
        const auto barra = nome.find_last_of('/');
        const std::string base = barra == std::string::npos ? nome : nome.substr(barra + 1);
        const std::string dir = barra == std::string::npos ? std::string{} : nome.substr(0, barra + 1);
        if (maiuscolo(base) == "GAME.EXE" && (!dentro || dir.size() < dentro->size())) dentro = dir;
    }
    if (!dentro) return std::nullopt;
    CopiaOriginale copia;
    copia.origine = zip;
    copia.dentro_zip = *dentro;
    std::map<std::string, const Byte*> nomi;
    for (const auto& [nome, dati] : voci)
        if (nome.size() > dentro->size() && nome.compare(0, dentro->size(), *dentro) == 0 && nome.find('/', dentro->size()) == std::string::npos)
            nomi[maiuscolo(nome.substr(dentro->size()))] = &dati;
    for (const auto& n : file_necessari()) {
        if (auto it = nomi.find(n); it != nomi.end()) copia.file[n] = *it->second;
        else copia.mancanti.push_back(n);
    }
    return copia;
}

}  // namespace

const Byte& CopiaOriginale::operator[](const std::string& nome) const {
    const auto it = file.find(nome);
    if (it == file.end()) throw std::runtime_error("manca " + nome + " nella copia del gioco");
    return it->second;
}

std::optional<CopiaOriginale> apri_copia(const fs::path& percorso) {
    std::error_code ec;
    if (e_zip(percorso)) return da_zip(percorso);
    if (fs::is_regular_file(percorso, ec)) return da_cartella(percorso.parent_path());   // per esempio GAME.EXE stesso
    if (fs::is_directory(percorso, ec)) return da_cartella(percorso);
    return std::nullopt;
}

std::vector<fs::path> cerca_copie(const std::vector<fs::path>& radici, int profondita) {
    std::vector<fs::path> trovate;
    std::set<fs::path> viste;
    auto aggiungi = [&](const fs::path& p) {
        std::error_code ec;
        const fs::path c = fs::weakly_canonical(p, ec);
        if (viste.insert(ec ? p : c).second) trovate.push_back(ec ? p : c);
    };
    std::function<void(const fs::path&, int)> visita = [&](const fs::path& c, int livello) {
        std::error_code ec;
        std::vector<fs::path> sotto;
        bool gioco = false, disco = false;   // una copia: GAME.EXE con DISK1.MLB accanto
        for (fs::directory_iterator it(c, fs::directory_options::skip_permission_denied, ec), fine; !ec && it != fine; it.increment(ec)) {
            std::error_code e2;
            const std::string nome = maiuscolo(it->path().filename().string());
            if (it->is_regular_file(e2)) {
                if (nome == "GAME.EXE") gioco = true;
                else if (nome == "DISK1.MLB") disco = true;
                else if (e_zip(it->path()) && nome.find("688") != std::string::npos && it->file_size(e2) < 64u * 1024 * 1024) {
                    try {
                        if (da_zip(it->path())) aggiungi(it->path());
                    } catch (const std::exception&) {   // zip rovinato: si ignora
                    }
                }
            } else if (it->is_directory(e2) && !it->is_symlink(e2) && nome.size() && nome[0] != '.') {
                sotto.push_back(it->path());
            }
        }
        if (gioco && disco) { aggiungi(c); return; }
        if (livello >= profondita) return;
        std::sort(sotto.begin(), sotto.end());
        for (const auto& s : sotto) visita(s, livello + 1);
    };
    for (const auto& r : radici) {
        std::error_code ec;
        if (fs::is_directory(r, ec)) visita(r, 0);
    }
    return trovate;
}

std::vector<fs::path> radici_di_ricerca() {
    std::vector<fs::path> r;
    if (const fs::path casa = cartella_casa(); !casa.empty()) {   // nucleo/sistema.hpp: $HOME, su Windows %USERPROFILE%
        for (const char* s : {"Games", "games", "dosbox", ".dosbox", "Scaricati", "Downloads", "Documenti", "Documents"}) r.push_back(casa / s);
#ifdef _WIN32
        r.push_back(casa / "Desktop");
#endif
        r.push_back(casa);
    }
#ifdef _WIN32
    // come /media su Linux: i dischi diversi da C: interi; su C: solo le cartelle dei giochi (C:\Windows e' troppo grande)
    for (const char* s : {"C:\\GOG Games", "C:\\Games", "C:\\DOSBox", "C:\\DOSGAMES", "C:\\688"}) r.emplace_back(s);
    const unsigned long dischi = GetLogicalDrives();
    for (char d = 'D'; d <= 'Z'; ++d)
        if (dischi & (1ul << (d - 'A'))) {
            const std::string radice = std::string(1, d) + ":\\";
            const UINT tipo = GetDriveTypeA(radice.c_str());
            if (tipo == DRIVE_FIXED || tipo == DRIVE_REMOVABLE) r.emplace_back(radice);
        }
#elif defined(__APPLE__)
    // macOS: i dischi esterni e le immagini montate stanno in /Volumes; le app (Boxer, DOSBox) in /Applications
    r.emplace_back("/Volumes");
    r.emplace_back("/Applications");
#else
    r.emplace_back("/media");
    r.emplace_back("/run/media");
#endif
    return r;
}

}  // namespace m688::importatore
