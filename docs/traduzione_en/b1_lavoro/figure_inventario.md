# Figure del manuale con testo: inventario per l'inglese (B1, 14/12/2026)

Il PDF inglese (`manuale_pdf.py --lingua en`) prende ogni figura da `docs/manuale_enhanced_en/figure/<percorso>` se
c'è, se no dall'italiano. Quindi una figura senza versione inglese esce ancora in italiano: niente si rompe.

## Fatte: i 25 schemi SVG (volume 2)

`acustica/` (8), `riferimento/` (4), `schemi/` (13): disegnati da `tools/manuale/figure_*.py` con le scritte in
italiano nel codice. `tools/pdf/figure_en.py` prende gli SVG italiani e ne volta le scritte (`<text>`, `<title>`) col
dizionario `tools/pdf/figure_en.json` (269 scritte); i numeri passano da soli col punto decimale. Uscita in
`docs/manuale_enhanced_en/figure/{acustica,riferimento,schemi}/`. Controllate a vista su quattro fogli: tre scritte
accorciate perché uscivano dal riquadro (c5_falso_victor, c13_due_gambe, c9_stadimetro). Rifatte le italiane, si
rilancia lo script: una scritta nuova senza traduzione lo fa uscire con 1.

## Senza testo da tradurre

- `acustica/c4_firma_victor3.png`: cascata e LOFAR, scritte BTR, LOFAR, HZ (uguali in inglese).
- `unita/*.png` (234): le sagome in gioco dell'enciclopedia, senza scritte.
- `decorazioni/*.png` (42): nastrini e medaglie.
- `foto/*.jpg`: foto storiche (i crediti sono nelle didascalie, già tradotte).
- `e2_perry_mk48.png`: solo la scala dei gradi.

## Da rifare col gioco in inglese: 49 schermate in `figure/*.png`

Tutte con l'interfaccia italiana (barre, pulsanti, pannelli, messaggi). Si rifanno quando A ha il catalogo
dell'interfaccia (`data/motore/lingua/en/codice_*.tsv`) e il motore con `--lingua en` (in costruzione in
`engine/build_en`), con le stesse missioni, gli stessi secondi e gli stessi tasti delle italiane, aggiungendo
`--lingua en`, e si mettono in `docs/manuale_enhanced_en/figure/` con lo stesso nome.

| Figura | Volumi | Ricetta nota |
|---|---|---|
| sonar_688, sonar_688_1989, sonar_alfa, sonar_analizzatore, sonar_analizzatore_nome, sonar_demon, sonar_righe, sonar_storia | 1, 2 | `tools/re/prove/figure_sonar/rifai_1911.sh` (punta a `/home/randolph/Claude/melchior-688`: va portato sulla copia) |
| centrale_688, centrale_688_notte, centrale_alfa, albo_ritratti, fascicolo_ritratto | 1 | `tools/pixellab_gioco/istantanee.sh` (`--grafica-pixellab`, albo di prova) |
| armi_688, armi_alfa, carta_688_mate, carta_alfa, manovra_688, manovra_alfa, radio_688, stato_688, squadre_688, squadre_alfa, periscopio_688, comandi_688, pagina_tiro_missili, quadro_fondale, ghiaccio_polynya, elicottero_sonar_calato, mare_2_5_7, sala_siluri, pannelli_688_rossa, pannelli_alfa | 1, 2 | nessuno script: `--missione … --stazione N --secondi … --istantanea`, le scene nelle didascalie e in `tools/rilascio/crediti_scatti/` |
| albo_onore, bacheca, briefing, debriefing, editor, missione_rapida, scelta_missione, replay, rapporto_pattuglia, statistiche_globali, statistiche_sandbox, serie_sandbox, vivo_sandbox, profilo_suono_vivo, libretto_tavola_krivak2 | 1, 2, 3 | `--schermata <nome> --istantanea` (le schermate fuori dal mare) |

Le copertine dei PDF usano centrale_688 (vol. 1), sonar_688 (vol. 2), periscopio_688 (vol. 3), carta_688_mate (vol. 4).
