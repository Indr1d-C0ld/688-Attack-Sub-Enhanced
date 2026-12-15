// Tappa A dell'importatore: palette, schermate dei titoli, font, campioni .T e messaggi di bordo. Rifa' cio' che
// tools/pipeline/esporta_motore.py (esporta_palette, esporta_schermate, esporta_font, esporta_testi) e
// tools/pipeline/suoni_classici.py scrivono in data/motore, leggendo la copia del giocatore.

#include "importatore/produttori_base.hpp"

#include "importatore/impronte.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <stdexcept>

namespace m688::importatore {

namespace {

constexpr std::size_t DS = 0x13060;   // segmento dati di GAME.EXE nell'immagine (tools/re/cls_layout.py)

Byte da_testo(const std::string& s) { return Byte(s.begin(), s.end()); }

std::uint16_t u16(const Byte& d, std::size_t p) {
    if (p + 2 > d.size()) throw std::runtime_error("GAME.EXE: lettura oltre l'immagine");
    return static_cast<std::uint16_t>(d[p] | (d[p + 1] << 8));
}

const Byte& voce(const std::map<std::string, Byte>& mlb, const std::string& nome, const char* archivio) {
    const auto it = mlb.find(nome);
    if (it == mlb.end()) throw std::runtime_error(std::string("manca ") + nome + " in " + archivio);
    return it->second;
}

Byte immagine_img(int w, int h, const std::uint8_t* px) {
    Byte o{'I', 'M', 'G', '1', static_cast<std::uint8_t>(w & 0xff), static_cast<std::uint8_t>(w >> 8),
           static_cast<std::uint8_t>(h & 0xff), static_cast<std::uint8_t>(h >> 8)};
    o.insert(o.end(), px, px + static_cast<std::size_t>(w) * static_cast<std::size_t>(h));
    return o;
}

Byte palette_768(const Byte& p) {
    Byte o(p.begin(), p.begin() + static_cast<std::ptrdiff_t>(std::min<std::size_t>(p.size(), 768)));
    o.resize(768, 0);
    return o;
}

// Colori degli effetti nei posti liberi (magenta 255,0,202) della palette, come COLORI_EFFETTI di esporta_motore.py
constexpr std::array<std::array<int, 4>, 7> COLORI_EFFETTI{{
    {190, 120, 24, 0}, {192, 255, 250, 190}, {193, 78, 40, 22}, {194, 150, 72, 30},
    {196, 96, 80, 54}, {197, 146, 124, 84}, {198, 62, 52, 44}}};

Byte palette_con_effetti(const Byte& originale, const char* nome) {
    if (originale.size() != 768) throw std::runtime_error(std::string(nome) + ": non sono 768 byte");
    Byte d = originale;
    for (const auto& [i, r, g, b] : COLORI_EFFETTI) {
        const std::size_t p = 3 * static_cast<std::size_t>(i);
        if (d[p] != 255 || d[p + 1] != 0 || d[p + 2] != 202) throw std::runtime_error(std::string(nome) + ": il posto " + std::to_string(i) + " non e' libero");
        d[p] = static_cast<std::uint8_t>(r); d[p + 1] = static_cast<std::uint8_t>(g); d[p + 2] = static_cast<std::uint8_t>(b);
    }
    return d;
}

// --- font (esporta_font) ---

constexpr int RIGHE = 15;   // 2 righe per gli accenti + 13 del glifo originale
struct Glifo { int w = 0; std::array<std::uint8_t, RIGHE> r{}; };

Glifo accentato(const Glifo& g, bool grave) {
    Glifo o = g;
    const int c = (g.w - 1) / 2;   // w >= 1 per le vocali
    auto bit = [](int k) { return static_cast<std::uint8_t>(k >= 0 && k < 8 ? 0x80 >> k : 0); };
    if (grave) o.r[0] |= bit(std::max(c - 1, 0)), o.r[1] |= bit(c);
    else o.r[0] |= bit(std::min(c + 1, 7)), o.r[1] |= bit(c);
    return o;
}

Glifo fisso(int w, std::initializer_list<std::uint8_t> righe) {
    Glifo g;
    g.w = w;
    int i = 0;
    for (auto x : righe) g.r[static_cast<std::size_t>(i++)] = x;
    return g;
}

Byte font_originale(const Byte& img) {
    const std::size_t t = DS + 0x9d5c;
    if (t + (256 - 32) * 14 > img.size()) throw std::runtime_error("GAME.EXE: il font e' oltre l'immagine");
    std::map<std::uint32_t, Glifo> glifi;
    for (int c = 32; c < 256; ++c) {
        const std::size_t p = t + static_cast<std::size_t>(c - 32) * 14;
        Glifo g;
        g.w = img[p];
        for (int k = 0; k < 13; ++k) g.r[static_cast<std::size_t>(2 + k)] = img[p + 1 + static_cast<std::size_t>(k)];
        glifi[c < 128 ? static_cast<std::uint32_t>(c) : 0xE000u + static_cast<std::uint32_t>(c)] = g;
    }
    // lettere accentate: minuscole -> maiuscole grandi con accento, maiuscole -> maiuscole piccole con accento
    struct A { char base; std::uint32_t grave, acuto; };
    static constexpr A accenti[] = {{'a', 0xE0, 0xE1}, {'e', 0xE8, 0xE9}, {'i', 0xEC, 0xED}, {'o', 0xF2, 0xF3}, {'u', 0xF9, 0xFA},
                                    {'A', 0xC0, 0xC1}, {'E', 0xC8, 0xC9}, {'I', 0xCC, 0xCD}, {'O', 0xD2, 0xD3}, {'U', 0xD9, 0xDA}};
    for (const auto& a : accenti) {
        const Glifo base = glifi.at(static_cast<std::uint32_t>(a.base));
        glifi[a.grave] = accentato(base, true);
        glifi[a.acuto] = accentato(base, false);
    }
    glifi[0x2019] = glifi.at('\'');   // ’
    glifi[';'] = fisso(2, {0, 0, 0b11000000, 0b11000000, 0, 0b01000000, 0b10000000});
    glifi[0xB0] = fisso(3, {0, 0, 0b01000000, 0b10100000, 0b01000000});                                        // °
    glifi[0xD7] = fisso(5, {0, 0, 0, 0b10001000, 0b01010000, 0b00100000, 0b01010000, 0b10001000});            // ×
    glifi[0xA7] = fisso(4, {0, 0, 0b01100000, 0b10000000, 0b01100000, 0b10010000, 0b01100000, 0b00010000, 0b01100000});   // §
    Byte o{'F', 'N', 'T', '1', static_cast<std::uint8_t>(glifi.size() & 0xff), static_cast<std::uint8_t>(glifi.size() >> 8), RIGHE};
    for (const auto& [cp, g] : glifi) {
        for (int k = 0; k < 4; ++k) o.push_back(static_cast<std::uint8_t>(cp >> (8 * k)));
        o.push_back(static_cast<std::uint8_t>(g.w));
        o.insert(o.end(), g.r.begin(), g.r.end());
    }
    return o;
}

// --- messaggi di bordo (esporta_testi, con la ricetta di tools/importatore/prepara_ricette.py) ---

std::string stringa_ds(const Byte& img, std::size_t off) {
    const std::size_t a = DS + off;
    if (a >= img.size()) throw std::runtime_error("GAME.EXE: stringa oltre l'immagine");
    const auto* fine = static_cast<const std::uint8_t*>(std::memchr(img.data() + a, 0, img.size() - a));
    if (!fine) throw std::runtime_error("GAME.EXE: stringa senza fine");
    return std::string(img.begin() + static_cast<std::ptrdiff_t>(a), img.begin() + (fine - img.data()));
}

std::string inglese(const Byte& img, const std::string& fonte) {
    if (fonte.rfind("T:", 0) == 0) return stringa_ds(img, u16(img, DS + 0x208 + 2 * std::stoul(fonte.substr(2), nullptr, 16)));
    if (fonte.rfind("DS:", 0) == 0) return stringa_ds(img, std::stoul(fonte.substr(3), nullptr, 16));
    throw std::runtime_error("ricetta dei messaggi: fonte sconosciuta " + fonte);
}

std::vector<std::string> campi(const std::string& riga) {
    std::vector<std::string> c;
    std::size_t a = 0;
    for (;;) {
        const auto t = riga.find('\t', a);
        c.push_back(riga.substr(a, t == std::string::npos ? std::string::npos : t - a));
        if (t == std::string::npos) return c;
        a = t + 1;
    }
}

Byte messaggi_bordo(const Byte& img, const std::filesystem::path& ricetta) {
    std::ifstream f(ricetta);
    if (!f) throw std::runtime_error("manca la ricetta " + ricetta.string());
    std::string riga, out;
    int controllate = 0;
    while (std::getline(f, riga)) {
        if (riga.empty() || riga[0] == '#') continue;
        const auto c = campi(riga);
        if (c.size() != 4) throw std::runtime_error("ricetta dei messaggi: riga di " + std::to_string(c.size()) + " campi");
        if (!c[2].empty()) {
            if (impronta_testo(inglese(img, c[2])) != c[3])
                throw std::runtime_error("messaggio " + c[0] + ": l'inglese di GAME.EXE (" + c[2] + ") non e' quello della traduzione");
            ++controllate;
        }
        out += c[0] + "\t" + c[1] + "\n";
    }
    if (controllate == 0) throw std::runtime_error("ricetta dei messaggi senza traduzioni");
    return da_testo(out);
}

// testi/messaggi_bordo_en.tsv: l'inglese del 1989 dalla copia del giocatore (controllato con l'impronta), quello del
// motore dalla ricetta (tools/importatore/prepara_ricette.py, ricetta_messaggi_en)
Byte messaggi_bordo_en(const Byte& img, const std::filesystem::path& ricetta) {
    std::ifstream f(ricetta);
    if (!f) throw std::runtime_error("manca la ricetta " + ricetta.string());
    std::string riga, out;
    while (std::getline(f, riga)) {
        if (riga.empty() || riga[0] == '#') continue;
        const auto c = campi(riga);
        if (c.size() != 4) throw std::runtime_error("ricetta dei messaggi inglesi: riga di " + std::to_string(c.size()) + " campi");
        if (c[2].empty()) {
            out += c[0] + "\t" + c[1] + "\n";
            continue;
        }
        const std::string en = inglese(img, c[2]);
        if (impronta_testo(en) != c[3])
            throw std::runtime_error("messaggio " + c[0] + ": l'inglese di GAME.EXE (" + c[2] + ") non e' quello atteso");
        out += c[0] + "\t" + en + "\n";
    }
    return da_testo(out);
}

}  // namespace

Byte immagine_game_exe(const CopiaOriginale& c) { return immagine_exe(c["GAME.EXE"]); }

Prodotti produci_palette(const CopiaOriginale& c, const Ricette&) {
    const auto mlb = leggi_mlb(c["DISK1.MLB"]);
    return {{"motore/palette/giorno.pal", palette_con_effetti(voce(mlb, "DAY.PAL", "DISK1.MLB"), "DAY.PAL")},
            {"motore/palette/notte.pal", palette_con_effetti(voce(mlb, "NIGHT.PAL", "DISK1.MLB"), "NIGHT.PAL")}};
}

Prodotti produci_titolo(const CopiaOriginale& c, const Ricette&) {
    const Byte& pak = c["TITLE.PAK"];
    if (pak.size() != 64000) throw std::runtime_error("TITLE.PAK: non sono 64000 byte");
    return {{"motore/immagini/TITLE.img", immagine_img(320, 200, pak.data())}, {"motore/immagini/TITLE.pal", palette_768(c["TITLE.PAL"])}};
}

Prodotti produci_main(const CopiaOriginale& c, const Ricette&) {
    const auto d2 = leggi_mlb(c["DISK2.MLB"]);
    const auto d1 = leggi_mlb(c["DISK1.MLB"]);
    const ImmagineEnc im = decodifica_enc(decomprimi_lzw(voce(d2, "MAIN.LZW", "DISK2.MLB")));
    if (im.larghezza != 320 || im.altezza != 200) throw std::runtime_error("MAIN.LZW: non e' 320x200");
    return {{"motore/immagini/MAIN.img", immagine_img(320, 200, im.pixel.data())},
            {"motore/immagini/MAIN.pal", palette_768(voce(d1, "DAY.PAL", "DISK1.MLB"))}};
}

Prodotti produci_font(const CopiaOriginale& c, const Ricette&) {
    return {{"motore/font/originale.fnt", font_originale(immagine_game_exe(c))}};
}

const std::vector<std::string>& campioni_classici() {
    static const std::vector<std::string> n{"EXP1", "PROP2", "PROPV2", "SONAR1", "TORPRAMP", "WHALE2"};
    return n;
}

Prodotti produci_campioni(const CopiaOriginale& c, const Ricette&) {
    const auto d2 = leggi_mlb(c["DISK2.MLB"]);
    Prodotti p;
    for (const auto& n : campioni_classici()) {
        std::string minuscolo;
        for (char ch : n) minuscolo += static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        p["motore/suoni_classici/" + minuscolo + ".t"] = voce(d2, n + ".T", "DISK2.MLB");
    }
    return p;
}

Prodotti produci_messaggi(const CopiaOriginale& c, const Ricette& r) {
    const Byte img = immagine_game_exe(c);
    Prodotti p{{"motore/testi/messaggi_bordo.tsv", messaggi_bordo(img, r.cartella / "messaggi_bordo.ricetta.tsv")}};
    if (std::filesystem::exists(r.cartella / "messaggi_bordo_en.ricetta.tsv"))   // la traduzione inglese (14/12/2026)
        p["motore/testi/messaggi_bordo_en.tsv"] = messaggi_bordo_en(img, r.cartella / "messaggi_bordo_en.ricetta.tsv");
    return p;
}

}  // namespace m688::importatore
