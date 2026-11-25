#pragma once
// L'importatore dei file del gioco originale (docs/30_importatore_originale.md): dalla copia del 1989 del giocatore
// rifa' i file che il pacchetto base non contiene, li confronta con le impronte attese (ricette in
// data/motore/importazione) e installa solo quelli identici, in $XDG_DATA_HOME/melchior688/originale/.

#include "importatore/copia_originale.hpp"

#include <filesystem>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace m688::importatore {

// Le ricette del pacchetto: impronte attese, versioni note, testi propri e traduzioni
struct Atteso {
    std::string percorso;    // relativo alla cartella dei dati: "motore/palette/giorno.pal", "missioni/SCENE1A.lua"
    std::size_t byte = 0;
    std::string sha256;
    bool tolleranza_campioni = false;   // WAV confrontato per campioni (D4): il Tandy
    std::size_t campioni = 0, blocco = 0;   // la firma: campioni a 16 bit e RMS x 10 di ogni blocco
    std::vector<long long> firma;
};
// D4: stesso numero di campioni e RMS x 10 di ogni blocco entro 2 della firma
bool uguale_a_tolleranza(const Byte& wav, const Atteso& atteso, std::string& nota);
struct VersioneNota {
    std::string id, nome;
    std::map<std::string, std::string> sha256;   // nome DOS -> impronta
};
struct Ricette {
    std::filesystem::path cartella;   // data/motore/importazione
    std::vector<Atteso> attesi;
    std::vector<VersioneNota> versioni;
};
Ricette carica_ricette(const std::filesystem::path& cartella);

// La versione riconosciuta dalle impronte dei file necessari; vuota se nessuna torna per intero
std::string riconosci_versione(const CopiaOriginale& c, const Ricette& r);

enum class Esito {
    installato,     // rifatto identico e installato
    gia_presente,   // identico a quello gia' installato: non riscritto
    diverso,        // rifatto, ma l'impronta non torna: non installato
    errore,         // non si e' potuto rifare (file d'origine mancante o rovinato)
};
const char* nome_esito(Esito e);

struct VoceRapporto {
    std::string percorso;
    Esito esito = Esito::errore;
    std::string nota;
};
struct Rapporto {
    std::filesystem::path origine, destinazione;
    std::string versione;   // id della versione nota, o vuoto
    std::map<std::string, std::string> impronte;   // SHA-256 dei file letti (nome DOS -> impronta): per aggiungere versioni
    std::vector<std::string> mancanti;             // file necessari che la copia non ha
    std::vector<VoceRapporto> voci;
    int quanti(Esito e) const;
    bool completo() const { return quanti(Esito::installato) + quanti(Esito::gia_presente) == static_cast<int>(voci.size()); }
};

// Un passo dell'importazione: i file che produce (percorsi come in Atteso) e la funzione che li fa
using Prodotti = std::map<std::string, Byte>;
struct Produttore {
    std::string nome;
    std::vector<std::string> uscite;
    std::function<Prodotti(const CopiaOriginale&, const Ricette&)> fai;
};
// I passi di oggi, nell'ordine (tappa A: palette, schermate, font, campioni .T, messaggi di bordo)
std::vector<Produttore> produttori();

// Avanzamento: (passo fatto, passi totali, nome del passo)
using Avanzamento = std::function<void(int, int, const std::string&)>;

// Importa nella cartella `destinazione` (creata se manca). Scrive ogni file prima in <destinazione>/.in_corso e lo
// rinomina al suo posto solo se l'impronta torna; alla fine scrive <destinazione>/importazione.toml
Rapporto importa(const CopiaOriginale& copia, const Ricette& ricette, const std::filesystem::path& destinazione,
                 const Avanzamento& avanzamento = {});

// $XDG_DATA_HOME/melchior688/originale, se no ~/.local/share/melchior688/originale
std::filesystem::path cartella_importazione_predefinita();

// Il rapporto in TOML (quello di importazione.toml)
std::string rapporto_toml(const Rapporto& r);

}  // namespace m688::importatore
