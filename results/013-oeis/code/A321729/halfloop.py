# Check of the conjecture in A321728/A321729: count half-loop-graphical partitions of n, i.e. degree sequences
# of simple graphs where each vertex may also carry one half-loop (degree +1) == symmetric 0/1 matrices
# with row sums lam (diagonal allowed). Exhaustive backtracking search per partition.
import sys
from functools import lru_cache
def partitions(n, m=None):
    if m is None: m=n
    if n==0: yield (); return
    for p in range(min(n,m),0,-1):
        for r in partitions(n-p,p): yield (p,)+r
def halfloop_graphical(lam):
    k=len(lam)
    @lru_cache(maxsize=None)
    def go(i, rem):  # rem: tuple of remaining degrees for vertices i..k-1
        if i==k: return True
        d=rem[0]; rest=list(rem[1:])
        # vertex i: choose half-loop h in {0,1} and a set of neighbours among later vertices with rest>0
        from itertools import combinations
        idx=[j for j in range(len(rest)) if rest[j]>0]
        for h in (0,1):
            need=d-h
            if need<0 or need>len(idx): continue
            seen=set()
            for comb in combinations(idx,need):
                new=rest[:]
                for j in comb: new[j]-=1
                # vertices are interchangeable only by equal remaining degree; canonicalize by sorting
                key=tuple(sorted(new,reverse=True))
                if key in seen: continue
                seen.add(key)
                if go(i+1,key): return True
        return False
    return go(0,tuple(sorted(lam,reverse=True)))
for n in range(int(sys.argv[1]),int(sys.argv[2])+1):
    print(n, sum(1 for l in partitions(n) if halfloop_graphical(l)) if n else 1, flush=True)
