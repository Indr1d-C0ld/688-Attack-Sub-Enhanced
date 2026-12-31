// Dai nomi dei comandi ai campi di Comandi: senza SDL, lo usano la finestra, i clic sulle aree e gli altri posti (docs/33)
#include <map>
#include <string>

#include "piattaforma/finestra.hpp"

namespace m688 {

// Il comando del tasto nei campi di Comandi (nomi in nucleo/mappa_tasti.cpp)
void applica(const std::string& k, Comandi& c) {
    if (k.empty()) return;
    static const std::map<std::string, Azione> AZIONI = {
        {"telegrafo_avanti", Azione::telegrafo_avanti}, {"telegrafo_indietro", Azione::telegrafo_indietro},
        {"timone_sinistra", Azione::timone_sinistra}, {"timone_dritta", Azione::timone_dritta},
        {"timone_centro", Azione::timone_centro}, {"barra_su", Azione::barra_su}, {"barra_giu", Azione::barra_giu},
        {"barra_zero", Azione::barra_zero}, {"pilota_automatico", Azione::pilota_automatico},
        {"periscopio", Azione::periscopio}, {"antenna", Azione::antenna},
        {"quota_periscopica", Azione::quota_periscopica}, {"quota_150_piedi", Azione::quota_150_piedi},
        {"emersione_emergenza", Azione::emersione_emergenza}, {"posati", Azione::posati},
        {"immersione_emergenza", Azione::immersione_emergenza},
    };
    if (const auto it = AZIONI.find(k); it != AZIONI.end()) { c.azioni.push_back(it->second); return; }
    if (k.rfind("pulsante_", 0) == 0) { c.cifre.push_back(std::stoi(k.substr(9))); return; }
    if (k == "esci") c.esc = true;
    else if (k == "conferma") c.invio = true;
    else if (k == "zona_avanti") c.tab = +1;
    else if (k == "zona_indietro") c.tab = -1;
    else if (k == "cambia_ingrandimento") c.cambia_ingrandimento = true;
    else if (k == "ingrandisci") c.ingrandisci = true;
    else if (k == "riduci") c.riduci = true;
    else if (k == "compressione_piu") c.compressione = +1;
    else if (k == "compressione_meno") c.compressione = -1;
    else if (k == "verita") c.verita = true;
    else if (k == "istantanea") c.istantanea = true;
    else if (k == "stazione_radio") c.stazione = 2;
    else if (k == "stazione_stato") c.stazione = 3;
    else if (k == "stazione_manovra") c.stazione = 4;
    else if (k == "stazione_periscopio") c.stazione = 5;
    else if (k == "stazione_navigazione") c.stazione = 6;
    else if (k == "stazione_armi") c.stazione = 7;
    else if (k == "stazione_sonar") c.stazione = 8;
    else if (k == "stazione_centrale") c.stazione = 9;
    else if (k == "pausa") c.pausa = true;
    else if (k == "stadimetro") c.stadimetro = true;
    else if (k == "carta_evento") c.evento = true;
    else if (k == "carta_aggancia") c.aggancia = true;
    else if (k == "carta_ekelund") c.ekelund = true;
    else if (k == "carta_pulisci") c.pulisci = true;
    else if (k == "silenzio_a_bordo") c.silenzio = true;
    else if (k.rfind("tubo_", 0) == 0) c.tubi.push_back(std::stoi(k.substr(5)));   // tubo_1 ... tubo_7
    else if (k == "lancia") c.lancia = true;
    else if (k == "bersaglio") c.bersaglio = true;
    else if (k == "siluro") c.siluro = true;
    else if (k == "cerca") c.cerca = true;
    else if (k == "detona") c.detona = true;
    else if (k == "punto_di_rotta") c.punto = true;
    else if (k == "cancella_punto") c.cancella_punto = true;
    else if (k == "proiezione") c.proiezione = true;
    else if (k == "sfondo") c.sfondo = true;
    else if (k == "mate") c.tma = true;
    else if (k == "filo_sinistra") c.filo_rotta = -1;
    else if (k == "filo_dritta") c.filo_rotta = +1;
    else if (k == "taglia_filo") c.taglia_filo = true;
    else if (k == "variante_arma") c.variante_arma = true;
    else if (k == "enciclopedia") c.enciclopedia = true;
    else if (k == "valore_meno") c.minuti = -1;
    else if (k == "valore_piu") c.minuti = +1;
    else c.nominati.push_back(k);   // li interpreta la stazione (boksit_*, akkord_*, sfoga, compensa_*, tan)
}

}  // namespace m688
