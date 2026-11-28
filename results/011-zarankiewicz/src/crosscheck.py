#!/usr/bin/env python3
# Re-solve every profile case of a prof/ directory with the independent encoding (enc2.build2_prof) and a
# different solver (glucose4), and independently re-enumerate the profile list to check coverage.
import sys, os, json, glob, math, time
sys.path.insert(0,'/home/user/work/zarankiewicz/src')
from enc2 import build2_prof
from pysat.solvers import Solver
d=sys.argv[1]; m,n,t,E,rmin,cmin=map(int,sys.argv[2:8]); slv=sys.argv[8] if len(sys.argv)>8 else 'glucose4'
# independent profile enumeration (itertools-based, different from prof.parts)
import itertools
def seqs(k,total,lo,hi):
    return [c for c in itertools.combinations_with_replacement(range(hi,lo-1,-1),k) if sum(c)==total]
C=math.comb
cols=set(c for c in seqs(n,E,cmin,m) if sum(C(x,2) for x in c)<=(t-1)*C(m,2))
rows=set(r for r in seqs(m,E,rmin,n) if sum(C(x,t) for x in r)<=C(n,t))
have=set()
for f in glob.glob(d+'/*.prof'):
    p=json.load(open(f)); have.add((tuple(p['R']),tuple(p['C'])))
need=set((r,c) for r in rows for c in cols)
print(f"{d}: independent enumeration {len(rows)}x{len(cols)}={len(need)} cases; prof dir has {len(have)}; missing={len(need-have)} extra={len(have-need)}")
t0=time.time(); nun=0
for (R,Cv) in sorted(need):
    F=build2_prof(m,n,t,R,Cv)
    with Solver(name=slv,bootstrap_with=F.clauses) as s: r=s.solve()
    if r: print("SAT!!",R,Cv); sys.exit(1)
    nun+=1
print(f"crosscheck {slv}: all {nun} cases UNSAT in {time.time()-t0:.0f}s")
