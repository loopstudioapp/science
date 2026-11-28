# A320449 method 1: multisets of nonempty finite sets of positive integers, total sum n,
# with no set a proper subset of another (repeated sets allowed). Blocks chosen in nondecreasing index order.
import sys, bisect
N=int(sys.argv[1])
def strict(n, m=None):
    if m is None: m=n
    if n==0: yield (); return
    for p in range(min(n,m),0,-1):
        for r in strict(n-p,p-1): yield (p,)+r
blocks=[]; 
for w in range(1,N+1):
    for s in strict(w): 
        mask=0
        for v in s: mask|=1<<v
        blocks.append((w,mask))
W=[b[0] for b in blocks]
def count(n):
    if n==0: return 1
    res=0
    chosen=[]
    def rec(start,rem):
        nonlocal res
        if rem==0: res+=1; return
        end=bisect.bisect_right(W,rem)
        for i in range(start,end):
            w,m=blocks[i]
            ok=True
            for c in chosen:
                if c!=m and (c&m==c or c&m==m): ok=False; break
            if ok:
                chosen.append(m); rec(i,rem-w); chosen.pop()
    rec(0,n)
    return res
for n in range(N+1): print(n,count(n),flush=True)
