#!/usr/bin/env python3
"""Generic generator: set S (first n primes, or 1..n), real colours with AP lengths ks,
plus m wildcards (= at most m removed elements). Output DIMACS.
usage: gen.py {primes|ints} n m k1 [k2 ...] > out.cnf
Colours: 2 colours -> one bool var per element (true=colour0); >2 colours -> one-hot.
"""
import sys, itertools
from pysat.card import CardEnc, EncType
def primes(n):
    ps=[];c=2
    while len(ps)<n:
        if all(c%p for p in ps if p*p<=c): ps.append(c)
        c+=1
    return ps
def aps(S,k):
    s=set(S); idx={v:i for i,v in enumerate(S)}; out=[]
    for i,a in enumerate(S):
        for b in S[i+1:]:
            d=b-a; last=a+(k-1)*d
            if last>S[-1]: break
            if all(a+j*d in s for j in range(k)): out.append([idx[a+j*d] for j in range(k)])
    return out
def build(kind,n,m,ks,symfix=True):
    S=primes(n) if kind=='primes' else list(range(1,n+1))
    r=len(ks); cl=[]; nv=0
    if r==2:
        X=[[i+1] for i in range(n)]; nv=n
        lit=lambda i,c: X[i][0] if c==0 else -X[i][0]
    else:
        X=[[i*r+c+1 for c in range(r)] for i in range(n)]; nv=n*r
        lit=lambda i,c: X[i][c]
    R=None
    if m>0:
        R=[nv+i+1 for i in range(n)]; nv+=n
    if r!=2:
        for i in range(n):
            base=[X[i][c] for c in range(r)]+([R[i]] if R else [])
            cl.append(base)
            for a,b in itertools.combinations(range(r),2): cl.append([-X[i][a],-X[i][b]])
    for c,k in enumerate(ks):
        if k<=1: continue
        for ap in aps(S,k):
            cl.append([-lit(i,c) for i in ap]+([R[i] for i in ap] if R else []))
    if symfix and r==2 and ks[0]==ks[1]:
        j=n//2
        cl.append([X[j][0]]+([R[j]] if R else []))
    if m>0:
        enc=CardEnc.atmost(lits=R,bound=m,top_id=nv,encoding=EncType.seqcounter)
        cl+=enc.clauses; nv=max(nv,enc.nv)
    return S,nv,cl
if __name__=='__main__':
    kind=sys.argv[1]; n=int(sys.argv[2]); m=int(sys.argv[3]); ks=list(map(int,sys.argv[4:]))
    S,nv,cl=build(kind,n,m,ks)
    out=[f"p cnf {nv} {len(cl)}"]+[' '.join(map(str,c))+' 0' for c in cl]
    sys.stdout.write('\n'.join(out)+'\n')
