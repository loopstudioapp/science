#!/usr/bin/env python3
"""Thread checker for d=4 constant-weight codes of any size (n<=63): distance>=4 iff every (w-1)-subset lies in
at most one codeword. usage: python3 vcw4.py FILE[.gz] n w   (same input formats as vcw.py)"""
import sys, gzip, numpy as np
fn,n,w=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
op=gzip.open if fn.endswith('.gz') else open
rows=[]
for line in op(fn,'rt'):
    s=line.strip()
    if not s or s.startswith('#'): continue
    t=s.replace(',',' ').split()
    if len(t)==1 and len(t[0])==n and set(t[0])<=set('01'): v=[i for i,c in enumerate(t[0]) if c=='1']
    else: v=[int(x) for x in t]
    rows.append(v)
A=np.array(rows,dtype=np.int64); M=len(A)
assert A.shape[1]==w and A.min()>=0 and A.max()<n
bits=(np.int64(1)<<A).astype(np.uint64)
words=np.bitwise_or.reduce(bits,axis=1)
assert np.all(np.bitwise_count(words)==w), 'repeated index in a word'
assert len(np.unique(words))==M, 'duplicate words'
sub=(words[:,None]^bits).ravel()   # all (w-1)-subsets
u=np.unique(sub)
ok=len(u)==len(sub)
print(f"vcw4: n={n} d=4 w={w} size={M} (w-1)-subsets {len(sub)} distinct {len(u)} -> {'OK' if ok else 'FAIL'}")
sys.exit(0 if ok else 1)
