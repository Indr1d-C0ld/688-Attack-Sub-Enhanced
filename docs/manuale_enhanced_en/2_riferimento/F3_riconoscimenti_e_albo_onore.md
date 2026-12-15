# F3. Achievements and Honor Roll

*Author: disassembler. Review of 26/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

It keeps count of what the commander has done, beyond the score: sinking without ever pinging, passing between the
buoys without being seen, copying every radio broadcast, playing the 22 original missions. **Achievements** are earned
in levels, for the commander and for the player. The **Honor Roll** keeps the best missions and the best closed
careers, and the cards of eight real Cold War commanders. It applies with the simulation rule; the Classic does not
change.

## 2. The model

The code is in `nucleo/achievement.hpp` and `nucleo/albo_onore.hpp`, with the adapter `missioni/achievement_missione.hpp`.
The data are in `data/motore/achievement.toml` and `data/motore/albo_onore_storico.toml`, from
`tools/pipeline/achievement.py`.

### 2.1 Achievements

There are 68 (13 added on 31/10/2026), in seven categories: tactical, stealth, technical, historical, career, editor
and hidden. Each
has:
- a **measure** (for example `affondati_ostili`, `siluri_evitati`, `serie_copiate`);
- the **levels**: bronze, silver and gold, or gold only (for example 1, 5 and 20 submarines sunk);
- the **scope**:
  - `missione`: the measure of a single mission;
  - `somma`: summed over the missions, or the distinct values of a key (the original missions, the quick-mission
    codes, the navies);
  - `carriera`: from the service record (chapter F2). With `fascicolo_prima` only what the mission changes counts: the
    rank, the qualifications and the entry decorations of the short career are not earned;
- the **conditions**, declarative: a list of (measure, operator, value), with `>=`, `>`, `<=`, `<`, `==`, `!=`. For
  example “Ears only” requires `ping_attivi == 0`. There is no Lua code: an unknown measure in the file is an error at
  load time.

`misure_achievement(missione, contesto, opzioni)` derives the measures from the outcome, from the log (chapter F1),
from the career context and from the service record. `valuta_achievement` returns the levels gained; a level never
goes down.

`colpi_subiti` is the outcome's tally (chapter F1): weapons on target and shots on target, direct or splinters, where
a burst counts as one; warning shots do not count. A mission in which the boat was shelled, therefore, does not count
for the achievements that require `colpi_subiti == 0` (Evasion, Mine eyes, Steered clear, Under the rotor).
`colpi_artiglieria_subiti` counts the shell hits only and serves “Under fire”: the two measures do not add up.

`registra_achievement(catalogo, misure, comandante, conta_comandante, ripresa, data, missione)` reads and saves
`achievement.toml` next to the Captains' Roster:
- for the commander, the mission counts if it counts for the career (`Carriera::conta`, chapter F2);
- for the player's global achievements, every mission that was not resumed counts;
- a mission resumed from an instant of the replay (`ContestoMissione::ripresa`) counts for nobody;
- a library mission counts for the career like an editor mission, that is, with the `carriera` block.

