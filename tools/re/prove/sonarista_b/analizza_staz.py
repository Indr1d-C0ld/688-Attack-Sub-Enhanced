#!/usr/bin/env python3
"""Conti delle letture della stazione (stazione_corpo.inc). Uso: analizza_staz.py esiti/ETICHETTA"""
import collections, glob, math, sys
def pc(k, n, z=1.96):
    if n == 0: return "-"
    p = k/n; d = 1+z*z/n; c = p+z*z/(2*n); r = z*math.sqrt(p*(1-p)/n+z*z/(4*n*n))
    return f"{k}/{n} = {100*k/n:.0f}% ({100*(c-r)/d:.0f}-{100*(c+r)/d:.0f})"
CIV = ("mercantile","cargo","petroliera","peschereccio","portarinfuse","traghetto","bmrt","nave_ricerca","rompighiaccio","agi","peschereccio_costiero","petroliera_costiera","ugra")
L = []
for f in glob.glob(f"{sys.argv[1]}/*.sta"):
    for l in open(f):
        c = l.rstrip("\n").split("\t")
        if len(c) < 15: continue
        g = "sub" if c[5] == "1" else ("civile" if c[4] in CIV or c[4].startswith(("pesch","merc","petrol","cargo")) else "guerra")
        if c[4] == "biologico": g = "natura"
        L.append(dict(cl=c[4], g=g, km=float(c[6]), nr=int(c[8]), nomi=c[9], passo=c[10], bers=c[11] == "1", vero=c[12] == "1"))
print(f"## {sys.argv[1]}: {len(L)} letture")
print("| Bersagli | Letture | Con righe | Un nome | Bersaglio fra i nomi | Nome vero (nel fascio) | POSSUB | PROBSUB |")
print("|---|---|---|---|---|---|---|---|")
for g in ("sub", "guerra", "civile", "natura"):
    X = [r for r in L if r["g"] == g]
    if not X: continue
    Y = [r for r in X if r["nr"] > 0]; N = [r for r in Y if r["nomi"] != "-"]
    print(f"| {g} | {len(X)} | {len(Y)} | {pc(len(N), len(Y))} | {pc(sum(r['bers'] for r in N), len(N))} | {pc(sum(r['vero'] for r in N), len(N))} | "
          f"{sum(r['passo']=='POSSUB' for r in Y)} | {sum(r['passo']=='PROBSUB' for r in Y)} |")
print("\n| Passo | Letture | Bersaglio sottomarino |")
print("|---|---|---|")
for p in ("POSSUB", "PROBSUB", "CERTSUB", "NONSUB"):
    X = [r for r in L if r["passo"] == p]
    if X: print(f"| {p} | {len(X)} | {pc(sum(r['g']=='sub' for r in X), len(X))} |")
