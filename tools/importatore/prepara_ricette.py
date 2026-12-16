"""Ricette dell'importatore (docs/30_importatore_originale.md) -> data/motore/importazione/.

Il pacchetto base non contiene i 64 file ricavati dal gioco del 1989 (crediti.toml, categoria «originale"): li rifa'
l'importatore del motore (engine/importatore) dalla copia del giocatore. Qui si preparano, dai dati del progetto, i
file che l'importatore porta con se' e che non contengono opere EA:
  attesi.toml                 SHA-256 e lunghezza dei 41 file che l'importatore rifa', come sono oggi in data/
                              (gli altri 23 dei 64, obiettivi e piano della sandbox, stanno nel pacchetto: D2)
  messaggi_bordo.ricetta.tsv  le righe di testi/messaggi_bordo.tsv: codice, testo italiano, fonte dell'inglese in
                              GAME.EXE e impronta (primi 10 caratteri dello SHA-1) dei byte dell'inglese. Le traduzioni
                              italiane viaggiano come patch legata al testo del giocatore (decisione D1 del 18/11/2026);
                              le righe proprie del motore hanno fonte e impronta vuote.
  messaggi_bordo_en.ricetta.tsv  le righe di testi/messaggi_bordo_en.tsv: codice, testo inglese proprio del motore
                              (vuoto per quelli del 1989), fonte in GAME.EXE e impronta: l'inglese del 1989 lo legge
                              l'importatore dalla copia del giocatore (traduzione inglese, 14/12/2026)
  versioni.toml               le impronte dei sei file letti, per ogni versione del gioco provata
  posa_scene.toml             posa delle carte SURF sui teatri e griglie dei teatri (convertitore degli scenari)
  scene_traduzioni.tsv        traduzioni italiane dei paragrafi di ordini ed esiti, per id dell'inglese (D1)
Uso: prepara_ricette.py <radice del progetto> [--uscita CARTELLA]
Richiede re/unpacked/GAME.EXE (lo si fa con tools/re/unexepack.py) solo per calcolare le impronte."""
import glob, hashlib, json, os, struct, sys, tomllib

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'pipeline'))

DS = 0x13060           # segmento dati di GAME.EXE nell'immagine (tools/re/cls_layout.py)
TABELLA = 0x0208       # DS:0208, puntatori ai messaggi di bordo


def originali(radice):
    crediti = tomllib.load(open(f'{radice}/data/motore/crediti.toml', 'rb'))
    return sorted({d.rstrip('/') for a in crediti['asset'] if a.get('categoria') == 'originale' for d in a['derivati']})


def immagine_exe(radice):
    d = open(f'{radice}/re/unpacked/GAME.EXE', 'rb').read()
    return d[struct.unpack_from('<H', d, 8)[0] * 16:]


def stringa(img, off):
    a = DS + off
    return img[a:img.index(b'\0', a)]


def inglese(img, fonte):
    """I byte dell'inglese: «T:NN» = voce NN della tabella DS:0208, «DS:XXXX» = stringa a DS:XXXX."""
    if fonte.startswith('T:'):
        return stringa(img, struct.unpack_from('<H', img, DS + TABELLA + 2 * int(fonte[2:], 16))[0])
    return stringa(img, int(fonte[3:], 16))


def impronta(b):
    return hashlib.sha1(b).hexdigest()[:10]


