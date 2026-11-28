#!/usr/bin/env python3
# Independent checker: matrix file (rows of 0/1), claims: no s x t all-ones submatrix (s rows, t cols).
import sys, itertools
def check(rows,s,t):
    m=len(rows); n=len(rows[0]); assert all(len(r)==n and set(r)<=set('01') for r in rows)
    cols=[frozenset(j for j in range(n) if r[j]=='1') for r in rows]
    worst=0
    for S in itertools.combinations(range(m),s):
        common=frozenset.intersection(*[cols[i] for i in S]); worst=max(worst,len(common))
        if len(common)>=t: return False,m,n,sum(r.count('1') for r in rows),worst
    return True,m,n,sum(r.count('1') for r in rows),worst
if __name__=='__main__':
    s,t=int(sys.argv[1]),int(sys.argv[2])
    for f in sys.argv[3:]:
        rows=[l.strip() for l in open(f) if l.strip()]
        ok,m,n,ones,worst=check(rows,s,t)
        print(f"{f}: {m}x{n} ones={ones} max common cols over {s}-row sets={worst} -> {'OK (no %dx%d all-ones)'%(s,t) if ok else 'VIOLATION'}")
