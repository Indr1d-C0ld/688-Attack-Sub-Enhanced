# 688 Attack Sub, Enhanced Edition: the manual

The Enhanced Edition manual is a compendium: whoever plays should find in it anything there is to know about the
simulation, from how to raise the periscope to the formula that decides whether a contact can be heard. It comes in
four volumes.

| Volume | Folder | For | Contents |
|---|---|---|---|
| **1. User's Manual** | `1_uso/` | players | the stations, the controls and the procedures, chapter by chapter, in the order you use them at sea |
| **2. Technical Reference** | `2_riferimento/` | readers who want to understand | every model in the simulation: formulas, parameters, sources, confidence, limits, differences from the Classic |
| **3. History and Units** | `3_storia/` | readers who want to know | the 1989 game, the Cold War under the sea, the theaters, the episodes, every unit and weapon with its history |
| **4. Tactics** | `4_tattiche/` | players who want to win | how to fight with the Enhanced models: the practical rules, the reasons behind them, the numbers measured with the engine and a scene to try them in (index in `4_tattiche/00_indice.md`) |

The original 1989 manual remains the reference for the Classic; its Italian translation is in
`docs/traduzione/manuale`.

## Common rules

- **Language and terms:** American English, with US Navy and NATO terminology of the period. The 1989 terms follow the
  glossary of the translation (`docs/traduzione/glossario.md`, original English column); new terms go in the English
  term lists (`docs/traduzione_en/`) before they are used.
- **Classic and Enhanced:** every feature says where it applies. The Classic is the 1989 game and stays identical.
- **Planned:** a feature that has been decided and is in development, not yet in the game. Check in the code or with
  snapshots that what is described really exists.
- **ESTIMATE:** a value chosen for the game where the sources are silent; always say so.
- **Data tables:** never copied by hand. `tools/pipeline/manuale.py` generates them from the files in `data/motore`,
  between the markers `<!-- generato: NAME -->` and `<!-- fine: NAME -->`, so they never drift away from the game
  (Volume 2, authors' template).
- **Keys:** every new or changed key goes in Appendix A of Volume 1. Command keys come from
  `data/motore/tasti_predefiniti.toml`; screen and station keys are explained in `tools/pipeline/tasti_schermate.toml`,
  and `manuale.py --controlla` reports any key in the code that is missing there.
- **Figures:** in `figure/`, shared by all volumes. Screenshots taken without a window (`--istantanea`, `--schermata`),
  graphics-kit plates, historical photos under free licenses only, credited as in `docs/CREDITI.md`. Figures with text
  have an English version in `docs/manuale_enhanced_en/figure/` with the same path (the SVG diagrams are rebuilt from
  the Italian ones by `tools/pdf/figure_en.py`); the English PDF uses it when present.
- **Cross-references:** written in fixed forms so the PDF can make them clickable: “chapter F1 §2.5”, “chapters C1, C2
  and C4”, “ch. 10”, “chapter 11 of Volume 1”, “Volume 1, §12.9”, “Appendix A”. File names and section numbers are
  the same as in the Italian edition, so the anchors are the same too.

## Editing

The graphics-kit session edits the manual, writes the chapters for its own areas and makes the figures. The chapters
for the other areas are written by the sessions that know them, following the common template in
`2_riferimento/SCHEMA_AUTORI.md`.

The PDF of the four English volumes: `tools/pipeline/manuale_pdf.py --lingua en` (into `rilascio/manuale_en/`).
