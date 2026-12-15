"""B3: prova che docs/traduzione_en/episodi_23_en.md passa dal parser di manuale.py episodi() e dà 32 schede.

Non scrive niente nel progetto: copia il file in una cartella temporanea come docs/ricerca/23_episodi_guerra_fredda.md e
chiama episodi() con RADICE spostata lì. Uso (dalla radice): python3 -I docs/traduzione_en/strumenti_B3/prova_episodi_en.py
"""
import pathlib, shutil, sys, tempfile
RADICE = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(RADICE / 'tools' / 'pipeline'))
import manuale  # noqa: E402
with tempfile.TemporaryDirectory() as d:
    dst = pathlib.Path(d) / 'docs' / 'ricerca'
    dst.mkdir(parents=True)
    shutil.copy(RADICE / 'docs' / 'traduzione_en' / 'episodi_23_en.md', dst / '23_episodi_guerra_fredda.md')
    manuale.RADICE = pathlib.Path(d)
    out = manuale.episodi(None)
n = out.count('\n### E')+out.startswith('### E')
print(f'{n} schede, {len(out.split())} parole')
sys.exit(0 if n == 32 else 1)
