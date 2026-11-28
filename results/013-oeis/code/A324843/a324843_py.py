# Method 2 for A324843 (independent Python implementation): valid trees stored as canonical nested tuples
# (sorted tuple of child trees); a multiset of children (nonincreasing canonical order) is accepted iff for every
# child b, the multiset of b's children is contained in the root's children multiset.
import sys
from collections import Counter
N=int(sys.argv[1])
valid={1:[()]}   # size -> list of canonical trees (tuples)
size={():1}
order={}          # tree -> rank (global sorted order: by size then index)
rank=0
for t in valid[1]: order[t]=rank; rank+=1
def multisets(rem, maxkey):
    # yield lists of trees (nonincreasing by key) with total size rem, all keys <= maxkey
    if rem==0: yield []; return
    for s in range(min(rem, maxkey[0]), 0, -1):
        lst=valid.get(s,[])
        top = len(lst)-1 if s<maxkey[0] else min(maxkey[1],len(lst)-1)
        for i in range(top, -1, -1):
            t=lst[i]
            for rest in multisets(rem-s, (s,i)):
                yield [t]+rest
print(1,1)
for n in range(2,N+1):
    out=[]
    for ms in multisets(n-1,(n-1,10**9)):
        C=Counter(ms)
        if all(not (Counter(b)-C) for b in C):
            out.append(tuple(ms))
    valid[n]=out
    print(n,len(out),flush=True)
