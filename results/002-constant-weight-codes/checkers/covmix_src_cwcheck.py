#!/usr/bin/env python3
"""Checker 1 (Python/numpy): constant-weight code given as support sets (0-based indices, one word per line).
usage: cwcheck.py n d w file"""
import sys, numpy as np
n,d,w=map(int,sys.argv[1:4])
rows=[list(map(int,l.split())) for l in open(sys.argv[4]) if l.strip() and not l.startswith('#')]
M=len(rows); A=np.zeros((M,n),dtype=np.int32)
for i,r in enumerate(rows):
    assert len(r)==w and len(set(r))==w, f'row {i} weight'
    assert all(0<=x<n for x in r), f'row {i} range'
    A[i,r]=1
G=A@A.T  # intersections
D=2*w-2*G; np.fill_diagonal(D,10**6)
md=int(D.min())
print(f'n={n} d={d} w={w} M={M} distinct={len(set(map(tuple,map(sorted,rows))))==M} mindist={md} ->', 'PASS' if md>=d and len(set(map(tuple,map(sorted,rows))))==M else 'FAIL')
