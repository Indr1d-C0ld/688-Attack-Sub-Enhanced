// Dopo l'impaginazione: i trattini morbidi che non vanno a capo si tolgono, quelli dove la parola si spezza diventano un
// trattino vero. Così nel PDF il testo si cerca e si copia intero («Portacontainer», non «Porta­container»), come in
// ogni libro sillabato. La pagina sta già larga quanto la colonna di stampa (manuale.css, @media screen), quindi le righe
// sono quelle della stampa; un trattino morbido spezzato ha la stessa larghezza del trattino che lo sostituisce
// (hyphenate-character). Si aspetta che Charis sia caricato: misurare col carattere di riserva darebbe altre righe.
document.fonts.ready.then(() => {
    const SHY = "­";
    const giro = document.createTreeWalker(document.body, NodeFilter.SHOW_TEXT,
        { acceptNode: (n) => (n.data.includes(SHY) ? NodeFilter.FILTER_ACCEPT : NodeFilter.FILTER_REJECT) });
    const nodi = [];
    while (giro.nextNode()) nodi.push(giro.currentNode);
    const r = document.createRange();
    const da_cambiare = nodi.map((n) => {
        const spezzati = new Set();
        // spezzato se la lettera dopo il trattino sta su una riga più in basso di quella prima. Non basta guardare se il
        // trattino ha larghezza: dentro una legatura («ff», «fi», «ffl») il suo riquadro è quello della legatura intera,
        // e così «efficienza» e «debriefing» prendevano un trattino in mezzo alla riga (14/12/2026, B1)
        const riquadro = (da) => {
            r.setStart(n, da);
            r.setEnd(n, da + 1);
            return r.getBoundingClientRect();
        };
        // Il trattino disegnato è a fine riga, salvo dentro una legatura: lì si controlla che la parola continui sotto.
        // Quello disegnato ma non a capo (la legatura) resta un trattino morbido: toglierlo cambiava le righe della stampa
        // e una parola troppo lunga allargava la pagina, che Chromium rimpiccioliva tutta (volume 2 da 432 a 320
        // pagine, 15/12/2026, principale)
        for (let i = n.data.indexOf(SHY); i >= 0; i = n.data.indexOf(SHY, i + 1)) {
            if (riquadro(i).width <= 0.5) continue;                         // non disegnato: si toglie
            if (i > 0 && i + 1 < n.data.length) {
                const prima = riquadro(i - 1), dopo = riquadro(i + 1);
                if (dopo.top - prima.top <= prima.height / 2) { spezzati.add(-1 - i); continue; }   // legatura: resta
            }
            spezzati.add(i);                                               // a fine riga: trattino vero
        }
        return spezzati;
    });
    // prima si misura tutto, poi si cambia: cambiare un nodo non deve spostare le misure degli altri
    nodi.forEach((n, k) => {
        let s = "";
        for (let i = 0; i < n.data.length; ++i) {
            const c = n.data[i];
            if (c !== SHY) s += c;
            else if (da_cambiare[k].has(i)) s += "-";
            else if (da_cambiare[k].has(-1 - i)) s += SHY;
        }
        n.data = s;
    });
    document.documentElement.dataset.sillabe = "fatte";
});
