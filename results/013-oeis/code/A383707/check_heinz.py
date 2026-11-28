# Checks for A383707 terms <= X from heinz_dfs2.py:
#  (a) every listed term passes the independent 'every strict partition of a part contains a part' test (ok_enum);
#  (b) completeness: for every n such that ALL strict partitions of n have Heinz number <= X, the number of listed terms
#      whose prime indices sum to n equals A179009(n) (independent data, n <= 90).
import sys
from sympy import primerange, primepi, factorint
X=int(sys.argv[1]); terms=[int(t) for t in open(sys.argv[2]).read().split('\n')[1].split(',')]
P=[0]+list(primerange(2,1000))
idx={p:i for i,p in enumerate(P) if i}
def ok_enum(y):
    s=set(y)
    def has(rem,maxp):
        if rem==0: return True
        for q in range(min(rem,maxp),0,-1):
            if q*(q+1)//2 < rem: break
            if q in s: continue
            if has(rem-q,q-1): return True
        return False
    return not any(has(p,p-1) for p in y)
sums={}
bad=0
for t in terms:
    f=factorint(t); assert all(e==1 for e in f.values())
    y=sorted(int(primepi(p)) for p in f)
    if not ok_enum(y): bad+=1
    sums[sum(y)]=sums.get(sum(y),0)+1
print('terms',len(terms),'failing independent test:',bad)
# max Heinz number of a strict partition of n (DP over parts)
N=90; best=[[0]*(N+1) for _ in range(N+2)]  # best[k][n]: max product using parts <= k
import math
mx=[1]+[0]*N
for k in range(1,N+1):
    for n in range(N,k-1,-1):
        if mx[n-k] and mx[n-k]*P[k] > mx[n]: mx[n]=mx[n-k]*P[k]
B=[int(x) for x in open(sys.argv[3]).read().strip().split(',')]
full=[n for n in range(1,N+1) if mx[n] and mx[n]<=X]
okc=all(sums.get(n,0)==B[n] for n in full)
print('n with all strict partitions <= X:', full[:3],'...',full[-1], ' counts == A179009(n):', okc)