def ricetta_messaggi(radice, img):
    import esporta_motore as E
    d = json.load(open(f'{radice}/docs/traduzione/messaggi_bordo.json'))
    exe = json.load(open(f'{radice}/docs/traduzione/messaggi_exe.json'))
    righe = []   # (codice, testo, fonte)
    for k, v in d.items():
        if not k.startswith('0x') or not isinstance(v, dict) or not v.get('it'): continue
        righe.append((int(k, 16), v['it'].replace(chr(9), ' ').replace(chr(10), ' '), f'T:{int(k, 16):02x}'))
    for k in E.MESSAGGI_EXE:
        righe.append((k, exe[f'0x{k:02x}']['it'], f'T:{k:02x}'))
    righe += [(k, t, '') for k, t in E.MESSAGGI_MOTORE.items()]
    righe += [(k, exe[ds]['it'], ds) for k, ds in E.MESSAGGI_EXE_DS.items()]
    righe += [(k, t, '') for k, t in getattr(E, 'MESSAGGI_CODA', {}).items()]
    # la verita' e' il file di data/: ogni riga che esporta_motore rifa' uguale prende la sua fonte; una riga scritta a
    # mano solo nel TSV (come la 499 fino al 19/11/2026) si tiene come testo proprio, con un avviso
    fonti = {k: (t, f) for k, t, f in righe}
    tenute = []
    for r in open(f'{radice}/data/motore/testi/messaggi_bordo.tsv').read().split('\n')[:-1]:
        k, t = r.split('\t', 1); k = int(k)
        if k in fonti:
            assert fonti[k][0] == t, f'messaggio {k}: il testo di data/ e quello di esporta_motore sono diversi'
            tenute.append((k, t, fonti[k][1]))
        else:
            print(f'messaggio {k}: solo in data/motore/testi/messaggi_bordo.tsv, preso come testo proprio')
            tenute.append((k, t, ''))
    righe = tenute
    out = ['# Ricetta di testi/messaggi_bordo.tsv (tools/importatore/prepara_ricette.py: non modificare a mano).',
           '# codice TAB testo TAB fonte dell\'inglese in GAME.EXE (T:NN tabella DS:0208, DS:XXXX stringa) TAB SHA-1[:10]']
    for k, t, f in righe:
        assert '\t' not in t and '\n' not in t
        out.append(f'{k}\t{t}\t{f}\t{impronta(inglese(img, f)) if f else ""}')
    return '\n'.join(out) + '\n'


def ricetta_messaggi_en(radice, img):
    """testi/messaggi_bordo_en.tsv: per i messaggi del 1989 solo fonte e impronta (l'inglese lo legge l'importatore dalla
    copia del giocatore), per quelli del motore il testo inglese del progetto"""
    import esporta_motore as E
    righe = E.righe_testi_en()
    attuale = open(f'{radice}/data/motore/testi/messaggi_bordo_en.tsv', encoding='utf-8').read()
    assert attuale == ''.join(f'{k}\t{t}\n' for k, t, _ in righe), 'messaggi_bordo_en.tsv non aggiornato: esporta_motore.py'
    out = ['# Ricetta di testi/messaggi_bordo_en.tsv (tools/importatore/prepara_ricette.py: non modificare a mano).',
           '# codice TAB testo del motore (vuoto per quelli del 1989) TAB fonte in GAME.EXE TAB SHA-1[:10] dell\'inglese']
    for k, t, f in righe:
        if f:
            assert inglese(img, f).decode('latin-1') == t, f'messaggio {k}: l\'inglese non e\' quello di GAME.EXE'
            out.append(f'{k}\t\t{f}\t{impronta(inglese(img, f))}')
        else:
            assert '\t' not in t and '\n' not in t
            out.append(f'{k}\t{t}\t\t')
    return '\n'.join(out) + '\n'


def ricetta_classico_en(radice):
    """lingua/en/classico.tsv (l'interfaccia del Classico coi testi dei .CLS del 1989, tools/lingua/classico_en.py):
    per ogni voce l'italiano e i pezzi dell'inglese nei .CLS di DISK1/DISK2.MLB (FILE.CLS:inizio:lunghezza, separati da
    virgole). L'importatore unisce i pezzi con uno spazio, toglie il markup @TESTO:TASTO@, comprime gli spazi e controlla
    l'impronta. Senza questa ricetta il pacchetto base mostrava il Classico inglese con le scritte della traduzione
    (BACK ... MAX invece di REV ... FLANK), 15/12/2026."""
    sys.path.insert(0, os.path.join(radice, 'tools', 'lingua'))
    import classico_en as C
    cls = {os.path.basename(f): open(f, 'rb').read() for f in glob.glob(f'{radice}/extracted/raw/DISK*/*.CLS')}
    d = json.load(open(f'{radice}/docs/traduzione/verifica_spazi.json', encoding='utf-8'))
    fonti = {}   # inglese pulito -> [(file, [testi grezzi])]
    for t in d['testi']:
        fonti.setdefault(C.pulito(t['en']), []).append((t['file'], [t['en']]))
    for p in d['paragrafi']:
        righe = p['en'].split(' / ')
        fonti.setdefault(C.pulito(' '.join(righe)), []).append((p['file'], righe))
    attuale = open(f'{radice}/data/motore/lingua/en/classico.tsv', encoding='utf-8').read()
    assert attuale == C.produci(), 'classico.tsv non aggiornato: tools/lingua/classico_en.py'
    out = ['# Ricetta di lingua/en/classico.tsv (tools/importatore/prepara_ricette.py: non modificare a mano).',
           '# riga TAB testo da scrivere com\'e\' | voce TAB italiano TAB pezzi dell\'inglese nei .CLS TAB SHA-1[:10] dell\'inglese']
    for riga in attuale.split('\n')[:-1]:
        if riga.startswith('#'):
            assert '\t' not in riga
            out.append(f'riga\t{riga}\t\t')
            continue
        it, en, _ = riga.split('\t')
        pezzi = None
        for f, grezzi in fonti.get(en, []):
            b, pz = cls[f], []
            for g in grezzi:
                i = b.find(g.encode('ascii'))
                if i < 0:
                    break
                pz.append(f'{f}:{i}:{len(g)}')
            else:
                pezzi = pz
                break
        assert pezzi, f'classico.tsv: {en!r} non si trova nei .CLS'
        assert C.codifica(en) == en
        out.append(f'voce\t{it}\t{",".join(pezzi)}\t{impronta(en.encode("ascii"))}')
    return '\n'.join(out) + '\n'


