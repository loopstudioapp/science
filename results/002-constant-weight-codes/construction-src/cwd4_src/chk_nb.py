#!/usr/bin/env python3
"""Checker 2 (numpy): for every codeword x and every swap (remove bit a, add bit b), the neighbor at distance 2
must not be in the code. Also checks weight, length, distinctness. usage: chk_nb.py file n w"""
import sys,numpy as np
fn,n,w=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
W=np.array([int(l.split()[0],16) for l in open(fn) if l.strip() and not l.startswith('#')],dtype=np.uint64)
pc=np.bitwise_count(W)
assert (pc==w).all(),'weight'
assert (W>>np.uint64(n)==0).all(),'length'
Ws=np.unique(W); assert len(Ws)==len(W),'duplicates'
bad=0
for a in range(n):
    A=np.uint64(1<<a)
    sel=Ws[(Ws&A)!=0]
    for b in range(n):
        if b==a: continue
        B=np.uint64(1<<b)
        s2=sel[(sel&B)==0]
        nb=(s2^A)|B
        idx=np.searchsorted(Ws,nb); idx[idx>=len(Ws)]=0
        bad+=int((Ws[idx]==nb).sum())
print(f"chk_nb: n={n} w={w} size={len(W)} distance-2 pairs={bad} -> {'OK' if bad==0 else 'FAIL'}")
sys.exit(0 if bad==0 else 1)
