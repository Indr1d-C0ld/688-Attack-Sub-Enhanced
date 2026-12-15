"""B3: capitoli 9-19 del volume 3 in inglese: testo a mano tradotto, blocchi generati copiati com'erano (li rifà A).

Uso (da docs/): python3 -I traduzione_en/strumenti_B3/vol3_capitoli_9_19.py. Riscrive i file 09-19 di
manuale_enhanced_en/3_storia. Servito una volta, il 14/12/2026: le correzioni fatte dopo (virgolette “ ”, «Volume» con la
maiuscola, «Honor Roll», ortografia americana) stanno solo nei file, quindi rilanciandolo si perdono."""
import re, pathlib
IT = pathlib.Path('manuale_enhanced/3_storia'); EN = pathlib.Path('manuale_enhanced_en/3_storia')
SEGNO = re.compile(r'<!-- generato: ([a-z0-9_]+) -->\n.*?<!-- fine: \1 -->', re.S)

def blocchi(nome):
    return {m[1]: m[0] for m in SEGNO.finditer((IT / nome).read_text(encoding='utf-8'))}

def scrivi(nome, testo):
    b = blocchi(nome)
    out = re.sub(r'\{\{([a-z0-9_]+)\}\}', lambda m: b.pop(m[1]), testo)
    assert not b, (nome, b.keys())
    (EN / nome).write_text(out, encoding='utf-8')

def semplice(nome, titolo, intro, blocco):
    scrivi(nome, f'# {titolo}\n\n{intro}\n\n{{{{{blocco}}}}}\n')

semplice('09_teatri.md', '9. The theaters', "The game's seven theaters, from the encyclopedia: where they are, what the "
         "seabed is like, what role they played in 1989. The charts are the game's period charts.", 'unita_teatri')
semplice('11_sottomarini.md', '11. Submarines', "The entries for the simulation's submarines, from the game's "
         "encyclopedia (the Museum): history and employment between 1985 and 1990, what they mean in play, the data "
         "sheet with its confidence and, where the game's value differs from the real one, the game's value. The in-game "
         "images are the sprite, the 3D model, the acoustic signature; the period photos are under free licences, with "
         "their credits.", 'unita_sottomarini')
semplice('12_navi.md', '12. Ships', "The entries for the simulation's warships and civilian ships, from the game's "
         "encyclopedia.", 'unita_navi')
semplice('13_aerei.md', '13. Aircraft and helicopters', "The entries for the simulation's anti-submarine aircraft, "
         "from the game's encyclopedia.", 'unita_aerei')
semplice('14_armi.md', '14. Torpedoes, missiles, mines and decoys', "The entries for the simulation's weapons, from "
         "the game's encyclopedia: torpedoes, missiles, mines, decoys and targets. The silhouettes are to scale.",
         'unita_armi')
semplice('15_sensori.md', '15. Sensors', "The entries for the simulation's sensors, from the game's encyclopedia: "
         "sonars, radars, ESM receivers, periscopes and buoys.", 'unita_sensori')
semplice('16_sistemi.md', '16. Shipboard systems', "The entries for the simulation's shipboard systems, from the "
         "game's encyclopedia, with the cutaway that shows where they are.", 'unita_sistemi')
semplice('17_basi.md', '17. Bases and markers', "The entries for the simulation's bases and markers, from the game's "
         "encyclopedia.", 'unita_basi')

scrivi('10_episodi.md', """# 10. Cold War episodes

The episodes that inspired the mission library, in order of time, from the project's dossier 23. For each one: where
and when, the units, what happened, what is certain and what is disputed, why it matters. The codes in square brackets
are the sources, listed in the dossier's bibliography (`docs/ricerca/23_episodi_guerra_fredda.md`); the confidence is
in round brackets. The entries marked «inspiration» are wars outside the two blocs, useful for doctrine.

The library missions inspired by these events always use fictional boats and people, and no death in them is an
objective or a spectacle.

{{episodi}}
""")

scrivi('18_gradi_e_decorazioni.md', """# 18. Ranks and decorations

*Sources: the project's dossier 13 (`docs/ricerca/13_carriera_gradi_decorazioni.md`) and the game's career data
(`data/motore/carriera.toml`). The medals are the ones the game draws for the ceremonies.*

## 18.1 Ranks

The two navies counted ranks differently. In the US Navy rank follows seniority and the promotion boards: you go up «in
zone» or early, and two failures of selection lead to separation. In the VMF **rank follows the billet**: every billet
has a maximum rank, and command of a nuclear submarine, a first-rank ship, «is worth» captain 1st rank (dossier 13 §1.7,
§2.2).

A 1989 688 is usually commanded by a **Commander** (O-5); a **Captain** (O-6) commands the squadron. An Alfa is commanded
by a captain 2nd or 1st rank (kapitan 2-go or 1-go ranga).

{{gradi}}

In the game the career ends at Captain or at captain 1st rank: rear admiral is in the tables, but no stage of the career
reaches it (volume 1, chapter 10).

## 18.2 Decorations

Decorations are of four kinds:
- **personal**, for an action: from the Navy Achievement Medal to the Medal of Honor, from the medal «For Combat Merit»
  to Hero of the Soviet Union. The highest require combat: they are not awarded in peacetime;
- **unit**, to the crew: the Presidential Unit Citation, the Navy Unit Commendation, the Order of the Red Banner to the
  boat;
- **service**: for years, campaigns, areas (the Arctic);
- **badges**: the submariners' dolphins, the Command at Sea insignia, the Soviet submarine commander's badge.

They are worn in order of **precedence**: the highest at the top left of the ribbon bar. The most secret operational
missions received deliberately vague citations: *Parche* is the most decorated ship in American history, and hardly
anyone knows why (chapter 19).

{{decorazioni}}
""")

scrivi('19_comandanti_storici.md', """# 19. Historical commanders

The game's hall of honor (volume 1, chapter 10) has a fixed page, «historical commanders», with eight real exploits of
the Cold War under the sea, four per side. They have no score: they are there as a yardstick. The entries come from the
game file `data/motore/albo_onore_storico.toml` and from dossier 13.

{{comandanti_storici}}
""")
print('ok')
