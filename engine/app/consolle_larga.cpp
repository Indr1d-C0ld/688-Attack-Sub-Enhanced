#include "consolle_larga.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace m688 {

ConsolleLarga ConsolleLarga::carica(const std::string& percorso, const std::vector<std::uint8_t>& indici) {
    std::ifstream in(percorso, std::ios::binary);
    if (!in) throw std::runtime_error("consolle: non trovo " + percorso);
    const std::vector<unsigned char> d((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::size_t o = 0;
    const auto serve = [&](std::size_t n) {
        if (n > d.size() - o) throw std::runtime_error("consolle: file troncato " + percorso);
    };
    const auto u16 = [&] {
        serve(2);
        const int v = d[o] | (d[o + 1] << 8);
        o += 2;
        return v;
    };
    serve(4);
    if (std::string(d.begin(), d.begin() + 4) != "CON1") throw std::runtime_error("consolle: formato sconosciuto " + percorso);
    o = 4;
    ConsolleLarga c;
    c.w_ = u16();
    c.h_ = u16();
    c.primo_ = u16();
    const int n = u16();
    if (c.w_ <= 0 || c.h_ <= 0 || n <= 0 || c.primo_ + n > 256) throw std::runtime_error("consolle: misure non valide " + percorso);
    serve(static_cast<std::size_t>(n) * 3);
    if (!indici.empty() && indici.size() < static_cast<std::size_t>(n)) throw std::runtime_error("consolle: troppi colori in " + percorso);
    std::array<std::uint8_t, 256> dove{};   // dagli indici del file a quelli della palette
    for (int i = 0; i < n; ++i, o += 3) {
        c.rgb_.push_back({d[o], d[o + 1], d[o + 2]});
        c.indici_.push_back(indici.empty() ? static_cast<std::uint8_t>(c.primo_ + i) : indici[static_cast<std::size_t>(i)]);
        dove[static_cast<std::size_t>(c.primo_ + i)] = c.indici_.back();
    }
    const int pezzi = u16();
    for (int i = 0; i < pezzi; ++i) {
        serve(1);
        const std::size_t lungo = d[o++];
        serve(lungo);
        const std::string nome(d.begin() + static_cast<std::ptrdiff_t>(o), d.begin() + static_cast<std::ptrdiff_t>(o + lungo));
        o += lungo;
        Pezzo p;
        p.x = u16();
        p.y = u16();
        p.w = u16();
        p.h = u16();
        const std::size_t quanti = static_cast<std::size_t>(p.w) * static_cast<std::size_t>(p.h);
        serve(quanti);
        if (p.x + p.w > c.w_ || p.y + p.h > c.h_) throw std::runtime_error("consolle: pezzo fuori dallo sfondo: " + nome);
        p.indici.assign(d.begin() + static_cast<std::ptrdiff_t>(o), d.begin() + static_cast<std::ptrdiff_t>(o + quanti));
        for (auto& q : p.indici) q = dove[q];
        o += quanti;
        c.pezzi_[nome] = std::move(p);
    }
    const Pezzo* s = c.pezzo("sfondo");
    if (!s || s->w != c.w_ || s->h != c.h_) throw std::runtime_error("consolle: manca lo sfondo intero in " + percorso);
    return c;
}

void ConsolleLarga::applica(Palette& p) const {
    for (std::size_t i = 0; i < rgb_.size(); ++i) p.imposta(indici_[i], rgb_[i][0], rgb_[i][1], rgb_[i][2]);
}

const ConsolleLarga::Pezzo* ConsolleLarga::pezzo(const std::string& nome) const {
    const auto it = pezzi_.find(nome);
    return it == pezzi_.end() ? nullptr : &it->second;
}

void ConsolleLarga::posa(Tela& t, const std::string& nome, int dx, int dy) const {
    const Pezzo* p = pezzo(nome);
    if (!p) return;
    const int px = p->x + dx, py = p->y + dy, w = std::min(p->w, t.larghezza() - px);
    if (w <= 0 || px < 0 || py < 0) return;
    for (int y = 0; y < p->h && py + y < t.altezza(); ++y) {
        const std::uint8_t* da = p->indici.data() + static_cast<std::size_t>(y) * static_cast<std::size_t>(p->w);
        std::uint8_t* a = t.riga(py + y) + px;
        for (int x = 0; x < w; ++x)
            if (da[x]) a[x] = da[x];
    }
}

const std::array<std::uint8_t, 256>& ConsolleLarga::mescola(Rgb inchiostro, double forza) const {
    const auto f = static_cast<std::uint32_t>(std::lround(std::clamp(forza, 0.0, 1.0) * 63.0));
    const std::uint32_t chiave = (f << 24) | (std::uint32_t{inchiostro[0]} << 16) | (std::uint32_t{inchiostro[1]} << 8) | inchiostro[2];
    if (const auto it = mescole_.find(chiave); it != mescole_.end()) return it->second;
    std::array<std::uint8_t, 256> v{};
    for (std::size_t i = 0; i < 256; ++i) v[i] = static_cast<std::uint8_t>(i);
    const double a = f / 63.0;
    for (std::size_t i = 0; i < rgb_.size(); ++i) {
        std::array<double, 3> voluto{};
        for (std::size_t k = 0; k < 3; ++k) voluto[k] = rgb_[i][k] * (1.0 - a) + inchiostro[k] * a;
        std::size_t meglio = i;
        double dmin = 1e18;
        for (std::size_t j = 0; j < rgb_.size(); ++j) {   // l'occhio pesa di piu' il verde e meno il blu
            const double dr = rgb_[j][0] - voluto[0], dg = rgb_[j][1] - voluto[1], db = rgb_[j][2] - voluto[2];
            const double q = 0.30 * dr * dr + 0.55 * dg * dg + 0.15 * db * db;
            if (q < dmin) dmin = q, meglio = j;
        }
        v[indici_[i]] = indici_[meglio];
    }
    return mescole_.emplace(chiave, v).first->second;
}

void ConsolleLarga::tingi(Tela& t, int x, int y, Rgb inchiostro, double forza) const {
    if (x < 0 || y < 0 || x >= t.larghezza() || y >= t.altezza()) return;
    std::uint8_t& q = t.riga(y)[x];
    q = mescola(inchiostro, forza)[q];
}

void ConsolleLarga::incidi(Tela& t, const Font& f, int x, int y, const std::string& s, Rgb inchiostro, double forza) const {
    const int w = f.larghezza(s, 1, f.spazio_predefinito()) + 4, h = f.righe() + 4;
    Tela m(w, h);   // la maschera del testo: 1 l'estremita' ammorbidita, 2 e 3 il tratto
    m.riempi(0);
    f.scrivi_toni(m, 1, 1, s, {1, 2, 3}, 1, f.spazio_predefinito());
    const auto &pieno = mescola(inchiostro, forza), &mezzo = mescola(inchiostro, forza * 0.40);
    for (int j = 0; j < h; ++j) {
        const int py = y + j - 1;
        if (py < 0 || py >= t.altezza()) continue;
        std::uint8_t* riga = t.riga(py);
        for (int i = 0; i < w; ++i) {
            const int px = x + i - 1, v = m.at(i, j);
            if (v && px >= 0 && px < t.larghezza()) riga[px] = (v > 1 ? pieno : mezzo)[riga[px]];
        }
    }
}

}  // namespace m688
