"""Sonda (15/12/2026): ogni voce di classico.tsv si ricostruisce da pezzi dei .CLS del 1989?"""
import json, pathlib, re, sys
R = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(R / 'tools' / 'lingua'))
import classico_en as C
cls = {p.name: p.read_bytes() for p in (R / 'extracted' / 'raw').glob('DISK*/*.CLS')}
d = json.loads((R / 'docs/traduzione/verifica_spazi.json').read_text(encoding='utf-8'))
fonti = {}   # en pulito -> lista di (file, [raw])
for t in d['testi']:
    fonti.setdefault(C.pulito(t['en']), []).append((t['file'], [t['en']]))
for p in d['paragrafi']:
    righe = p['en'].split(' / ')
    fonti.setdefault(C.pulito(' '.join(righe)), []).append((p['file'], righe))
ok = ko = 0
for riga in C.USCITA.read_text(encoding='utf-8').splitlines()[2:]:
    it, en, _ = riga.split('\t')
    trovato = False
    for f, raws in fonti.get(en, []):
        b = cls[f]; pezzi = []
        for r in raws:
            i = b.find(r.encode('latin-1'))
            if i < 0: break
            pezzi.append((i, len(r)))
        else:
            trovato = True; break
    if trovato: ok += 1
    else:
        ko += 1; print('NO', repr(en), fonti.get(en))
print('ok', ok, 'ko', ko)
