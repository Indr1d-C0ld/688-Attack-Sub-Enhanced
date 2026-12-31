#!/bin/bash
# La release su GitHub con gli allegati grandi e la linea lenta (23/12/2026: circa 100 KB/s in salita, due ore per 576 MB).
# Crea una bozza (o riprende quella che c'e'), carica gli allegati uno alla volta con nuovi tentativi, confronta le
# impronte SHA-256 calcolate da GitHub con quelle locali e solo allora la pubblica. Un allegato gia' giusto non si
# ricarica: dopo un'interruzione basta rilanciarlo uguale. Serve l'ok dell'utente, come per ogni release.
# Uso: pubblica_release.sh TAG COMMIT TITOLO NOTE.md FILE...      (lanciarlo staccato: setsid nohup ... > registro &)
set -uo pipefail
[ $# -ge 5 ] || { echo "uso: $0 TAG COMMIT TITOLO NOTE.md FILE..."; exit 2; }
REPO=${REPO:-Indr1d-C0ld/688-Attack-Sub-Enhanced}
T=$1 C=$2 N=$3 NOTE=$4; shift 4
dice() { echo "$(date +%T) $*"; }
for f in "$@"; do [ -f "$f" ] || { dice "manca $f"; exit 1; }; done
# una bozza non ha ancora il tag: si cerca nell'elenco, che chi ha il token vede per intero
id=$(gh api "repos/$REPO/releases?per_page=30" --jq ".[] | select(.tag_name==\"$T\") | .id" | head -1)
if [ -z "$id" ]; then
    gh release create "$T" --repo "$REPO" --target "$C" --title "$N" --notes-file "$NOTE" --draft > /dev/null || exit 1
    # appena creata, la bozza puo' non essere ancora nell'elenco: si riprova (25/12/2026)
    for k in 1 2 3 4 5 6 7 8 9 10; do
        id=$(gh api "repos/$REPO/releases?per_page=30" --jq ".[] | select(.tag_name==\"$T\") | .id" | head -1)
        [ -n "$id" ] && break; sleep 3
    done
fi
[ -n "$id" ] || { dice "la bozza $T non si trova: rilanciare"; exit 1; }
dice "bozza $id"
remota() { gh api "repos/$REPO/releases/$id/assets?per_page=100" --jq ".[] | select(.name==\"$(basename "$1")\" and .state==\"uploaded\") | .digest" 2>/dev/null; }
esito=0
for f in "$@"; do
    qui="sha256:$(sha256sum "$f" | cut -d' ' -f1)"; ok=0
    for k in 1 2 3 4 5 6; do
        [ "$(remota "$f")" = "$qui" ] && { ok=1; break; }
        dice "carico $(basename "$f") ($(($(stat -c %s "$f")/1000000)) MB), tentativo $k"
        gh release upload "$T" "$f" --repo "$REPO" --clobber 2>&1 | tail -2
        [ "$(remota "$f")" = "$qui" ] && { ok=1; break; }
        sleep 20
    done
    [ $ok = 1 ] && dice "$(basename "$f"): impronta uguale" || { dice "$(basename "$f"): NON RIUSCITO"; esito=1; }
done
[ $esito = 0 ] || { dice "== fine: resta in bozza"; exit 1; }
gh release edit "$T" --repo "$REPO" --draft=false --latest > /dev/null && dice "pubblicata: https://github.com/$REPO/releases/tag/$T" || esito=1
dice "== fine (rc $esito)"; exit $esito
