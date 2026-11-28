# Method 2 for A381865 (independent): work directly with surjective schedules. W_d[k] = #schedules of the depth-d bracket
# using exactly k rounds. Root of depth d: merge the three sub-schedules (k1,k2,k3 rounds) into exactly m rounds
# (each sub-schedule's rounds map injectively & increasingly into [m], images covering [m]), then the root plays alone in round m+1.
#   D(k1,k2,k3;m) = sum_j (-1)^j C(m,j) C(m-j,k1) C(m-j,k2) C(m-j,k3)
import sys
from math import comb
from functools import lru_cache
@lru_cache(None)
def D(k1,k2,k3,m): return sum((-1)**j*comb(m,j)*comb(m-j,k1)*comb(m-j,k2)*comb(m-j,k3) for j in range(m+1))
def a(n):
    if n==0: return 1
    W={1:1}  # depth 1: a single match, 1 round
    for d in range(2,n+1):
        # first convolve two, then the third, to keep it cheap: merging is associative via "number of rounds" bookkeeping
        # pair merge: P[m] = sum W[k1]W[k2] D2(k1,k2;m); then triple: T[m] = sum P[m'] W[k3] D2(m',k3;m)
        def D2(k1,k2,m): return sum((-1)**j*comb(m,j)*comb(m-j,k1)*comb(m-j,k2) for j in range(m+1))
        P={}
        for k1,w1 in W.items():
            for k2,w2 in W.items():
                for m in range(max(k1,k2),k1+k2+1):
                    P[m]=P.get(m,0)+w1*w2*D2(k1,k2,m)
        T={}
        for m1,p in P.items():
            for k3,w3 in W.items():
                for m in range(max(m1,k3),m1+k3+1):
                    T[m]=T.get(m,0)+p*w3*D2(m1,k3,m)
        W={m+1:v for m,v in T.items()}
    return sum(W.values())
def a_direct3(n):  # same but with the 3-way D (only for small n as a cross-check of the associativity shortcut)
    if n==0: return 1
    W={1:1}
    for d in range(2,n+1):
        T={}
        for k1,w1 in W.items():
            for k2,w2 in W.items():
                for k3,w3 in W.items():
                    for m in range(max(k1,k2,k3),k1+k2+k3+1):
                        T[m]=T.get(m,0)+w1*w2*w3*D(k1,k2,k3,m)
        W={m+1:v for m,v in T.items()}
    return sum(W.values())
N=int(sys.argv[1])
for n in range(N+1):
    v=a(n); print(n,len(str(v)), v if len(str(v))<200 else str(v)[:60]+'...', flush=True)
print('3-way D check n<=4:', [a_direct3(n) for n in range(5)])
