# A320449 method 2: for each integer partition of n (multiset of values), count the ways to split it into a
# multiset of sets (blocks listed in nonincreasing bitmask order) such that no block is a proper subset of another.
import sys
def partitions(n, m=None):
    if m is None: m=n
    if n==0: yield (); return
    for p in range(min(n,m),0,-1):
        for r in partitions(n-p,p): yield (p,)+r
def splits(lam):
    cnt={}
    for v in lam: cnt[v]=cnt.get(v,0)+1
    vals=sorted(cnt); k=len(vals)
    c=[cnt[v] for v in vals]  # bit i <-> value vals[i]
    res=0; chosen=[]
    def rec(prev):
        nonlocal res
        sup=0
        for i in range(k):
            if c[i]: sup|=1<<i
        if sup==0: res+=1; return
        if sup.bit_length()>prev.bit_length(): return
        S=sup
        while S:
            if S<=prev:
                ok=all(not (x!=S and (x&S==x or x&S==S)) for x in chosen)
                if ok:
                    for i in range(k):
                        if S>>i&1: c[i]-=1
                    chosen.append(S); rec(S); chosen.pop()
                    for i in range(k):
                        if S>>i&1: c[i]+=1
            S=(S-1)&sup
    rec((1<<k)-1)
    return res
for n in range(int(sys.argv[1]),int(sys.argv[2])+1):
    print(n, sum(splits(l) for l in partitions(n)) if n else 1, flush=True)
