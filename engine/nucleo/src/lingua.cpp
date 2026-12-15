#include "nucleo/lingua.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <set>
#include <sstream>
#include <unordered_map>

namespace m688 {

namespace {

std::atomic<Lingua> lingua_scelta{Lingua::it};

struct Catalogo {
    std::unordered_map<std::string, std::string> voci;   // chiave: contesto \x04 italiano, o solo italiano
    std::set<std::string> mancanti;
    std::mutex mutex_mancanti;
    bool registra = std::getenv("M688_LINGUA_MANCANTI") != nullptr;
    ~Catalogo() {
        if (!registra || mancanti.empty()) return;
        std::fprintf(stderr, "lingua: %zu chiavi senza inglese\n", mancanti.size());
        for (const auto& m : mancanti) std::fprintf(stderr, "  %s\n", m.c_str());
    }
};

Catalogo& catalogo() {
    static Catalogo c;
    return c;
}

std::string chiave(std::string_view contesto, std::string_view italiano) {
    if (contesto.empty()) return std::string(italiano);
    std::string k(contesto);
    k += '\x04';
    k += italiano;
    return k;
}

std::string decodifica(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            const char c = s[i + 1];
            if (c == 'n') { out += '\n'; ++i; continue; }
            if (c == 't') { out += '\t'; ++i; continue; }
            if (c == '\\') { out += '\\'; ++i; continue; }
        }
        out += s[i];
    }
    return out;
}

void segna_mancante(std::string_view contesto, std::string_view italiano) {
    auto& c = catalogo();
    if (!c.registra || italiano.empty()) return;
    std::lock_guard<std::mutex> g(c.mutex_mancanti);
    c.mancanti.insert(contesto.empty() ? std::string(italiano) : std::string(contesto) + " | " + std::string(italiano));
}

}  // namespace

Lingua lingua() { return lingua_scelta.load(std::memory_order_relaxed); }
void imposta_lingua(Lingua l) { lingua_scelta.store(l, std::memory_order_relaxed); }

bool lingua_da_nome(std::string_view nome, Lingua& out) {
    std::string n;
    for (char c : nome) n += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (n == "it" || n == "ita" || n == "italiano" || n == "italian") return out = Lingua::it, true;
    if (n == "en" || n == "eng" || n == "inglese" || n == "english") return out = Lingua::en, true;
    return false;
}

const char* nome_lingua(Lingua l) { return l == Lingua::en ? "en" : "it"; }

std::size_t carica_catalogo_testo(std::string_view testo) {
    auto& c = catalogo();
    std::size_t lette = 0;
    std::size_t a = 0;
    while (a < testo.size()) {
        auto b = testo.find('\n', a);
        if (b == std::string_view::npos) b = testo.size();
        std::string_view riga = testo.substr(a, b - a);
        a = b + 1;
        if (!riga.empty() && riga.back() == '\r') riga.remove_suffix(1);
        if (riga.empty() || riga[0] == '#') continue;
        const auto t1 = riga.find('\t');
        if (t1 == std::string_view::npos || t1 == 0) continue;
        const auto t2 = riga.find('\t', t1 + 1);
        const std::string it = decodifica(riga.substr(0, t1));
        const std::string en = decodifica(riga.substr(t1 + 1, t2 == std::string_view::npos ? std::string_view::npos : t2 - t1 - 1));
        const std::string_view ctx = t2 == std::string_view::npos ? std::string_view{} : riga.substr(t2 + 1);
        ++lette;
        if (en.empty()) continue;
        auto [p, nuova] = c.voci.try_emplace(chiave(ctx, it), en);
        (void)p;
        (void)nuova;
    }
    return lette;
}

std::size_t carica_catalogo(const std::filesystem::path& cartella) {
    std::error_code e;
    if (!std::filesystem::is_directory(cartella, e)) return 0;
    std::vector<std::filesystem::path> file;
    for (const auto& v : std::filesystem::directory_iterator(cartella, e))
        if (v.path().extension() == ".tsv") file.push_back(v.path());
    std::sort(file.begin(), file.end());
    std::size_t n = 0;
    for (const auto& f : file) {
        std::ifstream in(f, std::ios::binary);
        std::ostringstream s;
        s << in.rdbuf();
        n += carica_catalogo_testo(s.str());
    }
    return n;
}

