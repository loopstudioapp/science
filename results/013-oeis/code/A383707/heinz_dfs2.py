# A383707 method 1: DFS over strict partitions built in increasing order of parts, product of prime(part) <= X.
# A part q can only be a sum of non-parts smaller than q; those are fixed once all parts < q are chosen,
# so we keep the bitset b of subset sums of all non-parts below the candidate q and test each new part once.
# Pruning: if b contains every integer of [q, C] with C >= 2q then (adding the later non-parts) b will contain every
# integer >= q, so no further part is possible.  Bitsets are capped at C = min(L, QMAX).
import sys
from sympy import primerange, primepi
X=int(sys.argv[1]); QMAX=200000
P=[0]+list(primerange(2, 2750160))[:QMAX]; assert len(P)==QMAX+1   # prime(200000) = 2750159
res=[1]
def dfs(prod, m, b):
    L = int(primepi(X//prod))
    if L <= m: return
    C = min(L, QMAX); mask=(1<<(C+1))-1; b &= mask; q=m+1
    while q <= C:
        if ((~b) & mask) >> q == 0:
            if C < L and 2*q > C: raise SystemExit('cap too small')
            break
        if not (b>>q)&1:
            res.append(prod*P[q]); dfs(prod*P[q], q, b)
        b = (b | (b<<q)) & mask; q+=1
    else:
        if C < L: raise SystemExit('cap reached without pruning')
dfs(1,0,1)
res.sort(); print(len(res)); print(','.join(map(str,res)))