# le versioni del gioco provate (docs/30_importatore_originale.md §2): id, nome, cartella in original-game
VERSIONI = [('dos-1989-06-12', 'DOS 1989, GAME.EXE del 12/06/1989', 'original-game/688 attack sub')]
NECESSARI = ['GAME.EXE', 'CALLS.EXE', 'TITLE.PAK', 'TITLE.PAL', 'DISK1.MLB', 'DISK2.MLB']


def versioni(radice):
    out = ['# Versioni note del gioco originale: impronte dei file che legge l\'importatore (prepara_ricette.py).', '']
    for vid, nome, cartella in VERSIONI:
        out += ['[[versione]]', f'id = "{vid}"', f'nome = "{nome}"', '[versione.sha256]']
        for n in NECESSARI:
            out.append(f'"{n}" = "{hashlib.sha256(open(f"{radice}/{cartella}/{n}", "rb").read()).hexdigest()}"')
        out.append('')
    return '\n'.join(out)


def posa_scene(radice):
    """I dati del progetto che servono al convertitore degli scenari (tools/re/missioni_lua.py, classe Posa): la posa di
    ogni carta SURF sul suo teatro (associazione_surf.json, re/surf/ricollocazione.json) e la griglia dei teatri
    (heightmap.json; i valori stanno nei .fdl di data/motore/teatri). Numeri scritti con repr: tornano identici."""
    f = lambda v: repr(float(v))
    a = json.load(open(f'{radice}/data/teatri/associazione_surf.json'))['mappe']
    r = json.load(open(f'{radice}/re/surf/ricollocazione.json'))
    out = ['# Posa delle carte del 1989 sui teatri, per il convertitore degli scenari (prepara_ricette.py).', '']
    for m in sorted(a):
        v = a[m]
        out += [f'[mappe.{m}]', f'bbox = [{", ".join(f(x) for x in v["bbox_lat_lon"])}]', f'affidabilita = "{v["affidabilita_posizione"]}"',
                f'larghezza_nm = {f(v["larghezza_nm"])}', f'altezza_nm = {f(v["altezza_nm"])}']
        if m in r:
            q = r[m]
            out += [f'[mappe.{m}.ricollocazione]', f'jaccard = {f(q["jaccard"])}', f'metri_per_unita = {f(q["metri_per_unita"])}',
                    f'centro_m = [{", ".join(f(x) for x in q["centro_m"])}]', f'centro_lat_lon = [{", ".join(f(x) for x in q["centro_lat_lon"])}]']
        out.append('')
    for t in sorted(os.listdir(f'{radice}/data/teatri')):
        p = f'{radice}/data/teatri/{t}/heightmap.json'
        if not os.path.exists(p): continue
        h = json.load(open(p)); pr = h['proiezione']
        pj = dict(x.lstrip('+').split('=', 1) for x in pr['proj4'].split() if '=' in x)
        assert pj['proj'] == 'aeqd' and pj['datum'] == 'WGS84', p
        g, c = h['griglia'], h['codifica']
        out += [f'[teatri.{t}]', f'lat_0 = {f(pj["lat_0"])}', f'lon_0 = {f(pj["lon_0"])}', f'centro_lat = {f(pr["centro_lat"])}',
                f'centro_lon = {f(pr["centro_lon"])}', f'larghezza = {int(g["larghezza"])}', f'altezza = {int(g["altezza"])}',
                f'cella_m = {f(g["cella_m"])}', f'scala = {f(c["scala"])}', f'offset = {f(c["offset"])}', '']
    return '\n'.join(out)


