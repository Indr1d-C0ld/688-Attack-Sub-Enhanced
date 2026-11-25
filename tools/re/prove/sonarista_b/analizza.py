#!/usr/bin/env python3
"""Conti delle tracce dei sonaristi (sonda_tracce.inc): l'ultima lettura di ogni traccia per corsa.
Uso: analizza.py esiti/ETICHETTA [esiti/ALTRA]   (con due cartelle, anche il confronto)."""
import collections, glob, math, sys

def wilson(k, n, z=1.96):
    if n == 0: return (0, 0)
    p = k / n; d = 1 + z*z/n; c = p + z*z/(2*n); r = z*math.sqrt(p*(1-p)/n + z*z/(4*n*n))
    return (100*(c-r)/d, 100*(c+r)/d)
def pc(k, n):
    if n == 0: return "-"
    a, b = wilson(k, n); return f"{k}/{n} = {100*k/n:.0f}% ({a:.0f}-{b:.0f})"

def carica(d):
    ult = {}
    for f in glob.glob(f"{d}/*.tsv"):
        for l in open(f):
            c = l.rstrip("\n").split("\t")
            if len(c) != 17: continue
            k = (c[0], c[1], c[3], c[4], c[6])
            ult[k] = dict(scena=c[0], seme=c[1], t=float(c[2]), chi=c[3], oid=c[4], ocl=c[5], sid=c[6], vera=c[7], grp=c[8],
                          stato=int(c[9]), classe=c[10], conf=c[11], errata=c[12] == "1", tipo=c[13], km=float(c[14]))
    return list(ult.values())

def conti(R, titolo):
    print(f"\n## {titolo}: {len(R)} tracce")
    K = [r for r in R if r["stato"] in (1, 2) and (r["classe"] != "~" or r["conf"] != "POSSUB" or r["tipo"] != "~")]
    K = [r for r in R if r["stato"] == 1 or (r["stato"] == 2 and r["classe"] != "~")]
    print("| Chi | Bersaglio | Tracce | Classificate | Con classe | Classe giusta | Natura giusta | NONSUB | Errata (gioco) |")
    print("|---|---|---|---|---|---|---|---|---|")
    for chi in ("gioc", "ia"):
        for g in ("sub", "guerra", "civile", "natura", "arma", "?"):
            X = [r for r in R if r["chi"] == chi and r["grp"] == g]
            if not X: continue
            C = [r for r in X if r["stato"] == 1]
            N = [r for r in C if r["classe"] != "~"]
            nat = sum((r["conf"] != "NONSUB") == (g == "sub") for r in C)
            print(f"| {chi} | {g} | {len(X)} | {len(C)} | {len(N)} | {pc(sum(r['classe']==r['vera'] for r in N), len(N))} | {pc(nat, len(C))} | "
                  f"{sum(r['conf']=='NONSUB' for r in C)} | {pc(sum(r['errata'] for r in C), len(C))} |")
    print("\n### Taratura: quanto spesso ha ragione per livello (classificate; sub = la sorgente e' un sottomarino)")
    print("| Chi | Livello | Tracce | E' un sottomarino | Con classe: classe giusta |")
    print("|---|---|---|---|---|")
    for chi in ("gioc", "ia", "tutti"):
        for lv in ("NONSUB", "POSSUB", "PROBSUB", "CERTSUB"):
            X = [r for r in R if r["stato"] == 1 and r["conf"] == lv and (chi == "tutti" or r["chi"] == chi) and r["grp"] in ("sub", "guerra", "civile", "natura", "arma")]
            if not X: continue
            N = [r for r in X if r["classe"] != "~"]
            print(f"| {chi} | {lv} | {len(X)} | {pc(sum(r['grp']=='sub' for r in X), len(X))} | {pc(sum(r['classe']==r['vera'] for r in N), len(N))} |")
    E = [r for r in R if r["stato"] == 1 and r["classe"] != "~" and r["classe"] != r["vera"]]
    print("\nClassi sbagliate piu' frequenti (vera -> detta):", collections.Counter((r["vera"], r["classe"]) for r in E).most_common(12))
    return R

A = conti(carica(sys.argv[1]), sys.argv[1])
if len(sys.argv) > 2:
    B = conti(carica(sys.argv[2]), sys.argv[2])
