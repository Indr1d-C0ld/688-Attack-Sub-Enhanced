// Prove dell'importatore dei file originali (docs/30_importatore_originale.md). Quelle sui file del 1989 si saltano se
// original-game/ non c'e' (non va mai nei pacchetti ne' nel repo).

#include "importatore/formati.hpp"
#include "importatore/importatore.hpp"
#include "importatore/impronte.hpp"
#include "importatore/produttori_base.hpp"
#include "importatore/vista.hpp"
#include "../importatore/src/numeri_python.hpp"
#include "../importatore/src/scena_lua.hpp"

#include <doctest.h>

#include <atomic>
#include <cstdlib>
#include <thread>
#include <fstream>
#include <iterator>

namespace fs = std::filesystem;
using namespace m688::importatore;

namespace {

const fs::path RADICE = fs::path(M688_DATI).parent_path().parent_path();
const fs::path GIOCO = RADICE / "original-game" / "688 attack sub";
const fs::path ZIP = RADICE / "original-game" / "688_attack_sub.zip";
const fs::path RICETTE = fs::path(M688_DATI) / "importazione";

Byte leggi(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    return Byte(std::istreambuf_iterator<char>(f), {});
}

bool c_e_il_gioco() { return fs::exists(GIOCO / "GAME.EXE"); }

fs::path cartella_prova(const std::string& nome) {
    const fs::path p = fs::path(M688_BUILD) / "prove_importatore.dati" / nome;
    fs::remove_all(p);
    fs::create_directories(p);
    return p;
}

}  // namespace