void svuota_catalogo() {
    auto& c = catalogo();
    c.voci.clear();
    std::lock_guard<std::mutex> g(c.mutex_mancanti);
    c.mancanti.clear();
}

std::size_t voci_catalogo() { return catalogo().voci.size(); }

const std::string* cerca_inglese(std::string_view italiano, std::string_view contesto) {
    const auto& v = catalogo().voci;
    if (!contesto.empty()) {
        const auto i = v.find(chiave(contesto, italiano));
        if (i != v.end()) return &i->second;
    }
    const auto i = v.find(std::string(italiano));
    return i == v.end() ? nullptr : &i->second;
}

const char* tr(const char* italiano) {
    if (!inglese() || !italiano || !*italiano) return italiano;
    if (const auto* en = cerca_inglese(italiano)) return en->c_str();
    segna_mancante({}, italiano);
    return italiano;
}

std::string tr(const std::string& italiano) {
    if (!inglese() || italiano.empty()) return italiano;
    if (const auto* en = cerca_inglese(italiano)) return *en;
    segna_mancante({}, italiano);
    return italiano;
}

std::string tr(std::string_view italiano) { return tr(std::string(italiano)); }

const char* trc(const char* contesto, const char* italiano) {
    if (!inglese() || !italiano || !*italiano) return italiano;
    if (const auto* en = cerca_inglese(italiano, contesto ? contesto : "")) return en->c_str();
    segna_mancante(contesto ? contesto : "", italiano);
    return italiano;
}

std::string trc(const char* contesto, const std::string& italiano) {
    if (!inglese() || italiano.empty()) return italiano;
    if (const auto* en = cerca_inglese(italiano, contesto ? contesto : "")) return *en;
    segna_mancante(contesto ? contesto : "", italiano);
    return italiano;
}

std::vector<std::string> chiavi_mancanti() {
    auto& c = catalogo();
    std::lock_guard<std::mutex> g(c.mutex_mancanti);
    return {c.mancanti.begin(), c.mancanti.end()};
}

std::string bil(const std::string& it, const std::string& en) { return inglese() && !en.empty() ? en : it; }

std::string componi(std::string_view m, const std::vector<std::string>& a) {
    std::string out;
    out.reserve(m.size() + 16);
    std::size_t prossimo = 0;
    for (std::size_t i = 0; i < m.size(); ++i) {
        if (m[i] == '{' && i + 1 < m.size()) {
            if (m[i + 1] == '}') {
                if (prossimo < a.size()) out += a[prossimo];
                ++prossimo;
                ++i;
                continue;
            }
            if (i + 2 < m.size() && std::isdigit(static_cast<unsigned char>(m[i + 1])) && m[i + 2] == '}') {
                const std::size_t k = static_cast<std::size_t>(m[i + 1] - '0');
                if (k < a.size()) out += a[k];
                i += 2;
                continue;
            }
        }
        out += m[i];
    }
    return out;
}

std::string id_mostrato(std::string_view id, const char* contesto, bool spazi) {
    std::string out;
    if (inglese())   // prima l'id intero (petroliera_costiera -> coastal tanker), poi parola per parola
        if (const auto* en = cerca_inglese(id, contesto ? contesto : "")) {
            for (const char c : *en) out += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            return out;
        }
    std::size_t a = 0;
    while (a <= id.size()) {
        auto b = id.find('_', a);
        if (b == std::string_view::npos) b = id.size();
        std::string parola(id.substr(a, b - a));
        if (inglese() && !parola.empty()) parola = trc(contesto, parola);
        out += parola;
        if (b < id.size()) out += spazi ? ' ' : '_';
        a = b + 1;
    }
    for (char& c : out) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return out;
}

std::string num(double v, int cifre) {
    char b[64];
    std::snprintf(b, sizeof b, "%.*f", std::max(0, cifre), v);
    std::string s = b;
    if (!inglese())
        for (char& c : s)
            if (c == '.') c = ',';
    return s;
}

std::string decimali(std::string s) {
    if (!inglese()) return s;
    for (std::size_t i = 1; i + 1 < s.size(); ++i)
        if (s[i] == ',' && std::isdigit(static_cast<unsigned char>(s[i - 1])) && std::isdigit(static_cast<unsigned char>(s[i + 1])))
            s[i] = '.';
    return s;
}

}  // namespace m688
