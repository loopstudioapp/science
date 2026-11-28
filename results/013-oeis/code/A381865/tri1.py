# Method 1 for A381865: tie-permitting schedules of the complete ternary bracket of depth n (3^n players, (3^n-1)/2 matches).
# F_d(k) = #maps matches->{1..k} with every match strictly after its 3 feeder matches; F_1(k)=k, F_d(k)=sum_{j<=k} F_{d-1}(j-1)^3.
# a(n) = #surjective such maps onto some [k] = sum_k sum_i (-1)^i C(k,i) F_n(k-i).
import sys
from math import comb
def a(n):
    if n==0: return 1
    M=(3**n-1)//2
    F=[k for k in range(M+1)]            # depth 1
    for d in range(2,n+1):
        G=[0]*(M+1); s=0
        for k in range(1,M+1):
            s+=F[k-1]**3; G[k]=s
        F=G
    tot=0
    for k in range(1,M+1):
        tot+=sum((-1)**i*comb(k,i)*F[k-i] for i in range(k+1))
    return tot
for n in range(int(sys.argv[1])+1):
    v=a(n); print(n, len(str(v)), v if len(str(v))<200 else str(v)[:60]+'...', flush=True)
