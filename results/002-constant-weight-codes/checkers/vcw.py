#!/usr/bin/env python3
"""Independent checker (thread session) for binary constant-weight codes.
usage: python3 vcw.py FILE n d w
FILE: lines starting with '#' ignored; each other line is either a 0/1 string of length n
or whitespace/comma-separated 0-based support indices (if a line has values >1 or length!=n it is read as indices;
add --onebased if indices are 1-based)."""
import sys, numpy as np, itertools
args=[a for a in sys.argv[1:] if not a.startswith('--')]
one='--onebased' in sys.argv
fn,n,d,w=args[0],int(args[1]),int(args[2]),int(args[3])
words=[]
for line in open(fn):
    s=line.strip()
    if not s or s.startswith('#'): continue
    t=s.replace(',',' ').replace('{',' ').replace('}',' ').split()
    if len(t)==1 and set(t[0])<=set('01') and len(t[0])==n:
        v=[i for i,c in enumerate(t[0]) if c=='1']
    else:
        v=[int(x)-(1 if one else 0) for x in t]
    assert len(set(v))==len(v), ('repeat index',s)
    assert all(0<=i<n for i in v), ('index out of range',s)
    assert len(v)==w, ('wrong weight',len(v),s)
    words.append(sum(1<<i for i in v))
M=len(words)
assert len(set(words))==M, 'duplicate words'
a=np.array(words,dtype=np.uint64)
minI=-1
for i in range(M-1):
    inter=np.bitwise_count(a[i]&a[i+1:])
    m=int(inter.max())
    if m>minI: minI=m
mind=2*(w-minI) if M>1 else None
ok = M<2 or mind>=d
print(f"vcw: n={n} d={d} w={w} size={M} min_distance={mind} -> {'OK' if ok else 'FAIL'}")
sys.exit(0 if ok else 1)
