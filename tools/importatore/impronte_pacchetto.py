"""Controllo per impronta di un pacchetto (docs/30_importatore_originale.md): ogni file del tar.xz contro gli SHA-256 dei
64 file proprietari di data/ (crediti.toml prima di D2: i 41 «originale» di oggi + obiettivi e piano della sandbox), della
versione del piano prima di D2 (se data), di tutti i file di original-game/ (anche dentro gli zip) ed extracted/.
Uso: impronte_pacchetto.py RADICE PACCHETTO.tar.xz [piano_prima_di_D2.toml]
Stampa i file confrontati e le coincidenze, separando quelle attese per D2 (obiettivi e piano nel pacchetto base)."""
import hashlib, os, sys, tarfile, tomllib, zipfile

R, T = sys.argv[1], sys.argv[2]
h = lambda b: hashlib.sha256(b).hexdigest()
rif = {}   # impronta -> descrizione
c = tomllib.load(open(f'{R}/data/motore/crediti.toml', 'rb'))
for a in c['asset']:
    for d in a['derivati']:
        if a.get('categoria') == 'originale' or d.startswith('data/missioni/obiettivi/') or d == 'data/motore/sandbox_originali.toml':
            rif.setdefault(h(open(f'{R}/{d}', 'rb').read()), f'proprietario {d}')
n_prop = len(rif)
if len(sys.argv) > 3:
    rif.setdefault(h(open(sys.argv[3], 'rb').read()), 'piano della sandbox prima di D2')
n_altri = 0
for base in ('original-game', 'extracted'):
    for cart, _, fs in os.walk(f'{R}/{base}'):
        for f in fs:
            p = os.path.join(cart, f)
            if os.path.islink(p): continue
            b = open(p, 'rb').read(); n_altri += 1
            rif.setdefault(h(b), os.path.relpath(p, R))
            if p.lower().endswith('.zip'):
                with zipfile.ZipFile(p) as z:
                    for i in z.infolist():
                        if not i.is_dir():
                            n_altri += 1; rif.setdefault(h(z.read(i)), f'{os.path.relpath(p, R)}:{i.filename}')
# la categoria di ogni file di data/ nei crediti: un file del progetto puo' avere una copia di lavoro in extracted/ (i
# modelli 3D e gli scafi del kit stanno in extracted/navi): coincide, ma non e' del 1989
categoria = {d: a.get('categoria') for a in c['asset'] for d in a['derivati']}
D2 = lambda r: r.startswith('data/missioni/obiettivi/') or r == 'data/motore/sandbox_originali.toml'
confrontati, vietate, d2, progetto = 0, [], [], []
with tarfile.open(T) as tf:
    for m in tf:
        if not m.isfile(): continue
        confrontati += 1
        x = h(tf.extractfile(m).read())
        if x not in rif: continue
        r = m.name.split('/', 1)[1] if '/' in m.name else m.name
        da = rif[x]
        if D2(r) and da.startswith('proprietario ' + r):
            d2.append((r, da))
        elif da.startswith('extracted/') and categoria.get(r) == 'nostro':
            progetto.append((r, da))
        else:
            vietate.append((r, da))
print(f'riferimenti: {n_prop} impronte dei 64 file proprietari di oggi, {n_altri} file di original-game/ ed extracted/ '
      f'(zip compresi), {len(rif)} impronte diverse in tutto')
print(f'file del pacchetto confrontati: {confrontati}; coincidenze in tutto: {len(vietate) + len(d2) + len(progetto)}')
print(f'  vietate (un file del 1989 o ricavato, sotto qualunque nome): {len(vietate)}')
print(f'  attese per D2 (obiettivi e piano della sandbox, scritti dal progetto, nel base): {len(d2)}')
print(f'  file del progetto con una copia di lavoro in extracted/ (crediti: categoria «nostro»): {len(progetto)}'
      + (f', da {sorted({d.split("/")[1] + "/" + d.split("/")[2].split("/")[0] for _, d in progetto})[:3]}...' if progetto else ''))
for n, r in vietate: print(f'  !! {n} = {r}')
sys.exit(1 if vietate else 0)