def traduzioni_scene(radice):
    """id del paragrafo inglese (SHA-1[:10]) TAB italiano, per gli ordini e gli esiti delle 22 scene (D1)."""
    t = {}
    for p in sorted(glob.glob(f'{radice}/docs/traduzione/scene/SCENE*.json')):
        for pg in json.load(open(p))['pagine']:
            if pg['ruolo'] not in ('ordini', 'esito'): continue
            for x in pg['paragrafi']:
                assert t.get(x['id'], x['it']) == x['it'], x['id']
                assert '\t' not in x['it'] and '\n' not in x['it'], x['id']
                t[x['id']] = x['it']
    out = ['# Traduzioni dei briefing e degli esiti delle scene (prepara_ricette.py): id dell\'inglese TAB italiano.']
    out += [f'{k}\t{v}' for k, v in sorted(t.items())]
    return '\n'.join(out) + '\n'


BLOCCO = 4410   # campioni per blocco della firma (0,1 s a 44,1 kHz)


def firma_wav(p):
    """D4: il numero di campioni e l'RMS x 10 (arrotondato) di ogni blocco da 0,1 s. Dice se il brano rifatto e' lo
    stesso a meno degli arrotondamenti del filtro, e non basta a ricostruirlo."""
    import math, wave
    with wave.open(p) as w:
        assert w.getsampwidth() == 2 and w.getnchannels() == 1
        d = w.readframes(w.getnframes())
    x = struct.unpack(f'<{len(d) // 2}h', d)
    f = [round(10 * math.sqrt(sum(v * v for v in x[i:i + BLOCCO]) / len(x[i:i + BLOCCO]))) for i in range(0, len(x), BLOCCO)]
    return [f'campioni = {len(x)}', f'blocco = {BLOCCO}', 'firma = [' + ', '.join(map(str, f)) + ']']


def attesi(radice, file):
    out = ['# Impronte dei file ricavati dal gioco del 1989 come sono in data/ (tools/importatore/prepara_ricette.py).',
           '# L\'importatore installa un file solo se esce identico; tolleranza: confronto per campioni (D4 del 18/11/2026).', '']
    for f in file:
        b = open(f'{radice}/{f}', 'rb').read()
        rel = f[len('data/'):]
        out += [f'[[file]]', f'percorso = "{rel}"', f'byte = {len(b)}', f'sha256 = "{hashlib.sha256(b).hexdigest()}"']
        if rel.endswith('titolo_tandy.wav'):
            out += ['tolleranza = "campioni"'] + firma_wav(f'{radice}/{f}')
        out.append('')
    return '\n'.join(out)


if __name__ == '__main__':
    radice = sys.argv[1]
    uscita = sys.argv[sys.argv.index('--uscita') + 1] if '--uscita' in sys.argv else f'{radice}/data/motore/importazione'
    os.makedirs(uscita, exist_ok=True)
    file = originali(radice)
    # 41 (obiettivi e piano della sandbox sono «nostro» dal 18/11/2026) e, dal 14/12/2026, messaggi_bordo_en.tsv e classico.tsv
    assert len(file) == 43, len(file)
    # i 23 file scritti dal progetto (obiettivi e piano della sandbox) vanno nel pacchetto base (D2 del 18/11/2026):
    # l'importatore rifa' gli altri 41
    # e, dal 15/12/2026, anche classico.tsv (l'interfaccia dei .CLS del 1989 in inglese): sono 43
    file = [f for f in file if not f.startswith('data/missioni/obiettivi/') and f != 'data/motore/sandbox_originali.toml']
    assert len(file) == 43, len(file)
    img = immagine_exe(radice)
    open(f'{uscita}/attesi.toml', 'w').write(attesi(radice, file))
    open(f'{uscita}/versioni.toml', 'w').write(versioni(radice))
    open(f'{uscita}/posa_scene.toml', 'w').write(posa_scene(radice))
    open(f'{uscita}/scene_traduzioni.tsv', 'w').write(traduzioni_scene(radice))
    open(f'{uscita}/messaggi_bordo.ricetta.tsv', 'w').write(ricetta_messaggi(radice, img))
    open(f'{uscita}/messaggi_bordo_en.ricetta.tsv', 'w').write(ricetta_messaggi_en(radice, img))
    open(f'{uscita}/classico_en.ricetta.tsv', 'w', encoding='utf-8').write(ricetta_classico_en(radice))
    print(f'{uscita}: attesi.toml ({len(file)} file), messaggi_bordo.ricetta.tsv, messaggi_bordo_en.ricetta.tsv, '
          'classico_en.ricetta.tsv')
