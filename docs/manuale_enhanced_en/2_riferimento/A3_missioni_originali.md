# A3. The original missions

*Author: disassembler session. Review of 26/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

The 22 missions of 1989 come back as they were. In the original game a mission is not a list of data: it is a
**program** for a small virtual machine inside `GAME.EXE`, which creates the units, makes them navigate and fight,
handles the player's commands, the timers, the onboard messages and the outcome. The remake has reconstructed the
machine, has translated every scene into Lua instruction by instruction, and runs it with the same rules: the same
rate, the same countdowns, the same way a torpedo hits. This is why the original missions give the same outcomes as
back then.

## 2. The model

### 2.1 The virtual machine

Each scene is a bytecode file `SCENEnX.TOK` (`docs/04_vm_missioni.md`). The interpreter:
- loads the file into a 5 KB buffer and reads one byte at a time: `0` terminates, otherwise it calls one of the **118
  opcodes**, and each handler reads its own arguments;
- jumps are offsets from the start of the file; `CALL` runs a subroutine up to `END`;
- **units** are 100-byte records in a linked list: a *template* is filled in (position, depth, course, speed, type,
  flags, performance) and `NEW_UNIT` makes a copy of it with a new id;
- each unit has three **scripts**: on arrival (`+0E`, after `GOTO_XY`, `PURSUE`, `LAUNCH`), on target (`+10`, when a
  contact becomes a target) and on reaction (`+56`, when it loses it);
- **timers** (`AT tempo, etichetta`, i.e. time, label) sit in a sorted list; 1 tick = 2 s;
- **scenario variables** are a table of words; randomness is an 8-bit linear congruential generator, and `IF_RND p`
  jumps with probability (p + 1) / 256;
- `MSG c` queues an onboard message; codes from 100 up are the end-of-mission **outcome** (the briefing page
  “CODE: n-x-ACP”).

**The units of measure** of the record (`docs/04_vm_missioni.md` §2): 1 mile = 50 game units; depth in eighths of a
foot; course in 9000 parts of a full circle; speed in 1/350 of a knot. Motion is accelerated by about 3.5 times, as the
designer (Paul Grace) intended: combat ranges are “on the order of 15 miles”. In the remake, on the real charts, the
factor k ranges from 2 to 4.3 depending on the mission's placement (`moto_classico_m_s_per_nodo`, chapter A2).

**The rate**: one tick has 18 simulation steps, that is 9 steps per second of game time. The engine advances in fixed
steps of 1/9 s (`PASSO_S` in `missioni/src/missione.cpp`), so that the rules that count steps (the sensor visit, the
counters) run as in 1989.

### 2.2 Bytecode validation

Over all 22 files (42,208 bytes):
- **every byte decodes** into a valid instruction, covered exactly once, with no overlaps, with all labels at the start
  of an instruction;
- the flow, started from offset 0 and from all labels (jumps, `CALL`, timers, handlers, unit scripts), reaches 14,324
  instructions, 96% of the bytes; the rest are orphan blocks, leftovers of the authors;
- 14 opcodes are implemented in the executable but never used in the missions.

Two things found in the code:
- **`IF_TAMPERED`** (0x75) compares 45 bytes of DOS memory with expected values: it is an anti-tampering check. In
  SCENE1A, if it fails, the player's boat is sabotaged (integrity 10, sensors at minimum) with the message
  “adjusting engine speed”;
- **the `IF_VARCMP` bug** (0x65): on equality it jumps into the middle of the next instruction. In SCENE1C it makes the
  machine execute a meaningless depth, then `END`, and the mission outcome never arrives.

### 2.3 The conversion to Lua

`tools/re/missioni_lua.py` translates each scene into `data/missioni/<SCENA>.lua` (format in
`docs/09_schema_missioni.md`):
- each bytecode label becomes a function; conditions become `if m688.<condizione>(u, …) then goto
  L_xxxx end`, jumps `goto`, `CALL` a call;
- each opcode is a function of the **`m688` API** with an Italian name and converted quantities (`m688.dopo` is `AT`,
  `m688.caso` is `IF_RND`, `m688.attacca` is `ATTACK`); the list with the source opcode and the uses is generated in
  `data/missioni/API.md`;
