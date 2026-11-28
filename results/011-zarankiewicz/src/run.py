#!/usr/bin/env python3
"""Decide whether an m x n 0/1 matrix with exactly E ones exists with no 2 x t all-ones
submatrix (2 rows, t columns), every row having >= rmin ones and every column >= cmin ones.
Doubly-lexical symmetry breaking. Writes DIMACS, runs CaDiCaL binary (with DRAT proof if asked)."""
import sys, itertools, subprocess, time, os
sys.path.insert(0,'/home/user/work/zarankiewicz/src')
from enc import lex_geq
from pysat.formula import CNF, IDPool
from pysat.card import CardEnc, EncType
CAD='/home/user/work/zarankiewicz/ext/cadical/build/cadical'
def build(m,n,t,E,rmin,cmin,rmax=None,cmax=None):
    pool=IDPool(); cnf=CNF()
    x=[[pool.id(('x',i,j)) for j in range(n)] for i in range(m)]
    for i,k in itertools.combinations(range(m),2):
        ys=[]
        for j in range(n):
            y=pool.id(('y',i,k,j)); ys.append(y); cnf.append([-x[i][j],-x[k][j],y])
        cnf.extend(CardEnc.atmost(lits=ys,bound=t-1,vpool=pool,encoding=EncType.seqcounter).clauses)
    allx=[v for r in x for v in r]
    cnf.extend(CardEnc.equals(lits=allx,bound=E,vpool=pool,encoding=EncType.kmtotalizer).clauses)
    if rmin>0:
        for i in range(m): cnf.extend(CardEnc.atleast(lits=x[i],bound=rmin,vpool=pool,encoding=EncType.seqcounter).clauses)
    if cmin>0:
        for j in range(n): cnf.extend(CardEnc.atleast(lits=[x[i][j] for i in range(m)],bound=cmin,vpool=pool,encoding=EncType.seqcounter).clauses)
    if rmax is not None and rmax<n:
        for i in range(m): cnf.extend(CardEnc.atmost(lits=x[i],bound=rmax,vpool=pool,encoding=EncType.seqcounter).clauses)
    if cmax is not None and cmax<m:
        for j in range(n): cnf.extend(CardEnc.atmost(lits=[x[i][j] for i in range(m)],bound=cmax,vpool=pool,encoding=EncType.seqcounter).clauses)
    for i in range(m-1): lex_geq(cnf,pool,x[i],x[i+1],('lr',i))
    for j in range(n-1): lex_geq(cnf,pool,[x[i][j] for i in range(m)],[x[i][j+1] for i in range(m)],('lc',j))
    return cnf,x
if __name__=='__main__':
    m,n,t,E,rmin,cmin=map(int,sys.argv[1:7]); proof=len(sys.argv)>7 and sys.argv[7]=='proof'
    tag=f"z{m}_{n}_2_{t}_E{E}_r{rmin}_c{cmin}"
    d='/home/user/work/zarankiewicz/runs'; os.makedirs(d,exist_ok=True)
    cnf,x=build(m,n,t,E,rmin,cmin); f=f"{d}/{tag}.cnf"; cnf.to_file(f)
    cmd=['nice','-n','10',CAD,'-q',f]
    if proof: cmd=['nice','-n','10',CAD,'-q','--no-binary',f,f"{d}/{tag}.drat"]
    t0=time.time(); p=subprocess.run(cmd,capture_output=True,text=True); dt=time.time()-t0
    out=p.stdout
    if 's SATISFIABLE' in out:
        lits=set(int(v) for l in out.splitlines() if l.startswith('v') for v in l[1:].split())
        rows=[''.join('1' if x[i][j] in lits else '0' for j in range(n)) for i in range(m)]
        print(f"{tag} SAT {dt:.1f}s"); print('\n'.join(rows))
        open(f"{d}/{tag}.sol",'w').write('\n'.join(rows)+'\n')
    elif 's UNSATISFIABLE' in out: print(f"{tag} UNSAT {dt:.1f}s vars={cnf.nv} clauses={len(cnf.clauses)}")
    else: print(tag,'UNKNOWN',dt,out[-300:],p.stderr[-300:])
