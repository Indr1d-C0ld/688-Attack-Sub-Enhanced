import runpy,collections,sys,io,contextlib
d=sys.argv[1]; sys.argv=['x',d]
with contextlib.redirect_stdout(io.StringIO()): g=runpy.run_path('analizza.py')
R=[r for r in g['carica'](d) if r['stato']==1 and r['grp'] in ('sub','guerra','civile','natura','?')]
def orig(r):
    if r['classe']=='biologico': return 'biologico'
    if r['classe']!='~': return 'classe'
    if r['tipo'] not in ('~',): return 'orecchio:'+r['tipo'][:8]
    return 'senza'
for lv in ('NONSUB','POSSUB','PROBSUB','CERTSUB'):
    c=collections.defaultdict(lambda:[0,0])
    for r in R:
        if r['conf']!=lv: continue
        k=orig(r); c[k][0]+=1; c[k][1]+= r['grp']=='sub'
    print(lv, {k:f"{v[1]}/{v[0]}" for k,v in sorted(c.items())})