- the initialization script is executed symbolically (`tok_schede.py`) and yields the **initial variants** with their
  exact probabilities: in all 22 scenes they sum to 1 (SCENE9A has 576 combinations);
- the units are **placed on the real theater**: the original's SURF chart is relocated onto the real coasts
  (`ricolloca_surf.py`), with the scale in meters per unit; ships start in water of at least their draft plus 3 m,
  submarines with at least 10 m under the keel. The corrections are small (at most 2.5 km, once 12.6 km);
- courses are converted into compass degrees and turns with positive to starboard;
- weapons have their own run model (Mk 48: 50.3 knots in game, 280 s of run, 190 s of wire, damage 75).

The scene letters: A with the player on the 688, B on the Alfa, C probably the two-player game via modem (both
submarines at the top and scripts with `IF_PLAYER1`).

<!-- generato: carriera_originali -->
| Mission | Situation | Opponent | Difficulty | Special operation | Arctic |
|---|---|---|---|---|---|
| HIT AND RUN (SCENE0A) | war | regular | 4 | yes | — |
| TORPEX '89 (SCENE1A) | peace | unprepared | 1 | — | — |
| TORPEX '89 (SCENE1B) | peace | unprepared | 1 | — | — |
| TORPEX '89 (SCENE1C) | peace | unprepared | 1 | — | — |
| SHAKE 'EM (SCENE2A) | crisis | veteran | 2 | — | — |
| SHAKE 'EM (SCENE2B) | crisis | veteran | 2 | — | — |
| SHAKE 'EM (SCENE2C) | crisis | veteran | 2 | — | — |
| SUB OPS (SCENE3B) | peace | regular | 2 | — | yes |
| MUMAR CADAVER (SCENE4A) | crisis | regular | 3 | yes | — |
| ESCAPE (SCENE5A) | crisis | veteran | 3 | — | — |
| ESCAPE (SCENE5B) | crisis | veteran | 3 | — | — |
| ESCAPE (SCENE5C) | crisis | veteran | 3 | — | — |
| GOULASH (SCENE6A) | crisis | regular | 3 | — | — |
| CAT WALK (SCENE7A) | war | veteran | 4 | — | — |
| CAT WALK (SCENE7B) | war | veteran | 4 | — | — |
| CAT WALK (SCENE7C) | war | veteran | 4 | — | — |
| SURPRISE PARTY (SCENE8A) | war | regular | 4 | — | yes |
| SURPRISE PARTY (SCENE8B) | war | regular | 4 | — | yes |
| SURPRISE PARTY (SCENE8C) | war | regular | 4 | — | yes |
| HOMECOMING (SCENE9A) | war | elite | 5 | — | — |
| HOMECOMING (SCENE9B) | war | elite | 5 | — | — |
| HOMECOMING (SCENE9C) | war | elite | 5 | — | — |
<!-- fine: carriera_originali -->

The full table of the scenes, with forces, combinations and outcomes, is in `docs/04_vm_missioni.md` §7.

### 2.4 The player handlers

The player's submarine is driven by the bytecode as well. A dispatcher turns each command into the execution of a
script handler and **writes the command's parameters into the arguments of the handler's first instruction**: the
engine order telegraph (in 1/256 of maximum speed), the rudder (−10…+10), the planes (depth and rate), periscope
depth, the seven tubes, launch by weapon type, the periscope, the antenna, the array, the designated target, guidance
of wire-guided weapons.

