# B1 translation brief: Enhanced manual, Volumes 1 and 4 (Italian → American English)

Project: remake of *688 Attack Sub* (1989, Electronic Arts / Aegis), "Enhanced edition". Work only in
`/media/randolph/Data/Claude/melchior-688-en`. Source: `docs/manuale_enhanced/<vol>/<file>.md`. Target:
`docs/manuale_enhanced_en/<vol>/<same file name>.md`. Never write anywhere else except your own terms file
(`docs/traduzione_en/b1_lavoro/termini_<batch>.md`). Never touch `/media/randolph/Data/Claude/melchior-688`.
No git, no sudo, no downloads, no pip install.

## Goal and register

A complete, fluent, technical American English manual, as if written by an American naval-sim author who knows the
US Navy of the 1980s. Not word-for-word: rewrite sentences so they read naturally, but keep every fact, number, caveat,
example and nuance. Nothing is summarized or dropped, nothing is added. Address the reader as "you" where the Italian
uses impersonal or "si" forms. Short, dry, precise; the dry irony stays.

## Structure (the PDF build depends on this, do not deviate)

1. Same file name, same order of everything. Same headings, same levels, **same number prefix** on each heading
   (`## 2.5 Il registro` → `## 2.5 The log`); unnumbered headings stay unnumbered and in the same order.
2. Markdown kept exactly: tables (same columns and rows), lists, bold/italics, code spans, fenced blocks,
   `![alt](../figure/x.png)` links (path unchanged; translate the alt text), links to other `.md` files (path unchanged).
   Figure captions are the italic paragraph right after an image: keep them a single italic paragraph `*…*`.
   Wrap lines at about 120 characters like the source (not critical).
3. **Generated blocks**: everything between `<!-- generato: NAME -->` and `<!-- fine: NAME -->` is copied **verbatim,
   in Italian**, markers included. Another session regenerates them in English. Do not translate them.
4. Other HTML comments: translate their text, keep them as comments.
5. Code, file names, paths, command-line flags (`--grafica-procedurale`), preference/TOML keys and values
   (`grafica = "procedurale"`), Lua, key names (`Ctrl`, `F4`, `Shift`), data identifiers: **unchanged**.

## Cross-references (fixed English forms; the PDF makes them clickable)

| Italian | English |
|---|---|
| capitolo F1, capitolo F1 §2.5, capitolo C12 §2.3 e §2.11 | chapter F1, chapter F1 §2.5, chapter C12 §2.3 and §2.11 |
| capitoli C1, C2 e C4; capitoli 2-7 | chapters C1, C2 and C4; chapters 2-7 |
| cap. 10, cap. 2.9, cap. 5 §5.4 | ch. 10, ch. 2.9, ch. 5 §5.4 |
| capitolo 11 del volume 1 | chapter 11 of Volume 1 |
| volume 1, cap. 4; volume 1, §12.9; volume 2 | Volume 1, ch. 4; Volume 1, §12.9; Volume 2 |
| appendice A; A.17 | Appendix A; A.17 |
| §2.7 (alone) | §2.7 |
| dossier 01 §2 (external) | dossier 01 §2 |

Keep the reference in the same place in the sentence where possible; "chapter" lowercase mid-sentence, "Volume" always
capitalized.

## Work notes (the PDF strips them only with these exact words)

| Italian | English |
|---|---|
| `*Autore: …*`, `*Autori: …*` (line under the title) | `*Author: …*`, `*Authors: …*` |
| sentences starting «Revisione…», «Stato…», «Curatore…», «Bozza del…» | «Review…», «Status…», «Editor…», «Draft of…» |
| `## Stato`, `## Stato dei capitoli`, `## Appendici generate dai dati`, `## Appendici` (in 00_indice) | `## Status`, `## Chapter status`, `## Generated appendices`, `## Appendices` |
| «Indice approvato (26/10/2026).» | «Index approved (26/10/2026).» |
| «*Indice del … Curatore: kit.*» | «*Index of … Editor: kit.*» |
| «Le tabelle copiate dal volume 2 si rigenerano …» | «The tables copied from Volume 2 are regenerated …» |
| «Da ricercare con le fonti dell'epoca.» | «To be researched with period sources.» |
| table column «Autore» | «Author» |

## Typography and numbers

- Decimal point and thousands comma: `110,3 m` → `110.3 m`, `1.000` / `1 000` → `1,000`, `0,25` → `0.25`.
  Ranges with an en dash as in the source. Dates: keep `26/10/2026` style only inside work notes; in prose write
  "October 26, 2026".
- Units as in the Italian (metric where it is metric, feet and knots where the source has them). `nodi` → knots
  (`kn` in tables), `miglia nautiche` / `mn` → nautical miles / `nm`, `piedi` → feet / `ft`, `uzly` stays.
- «…» → “…” (American quotes; single ‘…’ inside). Em dashes as in the source.
- **STIMA** → **ESTIMATE** (always uppercase, it is a marker). **In arrivo** → **Planned** (status marker: decided
  and in development, not yet in the game).
- Italian spellings of place names → English names (Fær Øer → Faroe Islands, Poljarnyj → Polyarny, Gibilterra →
  Gibraltar, Mar di Norvegia → Norwegian Sea, Golfo di Biscaglia → Bay of Biscay, Bocche di Cattaro → Bay of Kotor).

## Terminology (fixed for all B1 batches)

