#!/usr/bin/env python3
"""Profile-split UNSAT/SAT for z(m,n;2,t) >= E.
Case = (sorted row-degree vector R, sorted column-degree vector Cv). Every matrix with exactly E ones and
no 2 x t all-ones submatrix can be permuted to have row degrees non-increasing, column degrees non-increasing,
rows lexicographically non-increasing within equal-degree row blocks and columns lexicographically
non-increasing within equal-degree column blocks (alternating within-block sorts strictly increase the
row-major binary string, so they reach a fixed point). Profiles are pruned by necessary counting conditions:
 sum C(c_j,2) <= (t-1) C(m,2);  sum C(r_i,t) <= C(n,t);  every row >= rmin, every column >= cmin."""
import sys, itertools, math, subprocess, time, os, json
sys.path.insert(0,'/home/user/work/zarankiewicz/src')
from enc import lex_geq
from pysat.formula import CNF, IDPool
from pysat.card import CardEnc, EncType
W='/home/user/work/zarankiewicz'; CAD=f'{W}/ext/cadical/build/cadical'
def parts(k,total,lo,hi):
    # non-increasing sequences of length k, entries in [lo,hi], summing to total
    def rec(k,total,hi):
        if k==0:
            if total==0: yield ()
            return
        for v in range(min(hi,total-lo*(k-1)),lo-1,-1):
            if v*k<total: break
            for rest in rec(k-1,total-v,v): yield (v,)+rest
    yield from rec(k,total,hi)
def profiles(m,n,t,E,rmin,cmin):
    C=math.comb
    cols=[c for c in parts(n,E,max(cmin,0),m) if sum(C(x,2) for x in c)<=(t-1)*C(m,2)]
    rows=[r for r in parts(m,E,max(rmin,0),n) if sum(C(x,t) for x in r)<=C(n,t)]
    return rows,cols
def build(m,n,t,R,Cv):
    pool=IDPool(); cnf=CNF()
    x=[[pool.id(('x',i,j)) for j in range(n)] for i in range(m)]
    for i,k in itertools.combinations(range(m),2):
        ys=[]
        for j in range(n):
            y=pool.id(('y',i,k,j)); ys.append(y); cnf.append([-x[i][j],-x[k][j],y])
        cnf.extend(CardEnc.atmost(lits=ys,bound=t-1,vpool=pool,encoding=EncType.seqcounter).clauses)
    for i in range(m): cnf.extend(CardEnc.equals(lits=x[i],bound=R[i],vpool=pool,encoding=EncType.seqcounter).clauses)
    for j in range(n): cnf.extend(CardEnc.equals(lits=[x[i][j] for i in range(m)],bound=Cv[j],vpool=pool,encoding=EncType.seqcounter).clauses)
    for i in range(m-1):
        if R[i]==R[i+1]: lex_geq(cnf,pool,x[i],x[i+1],('lr',i))
    for j in range(n-1):
        if Cv[j]==Cv[j+1]: lex_geq(cnf,pool,[x[i][j] for i in range(m)],[x[i][j+1] for i in range(m)],('lc',j))
    return cnf,x
def run_profiles(m,n,t,E,rmin,cmin,lim=3600,out=print):
    rows,cols=profiles(m,n,t,E,rmin,cmin)
    out(f"z({m},{n};2,{t}) E={E} rmin={rmin} cmin={cmin}: {len(rows)} row profiles x {len(cols)} col profiles = {len(rows)*len(cols)} cases")
    d=f'{W}/prof/z{m}_{n}_2_{t}_E{E}_r{rmin}_c{cmin}'; os.makedirs(d,exist_ok=True)
    log=open(f'{d}/log.txt','a'); nun=0; t00=time.time()
    for a,R in enumerate(rows):
        for b,Cv in enumerate(cols):
            tag=f'{d}/r{a}_c{b}'
            if os.path.exists(tag+'.res'):
                st=open(tag+'.res').read().split()[0]
                if st=='UNSAT': nun+=1; continue
            cnf,x=build(m,n,t,R,Cv); cnf.to_file(tag+'.cnf')
            open(tag+'.prof','w').write(json.dumps({'R':R,'C':Cv}))
            t0=time.time()
            try:
                p=subprocess.run(['nice','-n','10',CAD,'-q','--no-binary',tag+'.cnf',tag+'.drat'],capture_output=True,text=True,timeout=lim)
                o=p.stdout
            except subprocess.TimeoutExpired: o='TIMEOUT'
            dt=time.time()-t0
            if 's UNSATISFIABLE' in o: st='UNSAT'; nun+=1
            elif 's SATISFIABLE' in o:
                st='SAT'; from pysat.solvers import Solver as _S; _s=_S(name='cadical195',bootstrap_with=cnf.clauses); assert _s.solve(); lits=set(v for v in _s.get_model() if v>0); _s.delete()
                rws=[''.join('1' if x[i][j] in lits else '0' for j in range(n)) for i in range(m)]
                open(tag+'.sol','w').write('\n'.join(rws)+'\n'); os.remove(tag+'.drat')
            else: st='TIMEOUT'
            open(tag+'.res','w').write(f"{st} {dt:.1f}\n")
            log.write(f"case r{a} {R} c{b} {Cv}: {st} {dt:.1f}s\n"); log.flush()
            if st=='SAT': return ('SAT',rws,time.time()-t00,d)
            if st=='TIMEOUT': return ('TIMEOUT',None,time.time()-t00,d)
    return ('UNSAT',nun,time.time()-t00,d)
if __name__=='__main__':
    m,n,t,E,rmin,cmin=map(int,sys.argv[1:7]); lim=int(sys.argv[7]) if len(sys.argv)>7 else 3600
    st,res,dt,d=run_profiles(m,n,t,E,rmin,cmin,lim)
    print(st,dt,d)
    if st=='SAT': print('\n'.join(res))
