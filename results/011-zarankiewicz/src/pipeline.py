#!/usr/bin/env python3
# Computes z(m,n;2,t) for a range of cells from scratch: lower bounds via local search (ls2t),
# upper bounds via counting + deletion lemma, closing gaps with SAT (CaDiCaL, DRAT logged).
import sys, json, os, subprocess, time, math
sys.path.insert(0,'/home/user/work/zarankiewicz/src')
from run import build, CAD
from prof import run_profiles
W='/home/user/work/zarankiewicz'
t=int(sys.argv[1]); M=int(sys.argv[2]); N=int(sys.argv[3]); SATLIM=int(sys.argv[4]) if len(sys.argv)>4 else 600
DB=f'{W}/db_2_{t}.json'
db=json.load(open(DB)) if os.path.exists(DB) else {}
def key(m,n): return f"{m},{n}"
def save(): json.dump(db,open(DB,'w'),indent=0)
def C(a,b): return math.comb(a,b) if a>=b else 0
def count_ub(m,n):
    # max sum c_j s.t. sum C(c_j,2) <= (t-1)C(m,2), c_j<=m ; and sum r_i s.t. sum C(r_i,t)<=C(n,t), r_i<=n
    def best(k,cap,budget,r):
        # k parts each <=cap, sum C(p,r)<=budget, maximize sum: greedy balanced
        p=[0]*k; used=0; tot=0
        while True:
            i=min(range(k),key=lambda a:p[a])
            if p[i]>=cap: break
            inc=C(p[i]+1,r)-C(p[i],r)
            if used+inc>budget: break
            p[i]+=1; used+=inc; tot+=1
        return tot
    return min(best(n,m,(t-1)*C(m,2),2), best(m,n,(t-1)*C(n,t)//(t-1) if False else C(n,t)*(1),t) if t>1 else m*n)
def Z(m,n):
    if m<=0 or n<=0: return (0,0)
    if m==1 or n<=t-1: return (m*n,m*n)
    return tuple(db[key(m,n)][:2])
def ls(m,n,E,secs=8,seed=1):
    try:
        p=subprocess.run(['nice','-n','10',f'{W}/ls2t',str(m),str(n),str(t),str(E),str(seed),'400000000'],capture_output=True,text=True,timeout=secs)
    except subprocess.TimeoutExpired: return None
    if p.stdout.startswith('FOUND'): return p.stdout.split('\n')[1:1+m]
    return None
def verify(rows,m,n):
    import itertools
    assert len(rows)==m and all(len(r)==n for r in rows)
    for a,b in itertools.combinations(range(m),2):
        if sum(1 for j in range(n) if rows[a][j]=='1' and rows[b][j]=='1')>t-1: return False
    return True
def sat(m,n,E,rmin,cmin):
    tag=f"z{m}_{n}_2_{t}_E{E}_r{rmin}_c{cmin}"; d=f'{W}/runs'; os.makedirs(d,exist_ok=True)
    cnf,x=build(m,n,t,E,rmin,cmin,E-(m-1)*rmin,E-(n-1)*cmin); f=f"{d}/{tag}.cnf"; cnf.to_file(f)
    t0=time.time()
    try:
        p=subprocess.run(['nice','-n','10',CAD,'-q','--no-binary',f,f"{d}/{tag}.drat"],capture_output=True,text=True,timeout=SATLIM)
    except subprocess.TimeoutExpired:
        return ('TIMEOUT',None,time.time()-t0)
    out=p.stdout; dt=time.time()-t0
    if 's SATISFIABLE' in out:
        from pysat.solvers import Solver as _S; _s=_S(name='cadical195',bootstrap_with=cnf.clauses); assert _s.solve(); lits=set(v for v in _s.get_model() if v>0); _s.delete()
        rows=[''.join('1' if x[i][j] in lits else '0' for j in range(n)) for i in range(m)]
        os.remove(f"{d}/{tag}.drat"); return ('SAT',rows,dt)
    if 's UNSATISFIABLE' in out: return ('UNSAT',tag,dt)
    return ('ERR',out[-200:],dt)
for m in range(2,M+1):
  for n in range(t,N+1):
    k=key(m,n)
    if m==1: continue
    if k in db and db[k][0]==db[k][1]: continue
    ub=count_ub(m,n)
    Lm,Um=Z(m-1,n); Ln,Un=Z(m,n-1)
    # deletion: E - floor(E/m) <= Um and E - floor(E/n) <= Un
    while ub>0 and not (ub-ub//m<=Um and ub-ub//n<=Un): ub-=1
    rec=db.get(k,[0,ub,None,[]]); rec[1]=min(rec[1],ub)
    L=max(rec[0], Lm + (Ln-Lm if False else 0))
    # lower bound: local search upward from max(Lm,Ln)+...
    L=max(L,Lm,Ln); wit=rec[2]
    sf=f'{W}/seeds/z{m}_{n}.txt'
    if os.path.exists(sf):
        rows=[l.strip() for l in open(sf) if l.strip()]
        if len(rows)==m and verify(rows,m,n) and sum(r.count('1') for r in rows)>L: L=sum(r.count('1') for r in rows); wit=rows
    E=L+1
    while E<=rec[1]:
        rows=None
        for s in range(1,4):
            rows=ls(m,n,E,secs=12,seed=s)
            if rows: break
        if rows and verify(rows,m,n): L=E; wit=rows; E+=1
        else: break
    rec[0]=L; rec[2]=wit
    # close gap with SAT
    while rec[0]<rec[1]:
        E=rec[1]
        rmin=max(0,E-Um); cmin=max(0,E-Un)
        st,res,dt,pd=run_profiles(m,n,t,E,rmin,cmin,SATLIM,out=lambda s:print('   ',s,flush=True))
        if st=='UNSAT': res=pd
        print(f"  SAT ({m},{n}) E={E} rmin={rmin} cmin={cmin}: {st} {dt:.1f}s",flush=True)
        if st=='UNSAT': rec[1]=E-1; rec[3].append([E,rmin,cmin,res,round(dt,1)])
        elif st=='SAT': rec[0]=E; rec[2]=res
        else: break
    db[k]=rec; save()
    print(f"z({m},{n};2,{t}) in [{rec[0]},{rec[1]}]",flush=True)
