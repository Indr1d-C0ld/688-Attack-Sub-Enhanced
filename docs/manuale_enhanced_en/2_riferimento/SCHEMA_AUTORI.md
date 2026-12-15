# Authors' Template for Volume 2

Every chapter of the technical reference follows the same template, so the reader knows where to find what. The editor
(the kit session) revises the texts, standardizes the terms and makes the figures.

## Files

- `2_riferimento/<sigla>_<nome>.md`, for example `C1_equazione_del_sonar.md`. The code is the one in the index.
- At the top: title, author (the session), date of the last revision, status (draft, reviewed).

## The eight sections

### 1. What it is for

One paragraph for the player: what this model decides in the game, and why it matters. No formulas.

### 2. The model

The heart of the chapter. For each quantity:
- what it is, with its unit of measure;
- the formula, written in plain text or in a code block (`TL = 20 log r + α r`), with every symbol explained right
  below;
- the parameters with their values, and where they live: the data file (`data/motore/acustica.toml [firme.victor3]`) or
  the constant in the code (`nucleo/src/danni.cpp`, `p_fuoco`);
- the order of the steps when it matters (what is computed first, at what rate).

A numerical example for the main formulas: “a Victor III at 5 knots and 10 km, in the Norwegian Sea in October, below
the layer…”.

### 3. Sources and confidence

For each important parameter: the source (dossier and section, `dossier 02 §5.3 [Urick]`) and the confidence (high,
medium, low, **ESTIMATE**). The ESTIMATES say why that value was chosen.

### 4. Classic and Enhanced

What holds in the Classic (as it was in 1989, with the numbers derived from the executable) and what holds only in the
Enhanced. If the model does not exist in the Classic, say so in one line.

### 5. How it shows in the game

Where the player meets the model: stations, panels, onboard messages (with the number, `message 447`), effects,
sounds, debriefing. Refer to the chapter of Volume 1 where its use is explained.

### 6. Calibration and tests

The cases the model is calibrated on (historical cases, unit-versus-unit trials) with the results, and the automated
tests that hold it in place (`test/prove_danni.cpp` (`danni:`): “artillery shells above the waterline”).

### 7. Known limits and planned work

What the model simplifies or does not do, and what has been decided but not yet done (**planned**).

### 8. References

Code and data files, research dossiers, design documents (`docs/10`, `docs/16`…).

## Data tables

Tables that come from `data/motore` are not written by hand. You put in the placeholder and
`tools/pipeline/manuale.py` fills it:

```
<!-- generato: firme_acustiche -->
<!-- fine: firme_acustiche -->
```

The name says which table. The tables of an area are written by whoever writes its chapters, in a module of their own:
`tools/pipeline/manuale_<area>.py` with a dictionary `TABELLE_<AREA>` (name → function that receives the data folder
as a `pathlib.Path` and returns the table's markdown). `manuale.py` imports them by itself (today `manuale_acustica` and
`manuale_missioni`; for a new area tell the editor, who adds a line). A placeholder for a table that does not exist yet
stays as it is, with a warning. From `manuale.py` you can reuse `numero` (decimal comma), `glossario` (terms and accents
of the texts taken from the data) and `RADICE`, importing them inside the functions. Small tables belonging to a single chapter (three or four example rows) can be written
by hand, with the source.

## Style

- American English, with the translation glossary (`docs/traduzione/glossario.md`, read from Italian back to English)
  and the term lists `docs/traduzione_en/termini_*.md`: depth, bearing, towed array, dive planes, decoy, sonobuoy. A new
  term is proposed to the editor before it is used.
- Short sentences, one thing per sentence; lists for sequences; no emphasis.
- Numbers with a decimal point (3.5 kg), SI units next to feet and knots where the game uses them.
- Names of classes, systems and designations as in the game (Los Angeles, Alfa, BQQ-5, Akkord); Cyrillic transliterated
  as in the Museum, with the original in parentheses at first use (ПОКС).
- No text copied from the sources: paraphrase and cite.
- Formulas are verified against the code, not against the design document: if they diverge the code prevails, and the
  difference is reported.

## Figures

They are requested from the editor, saying what to show. The editor makes them without a window (`--istantanea`,
`--schermata`, the tools in `engine/strumenti`) or with the kit's plates, and puts them in `figure/`. Function plots
(transmission loss, Wenz curves, flooding times) are generated from scripts, with the game's data.