TEST_CASE("impronte: SHA-1 e SHA-256 dei vettori di prova FIPS 180") {
    CHECK(sha1_esadecimale(std::string_view("abc")) == "a9993e364706816aba3e25717850c26c9cd0d89d");
    CHECK(sha1_esadecimale(std::string_view("")) == "da39a3ee5e6b4b0d3255bfef95601890afd80709");
    CHECK(sha256_esadecimale(std::string_view("abc")) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    CHECK(sha256_esadecimale(std::string_view("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq")) ==
          "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    CHECK(impronta_testo("MISSION ORDERS") == "d32d048680");   // l'id dei paragrafi di tools/re/lza_testi.py
}

TEST_CASE("formati: ENC e LZW su dati costruiti") {
    // 3x2, un letterale di 4 byte: righe nel file dal basso
    const Byte enc{3, 0, 1, 0, 3, 0x12, 0x30, 0x45, 0x60};
    const auto im = decodifica_enc(enc);
    CHECK(im.larghezza == 3);
    CHECK(im.altezza == 2);
    CHECK(im.pixel == Byte{4, 5, 6, 1, 2, 3});
    CHECK_THROWS(decodifica_enc(Byte{3, 0, 1, 0, 0x81}));
    CHECK_THROWS(immagine_exe(Byte{'X', 'Y'}));
}

TEST_CASE("copia originale: cartella, sottocartella e zip" * doctest::skip(!c_e_il_gioco())) {
    const auto c = apri_copia(GIOCO);
    REQUIRE(c);
    CHECK(c->mancanti.empty());
    const auto sopra = apri_copia(GIOCO.parent_path());   // la cartella del gioco e' una sottocartella
    REQUIRE(sopra);
    CHECK(sopra->file.size() == 6);
    const auto z = apri_copia(ZIP);
    REQUIRE(z);
    CHECK(z->dentro_zip == "688 attack sub/");
    REQUIRE(z->file.size() == 6);
    for (const auto& [nome, dati] : c->file) CHECK(z->file.at(nome) == dati);
    const Ricette r = carica_ricette(RICETTE);
    CHECK(riconosci_versione(*c, r) == "dos-1989-06-12");
    const auto trovate = cerca_copie({RADICE / "original-game"}, 2);
    CHECK(trovate.size() == 2);   // la cartella e lo zip
}

TEST_CASE("formati: EXEPACK, MLB e LZW sui file del 1989" * doctest::skip(!c_e_il_gioco())) {
    const auto c = *apri_copia(GIOCO);
    const Byte img = immagine_game_exe(c);
    const Byte riferimento = leggi(RADICE / "re" / "unpacked" / "GAME.EXE");
    if (!riferimento.empty()) {
        const std::size_t h = std::size_t{riferimento[8]} * 16 + std::size_t{riferimento[9]} * 16 * 256;
        CHECK(img == Byte(riferimento.begin() + static_cast<std::ptrdiff_t>(h), riferimento.end()));
    }
    const auto d1 = leggi_mlb(c["DISK1.MLB"]);
    CHECK(d1.size() == 55);
    CHECK(d1.count("SCENE1A.TOK") == 1);
    const auto d2 = leggi_mlb(c["DISK2.MLB"]);
    const auto main = decomprimi_lzw(d2.at("MAIN.LZW"));
    CHECK(decodifica_enc(main).larghezza == 320);
}

TEST_CASE("importazione: i file rifatti identici a data/ (Tandy a tolleranza), installazione ripetibile" * doctest::skip(!c_e_il_gioco())) {
    const fs::path dest = cartella_prova("completa");
    const auto c = *apri_copia(ZIP);
    const Ricette r = carica_ricette(RICETTE);
    const Rapporto rap = importa(c, r, dest);
    CHECK(rap.versione == "dos-1989-06-12");
    CHECK(rap.voci.size() == 43);   // 41, dal 14/12/2026 testi/messaggi_bordo_en.tsv, dal 15/12/2026 lingua/en/classico.tsv
    int installati = 0;
    for (const auto& v : rap.voci) {
        CAPTURE(v.percorso);
        CAPTURE(v.nota);
        CHECK(v.esito == Esito::installato);
        ++installati;
        if (v.percorso.find("titolo_tandy") != std::string::npos) {
            CHECK(v.nota == "uguale a tolleranza (D4)");
            continue;
        }
        CHECK(leggi(dest / v.percorso) == leggi(fs::path(M688_DATI).parent_path() / v.percorso));
    }
    CHECK(installati == 43);
    CHECK(fs::exists(dest / "importazione.toml"));
    CHECK_FALSE(fs::exists(dest / ".in_corso"));
    const Rapporto di_nuovo = importa(c, r, dest);
    for (const auto& v : di_nuovo.voci)
        if (v.percorso.rfind("motore/palette/", 0) == 0 || v.percorso == "missioni/SCENE1A.lua") CHECK(v.esito == Esito::gia_presente);
}

TEST_CASE("importazione: la firma del Tandy scarta un brano diverso" * doctest::skip(!c_e_il_gioco())) {
    const Ricette r = carica_ricette(RICETTE);
    const Atteso* t = nullptr;
    for (const auto& a : r.attesi)
        if (a.tolleranza_campioni) t = &a;
    REQUIRE(t);
    Byte w = leggi(fs::path(M688_DATI) / "musica" / "titolo_tandy.wav");
    std::string nota;
    CHECK(uguale_a_tolleranza(w, *t, nota));
    for (std::size_t i = 44 + 2 * 44100 * 30; i < 44 + 2 * 44100 * 31; ++i) w[i] = 0;   // un secondo di silenzio
    CHECK_FALSE(uguale_a_tolleranza(w, *t, nota));
    CHECK(nota.find("blocco") != std::string::npos);
    w.resize(w.size() - 2);
    CHECK_FALSE(uguale_a_tolleranza(w, *t, nota));
}

TEST_CASE("importazione: una copia senza GAME.EXE non si apre, file mancanti e inglese diverso si scartano" * doctest::skip(!c_e_il_gioco())) {
    const fs::path vuota = cartella_prova("vuota");
    CHECK_FALSE(apri_copia(vuota));
    // una copia con GAME.EXE rovinato: niente font ne' messaggi, il resto si'
    const fs::path finta = cartella_prova("rovinata");
    for (const auto& n : file_necessari()) fs::copy_file(GIOCO / n, finta / n);
    {
        Byte g = leggi(finta / "GAME.EXE");
        g.resize(g.size() / 2);
        std::ofstream(finta / "GAME.EXE", std::ios::binary | std::ios::trunc).write(reinterpret_cast<const char*>(g.data()), static_cast<std::streamsize>(g.size()));
    }
    fs::remove(finta / "TITLE.PAK");
    const auto c = apri_copia(finta);
    REQUIRE(c);
    CHECK(c->mancanti == std::vector<std::string>{"TITLE.PAK"});
    const Ricette r = carica_ricette(RICETTE);
    CHECK(riconosci_versione(*c, r).empty());
    const fs::path dest = cartella_prova("rovinata_dest");
    const Rapporto rap = importa(*c, r, dest);
    for (const auto& v : rap.voci) {
        CAPTURE(v.percorso);
        if (v.percorso == "motore/font/originale.fnt" || v.percorso == "motore/testi/messaggi_bordo.tsv" ||
            v.percorso == "motore/immagini/TITLE.img") {
            CHECK(v.esito != Esito::installato);
            CHECK_FALSE(fs::exists(dest / v.percorso));
        }
        if (v.percorso == "motore/palette/giorno.pal") CHECK(v.esito == Esito::installato);
    }
    CHECK_FALSE(rap.completo());
}

TEST_CASE("numeri come Python: repr, round, divisione intera") {
    namespace py = m688::importatore::py;
    CHECK(py::repr(0.1) == "0.1");
    CHECK(py::repr(37.0) == "37.0");
    CHECK(py::repr(0.0001) == "0.0001");
    CHECK(py::repr(1e-05) == "1e-05");
    CHECK(py::repr(-2.5) == "-2.5");
    CHECK(py::repr(1e16) == "1e+16");
    CHECK(py::repr(123456789012345.6) == "123456789012345.6");
    CHECK(py::round(2.675, 2) == 2.67);   // il binario di 2.675 e' sotto la meta'
    CHECK(py::round(0.125, 2) == 0.12);   // meta' esatta: al pari
    CHECK(py::round_intero(2.5) == 2);
    CHECK(py::round_intero(3.5) == 4);
    CHECK(py::floordiv(-7.5, 2.0) == -4.0);
    CHECK(py::numero(-0.00001) == "0");
    CHECK(py::numero(12.00004) == "12");
    CHECK(py::numero(0.36) == "0.36");
}

TEST_CASE("tipi d'unita' di GAME.EXE come re/tok/tipi_unita.txt" * doctest::skip(!c_e_il_gioco() || !fs::exists(RADICE / "re" / "tok" / "tipi_unita.txt"))) {
    const auto tipi = m688::importatore::scena::tipi_unita(immagine_game_exe(*apri_copia(GIOCO)));
    std::ifstream f(RADICE / "re" / "tok" / "tipi_unita.txt");
    std::string riga;
    int n = 0;
    while (std::getline(f, riga)) {
        if (riga.rfind("0x", 0) != 0) continue;
        const auto sp = riga.find(' ');
        const long long k = std::stoll(riga.substr(0, sp), nullptr, 16);
        std::string v = riga.substr(sp);
        v.erase(0, v.find_first_not_of(' '));
        while (!v.empty() && v.back() == ' ') v.pop_back();
        CAPTURE(k);
        CHECK(tipi.at(k) == v);
        ++n;
    }
    CHECK(n == static_cast<int>(tipi.size()));
}

TEST_CASE("vista: lo specchio del pacchetto base con i file importati" * doctest::skip(!c_e_il_gioco())) {
    // un elemento che rimanda al pacchetto: su Linux un collegamento simbolico; su Windows (importatore/src/vista.cpp,
    // docs/32_windows.md) un file collegato fisicamente o una cartella rifatta vera
    const auto collegato = [](const fs::path& p) {
#ifdef _WIN32
        std::error_code ec;
        return fs::is_directory(p, ec) || (fs::is_regular_file(p, ec) && fs::hard_link_count(p, ec) > 1);
#else
        return fs::is_symlink(p);
#endif
    };
    // un pacchetto base finto: le ricette, un font proprio, gli obiettivi, i suoni; niente file del 1989
    const fs::path pac = cartella_prova("pacchetto_base") / "data";
    fs::create_directories(pac / "motore" / "importazione");
    for (const auto& e : fs::directory_iterator(RICETTE)) fs::copy_file(e.path(), pac / "motore" / "importazione" / e.path().filename());
    fs::create_directories(pac / "motore" / "font");
    fs::copy_file(fs::path(M688_DATI) / "font" / "fosforo688_5x7.fnt", pac / "motore" / "font" / "fosforo688_5x7.fnt");
    fs::create_directories(pac / "motore" / "teatri");
    for (const auto& e : fs::directory_iterator(fs::path(M688_DATI) / "teatri"))
        if (e.path().extension() == ".fdl") fs::copy_file(e.path(), pac / "motore" / "teatri" / e.path().filename());
    fs::copy_file(fs::path(M688_DATI) / "classi.toml", pac / "motore" / "classi.toml");
    fs::create_directories(pac / "missioni" / "obiettivi");
    fs::copy_file(fs::path(M688_DATI).parent_path() / "missioni" / "obiettivi" / "SCENE1A.lua", pac / "missioni" / "obiettivi" / "SCENE1A.lua");
    fs::create_directories(pac / "suoni");
    const fs::path imp = cartella_prova("importati_base");
    StatoOriginale s0 = stato_originale(pac, imp);
    CHECK(s0.ricette);
    CHECK_FALSE(s0.giocabile());
    CHECK(s0.mancanti.size() == 43);
    CHECK_FALSE(prepara_vista(pac, imp));   // niente importato: niente vista
    const Rapporto rap = importa(*apri_copia(ZIP), carica_ricette(pac / "motore" / "importazione"), imp);
    CHECK(rap.quanti(Esito::installato) == 43);
    const StatoOriginale s1 = stato_originale(pac, imp);
    CHECK(s1.giocabile());
    std::string errore;
    const auto v = prepara_vista(pac, imp, &errore);
    REQUIRE(v);
    CAPTURE(errore);
    CHECK(collegato(*v / "motore" / "palette" / "giorno.pal"));
    CHECK(leggi(*v / "motore" / "palette" / "giorno.pal") == leggi(fs::path(M688_DATI) / "palette" / "giorno.pal"));
    CHECK(collegato(*v / "motore" / "font" / "fosforo688_5x7.fnt"));   // la cartella mista e' vera, i file collegati
    CHECK_FALSE(fs::is_symlink(*v / "motore" / "font"));
    CHECK(collegato(*v / "motore" / "importazione"));                 // le cartelle tutte del pacchetto: un collegamento
    CHECK(collegato(*v / "missioni" / "obiettivi"));
    CHECK(fs::exists(*v / "missioni" / "SCENE1A.lua"));
    CHECK(fs::exists(*v / "suoni"));
    // la stessa firma: si riusa; tanti processi insieme (le serie della sandbox) non si pestano
    const auto prima = fs::last_write_time(*v / ".firma");
    REQUIRE(prepara_vista(pac, imp));
    CHECK(fs::last_write_time(*v / ".firma") == prima);
    // la versione nuova estratta sopra la vecchia: un file in piu' e uno cambiato si vedono subito
    std::ofstream(pac / "motore" / "nuovo_nella_versione.txt") << "consolle";
    fs::remove(pac / "motore" / "font" / "fosforo688_5x7.fnt");
    std::ofstream(pac / "motore" / "font" / "fosforo688_5x7.fnt") << "font nuovo";
    REQUIRE(prepara_vista(pac, imp));
    CHECK(collegato(*v / "motore" / "nuovo_nella_versione.txt"));
    CHECK(fs::file_size(*v / "motore" / "font" / "fosforo688_5x7.fnt") == 10);
    fs::remove(*v / ".firma");   // firma diversa: si rifa', anche con otto fili insieme
    std::vector<std::thread> fili;
    std::atomic<int> riusciti{0};
    for (int i = 0; i < 8; ++i) fili.emplace_back([&] { if (prepara_vista(pac, imp)) ++riusciti; });
    for (auto& t : fili) t.join();
    CHECK(riusciti == 8);
    CHECK(fs::exists(*v / ".firma"));
    CHECK(collegato(*v / "motore" / "palette" / "giorno.pal"));
    CHECK(fs::exists(pac / "motore" / "font" / "fosforo688_5x7.fnt"));
    CHECK(fs::exists(imp / "motore" / "palette" / "giorno.pal"));
}
