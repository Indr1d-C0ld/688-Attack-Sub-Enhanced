#include "nucleo/mappa_tasti.hpp"
#include "nucleo/lingua.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <toml.hpp>

namespace m688 {

namespace {
struct Predefinito {
    std::string_view comando, tasto;
};

// Tasti del manuale dell'originale [r. 3274-3366] e ordini rapidi del §5
constexpr Predefinito PREDEFINITI[] = {
    {"esci", "Esc"}, {"conferma", "Invio"}, {"conferma", "Tastierino Invio"},
    {"zona_avanti", "Tab"}, {"zona_indietro", "Maiusc+Tab"},
    {"cambia_ingrandimento", "Su"}, {"cambia_ingrandimento", "Giu"}, {"ingrandisci", "I"}, {"riduci", "O"},
    {"compressione_piu", "Pag Su"}, {"compressione_meno", "Pag Giu"},
    {"verita", "V"}, {"istantanea", "F12"}, {"uscita_schermo", "F10"}, {"schermo_intero", "Alt+Invio"},
    {"stazione_radio", "F2"}, {"stazione_stato", "F3"}, {"stazione_manovra", "F4"}, {"stazione_periscopio", "F5"}, {"stazione_navigazione", "F6"}, {"stazione_armi", "F7"},
    {"stazione_sonar", "F8"}, {"stazione_centrale", "F9"}, {"pausa", "P"},
    {"tubo_1", "R"}, {"tubo_5", "A"}, {"tubo_7", "M"},
    {"pulsante_1", "1"}, {"pulsante_2", "2"}, {"pulsante_3", "3"}, {"pulsante_4", "4"}, {"pulsante_5", "5"},
    {"pulsante_6", "6"}, {"pulsante_7", "7"}, {"pulsante_8", "8"}, {"pulsante_9", "9"},
    {"lancia", "L"}, {"bersaglio", "G"}, {"siluro", "S"}, {"cerca", "C"}, {"detona", "D"},
    {"punto_di_rotta", "W"}, {"cancella_punto", "K"}, {"proiezione", "J"}, {"sfondo", "B"}, {"mate", "T"},
    {"filo_sinistra", "Z"}, {"filo_dritta", "X"}, {"taglia_filo", "Y"}, {"variante_arma", "Ctrl+V"}, {"enciclopedia", "F1"},
    {"valore_meno", "["}, {"valore_piu", "]"},
    {"telegrafo_avanti", "+"}, {"telegrafo_avanti", "Tastierino +"}, {"telegrafo_avanti", "="},
    {"telegrafo_indietro", "-"}, {"telegrafo_indietro", "Tastierino -"},
    {"timone_sinistra", "Tastierino 4"}, {"timone_dritta", "Tastierino 6"}, {"timone_centro", "Tastierino 5"},
    {"barra_su", "Tastierino 8"}, {"barra_giu", "Tastierino 2"}, {"barra_zero", "Tastierino 0"},
    {"pilota_automatico", "."}, {"pilota_automatico", "Tastierino ."},
    {"periscopio", "U"}, {"antenna", "N"}, {"stadimetro", "H"},
    {"quota_periscopica", "Ctrl+P"}, {"quota_150_piedi", "Ctrl+1"}, {"emersione_emergenza", "Ctrl+E"},
    {"posati", "Ctrl+F"}, {"immersione_emergenza", "Ctrl+D"},
    // l'Alfa nell'Enhanced: Boksit, ПОКС e Akkord (anche dai pulsanti dei pulti)
    {"boksit_rotta", "Ctrl+B"}, {"boksit_quota", "Ctrl+U"}, {"boksit_tappa", "Ctrl+T"}, {"tan", "Ctrl+N"},
    {"sfoga", "Ctrl+G"}, {"compensa_piu", "Ctrl+K"}, {"compensa_meno", "Ctrl+J"},
    {"akkord_designa", "Ctrl+A"}, {"akkord_1", "Ctrl+5"}, {"akkord_2", "Ctrl+6"}, {"akkord_3", "Ctrl+7"},
    {"bqs15", "Ctrl+M"}, {"radar_giocatore", "Ctrl+R"}, {"punto_nave", "Ctrl+O"}, {"aiuto_comandi", "F11"}, {"muto", "Ctrl+Q"}, {"registro_messaggi", "Ctrl+L"}, {"guida_punto", "Ctrl+I"}, {"intercettazione", "Ctrl+W"}, {"quadro_fondale", "Ctrl+H"},
    {"libretto", "Ctrl+Z"}, {"osserva_aob", "Spazio"},
    {"silenzio_a_bordo", "Ctrl+S"}, {"carta_evento", "E"}, {"carta_aggancia", "F"}, {"carta_ekelund", "Q"}, {"carta_pulisci", "Ctrl+X"},
};
}  // namespace

const std::vector<VoceComando>& comandi_rimappabili() {
    static const std::vector<VoceComando> v = {
        {"esci", N_("esce dal gioco; in una scelta la annulla")},
        {"conferma", N_("conferma la scelta in corso")},
        {"zona_avanti", N_("scelta: zona successiva; Armi dell'Enhanced: campo successivo")},
        {"zona_indietro", N_("scelta: zona precedente")},
        {"cambia_ingrandimento", N_("periscopio: 1,5x o 6x")},
        {"ingrandisci", N_("periscopio: 6x; carta: zoom in avanti")},
        {"riduci", N_("carta: zoom all'indietro")},
        {"compressione_piu", N_("raddoppia la compressione del tempo")},
        {"compressione_meno", N_("dimezza la compressione del tempo")},
        {"verita", N_("diagnosi: classe, distanza e AOB veri")},
        {"istantanea", N_("salva la schermata in BMP")},
        {"uscita_schermo", N_("uscita a schermo: nitida, sharp bilinear, sharp bilinear col CRT (E9 §2.1)")},
        {"schermo_intero", N_("schermo intero o finestra, da ogni schermata")},
        {"stazione_radio", N_("stazione Radio (archivio dei messaggi; nell'Enhanced la sala radio)")},
        {"stazione_stato", N_("stazione Stato (quadro danni)")},
        {"stazione_manovra", N_("stazione Manovra")},
        {"stazione_periscopio", N_("stazione Periscopio (Enhanced: i periscopi veri)")},
        {"stazione_navigazione", N_("stazione Navigazione (carta)")},
        {"stazione_armi", N_("stazione Armi")},
        {"stazione_sonar", N_("stazione Sonar")},
        {"stazione_centrale", N_("Centrale: stato rapido e menu (nel classico ferma il tempo)")},
        {"pausa", N_("pausa (Enhanced; nel classico ferma il tempo anche la Centrale)")},
        {"tubo_1", N_("tubo 1")}, {"tubo_5", N_("tubo 5 (primo ausiliario)")}, {"tubo_7", N_("tubo 7 (missili)")},
        {"tubo_2", N_("tubo 2 (pannello Armi della Fase 3)")}, {"tubo_3", N_("tubo 3")}, {"tubo_4", N_("tubo 4")}, {"tubo_6", N_("tubo 6")},
        {"pulsante_1", N_("pulsante 1 della stazione")}, {"pulsante_2", N_("pulsante 2")}, {"pulsante_3", N_("pulsante 3")},
        {"pulsante_4", N_("pulsante 4")}, {"pulsante_5", N_("pulsante 5")}, {"pulsante_6", N_("pulsante 6")},
        {"pulsante_7", N_("pulsante 7")}, {"pulsante_8", N_("pulsante 8")}, {"pulsante_9", N_("pulsante 9")},
        {"lancia", N_("lancio dal tubo selezionato")},
        {"bersaglio", N_("TARGET: scelta del bersaglio")},
        {"siluro", N_("siluro filoguidato successivo")},
        {"cerca", N_("classico: CERCA; Enhanced: testa attiva")},
        {"detona", N_("classico: DETONATE; Enhanced: spegnimento")},
        {"punto_di_rotta", N_("carta: nuovo punto di rotta")},
        {"cancella_punto", N_("carta: cancella l'ultimo punto")},
        {"proiezione", N_("carta: proiezione a N minuti")},
        {"sfondo", N_("carta: sfondo senza fondale (Enhanced: stile della carta)")},
        {"mate", N_("carta: strumento MATE della TMA")},
        {"filo_sinistra", N_("siluro via filo: rotta -10 gradi")},
        {"filo_dritta", N_("siluro via filo: rotta +10 gradi")},
        {"taglia_filo", N_("siluro: taglia il filo")},
        {"variante_arma", N_("Armi dell'Enhanced: arma successiva della rastrelliera nel tubo scelto")},
        {"enciclopedia", N_("il Museo dal menu; in missione la scheda dell'enciclopedia (Enhanced)")},
        {"valore_meno", N_("carta: minuti -1; Armi dell'Enhanced: valore precedente; Manovra del 688: angolo massimo -5°")},
        {"valore_piu", N_("carta: minuti +1; Armi dell'Enhanced: valore successivo; Manovra del 688: angolo massimo +5°")},
        {"telegrafo_avanti", N_("telegrafo avanti di una posizione")},
        {"telegrafo_indietro", N_("telegrafo indietro di una posizione")},
        {"timone_sinistra", N_("timone uno scatto a sinistra")},
        {"timone_dritta", N_("timone uno scatto a dritta")},
        {"timone_centro", N_("timone al centro")},
        {"barra_su", N_("barra di immersione su (Enhanced: quota -15 m)")},
        {"barra_giu", N_("barra di immersione giu' (Enhanced: quota +15 m)")},
        {"barra_zero", N_("barra a zero: tiene la quota")},
        {"pilota_automatico", N_("pilota automatico")},
        {"periscopio", N_("periscopio su o giu'")},
        {"antenna", N_("antenna su o giu'")},
        {"stadimetro", N_("periscopio: distanza del bersaglio dall'altezza dell'albero")},
        {"quota_periscopica", N_("quota periscopica")},
        {"quota_150_piedi", N_("150 piedi")},
        {"emersione_emergenza", N_("emersione d'emergenza")},
        {"posati", N_("Enhanced: posarsi sul fondo")},
        {"immersione_emergenza", N_("Enhanced: immersione d'emergenza, avanti tutta alla quota di sicurezza")},
        {"boksit_rotta", N_("Alfa: Boksit, modo della rotta (manuale, automatico, programma)")},
        {"boksit_quota", N_("Alfa: Boksit, modo della quota (manuale, automatico, programma)")},
        {"boksit_tappa", N_("Alfa: Boksit, il programma dai punti di rotta della carta")},
        {"tan", N_("Alfa: Tan, assetto automatico inserito o disinserito")},
        {"sfoga", N_("Enhanced: apre gli sfoghi delle casse principali (sull'Alfa, ПОКС)")},
        {"compensa_piu", N_("Enhanced: imbarca mezzo metro cubo nelle casse d'assetto (sull'Alfa, ПОКС)")},
        {"compensa_meno", N_("Enhanced: espelle mezzo metro cubo dalle casse d'assetto (sull'Alfa, ПОКС)")},
        {"akkord_designa", N_("Alfa: Akkord, designa il bersaglio corrente in uno slot libero")},
        {"akkord_1", N_("Alfa: Akkord, sceglie il bersaglio 1")},
        {"akkord_2", N_("Alfa: Akkord, sceglie il bersaglio 2")},
        {"akkord_3", N_("Alfa: Akkord, sceglie il bersaglio 3")},
        {"bqs15", N_("688: BQS-15, il sonar per le mine acceso o spento")},
        {"radar_giocatore", N_("Enhanced: il radar del battello, emerso o con l'albero su a quota periscopica")},
        {"punto_nave", N_("carta, navigazione realistica: il menu dei punti nave (Transit, Omega, stelle...)")},
        {"aiuto_comandi", N_("la schermata dei comandi, da ogni stazione")},
        {"muto", N_("classico: suoni spenti o accesi, come Ctrl-Q nel 1989 (Ctrl+N: senza campioni)")},
        {"registro_messaggi", N_("Enhanced: il registro dei messaggi di bordo, da ogni stazione")},
        {"intercettazione", N_("Enhanced: la pagina dell'intercettazione del sonar (WLR-9), da ogni stazione")},
        {"quadro_fondale", N_("Enhanced: la pagina del quadro del fondale alla Navigazione (ecoscandaglio, sezione di prua, ritorni), da ogni stazione")},
        {"libretto", N_("Enhanced: il libretto di riconoscimento accanto alla vista del Periscopio, da ogni stazione (Tab sfoglia, Invio identifica il bersaglio, [ ] l'altezza d'albero a mano, Z X l'AOB)")},
        {"osserva_aob", N_("Enhanced, libretto aperto: l'angolo sulla prora impostato va alla TMA, a periscopio alzato")},
        {"guida_punto", N_("carta: DIRECT, il siluro filoguidato scelto verso un punto")},
        {"silenzio_a_bordo", N_("Enhanced: silenzio a bordo (ricariche piu' lente e senza rumore)")},
        {"carta_evento", N_("carta dell'Enhanced: evento con l'ora sulla posizione del battello")},
        {"carta_aggancia", N_("carta dell'Enhanced: aggancia l'estremo del righello al battello o al contatto piu' vicino")},
        {"carta_ekelund", N_("carta dell'Enhanced: regolo di Ekelund")},
        {"carta_pulisci", N_("carta dell'Enhanced: pulisce il lucido (tratti, linee, eventi, datum)")},
    };
    return v;
}

MappaTasti MappaTasti::predefinita() {
    MappaTasti m;
    for (const auto& p : PREDEFINITI) m.lega(std::string(p.tasto), std::string(p.comando));
    return m;
}

void MappaTasti::lega(const std::string& tasto, const std::string& comando) {
    if (!tasto.empty()) tasto_comando_[tasto] = comando;   // un tasto ha un comando solo: l'ultimo vince
}

std::string MappaTasti::comando(const std::string& tasto) const {
    const auto it = tasto_comando_.find(tasto);
    return it == tasto_comando_.end() ? std::string{} : it->second;
}

std::vector<std::string> MappaTasti::tasti(std::string_view comando) const {
    std::vector<std::string> r;
    for (const auto& [t, c] : tasto_comando_)
        if (c == comando) r.push_back(t);
    return r;
}

void MappaTasti::applica_testo(const std::string& testo) {
    toml::table radice;
    try {
        radice = toml::parse(testo);
    } catch (const toml::parse_error& e) {
        throw std::runtime_error(std::string("tasti: ") + std::string(e.description()));
    }
    const auto* t = radice["tasti"].as_table();
    if (!t) return;
    for (const auto& [chiave, valore] : *t) {
        const std::string comando(chiave.str());
        bool noto = false;
        for (const auto& v : comandi_rimappabili()) noto = noto || v.id == comando;
        if (!noto) throw std::runtime_error("tasti: comando sconosciuto «" + comando + "»");
        std::vector<std::string> nuovi;
        if (const auto* s = valore.as_string()) nuovi.push_back(s->get());
        else if (const auto* a = valore.as_array()) {
            for (const auto& x : *a) {
                const auto* s2 = x.as_string();
                if (!s2) throw std::runtime_error("tasti: «" + comando + "» vuole nomi di tasti fra virgolette");
                nuovi.push_back(s2->get());
            }
        } else {
            throw std::runtime_error("tasti: «" + comando + "» vuole un tasto o un elenco di tasti");
        }
        for (const auto& vecchio : tasti(comando)) tasto_comando_.erase(vecchio);
        for (const auto& n : nuovi) lega(n, comando);
    }
}

void MappaTasti::carica(const std::string& percorso) {
    std::ifstream f(percorso);
    if (!f) throw std::runtime_error("tasti: impossibile aprire " + percorso);
    std::stringstream ss;
    ss << f.rdbuf();
    applica_testo(ss.str());
}

std::string MappaTasti::come_toml() const {
    // i commenti nella lingua del gioco (il formato, le chiavi e i nomi dei tasti restano)
    std::string r = std::string("# ") + tr("Tasti di 688 Attack Sub - Enhanced (melchior688 --tasti FILE). Per ogni comando un tasto o un elenco;") +
                    "\n# " + tr("\"\" toglie il comando. Nomi: lettere e cifre come sono, F1-F12, Tastierino 0-9 + - . Invio,") +
                    "\n# " + tr("Su Giu Sinistra Destra, Pag Su, Pag Giu, Invio, Esc, Tab, Spazio, con Ctrl+ e Maiusc+ davanti; Alt+ solo con Invio.") +
                    "\n\n[tasti]\n";
    for (const auto& v : comandi_rimappabili()) {
        const auto t = tasti(v.id);
        std::string valore;
        if (t.size() == 1) valore = "\"" + t.front() + "\"";
        else {
            valore = "[";
            for (std::size_t i = 0; i < t.size(); ++i) valore += (i ? ", \"" : "\"") + t[i] + "\"";
            valore += "]";
        }
        if (t.empty()) valore = "\"\"";
        r += std::string(v.id) + " = " + valore + "   # " + tr(std::string(v.descrizione)) + "\n";
    }
    return r;
}

}  // namespace m688