<!-- generato: achievement_elenco -->
| Achievement | Category | What | Levels | Scope | Conditions |
|---|---|---|---|---|---|
| First blood | tactical | Sink a hostile unit (`affondati_ostili`) | gold 1 | in one mission | — |
| Submarine hunter | tactical | Hostile submarines sunk (`sottomarini_affondati`) | bronze 1, silver 5, gold 20 | summed over missions | — |
| Against the fleet | tactical | Hostile ships sunk (`navi_affondate`) | bronze 3, silver 15, gold 50 | summed over missions | — |
| One fish, one hit | tactical | Every launch of a patrol on target (`tutti_a_segno`) | bronze 3, silver 5, gold 8 | in one mission | — |
| Double | tactical | Two hostile units sunk within a minute (`doppietta`) | gold 1 | in one mission | — |
| Evasion | tactical | Torpedoes evaded without being hit (`siluri_evitati`) | bronze 1, silver 3, gold 5 | in one mission | `colpi_subiti == 0` |
| Mission complete | tactical | Every objective against a regular, veteran or elite opponent (`avversario`) | bronze 1, silver 2, gold 3 | in one mission | `completezza >= 1` |
| Precision lay | tactical | At least four mines laid, none inert (`mine_posate`) | gold 4 | in one mission | `mine_inerti == 0` |
| Over the horizon | tactical | A target sunk with an over-the-horizon missile (`affondati_missile_oth`) | gold 1 | in one mission | — |
| Clean box | tactical | A salvo with a neutral in the box, left untouched (`salve_neutrale_illeso`) | gold 1 | in one mission | — |
| Torpedo alarm | tactical | Torpedoes evaded after the intercept alarm (`siluri_evitati_allarme`) | bronze 1, silver 3, gold 5 | summed over missions | — |
| Minefield | tactical | A minefield crossed with the mine-hunting sonar (BQS-15 or MG-70), unharmed (`campi_minati_attraversati`) | gold 1 | in one mission | — |
| In the storm | tactical | A patrol completed in sea state 6 or more (`uno`) | gold 1 | in one mission | `successo >= 1`; `mare_max >= 6` |
| Under fire | tactical | A patrol completed after taking gunfire (`uno`) | gold 1 | in one mission | `successo >= 1`; `colpi_artiglieria_subiti >= 1` |
| Mine eyes | tactical | Mines detected with the mine-hunting sonar, without being hit (`mine_scoperte`) | bronze 5, silver 20, gold 50 | summed over missions | `colpi_subiti == 0`; `battello_perso == 0` |
| Steered clear | tactical | At least three mines detected, none approached within 200 m afterwards (`mine_aggirate`) | gold 3 | in one mission | `colpi_subiti == 0` |
| Ghost | stealth | Success with no fix, sighting or ping received; then no ASW contact; then no transient or own ping (`fantasma`) | bronze 1, silver 2, gold 3 | in one mission | `successo >= 1` |
| Radio silence | stealth | Success without transmitting, with at least one broadcast copied (`serie_copiate`) | gold 1 | in one mission | `successo >= 1`; `trasmissioni == 0` |
| Among the buoys | stealth | Hostile buoys close aboard, never sighted (`boe_vicine`) | bronze 1, silver 3, gold 6 | in one mission | `avvistamenti == 0`; `battello_perso == 0` |
| Ears only | stealth | A kill without a single active ping (`affondati_ostili`) | gold 1 | in one mission | `ping_attivi == 0` |
| Close pass | stealth | Within 900 m of a hostile submarine, undetected (`sottomarino_vicino`) | gold 1 | in one mission | `avvistamenti == 0` |
| Head down | stealth | Successful patrols with under a minute of periscope exposure (`uno`) | bronze 3, silver 10, gold 25 | summed over missions | `successo >= 1`; `esposizione_periscopio_s < 60` |
| Under the keel | stealth | Over 10 minutes with less than 20 m under the keel, without touching (`sotto_chiglia_20_s`) | gold 600 | in one mission | `incaglio == 0` |
| In his baffles | stealth | Minutes trailing a submarine (within 3 nm, astern, holding contact) without being classified (`in_coda_s`) | bronze 1800, silver 3600, gold 7200 | in one mission | — |
| Under the rotor | stealth | ASW helicopter overflights, never sighted or hit (`sorvoli_elicottero`) | bronze 1, silver 3, gold 6 | in one mission | `avvistamenti == 0`; `colpi_subiti == 0` |
| Between the tails | stealth | Ships streaming VDS or towed array passed within 5 km, undetected (`navi_traino_vicine`) | bronze 1, silver 3, gold 6 | in one mission | `avvistamenti == 0` |
| Golden ear | technical | Correct classifications, none wrong (`classificazioni_giuste`) | bronze 3, silver 6, gold 10 | in one mission | `classificazioni_errate == 0` |
| First to know | technical | Classified in under two minutes on average (at least three) (`classificazioni_giuste`) | gold 3 | in one mission | `anticipo_medio_s < 120` |
| Damage control | technical | Damage brought under control, boat saved (`danni_domati`) | bronze 1, silver 5, gold 15 | summed over missions | `battello_perso == 0` |
| On the edge | technical | Within 5% of crush depth, and back (`uno`) | gold 1 | in one mission | `margine_collasso < 0.05`; `battello_perso == 0` |
| Photographer | technical | Type 18 periscope photographs (`foto_periscopio`) | bronze 5, silver 20, gold 60 | summed over missions | — |
| Radioman | technical | Every broadcast copied and every report sent (`serie_copiate`) | bronze 2, silver 4, gold 6 | in one mission | `serie_perse == 0`; `rapporti_mancati == 0` |
| By the book | technical | Patrols with every order carried out and the ROE respected (`uno`) | bronze 3, silver 10, gold 25 | summed over missions | `ordini >= 1`; `ordini_mancati == 0`; `ordini_rispettati >= 1` |
| Eye on the book | technical | Correct visual identifications at the periscope (`visive_giuste`) | bronze 1, silver 10, gold 50 | summed over missions | — |
| Rangefinder | technical | A rangefinder reading within 5% of the true range (`telemetro_entro_5`) | gold 1 | in one mission | — |
| Angle on the bow | technical | An AOB within 10 degrees of the truth, sent to the TMA (`aob_entro_10`) | gold 1 | in one mission | — |
| Eyes first | technical | A contact correctly identified by eye before the sonar (`prima_la_vista`) | gold 1 | in one mission | — |
| Fix | technical | Finish with uncertain navigation, error under 500 m, without GPS (`uno`) | gold 1 | in one mission | `navigazione_incerta >= 1`; `gps == 0`; `errore_finale_m < 500` |
| Not authenticated | technical | An unauthenticated radio order recognised and not carried out (`non_autentici_respinti`) | gold 1 | in one mission | — |
| For intelligence | technical | New lines in the ACINT report, not explained by the library (`righe_nuove_acint`) | bronze 1, silver 5, gold 10 | summed over missions | — |
| Polynya | technical | Surface inside the pack, in open water or thin ice, without striking the ice (`emersioni_ghiaccio`) | gold 1 | in one mission | `urti_ghiaccio == 0` |
| Reading lights | technical | Correct visual identifications at night from the lights alone, beyond silhouette range (`visive_fanali_giuste`) | bronze 1, silver 5, gold 15 | summed over missions | — |
| Darkened ship | technical | At night, a darkened ship correctly identified (`visive_luci_spente`) | gold 1 | in one mission | — |
| Catalog | technical | Different classes correctly classified, across all patrols (`uno`) | bronze 10, silver 30, gold 60 | summed over missions (distinct values of “classi_giuste”) | — |
| The 1989 patrols | historical | Different original missions completed (`uno`) | bronze 5, silver 12, gold 22 | summed over missions (distinct values of “missione”) | `successo >= 1`; `originale >= 1` |
| Barents silence | historical | Success in the Barents with no ping and no transmission (`uno`) | gold 1 | in one mission | `successo >= 1`; `teatro == barents`; `ping_attivi == 0`; `trasmissioni == 0` |
| Under the ice | historical | Arctic patrols completed (`uno`) | bronze 1, silver 3, gold 6 | summed over missions | `successo >= 1`; `artico >= 1` |
| Cool head | historical | A crisis handled without firing unprovoked (`uno`) | gold 1 | in one mission | `successo >= 1`; `crisi >= 1`; `ordini_rispettati >= 1` |
| Cold war, hot war | historical | Wartime patrols completed (`uno`) | bronze 1, silver 5, gold 10 | summed over missions | `successo >= 1`; `guerra >= 1` |
| Both sides | historical | Patrols completed with the 688 and the Alfa (`uno`) | gold 2 | summed over missions (distinct values of “marina”) | `successo >= 1` |
| White ceiling | historical | Hours under the pack without striking the ice (`sotto_banchisa_s`) | bronze 3600, silver 18000, gold 72000 | summed over missions | `urti_ghiaccio == 0` |
| Rescue | historical | Every man in the water rescued (`tutti_salvati`) | gold 1 | in one mission | — |
| True stories | historical | Different historical library missions completed (24 in all) (`uno`) | bronze 5, silver 12, gold 24 | summed over missions (distinct values of “missione”) | `successo >= 1`; `libreria_storica >= 1` |
| Dolphins | career | Submarine qualification (dolphins or VSOK) (`qualifica_sommergibilista`) | gold 1 | from the service record | — |
| In command | career | Commander or kapitan 2-go ranga (`grado_ordine`) | gold 4 | from the service record | — |
| Four stripes | career | Captain or kapitan 1-go ranga (`grado_ordine`) | gold 5 | from the service record | — |
| Decorated | career | Personal decorations (`decorazioni_personali`) | bronze 1, silver 5, gold 12 | from the service record | — |
| For valor | career | Silver Star or Red Banner; Navy Cross or Order of Lenin; Medal of Honor or Hero of the USSR (`decorazione_massima`) | bronze 1, silver 2, gold 3 | from the service record | — |
| Veteran | career | Career patrols (`missioni_carriera`) | bronze 15, silver 30, gold 60 | from the service record | — |
| Retired | career | A career ended in retirement (`pensione`) | gold 1 | from the service record | — |
| Author | editor | Editor missions played to the end (`uno`) | bronze 1, silver 5, gold 20 | summed over missions | `editor >= 1` |
| Shared codes | editor | Different quick-mission codes played (`uno`) | bronze 5, silver 20, gold 50 | summed over missions (distinct values of “codice”) | `rapida >= 1` |
| Library | editor | Different library missions completed (41 in all) (`uno`) | bronze 5, silver 20, gold 41 | summed over missions (distinct values of “missione”) | `successo >= 1`; `libreria >= 1` |
<!-- fine: achievement_elenco -->

