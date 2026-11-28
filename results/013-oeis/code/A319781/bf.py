# A319781 method 2: direct enumeration of all multisets of nonempty multisets (blocks) with total sum n,
# counting those where no value occurs in every block.
import sys
def partitions(n, m=None):
    if m is None: m=n
    if n==0: yield (); return
    for p in range(min(n,m),0,-1):
        for r in partitions(n-p,p): yield (p,)+r
N=int(sys.argv[1])
blocks=[]  # (weight, frozenset of values)
for w in range(1,N+1):
    for l in partitions(w): blocks.append((w,frozenset(l)))
def count(n):
    if n==0: return 1
    res=0
    def rec(start,rem,inter):
        nonlocal res
        if rem==0:
            if not inter: res+=1
            return
        for i in range(start,len(blocks)):
            w,s=blocks[i]
            if w>rem: continue
            rec(i,rem-w,(inter & s) if inter is not None else s)
    rec(0,n,None)
    return res
print(",".join(str(count(n)) for n in range(N+1)),flush=True)