Authority for 1989 terms: `docs/traduzione/glossario.md` (column "Inglese/Originale" is the 1989 English).
The original 1989 English manual text is in `docs/traduzione_en/b1_lavoro/manuale_originale_1989_en.txt`; original
English UI strings in `docs/traduzione/interfaccia_en.json`, original messages in `docs/traduzione/memoria_en.json`.
When the Italian quotes a **Classic** (1989) screen label or message, use the **original 1989 English wording**, not a
back-translation.

| Italian | English |
|---|---|
| classico / il classico; Enhanced | the Classic (Classic mode); the Enhanced (edition) |
| regola classica / regola di simulazione | classic rules / simulation rules |
| modo 1989 / modo moderno | 1989 mode / modern mode |
| battello | boat (submarines are "boats") |
| Centrale (F9, the station); centrale (the room) | Conn (F9), as the 1989 CONN; control room |
| Radio (F2), Stato (F3), Manovra (F4), Periscopio (F5), Navigazione (F6), Armi (F7), Sonar (F8) | Radio (F2), Status (F3), Ship Control (F4), Periscope (F5), Navigation (F6), Weapons (F7), Sonar (F8) |
| stazione, consolle, pulsante, tasto, spia | station, console, button, key, indicator light |
| barra dei messaggi | message bar |
| quota; quota periscopica; quota di collaudo / di collasso | depth; periscope depth; test depth / collapse (crush) depth |
| rotta; rilevamento; distanza | course (heading for the ship's head); bearing; range |
| timone; a dritta / a sinistra; barra tutta | rudder; right / left (US Navy helm orders: "right 15 degrees rudder"); full rudder |
| timoni orizzontali; casse zavorra; assetto | planes (sail/fairwater and stern planes); ballast tanks; trim |
| telegrafo | engine order telegraph (annunciator) |
| massima forza / tutta avanti | flank / full ahead |
| carta; tavolo di carteggio; punto di rotta | chart; plotting table; waypoint |
| soluzione di tiro; tiro | firing solution; fire control |
| siluro, tubo, rastrelliera, ricarica, sala siluri | torpedo, tube, stowage racks, reload, torpedo room |
| esca (acustica); lanciatore di esche | decoy (noisemaker in the Classic); countermeasure launcher |
| guida via filo; filo tranciato | wire guidance; wire cut |
| programma di ricerca | search pattern |
| antenna rimorchiata («schiera») | towed array |
| cascata | waterfall |
| cuffia | headphones (aural / listening) |
| sonarista | sonar operator (the sonar supervisor when it is the AI crew member who reports) |
| firma acustica; righe (spettrali) | acoustic signature; (spectral) lines / tonals |
| cono d'ombra poppiero | baffles |
| strato termico, termoclino, canale superficiale, zona d'ombra, zona di convergenza | layer, thermocline, surface duct, shadow zone, convergence zone (CZ) |
| fondale | bottom (seabed) |
| contatto; bersaglio; classificare | contact; target; classify |
| guardata (al periscopio) | periscope look (a "look") |
| libretto di riconoscimento; stadimetro | recognition book; stadimeter |
| sala radio; telescrivente; trasmissione circolare | radio room; teletype; broadcast |
| quadro danni; allagamento; falla; squadre; compartimento | damage control panel; flooding; hull breach; damage control parties; compartment |
| comandante (in dialogue) / compagno comandante | Captain / Comrade Captain |
| comandante in seconda; ufficiale di rotta | executive officer (XO); navigator |
| carriera; decorazioni; albo d'onore; gradi | career; decorations (awards); Honor Roll; ranks |
| albo dei comandanti; fascicolo; riconoscimenti | Captains' Roster; service record; achievements |
| vetrino (sandbox); vetrino di Dio; vista dal vivo | slide; God's-eye slide; God's-eye view |
| testa (del siluro); quadro del fondale; regolo di Ekelund; illuminanti | seeker; bottom display; Ekelund ranging; star shells |
| registro; storico della partita; ripresa | log; game history; resume (from any moment) |
| missioni rapide; libreria; editor; pacchetti; museo; enciclopedia | quick missions; library; editor; packages; Museum; Encyclopedia |
| teatro | theater |
| lato (USA / sovietico) | side (US / Soviet) |
| tavola del kit grafico | graphics-kit plate |
| antisommergibile (ASW) | antisubmarine (ASW) |
| Marina sovietica (VMF) | Soviet Navy (VMF) |

Soviet transliterations stay (KURS, GLUB, PULT ZHIVUCHESTI, OTSEK, ZADANO, FAKT, Boksit, Akkord…). 688 console labels
already in English (FLOOD CONTROL, SHIP CONTROL, CAV…) stay. For an Enhanced on-screen label quoted in Italian
(a button, a menu item, a message), give a natural short English label in the style of the 688 consoles and list it
in your terms file: another session is translating the game UI and will reconcile.

## Your terms file

`docs/traduzione_en/b1_lavoro/termini_<batch>.md`: one table row per **new** term you had to decide that is not in
the table above (Italian → English → note), plus every on-screen label you translated. Keep it short.

## Finish

Re-read your English against the Italian once, paragraph by paragraph: nothing missing, numbers identical (with the
decimal point), headings and references in the right form. Then check mechanically:
`python3 docs/traduzione_en/b1_lavoro/controlla_traduzione.py <vol>/<file>.md` (compares headings, generated blocks,
figures, tables, links and references between the two versions) and fix whatever it reports.
