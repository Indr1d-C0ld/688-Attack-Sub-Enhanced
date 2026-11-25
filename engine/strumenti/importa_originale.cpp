// Importatore dei file del gioco originale da riga di comando (docs/30_importatore_originale.md), senza finestra.
//   importa_originale ORIGINE [--ricette CARTELLA] [--destinazione CARTELLA]
//   importa_originale --cerca                      le copie trovate da sole
// ORIGINE: la cartella del gioco (o una che la contiene) oppure lo zip. Ricette predefinite: data/motore/importazione
// della build; destinazione predefinita: $XDG_DATA_HOME/melchior688/originale. Esce con 0 solo se tutto e' installato.

#include "importatore/importatore.hpp"

#include <cstdio>
#include <iostream>
#include <string>

namespace fs = std::filesystem;
using namespace m688::importatore;

int main(int argc, char** argv) {
    fs::path origine, ricette = fs::path(M688_DATI) / "importazione", destinazione = cartella_importazione_predefinita();
    bool cerca = false;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        auto valore = [&]() -> std::string {
            if (i + 1 >= argc) throw std::runtime_error("manca il valore di " + a);
            return argv[++i];
        };
        try {
            if (a == "--ricette") ricette = valore();
            else if (a == "--destinazione") destinazione = valore();
            else if (a == "--cerca") cerca = true;
            else if (!a.empty() && a[0] != '-') origine = a;
            else throw std::runtime_error("opzione sconosciuta " + a);
        } catch (const std::exception& e) {
            std::cerr << e.what() << "\n";
            return 2;
        }
    }
    if (cerca) {
        for (const auto& p : cerca_copie(radici_di_ricerca())) std::cout << p.string() << "\n";
        return 0;
    }
    if (origine.empty()) {
        std::cerr << "uso: importa_originale ORIGINE [--ricette CARTELLA] [--destinazione CARTELLA] | --cerca\n";
        return 2;
    }
    try {
        const auto copia = apri_copia(origine);
        if (!copia) {
            std::cerr << "nessuna copia di 688 Attack Sub (GAME.EXE) in " << origine.string() << "\n";
            return 1;
        }
        for (const auto& m : copia->mancanti) std::cerr << "manca nella copia: " << m << "\n";
        const Ricette r = carica_ricette(ricette);
        const Rapporto rap = importa(*copia, r, destinazione, [](int k, int n, const std::string& nome) {
            std::fprintf(stderr, "[%d/%d] %s\n", k, n, nome.c_str());
        });
        std::cout << "origine: " << rap.origine.string() << (copia->dentro_zip.empty() ? "" : " (" + copia->dentro_zip + ")") << "\n"
                  << "versione: " << (rap.versione.empty() ? "sconosciuta" : rap.versione) << "\n"
                  << "destinazione: " << rap.destinazione.string() << "\n";
        for (const auto& v : rap.voci)
            if (v.esito != Esito::installato && v.esito != Esito::gia_presente)
                std::cout << nome_esito(v.esito) << "\t" << v.percorso << "\t" << v.nota << "\n";
        std::cout << "installati " << rap.quanti(Esito::installato) << ", gia' presenti " << rap.quanti(Esito::gia_presente) << ", diversi "
                  << rap.quanti(Esito::diverso) << ", errori " << rap.quanti(Esito::errore) << " su " << rap.voci.size() << "\n";
        return rap.completo() ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << "importazione fallita: " << e.what() << "\n";
        return 1;
    }
}
