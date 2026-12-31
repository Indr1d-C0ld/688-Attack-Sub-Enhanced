// Gli altri posti: uno schermo in piu' (un tablet, docs/33) che mostra una stazione del 688 mentre il PC ne mostra un'altra.
//
// Lo stato di una stazione (il foglio aperto, il sistema scelto, la lente) e' della stazione, e chi la guarda vede lo stesso
// da ogni schermo. Dello schermo sono solo la stazione aperta, le aree da toccare, il puntatore e il registro: stanno in
// AltroPosto, e per il tempo di un disegno o di un comando si scambiano con quelle del PC. Gli ordini vanno nello stesso
// registro della tastiera, nel giro di main: la simulazione resta deterministica e il replay li ha.

#include <algorithm>
#include <utility>

#include "interfaccia.hpp"
#include "missioni/danni_sottomarini.hpp"
#include "nucleo/battello.hpp"
#include "stato_largo.hpp"

namespace m688 {

// Lo scambio, disfatto all'uscita anche con un'eccezione. La scheda dei comandi (F11) e' dello schermo del PC: ferma il tempo,
// ma non copre gli altri posti
struct InterfacciaMissione::Scambio {
    InterfacciaMissione& i;
    AltroPosto& p;
    const bool scheda, pausa;
    Scambio(InterfacciaMissione& ui, AltroPosto& posto) : i(ui), p(posto), scheda(ui.schermata_aperta_), pausa(ui.pausa_) {
        gira();
        i.pausa_ = pausa || scheda;
        i.schermata_aperta_ = false;
    }
    ~Scambio() {
        i.pausa_ = pausa;
        i.schermata_aperta_ = scheda;
        gira();
    }
    Scambio(const Scambio&) = delete;
    Scambio& operator=(const Scambio&) = delete;
    void gira() {
        std::swap(i.stazione_, p.stazione);
        std::swap(i.aree_vista_, p.aree);
        std::swap(i.mouse_stato_, p.mouse);
        std::swap(i.registro_aperto_, p.registro);
    }
};

bool InterfacciaMissione::posto_possibile(int stazione) const {
    if (stazione != 3) return false;   // per ora lo Stato; le altre una alla volta (docs/33 §10)
    const SottomarinoColpito* sc = stato_largo_ && spaccato_ && st_.danni() && m_.giocatore() ? st_.danni()->sottomarino(m_.giocatore()->id) : nullptr;
    return sc && sc->danni;
}

bool InterfacciaMissione::disegna_posto(AltroPosto& p, Tela& t, const StatoPannello& s, Palette& pal) {
    if (!posto_possibile(p.stazione)) {
        p.aree.clear();
        return false;
    }
    const Scambio qui(*this, p);
    disegna_larga(t, s);
    palette_larga(pal, s.luce);
    return true;
}

bool InterfacciaMissione::comandi_posto(AltroPosto& p, const Comandi& c, double dt) {
    // una scelta in corso o la scheda F11 al PC: prima si chiudono la'
    if (scelta_ != Scelta::nessuna || schermata_aperta_ || !posto_possibile(p.stazione)) return false;
    // Passa solo quello che e' della stazione: uscita, pausa, tempo e cambio di stazione restano al PC. Un tocco vale il
    // comando dell'area che ha sotto, dall'ultimo disegno di questo posto
    Comandi tocchi = c;
    for (const auto& [x, y] : c.clic)
        for (const auto& a : p.aree)
            if (a.contiene(x, y)) { applica(a.comando, tocchi); break; }
    Comandi q;
    q.azioni = tocchi.azioni;
    q.cifre = tocchi.cifre;
    q.nominati = tocchi.nominati;
    q.tab = tocchi.tab;
    q.silenzio = tocchi.silenzio;
    q.mouse = tocchi.mouse;
    q.rotella = tocchi.rotella;

    const double t = m_.tempo();
    const int prima = p.stazione;
    {
        const bool gia_al_pc = stazione_ == p.stazione;   // i conti alla rovescia della stazione scorrono una volta sola
        const Scambio qui(*this, p);
        if (q.tab) {   // come in comandi(): il compartimento della lente, poi l'automatico
            const int n = spaccato_->compartimenti();
            if (q.tab > 0) dettaglio_danni_ = dettaglio_danni_ + 1 >= n ? -1 : dettaglio_danni_ + 1;
            else dettaglio_danni_ = dettaglio_danni_ < 0 ? n - 1 : dettaglio_danni_ - 1;
        }
        comandi_stato_largo(q, gia_al_pc ? 0.0 : dt);
        for (const Azione a : q.azioni) {
            azione_posto(a);
            if (scelta_ != Scelta::nessuna) break;
        }
        for (const auto& k : q.nominati) {
            if (k == "registro_messaggi") registro_aperto_ = !registro_aperto_;
            else comando_alfa(k);
        }
        for (const int n : q.cifre)
            if (n >= 1 && n <= 5) pulsante_squadre(n, t);
        if (q.silenzio && st_.armi().ricarica_realistica()) ordina({t, TipoOrdine::silenzio_a_bordo, 0, 0, st_.armi().silenzio() ? 0 : 1});
    }
    if (!posto_possibile(p.stazione)) p.stazione = prima;   // il tasto verso una stazione che qui non c'e' ancora
    return true;
}

}  // namespace m688
