import runpy,collections,sys,io,contextlib
def carica(d):
    sys.argv=['x',d]
    with contextlib.redirect_stdout(io.StringIO()): g=runpy.run_path('analizza.py')
    return [r for r in g['carica'](d) if r['stato']==1 and r['grp']=='sub']
for d in sys.argv[1:]:
    R=carica(d); N=[r for r in R if r['classe']!='~']
    print(f"\n## {d}: sottomarini classificati {len(R)}, con classe {len(N)}, giusta {sum(r['classe']==r['vera'] for r in N)}")
    print(" per chi:", {c:f"{sum(r['classe']==r['vera'] for r in N if r['chi']==c)}/{sum(r['chi']==c for r in N)}" for c in ('gioc','ia')})
    print(" per distanza:", {f"{a}-{b}":f"{sum(r['classe']==r['vera'] for r in N if a<=r['km']<b)}/{sum(a<=r['km']<b for r in N)}" for a,b in ((0,3),(3,10),(10,25),(25,999))})
    print(" per classe vera:", {k:f"{sum(r['classe']==r['vera'] for r in N if r['vera']==k)}/{sum(r['vera']==k for r in N)}" for k in sorted(set(r['vera'] for r in N))})
    print(" sbagliate (vera->detta):", collections.Counter((r['vera'],r['classe']) for r in N if r['classe']!=r['vera']).most_common(10))
    print(" osservatore delle sbagliate:", collections.Counter((r['ocl'],r['scena'].split('/')[-2] if r['scena'].count('/')>1 else r['scena'].split('/')[0]) for r in N if r['classe']!=r['vera']).most_common(8))
