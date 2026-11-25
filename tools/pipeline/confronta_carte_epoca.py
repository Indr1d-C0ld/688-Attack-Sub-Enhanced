"""Confronta due copie delle carte d'epoca (.fdl): griglia e blocchi diversi da ANN1 devono essere identici;
per ANN1 conta le note tenute uguali, spostate in un'altra direzione e tolte.
Uso: confronta_carte_epoca.py <cartella prima> <cartella dopo>"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from controlla_annotazioni import leggi_annotazioni

def blocchi(b):
    n = struct.unpack_from('<I', b, 20)[0]
    out, i = {'griglia': b[:24 + n]}, 24 + n
    while i + 8 <= len(b):
        tag, l = b[i:i + 4].decode(), struct.unpack_from('<I', b, i + 4)[0]
        out[tag] = b[i + 8:i + 8 + l]; i += 8 + l
    return out

prima, dopo = sys.argv[1:3]
for f in sorted(os.listdir(prima)):
    a, b = blocchi(open(f'{prima}/{f}', 'rb').read()), blocchi(open(f'{dopo}/{f}', 'rb').read())
    diversi = [k for k in a if k != 'ANN1' and a[k] != b.get(k)]
    na, nb = leggi_annotazioni(f'{prima}/{f}'), leggi_annotazioni(f'{dopo}/{f}')
    chiave = lambda x: (x['tipo'], x['anno'], round(x['profondita']))
    uguali = sum(1 for x in na if x in nb)
    print(f'{f}: {"griglia/blocchi IDENTICI" if not diversi else "DIVERSI " + str(diversi)}; note {len(na)} -> {len(nb)}, '
          f'{uguali} identiche, {len(nb) - uguali} nuove posizioni')
