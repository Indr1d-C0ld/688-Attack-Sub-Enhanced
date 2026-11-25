#pragma once
// La vista dei dati per il pacchetto base (docs/30_importatore_originale.md §4): il gioco legge data/motore e
// data/missioni come cartelle uniche (obiettivi, libreria e prove accanto alle missioni, ../suoni accanto a motore). La
// vista e' uno specchio di data/ del pacchetto fatto di collegamenti simbolici, con dentro i file importati dalla copia
// del giocatore: <importati>/vista/{motore,missioni,suoni,...}. Si rifa' a ogni avvio (pochi collegamenti), cosi' segue
// un pacchetto spostato o aggiornato. Il pacchetto privato e la build di sviluppo, che hanno gia' i file, non la usano.

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace m688::importatore {

// Lo stato dei file del gioco originale per un pacchetto: quali dei file attesi (ricette in
// <dati_pacchetto>/motore/importazione/attesi.toml) ci sono nel pacchetto, quali fra gli importati, quali mancano
struct StatoOriginale {
    bool ricette = false;                    // il pacchetto ha le ricette (se no: pacchetto vecchio o privato senza)
    std::vector<std::string> nel_pacchetto, importati, mancanti;   // percorsi relativi a data/ ("motore/palette/giorno.pal")
    bool completo_nel_pacchetto() const { return ricette && mancanti.empty() && importati.empty(); }
    bool giocabile() const;                  // ci sono i file_fondamentali (senza, solo l'importazione)
};
StatoOriginale stato_originale(const std::filesystem::path& dati_pacchetto, const std::filesystem::path& importati);

// I file senza i quali il gioco non parte
const std::vector<std::string>& file_fondamentali();

// Prepara la vista in <importati>/vista: restituisce la sua radice (con motore/ e missioni/ dentro), o vuoto se non
// serve (tutto nel pacchetto) o non si puo' fare. `dati_pacchetto` e' la cartella data/ del pacchetto
std::optional<std::filesystem::path> prepara_vista(const std::filesystem::path& dati_pacchetto, const std::filesystem::path& importati,
                                                   std::string* errore = nullptr);

}  // namespace m688::importatore