**The hidden ones.** The trophy case shows them with a “?” until they are earned. If you would rather not know them,
skip the table.

<!-- generato: achievement_nascosti -->
| Achievement | Category | What | Levels | Scope | Conditions |
|---|---|---|---|---|---|
| 500 yards | hidden | Five minutes within 500 yards of a foreign submarine, no collision, undetected (`entro_500yd_s`) | gold 300 | in one mission | `collisioni == 0`; `avvistamenti == 0` |
| Pebble in the shoe | hidden | Ran aground, and still succeeded (`incaglio`) | gold 1 | in one mission | `successo >= 1` |
| By a whisker | hidden | A hostile torpedo passed within 50 m (`uno`) | gold 1 | in one mission | `distanza_min_siluro_m < 50`; `battello_perso == 0` |
| The last fish | hidden | Success with no weapon left aboard (`uno`) | gold 1 | in one mission | `successo >= 1`; `armi_a_bordo == 0` |
| Commuter | hidden | A near miss with a unit we did not know was there (`quasi_collisione_ignota`) | gold 1 | in one mission | — |
<!-- fine: achievement_nascosti -->

### 2.2 The Honor Roll

`albo_onore.toml`, next to the Captains' Roster:
- **the 20 best missions** (`proponi_missione`): they get in only without aids (realism 1) and never if resumed. Quick
  missions carry their code, so they can be replayed. On equal scores the older one stays first;
