#pragma once
// L'avvio col pacchetto base (docs/30_importatore_originale.md §4-§5): se il pacchetto non ha i file ricavati dal gioco
// del 1989, li cerca fra quelli importati ($XDG_DATA_HOME/melchior688/originale) e, se mancano quelli senza cui il gioco
// non parte, mostra la schermata d'importazione. Poi il gioco legge la vista: data/ del pacchetto con dentro gli
// importati. Il pacchetto privato e la build di sviluppo hanno gia' tutto e non cambiano.

#include <cstdio>
#include <filesystem>
#include <string>

#include "importatore/importatore.hpp"
#include "importatore/vista.hpp"
#include "piattaforma/finestra.hpp"
#include "schermata_importazione.hpp"

namespace m688 {

// La schermata d'importazione in una finestra sua. Vero se alla fine i file per giocare ci sono
inline bool mostra_importazione(const std::filesystem::path& dati_motore, bool primo_avvio) {
    namespace fs = std::filesystem;
    const fs::path importati = importatore::cartella_importazione_predefinita();
    Finestra w("688 Attack Sub - Enhanced");
    Tela tela;
    const Font f = Font::carica((dati_motore / "font" / "fosforo688_7x9.fnt").string());
    const Palette pal = SchermataImportazione::palette();
    SchermataImportazione s(dati_motore / "importazione", importati, primo_avvio);
    bool testo = false;
    for (;;) {
        if (s.vuole_testo() != testo) w.modo_testo(testo = s.vuole_testo());
        const auto fine = s.comandi(w.eventi());
        if (fine == SchermataImportazione::Fine::esci) break;
        if (fine == SchermataImportazione::Fine::importato) break;
        s.disegna(tela, f);
        w.presenta(tela, pal);
    }
    return importatore::stato_originale(dati_motore.parent_path(), importati).giocabile();
}

// Sistema `dati` (data/motore) e `missioni` (data/missioni) prima di caricare le risorse. Falso se il gioco non puo'
// partire (file dell'originale mancanti e importazione non fatta); con `esplicite` (--dati o --cartella-missioni dati a
// mano) non tocca niente. Senza finestra (istantanee, prove) non mostra la schermata: dice come importare
inline bool prepara_file_originali(std::string& dati, std::string& missioni, bool esplicite, bool con_finestra) {
    namespace fs = std::filesystem;
    if (esplicite) return true;
    const fs::path motore(dati), pacchetto = motore.parent_path();
    const fs::path importati = importatore::cartella_importazione_predefinita();
    auto stato = importatore::stato_originale(pacchetto, importati);
    if (!stato.ricette || stato.completo_nel_pacchetto()) return true;
    if (!stato.giocabile()) {
        if (!con_finestra) {
            std::fprintf(stderr, "mancano i file del gioco originale (1989): importali con\n  melchior688 --importa CARTELLA_DEL_GIOCO\n");
            return false;
        }
        if (!mostra_importazione(motore, true)) return false;
        stato = importatore::stato_originale(pacchetto, importati);
    }
    std::string errore;
    if (const auto v = importatore::prepara_vista(pacchetto, importati, &errore)) {
        dati = (*v / "motore").string();
        missioni = (*v / "missioni").string();
    } else if (!errore.empty()) {
        std::fprintf(stderr, "vista dei file importati non riuscita: %s\n", errore.c_str());
        return false;
    }
    return true;
}

// --importa CARTELLA: l'importazione da riga di comando, col rapporto su stdout. 0 se i file per giocare ci sono
inline int importa_da_riga_di_comando(const std::string& dati, const std::string& origine) {
    namespace fs = std::filesystem;
    namespace imp = importatore;
    try {
        const auto copia = imp::apri_copia(origine);
        if (!copia) {
            std::fprintf(stderr, "nessuna copia di 688 Attack Sub (GAME.EXE) in %s\n", origine.c_str());
            return 1;
        }
        const fs::path dest = imp::cartella_importazione_predefinita();
        const auto rap = imp::importa(*copia, imp::carica_ricette(fs::path(dati) / "importazione"), dest,
                                      [](int k, int n, const std::string& p) { std::fprintf(stderr, "[%d/%d] %s\n", k, n, p.c_str()); });
        for (const auto& v : rap.voci)
            if (v.esito != imp::Esito::installato && v.esito != imp::Esito::gia_presente)
                std::printf("%s\t%s\t%s\n", imp::nome_esito(v.esito), v.percorso.c_str(), v.nota.c_str());
        std::printf("versione %s; pronti %d su %zu in %s\n", rap.versione.empty() ? "sconosciuta" : rap.versione.c_str(),
                    rap.quanti(imp::Esito::installato) + rap.quanti(imp::Esito::gia_presente), rap.voci.size(), dest.string().c_str());
        return imp::stato_originale(fs::path(dati).parent_path(), dest).giocabile() ? 0 : 1;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "importazione fallita: %s\n", e.what());
        return 1;
    }
}

}  // namespace m688
