#!/usr/bin/env python3
# Independent re-derivation of the z(m,n;2,3) table from: (a) explicit witnesses (lower bounds, re-verified),
# (b) the deletion lemma and pair-counting bound (upper bounds), (c) SAT-UNSAT facts "no matrix with exactly E
# ones, all rows >= rmin, all cols >= cmin" (each backed by DRAT-checked proofs). For (c) we re-check that rmin/cmin
# are justified: rmin <= E - U(m-1,n) and cmin <= E - U(m,n-1) (a matrix with exactly E ones has every row >= E - z(m-1,n)).
import json, sys, math, itertools
t=3
db=json.load(open('/home/user/work/zarankiewicz/db_2_3.json'))
def C(a,b): return math.comb(a,b) if a>=b else 0
def ok_witness(rows,m,n):
    if rows is None or len(rows)!=m: return False
    S=[{j for j in range(n) if r[j]=='1'} for r in rows]
    return all(len(S[a]&S[b])<=t-1 for a,b in itertools.combinations(range(m),2))
def dpbound(k,cap,B,r):
    best={0:0}
    for _ in range(k):
        nb={}
        for used,sm in best.items():
            for c in range(cap+1):
                u=used+C(c,r)
                if u>B: break
                if nb.get(u,-1)<sm+c: nb[u]=sm+c
        best={}; mx=-1
        for u in sorted(nb):
            if nb[u]>mx: best[u]=nb[u]; mx=nb[u]
    return max(best.values())
def pairbound(m,n):
    # columns: sum C(c_j,2) <= (t-1)C(m,2); rows: sum C(r_i,t) <= C(n,t)
    return min(dpbound(n,m,(t-1)*C(m,2),2), dpbound(m,n,C(n,t),t))
def _old_pairbound(m,n):
    # max sum of n integers c_j in [0,m] with sum C(c_j,2) <= (t-1)C(m,2): exact via DP over columns
    B=(t-1)*C(m,2); best={0:0}
    for _ in range(n):
        nb={}
        for used,s in best.items():
            for c in range(m+1):
                u=used+C(c,2)
                if u>B: break
                if nb.get(u,-1)<s+c: nb[u]=s+c
        # prune dominated
        best={}; mx=-1
        for u in sorted(nb):
            if nb[u]>mx: best[u]=nb[u]; mx=nb[u]
    return max(best.values())
L={};U={}
def get(m,n):
    if m<=0 or n<=0: return 0,0
    if m==1 or n<=t-1: return m*n,m*n
    return L[m,n],U[m,n]
cells=sorted(tuple(map(int,k.split(','))) for k in db)
bad=0
for (m,n) in cells:
    rec=db[f"{m},{n}"]
    import os
    sf=f'/home/user/work/zarankiewicz/seeds/z{m}_{n}.txt'
    if os.path.exists(sf):
        sr=[l.strip() for l in open(sf) if l.strip()]
        if ok_witness(sr,m,n) and sum(r.count('1') for r in sr)>=(sum(r.count('1') for r in rec[2]) if rec[2] else 0): rec[2]=sr
    lo=sum(r.count('1') for r in rec[2]) if rec[2] else 0
    if rec[2] and not ok_witness(rec[2],m,n): print("BAD WITNESS",m,n); bad+=1; lo=0
    _,Um=get(m-1,n); _,Un=get(m,n-1)
    ub=pairbound(m,n)
    while ub-ub//m>Um or ub-ub//n>Un: ub-=1
    for (E,rmin,cmin,tag,dt) in sorted(rec[3],reverse=True):
        if E==ub and rmin<=E-Um and cmin<=E-Un: ub=E-1
    L[m,n]=lo; U[m,n]=ub
    if lo!=rec[0] or ub!=rec[1]: print("MISMATCH",m,n,lo,ub,rec[:2]); bad+=1
print("cells",len(cells),"problems",bad)
import importlib.util
sys.path.insert(0,'/home/user/work/zarankiewicz/src'); from guy23 import guyz
diff=[(m,n,L[m,n],U[m,n],guyz(m,n)) for (m,n) in cells if guyz(m,n) is not None and not (L[m,n]==U[m,n]==guyz(m,n))]
print("disagreements with Guy 1967 table:",diff)
new=[(m,n,L[m,n],U[m,n]) for (m,n) in cells if guyz(m,n) is None]
print("cells absent from Guy table:",new)
