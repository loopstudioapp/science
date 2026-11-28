#!/usr/bin/env python3
"""transv.py k nmax : tau_k(n) = min #primes among first n primes hitting all k-APs, n=1..nmax (RC2 MaxSAT, exact).
Prints n tau and the transversal numbers grt_{m+1}(2^m,k) = least n with tau(n) > m."""
import sys,time
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import gen
from pysat.examples.rc2 import RC2
from pysat.formula import WCNF
k,nmax=int(sys.argv[1]),int(sys.argv[2])
P=gen.primes(nmax); taus=[]; prev=0
out=open(f'/mnt/project-files/arith-ramsey/runs/transv_k{k}.txt','w')
for n in range(1,nmax+1):
    S=P[:n]; w=WCNF()
    for ap in gen.aps(S,k): w.append([i+1 for i in ap])
    for i in range(n): w.append([-(i+1)],weight=1)
    with RC2(w) as r:
        mdl=r.compute(); t=r.cost
    taus.append(t)
    sol=[S[i] for i in range(n) if mdl and mdl[i]>0]
    out.write(f"{n} {t} {' '.join(map(str,sol))}\n"); out.flush()
    if t>prev: print(f"grt({t-1} wildcards,{k}) = {n}",flush=True); prev=t
