#!/usr/bin/env python3
# Independent checker (numpy): verify.py file n d w  -> checks all words have weight w, entries in [0,n), distinct, pairwise distance >= d
import sys, numpy as np
fn,n,d,w=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4])
rows=[]
for line in open(fn):
    line=line.strip()
    if not line or line.startswith('#'): continue
    rows.append([int(x) for x in line.split()])
M=len(rows)
X=np.zeros((M,n),dtype=np.int32)
ok=True
for i,r in enumerate(rows):
    if len(r)!=w or len(set(r))!=w or min(r)<0 or max(r)>=n: ok=False; print("bad word",i,r)
    X[i,r]=1
assert (X.sum(1)==w).all()
mx=0
B=2000
for s in range(0,M,B):
    G=X[s:s+B]@X.T  # intersections
    for i in range(G.shape[0]): G[i,s+i]=-1
    mx=max(mx,int(G.max()))
mind=2*(w-mx)
print(f"file={fn} M={M} n={n} w={w} max_intersection={mx} min_distance={mind} required_d={d} distinct={len(set(map(tuple,map(sorted,rows))))==M}")
print("PASS" if ok and mind>=d and len(set(map(tuple,map(sorted,rows))))==M else "FAIL")