In Lua they are the mission's `gestori_giocatore` (`telegrafo`, `quota`, `timone`, `carica_tubo_1..7`,
`schiera_cala`…). The nine handlers with parameters are `function(u, p)`: where the original wrote the parameter,
there is `par(p, i, valore originale)` (original value). The engine calls them with `Missione::comando` (the
dispatcher) and `Missione::applica` (the player's orders). The full table of the codes is in
`docs/originale/sensori_e_navigazione.md` §7.

### 2.5 The impact rule

Recovered from the disassembly on October 24, 2026 (`docs/originale/sensori_e_navigazione.md` §9.8). In the original
there is no routine for weapons: collision sits in the same routine as the observer–target pairs, before detection.
- **Weapons do not hit each other.**
- Impact if depth differs by less than 100 feet (30.5 m) and range by less than 5 units per axis (185 m in game scale:
  a square, up to 262 m on the diagonal), and neither of the two is linked to the other.
- The victim is not an aircraft, another weapon or a false target (decoys, biologics, missile targets).
- **Any unit**, not only the target: friendlies and neutrals get hit, even those already sinking.
- Once the wire is cut, the torpedo **can hit its own launcher** (a bug of the original).
- The damage is the weapon's (Mk 48 75, 533 mm 100), **halved in 7 steps out of 18**; then integrity drops by the
  damage. Below zero the unit is destroyed and the kill is credited to the launcher.
- The weapon leaves the game at once. Charges and missiles are not objects but opcodes (`ATTACK`, `ATTACK_RND`), with
  their own probabilities and a fixed or random damage.

### 2.6 In the engine

`engine/missioni/` (`Missione`): the runtime of the classic level with all the `m688` functions, Lua 5.4 in a
sandboxed environment. `melchior688 --missione <SCENA>` plays a scene. With the Enhanced simulation rules the same
missions run with the new physics (detection, torpedoes, damage), but the observer rate, the timers and the scripts
remain those of the original.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Interpreter, opcodes, argument lengths | disassembly of `GAME.EXE` (`tools/re/vm_paths.py`, `tok_disasm.py`) | high (checked on all bytes) |
| Units of measure of the record | values in the files and tables of the original manual | high |
| Rate: 18 steps per tick, 2 s ticks | timer interrupt handler | high |
| Impact rule and damage | disassembly, `docs/originale/sensori_e_navigazione.md` §9.8 | high, except where noted |
| Letter C as modem game | content of the scenes | medium (to be confirmed in the selection code) |
| Placement on the real theater | `ricolloca_surf.py`, theater heightmap | medium (Jaccard index of the land about 0.3) |

## 4. Classic and Enhanced

This chapter is the Classic: the original missions run as in 1989. The **110-game regression** (22 scenes times 5
seeds, chapter A1) holds the outcomes fixed: every engine change must leave 0 differing games. The Enhanced changes
the physics under the same scripts (chapters C1, D1, B3), not the scripts.

## 5. How it shows in the game

- **Mission selection**: the 22 scenes, with the side (688 or Alfa) and the theater.
- **Briefing**: the original text, translated; the initial variants are those of the bytecode, with their
  probabilities.
- **Onboard messages**: the same codes as the original (7 target hit, 26 we've been hit, 53 emergency surface, 67
  friendly fire…); codes from 100 are the outcome.
- **Outcome**: the original's “CODE: n-x-ACP” page.

## 6. Calibration and tests

- `tools/re/missioni_lua.py --verifica`: naval units in water on the heightmap; `tools/re/verifica_missioni.lua`
  loads each file with a fake `m688`, checks that every script referenced exists and that the probabilities sum to 1,
  and runs each script 200 times with random conditions. Status: 22 files, 0 errors.
- `tools/lua/src/luac -p data/missioni/*.lua` (syntax) and `tools/re/prova_gestori_parametrici.lua` (handlers with
  and without parameters).
- In the engine: the tests run the 22 scenes for 15 minutes without errors or missing functions
  (`test/prove_missioni.cpp`), and `tools/regressione/rilievo_classico.sh` replays the 110 games.

## 7. Known limits and planned work

- The original's BEGINNER level (`DS:0331`) and the exact meaning of parameters `+3A-+3D` are hypotheses still to be
  verified.
- The two-player game via modem (C scenes) is not in the remake.
- The original's bugs are kept (the cut wire that hits the launcher, `IF_VARCMP`): fixing them would change the
  outcomes.
- In the corner of the original chart the units that enter later stay “parked” with the timer, as back then.

## 8. References

- Documents: `docs/04_vm_missioni.md` (the VM, the opcodes, the scenario sheets), `docs/09_schema_missioni.md` (the
  Lua format), `docs/originale/sensori_e_navigazione.md` (detection, handlers, impact),
  `docs/originale/numeri_eseguibile.md`.
- Tools: `tools/re/vm_paths.py`, `tok_disasm.py`, `tok_ops.py`, `tok_schede.py`, `missioni_lua.py`,
  `ricolloca_surf.py`, `verifica_missioni.lua`.
- Data: `data/missioni/SCENE*.lua`, `data/missioni/API.md`.
- Code: `engine/missioni/` (`Missione`, `missioni/src/missione.cpp`).
