# A382214 method 1: a(n) = sum over partitions lam of n that are "set-partitionable" of #distinct rearrangements.
# Feasibility via class-splitting DP: process elements; columns (blocks) are grouped into classes of identical
# partial columns; each element splits classes; at the end every class must be a singleton.
import sys
from functools import lru_cache
from math import factorial
from collections import Counter
sys.setrecursionlimit(10000)

def feasible(m):
    m=tuple(sorted(m,reverse=True)); k=len(m)
    @lru_cache(maxsize=None)
    def go(i,classes):
        # classes: sorted tuple of class sizes (>=1)
        rem=k-i
        for c in classes:
            if c>(1<<rem): return False
        if i==k: return all(c==1 for c in classes)
        mi=m[i]
        cl=list(classes)
        # distribute: choose t new columns, and j_c from each class
        res=False
        def dist(idx,left,acc):
            nonlocal res
            if res: return
            if idx==len(cl):
                # remaining 'left' go to new columns as one new class
                new=list(acc)
                if left>0: new.append(left)
                if go(i+1,tuple(sorted(new))): res=True
                return
            c=cl[idx]
            for j in range(min(c,left),-1,-1):
                a=list(acc)
                if j>0: a.append(j)
                if c-j>0: a.append(c-j)
                dist(idx+1,left-j,a)
                if res: return
        dist(0,mi,[])
        return res
    return go(0,())

def partitions(n,maxp=None):
    if maxp is None: maxp=n
    if n==0: yield (); return
    for p in range(min(n,maxp),0,-1):
        for rest in partitions(n-p,p): yield (p,)+rest

def arr(lam):
    c=Counter(lam); r=factorial(len(lam))
    for v in c.values(): r//=factorial(v)
    return r

if __name__=="__main__":
    lo,hi=int(sys.argv[1]),int(sys.argv[2])
    for n in range(lo,hi+1):
        print(n, sum(arr(l) for l in partitions(n) if feasible(l)), flush=True)
