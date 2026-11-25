"""Controllo delle note delle carte d'epoca (ED, PA, acqua scolorita, profondita' minore) di tutti i teatri.

Legge il blocco ANN1 di ogni data/motore/teatri/<teatro>_carta_<parte>.fdl e verifica, per ogni nota:
 - il punto della nota e' in mare sul fondale vero, con almeno 0,25 NM di mare tutt'attorno (il quadratino);
 - la scritta, a destra del punto, e' sul mare alla scala 4 della carta (74 m per pixel, la scala dei difetti del 08/11);
 - la nota e la scritta stanno dentro il foglio, ad almeno 2 NM dal bordo della griglia.
I criteri sono quelli di carta_epoca.posto_per_nota (stessa funzione), cosi' il controllo e la generazione non si
separano. Esce con 1 se una nota non va; con --elenco stampa tutte le note.

Uso: controlla_annotazioni.py <radice del progetto> [--elenco] [teatro ...]
"""
import math, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import yaml
from carta_epoca import PARTI, Teatro, posto_per_nota, testo_nota


def leggi_annotazioni(percorso):
    b = open(percorso, 'rb').read()
    assert b[:4] == b'FDL2', percorso
    n = struct.unpack_from('<I', b, 20)[0]
    i = 24 + n
    while i + 8 <= len(b):
        tag, lung = b[i:i + 4], struct.unpack_from('<I', b, i + 4)[0]
        c = b[i + 8:i + 8 + lung]
        i += 8 + lung
        if tag != b'ANN1': continue
        k = struct.unpack_from('<H', c, 0)[0]
        return [dict(zip(('tipo', 'x', 'y', 'profondita', 'anno'), struct.unpack_from('<BfffH', c, 2 + 15 * j))) for j in range(k)]
    return []


def main():
    arg = sys.argv[1:]
    radice = arg.pop(0) if arg and not arg[0].startswith('--') else '.'
    elenco = '--elenco' in arg
    teatri = [a for a in arg if not a.startswith('--')]
    conf = yaml.safe_load(open(f'{radice}/tools/pipeline/carte_epoca.yaml'))
    male = tot = 0
    for t in sorted(conf['teatri']):
        if teatri and t not in teatri: continue
        if not os.path.exists(f'{radice}/data/teatri/{t}/heightmap.json'): continue
        T = Teatro(radice, t)
        for parte in PARTI:
            p = f'{radice}/data/motore/teatri/{t}_carta_{parte}.fdl'
            ann = leggi_annotazioni(p)
            for a in ann:
                tot += 1
                testo = testo_nota(('ed', 'pa', 'acqua_scolorita', 'profondita_minore')[a['tipo']], a['profondita'], a['anno'])
                motivo = posto_per_nota(T, a['x'], a['y'], testo)
                lon, lat = T.proj(a['x'], a['y'], inverse=True)
                riga = (f"{t} {parte}: {testo} a x={a['x']:.0f} y={a['y']:.0f} "
                        f"{int(abs(lat))}°{abs(lat) % 1 * 60:04.1f}'{'N' if lat >= 0 else 'S'} "
                        f"{int(abs(lon))}°{abs(lon) % 1 * 60:04.1f}'{'E' if lon >= 0 else 'W'}")
                if motivo:
                    male += 1
                    print(f'NO  {riga}: {motivo}')
                elif elenco:
                    print(f'ok  {riga}')
    print(f'{tot} note controllate, {male} fuori posto')
    return 1 if male else 0


if __name__ == '__main__':
    sys.exit(main())
