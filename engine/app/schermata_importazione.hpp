#pragma once
// La schermata d'importazione dei file del gioco originale (docs/30_importatore_originale.md §4): al primo avvio del
// pacchetto base, o a richiesta. Si disegna col font del progetto (fosforo688) e con colori fissi, perche' il font e la
// palette dell'originale arrivano proprio dall'importazione. Cerca da sola le copie del gioco, lascia sceglierne una o
// indicarne la cartella (finestra di sistema di SDL3, o il percorso scritto a mano), importa in un filo a parte e mostra
// il rapporto.

#include <atomic>
#include <filesystem>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include "grafica/font.hpp"
#include "grafica/palette.hpp"
#include "grafica/tela.hpp"
#include "importatore/importatore.hpp"
#include "piattaforma/finestra.hpp"

namespace m688 {

class SchermataImportazione {
public:
    // `ricette`: data/motore/importazione del pacchetto; `destinazione`: la cartella dei file importati
    SchermataImportazione(std::filesystem::path ricette, std::filesystem::path destinazione, bool primo_avvio);
    ~SchermataImportazione();

    enum class Fine { nessuna, importato, esci };
    // Un fotogramma di comandi. `testo` acceso: la schermata vuole la digitazione (Finestra::modo_testo)
    Fine comandi(const Comandi& c);
    bool vuole_testo() const { return stato_ == Stato::percorso; }
    void disegna(Tela& t, const Font& f) const;
    static Palette palette();   // EGA 0-15 e il tema delle stazioni, senza la palette dell'originale

    // per le prove e l'anteprima: le copie da proporre (se no le cerca da sola alla prima chiamata)
    void imposta_copie(std::vector<std::filesystem::path> c) { copie_ = std::move(c); cercate_ = true; }
    void importa_da(const std::filesystem::path& origine);   // avvia l'importazione (in un filo a parte)
    void attendi();                                           // per le prove: aspetta la fine dell'importazione

private:
    enum class Stato { scelta, percorso, in_corso, fatto, errore };
    void cerca();
    void scegli_cartella();   // la finestra di sistema (asincrona)

    std::filesystem::path ricette_, destinazione_;
    bool primo_avvio_;
    Stato stato_ = Stato::scelta;
    std::vector<std::filesystem::path> copie_;
    bool cercate_ = false;
    int scelta_ = 0, prec_su_giu_ = 0;
    std::string percorso_, errore_;
    // l'importazione nel filo a parte
    struct Lavoro {
        std::mutex m;
        int fatti = 0, totale = 1;
        std::string passo;
        std::atomic<bool> finito{false};
        std::optional<importatore::Rapporto> rapporto;
        std::string errore;
        std::optional<std::string> dalla_finestra;   // la cartella scelta nella finestra di sistema
        std::atomic<bool> finestra_aperta{false};
    };
    std::shared_ptr<Lavoro> lavoro_ = std::make_shared<Lavoro>();
    std::thread filo_;
};

}  // namespace m688
