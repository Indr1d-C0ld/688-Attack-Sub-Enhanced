# Porta la correzione di f11_alfa.py nella fonte (tools/pipeline/tasti_schermate.toml): da lanciare una volta sola.
import pathlib, re, tomllib
R = pathlib.Path(__file__).resolve().parents[4]
F = R / "tools/pipeline/tasti_schermate.toml"; G = R / "tools/pipeline/manuale_tasti.py"
C = tomllib.loads((R / "data/motore/comandi_schermata.toml").read_text())   # gia' corretto da f11_alfa.py
t = F.read_text(); assert "Enhanced, Alfa: su un compartimento" not in t, "gia' fatto"
righe = [r for s in C["scheda"] for g in s.get("gruppo", []) for r in g.get("riga", [])]
comuni = {r["cosa"] for r in righe if r["solo"] == "enhanced"}
n = 0
def cambia(m):
    global n
    corpo = " ".join(re.sub(r" *\((?:cap\.|§)[^)]*\)", "", m.group(1)).split())
    if corpo in comuni: n += 1; return 'cosa = "Enhanced: ' + m.group(1) + '"'
    return m.group(0)
t = re.sub(r'cosa = "Enhanced, 688: ([^"]*)"', cambia, t)
p = " (sull'Alfa la pagina delle squadre, dove valgono 2, 3 e 4)"; assert t.count(p) == 1; t = t.replace(p, "")
def alfa(dopo, uso, tasti, inizio):
    global t
    cosa = next(r["cosa"] for r in righe if r["solo"] == "alfa" and r["cosa"].startswith(inizio))
    i = t.index('cosa = "Enhanced, ' + dopo); a = t.rindex("\n", 0, i) + 1; f = t.index("\n", i) + 1
    gruppo = re.search(r'gruppo = "([^"]*)"', t[a:f]).group(1)
    tt = f' tasti = ["fisso:{tasti}"],' if tasti else ""
    t = t[:f] + f'    {{ gruppo = "{gruppo}", uso = [{uso}],{tt} cosa = "Enhanced, Alfa: {cosa}" }},\n' + t[f:]
alfa("688: su un compartimento lo porta", '"campo:clic"', "", "su un compartimento o su un canale")
alfa("688: gira la manopola o il quadrante", '"campo:clic", "campo:rotella"', "clic, rotella", "su un quadrante ordina")
alfa("688: muove il cursore; un colpo", '"campo:clic"', "", "sul tubo tondo")
alfa("Alfa: sul tubo tondo", '"campo:rotella"', "rotella", "ingrandisce il LOFAR, muove")
alfa("Alfa: ingrandisce il LOFAR, muove", '"campo:clic"', "il volantino, trascinato", "muove il cursore")
F.write_text(t)
g = G.read_text(); v = "for testa in ('Enhanced, 688: ', 'Enhanced: '):"; assert g.count(v) == 1
G.write_text(g.replace(v, "for testa in ('Enhanced, 688: ', 'Enhanced, Alfa: ', 'Enhanced: '):"))
print("comuni", n)
