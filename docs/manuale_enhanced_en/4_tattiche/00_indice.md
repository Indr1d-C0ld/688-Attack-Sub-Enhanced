# Volume 4 — Operational tactics

*Index of October 31, 2026 (manual revision plan, roadmap 39). Editor: kit.* This volume tells you how to fight with the
Enhanced's models: what works, why, and by how much. It picks up chapter 6 of the original manual (thermal layers,
decoys, the A/B/C zones, the baffles), the doctrine of the dossiers (02 §6-7, 03 §C4, 24) and Volumes 2 and 3, and
rewrites it on the game's models.

## How each chapter is built

- **The rules of thumb**, in a few numbered lines.
- **The why**, with a reference to the Volume 2 chapter that holds the model.
- **A numerical example** taken from the game: the numbers are measured with the engine over several seeds
  (`scene_interazioni --semi N`, the sandbox series, the probes in `tools/re/prove`), not estimated. Each chapter says
  how they were measured.
- **A scene to try it**: a sandbox slide or a library mission.

The tables copied from Volume 2 are regenerated the same way as there (`tools/pipeline/manuale.py`), so they never
drift away from the game. The tactics apply to the Enhanced; where the Classic behaves differently, the text says so.

## Chapters

| Chapter | Contents | Basis in Volume 2 | Status |
|---|---|---|---|
| [T1 Principles](T1_principi.md) | the cycle of detection, classification, localization, attack; noise versus speed and depth; exposure | B1, C1, C4, F4 | edited draft |
| [T2 The environment as a weapon](T2_ambiente_come_arma.md) | layer and thermocline, shadow zone, convergence, surface duct, bottom, fringes, sea and shipping noise, weather by theater and month | C2, C3, E7, E10 | edited draft |
| [T3 Searching](T3_cercare.md) | sprint and drift; the array and the mirror bearing; the blind cone; above or below the layer; ESM and periscope, the radar that gives you away | C1, C6, C9, C10 | edited draft |
| [T4 Classifying](T4_classificare.md) | LOFAR and DEMON, the library and the slots, the sonar operator; the recognition book and the periscope; how the AI classifies you | C4, C5, C9 | edited draft |
| [T5 TMA in practice](T5_tma.md) | the legs, the 1934 rule, Ekelund, the MATE, AOB at the periscope; what the AI's TMA knows about you | C13, E6 §2.5 | edited draft |
| [T6 Attacking with the 688](T6_attacco_688.md) | the Mk 48 (RTE, ceiling, floor, wire); salvos; Harpoon and TLAM; the launch point and the withdrawal | D1, D3, D5 | edited draft |
| [T7 Fighting with the Alfa](T7_alfa.md) | speed and depth as weapons; no towed array; Soviet torpedoes; the reticle; the Bukhta | Volume 1 §2.6, C9, C10, D1 | edited draft |
| [T8 Defense and evasion](T8_difesa_ed_evasione.md) | the A/B/C zones redone with endurance, turn rate, seeker and anti-circular run; ADC and MG-74 decoys; the torpedo under the seeker's ceiling; the Crazy Ivan seen from behind | D1, D2, E6 §2.12, E3 | edited draft |
| [T9 Against aircraft and ships](T9_aerei_e_navi.md) | buoys, dipping, MAD; depth and layer; EMCON; guns and star shells; the embarked helicopter | E5, E4, C10 | edited draft |
| [T10 Peace and crisis](T10_pace_e_crisi.md) | trailing and being trailed, the blind cone, INCSEA, ROE, visual identification, navigation lights, territorial waters | E6 §2.11, Volume 3 §6.7, C9 | edited draft |
| [T11 Difficult waters](T11_acque_difficili.md) | bottom and grounding, mines and BQS-15, uncertain navigation and fixes, under the ice | C12, D4, E11 | edited draft |
| [T12 Case studies](T12_casi_di_studio.md) | the library's 24 historical missions by lesson, two episodes up close; three originals annotated with the replay | A3, F7, Volume 3 ch. 10 | edited draft |

The drafts of T2, T4 and T11 are by the disassembler, those of T1, T6 and T7 by the kit; T3 by the disassembler and the
kit, T8 and T9 by the runtime, T10 by the runtime and the kit, T12 by trailer-1; the editing (proofreading, references,
style) is by the kit.
