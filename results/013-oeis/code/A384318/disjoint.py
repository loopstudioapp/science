# A383710 / A384317 (and A383708) by direct search (method 2):
# for each partition y of n count (up to 2) the tuples (z_1..z_k), z_i a strict partition of y_i, pairwise disjoint.
import sys
from functools import lru_cache
sys.setrecursionlimit(10000)
@lru_cache(maxsize=None)
def strict_list(m):
    out=[]
    def rec(rem,maxp,bits):
        if rem==0: out.append(bits); return
        for p in range(min(rem,maxp),0,-1):
            if p*(p+1)//2 < rem: break
            rec(rem-p,p-1,bits|(1<<p))
    rec(m,m,0); return tuple(out)
def ways(y, cap=2):
    # y sorted decreasingly; count disjoint choices, stop at cap
    k=len(y); cnt=0
    def rec(i,used):
        nonlocal cnt
        if i==k: cnt+=1; return cnt>=cap
        for b in strict_list(y[i]):
            if b & used: continue
            if rec(i+1, used|b): return True
        return False
    rec(0,0); return cnt
def partitions(n, maxp=None):
    if maxp is None: maxp=n
    if n==0: yield (); return
    for p in range(min(n,maxp),0,-1):
        for r in partitions(n-p,p): yield (p,)+r
N=int(sys.argv[1]); A710=[]; A317=[]; A708=[]
for n in range(N+1):
    a=b=c=0
    for y in partitions(n):
        w=ways(y)
        if w==0: a+=1
        elif w>=2: b+=1
        if w>=1: c+=1
    A710.append(a); A317.append(b); A708.append(c)
    print(n,a,b,c,flush=True)
print('A383710 =',A710); print('A384317 =',A317); print('A383708 =',A708)
