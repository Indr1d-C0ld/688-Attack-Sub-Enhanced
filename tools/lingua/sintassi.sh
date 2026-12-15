#!/bin/bash
# Compila senza costruire (solo -fsyntax-only) i file C++ dati, con le opzioni della build engine/build_en
# (compile_commands.json, rifatto da ninja se manca). Per le .hpp: un .cpp che le include.
#   tools/lingua/sintassi.sh engine/app/stazione_radio.cpp [altri...]
set -uo pipefail
RADICE="$(cd "$(dirname "$0")/../.." && pwd)"
BUILD="${M688_BUILD:-$RADICE/engine/build_en}"
DB="$BUILD/compile_commands.json"
if [[ ! -s "$DB" ]]; then "$RADICE/tools/venv/bin/ninja" -C "$BUILD" -t compdb > "$DB.tmp" && mv "$DB.tmp" "$DB"; fi
esito=0
for f in "$@"; do
  assoluto="$(cd "$(dirname "$f")" && pwd)/$(basename "$f")"
  cmd=$(python3 -I - "$DB" "$assoluto" <<'PY'
import json, shlex, sys
db, f = json.load(open(sys.argv[1])), sys.argv[2]
for c in db:
    if c['file'] == f or c['file'].endswith(f.split('/engine/', 1)[-1]) and '/engine/' in c['file']:
        a = shlex.split(c['command'])
        out, salta = [], False
        for x in a:
            if salta: salta = False; continue
            if x in ('-o', '-MF', '-MT', '-MQ'): salta = True; continue
            if x in ('-MD', '-MMD', '-c'): continue
            out.append(x)
        print(c['directory']); print(shlex.join(out + ['-fsyntax-only', '-w']))
        break
PY
)
  if [[ -z "$cmd" ]]; then echo "$f: non e' nella build (compile_commands.json)" >&2; esito=1; continue; fi
  dir=$(head -1 <<<"$cmd"); riga=$(tail -1 <<<"$cmd")
  if (cd "$dir" && eval "$riga"); then echo "$f: ok"; else echo "$f: ERRORI"; esito=1; fi
done
exit $esito
