#!/usr/bin/env python3
# cwloc independent checker: pure-python bitmask; usage mycheck.py FILE n d w
import sys
fn,n,d,w=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4])
W=[]
for l in open(fn):
    l=l.strip()
    if not l or l[0]=='#': continue
    s=[int(x) for x in l.split()]
    assert len(s)==w and len(set(s))==w and all(0<=x<n for x in s), l
    W.append(sum(1<<x for x in s))
assert len(set(W))==len(W),'dup'
md=min(bin(a^b).count('1') for i,a in enumerate(W) for b in W[i+1:])
print(f"mycheck: n={n} d={d} w={w} size={len(W)} mindist={md} {'OK' if md>=d else 'FAIL'}")
