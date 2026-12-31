# La scheda F11 (e l'appendice A del manuale) per le consolle a 960x540 dell'Alfa: da lanciare una volta sola, con la verifica ferma.
import pathlib, re
R = pathlib.Path(__file__).resolve().parents[4]
P = R / "data/motore/comandi_schermata.toml"; L = R / "data/motore/lingua/en/dati_comandi_schermata.tsv"
t = P.read_text(); l = L.read_text()
assert 'solo = "alfa"\ncosa = "sul tubo tondo' not in t, "gia' fatto"
def comune(inizio):   # la riga vale per tutti e due i battelli: da "688" a "enhanced"
    global t
    i = t.index('cosa = "' + inizio); j = t.rindex('solo = "688"', 0, i)
    assert i - j == len('solo = "688"\n'), inizio
    t = t[:j] + 'solo = "enhanced"' + t[j + len('solo = "688"'):]
for x in ("il foglio del terminale (traffico", "su un picco, un rilevamento", "scorre la carta della telescrivente", "le campane del telegrafo, da", "l'angolo massimo d'immersione, 5",
          "il foglio dello schermo (profilo", "sulla vista, trascinando", "sulla vista ingrandisce; sul nastro", "il foglio dello schermo (alberi",
          "su un contatto lo designa bersaglio, altrove", "sul foglio ingrandisce o riduce", "la pagina dello schermo del plottaggio"): comune(x)
def alfa(dopo, tasti, cosa, inglese):   # una riga dell'Alfa sotto quella del 688
    global t, l
    i = t.index('cosa = "' + dopo); i = t.index("\n", i) + 1
    t = t[:i] + f'\n[[scheda.gruppo.riga]]\ntasti = ["fisso:{tasti}"]\nsolo = "alfa"\ncosa = "{cosa}"\n' + t[i:]
    l = l.rstrip("\n") + f"\n{cosa}\t{inglese}\n"
alfa("su un compartimento lo porta nella lente", "clic", "su un compartimento o su un canale ci porta la televisione di bordo; il tasto di una porta chiude subito o riapre; sulla lampada di un impianto o su una riga del registro sceglie il sistema, di nuovo lo porta in cima alle riparazioni; EMERSIONE vuole due clic; la rotella scorre",
     "on a compartment or a channel it takes the on-board television there; a door key shuts at once or reopens; on a plant lamp or a register row it selects the system, again it moves it to the top of the repairs; SURFACE takes two clicks; the wheel scrolls")
alfa("gira la manopola o il quadrante sotto", "clic, rotella", "su un quadrante ordina quel valore, sul telegrafo quella campana; la leva unica si trascina in avanti per scendere, indietro per salire, di lato per accostare, e un tocco vale un passo; i tasti dei modi scelgono manuale, automatico o programma; il coperchio di SOFFIA si apre al primo clic e soffia al secondo; la rotella gira la manopola o il quadrante sotto il puntatore",
     "on a dial it orders that value, on the telegraph that bell; the single lever is dragged forward to dive, back to rise, sideways to turn, and a touch is one step; the mode keys choose manual, automatic or program; the cover of BLOW opens at the first click and blows at the second; the wheel turns the knob or the dial under the pointer")
alfa("muove il cursore; un colpo solo ne cambia il modo", "clic", "sul tubo tondo punta il fascio, sulla targhetta di un tracker lo segue; sul LOFAR porta il cursore, sul DEMON l'asse, sull'elenco dei contatti sceglie il tracker da seguire; tasti, spie e valori della presentazione si premono, le manopole girano a sinistra o a destra",
     "on the round tube it steers the beam, on a tracker's tag it follows it; on the LOFAR it places the cursor, on the DEMON the shaft, on the contact list it selects the tracker to follow; keys, lights and display values are pressed, the knobs turn left or right")
alfa("sul tubo tondo punta il fascio", "il volantino, trascinato", "muove il cursore; un colpo solo ne cambia il modo", "")
l = l.replace("\nmuove il cursore; un colpo solo ne cambia il modo\t\n", "\n")   # c'e' gia'
l += "il volantino, trascinato\tthe handwheel, dragged\nclic, rotella\tclick, wheel\n"
alfa("sul tubo tondo punta il fascio", "rotella", "ingrandisce il LOFAR, muove il cursore sul volantino, gira la manopola sotto il puntatore, scorre la libreria",
     "zooms the LOFAR, moves the cursor on the handwheel, turns the knob under the pointer, scrolls the library")
for f, a, b in ((0, " (sull'Alfa la pagina delle squadre, dove valgono 2, 3 e 4)", ""),):
    assert t.count(a) == 1; t = t.replace(a, b)
righe = l.split("\n")
for k, r in enumerate(righe):
    if "(sull'Alfa la pagina delle squadre, dove valgono 2, 3 e 4)" in r:
        it, en = r.split("\t")[:2]
        en = re.sub(r" \(on the Alfa[^)]*\)", "", en)
        righe[k] = it.replace(" (sull'Alfa la pagina delle squadre, dove valgono 2, 3 e 4)", "") + "\t" + en
P.write_text(t); L.write_text("\n".join(righe))
print("fatto")
