// Anteprima della schermata d'importazione (app/schermata_importazione) senza finestra: un BMP per stato.
//   anteprima_importazione DATI_MOTORE ORIGINE CARTELLA_DI_USCITA
// Importa davvero da ORIGINE in CARTELLA_DI_USCITA/importati, per disegnare anche il rapporto.

#include "avvio_originale.hpp"   // compilato qui finche' main.cpp non lo usa
#include "schermata_importazione.hpp"

#include <cstdio>

using namespace m688;
namespace fs = std::filesystem;

int main(int argc, char** argv) {
    if (argc < 4) { std::fprintf(stderr, "uso: anteprima_importazione DATI_MOTORE ORIGINE USCITA\n"); return 2; }
    const fs::path dati = argv[1], origine = argv[2], uscita = argv[3];
    fs::create_directories(uscita);
    const Font f = Font::carica((dati / "font" / "fosforo688_7x9.fnt").string());
    const Palette p = SchermataImportazione::palette();
    Tela t;
    SchermataImportazione s(dati / "importazione", uscita / "importati", true);
    s.imposta_copie({origine, "/home/giocatore/Giochi/688 attack sub"});
    s.disegna(t, f);
    t.salva_bmp((uscita / "1_scelta.bmp").string(), p);
    Comandi c;
    c.lettere = {'P'};
    s.comandi(c);
    c = Comandi{};
    c.testo = "Giochi/688";
    s.comandi(c);
    s.disegna(t, f);
    t.salva_bmp((uscita / "2_percorso.bmp").string(), p);
    s.importa_da(origine);
    s.disegna(t, f);
    t.salva_bmp((uscita / "3_in_corso.bmp").string(), p);
    s.attendi();
    s.disegna(t, f);
    t.salva_bmp((uscita / "4_fatto.bmp").string(), p);
    std::printf("anteprime in %s\n", uscita.c_str());
    return 0;
}