- **the 10 best closed careers** (`proponi_carriera`): separation, retirement, relieved, transferred or dead; those
  killed stay. Each has the sum of the mission points, the highest decoration by precedence and the status. The entry
  of a commander already present is updated;
- an entry stays even if the commander is removed from the Captains' Roster;
- `registra_missione_onore` and `registra_carriera_onore` read and save the file. The module does not read the clock:
  the real date is passed in by the app.

**The historical commanders** (`carica_storici`): eight fixed cards from dossier 13 §3.3 and §3.6, with the boat, the
commander, the feat, the decoration, the source and the confidence, without scores. The cards are in Volume 3.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| List, levels and conditions of the achievements | dossier 15 §7.10; proposal approved on 26/10/2026 | game choice |
| Honor Roll rules | dossier 15 §7.10 | game choice |
| Historical commanders | dossier 13 §3.3 and §3.6 (source per card) | per card |

## 4. Classic and Enhanced

Enhanced only, with the simulation rule. The Classic has neither achievements nor Honor Roll.

## 5. How it shows in the game

- **New achievements**: the page after the outcome, with those just earned (Volume 1, §10.5).
- **Trophy case** (B from the Captains' Roster): the medallions by category, the level reached, the condition, the
  date, the mission and the progress (“12 of 20”); G switches between the commander and the player.
- **Honor Roll** (O from the Captains' Roster): best missions with the code to copy down, best careers, historical
  commanders.

## 6. Calibration and tests

Tests in `test/prove_achievement.cpp`:
- `achievement:` “the catalog, the levels and the known measures”;
- `achievement:` “one mission, the sums, the distinct values; levels do not go down”;
- `achievement:` “the file, the globals and the commander, the resumes”;
- `achievement:` “the measures of a real mission and of the service record”;
- `albo d'onore:` “best missions without aids, closed careers with the fallen, historical commanders”.

## 7. Known limits and planned work

- Achievements are local: no online leaderboards.
- The level thresholds are a game device, chosen so that bronze comes early and gold takes a career.

## 8. References

- Code: `nucleo/achievement.hpp`, `nucleo/src/achievement.cpp`, `nucleo/albo_onore.hpp`,
  `nucleo/src/albo_onore.cpp`, `missioni/achievement_missione.hpp`; `app/albo_onore.cpp`, `app/bacheca.cpp`.
- Data: `data/motore/achievement.toml`, `data/motore/albo_onore_storico.toml` (from `tools/pipeline/achievement.py`).
- Research: dossier 13 §3.3 and §3.6; dossier 15 §7.10.
