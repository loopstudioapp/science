# Exact formula for A086215 (and A114601 as w=1) via root-lattice bases (Witt: A_k, D_k, E6, E7, E8),
# weighted by w^(#nonzero off-diagonal pairs), w = 2/3, times 3^C(n,2).
# A_k part: k root bases <-> spanning trees of K_{k+1}; #nonzero Gram pairs = sum_v C(deg v, 2).
# D_k part: connected unicyclic typed multigraphs with unbalanced cycle; #nonzero pairs = sum_v C(deg,2) (-2 if double edge).
# E part: constants from exhaustive enumeration (conn_hist.txt: det 3 at k=6, det 2 at k=7, det 1 at k=8).
from fractions import Fraction as Fr
from math import comb, factorial
import sys
def mul(a,b,N):
    c=[Fr(0)]*(N+1)
    for i,x in enumerate(a):
        if x:
            for j in range(N+1-i):
                if b[j]: c[i+j]+=x*b[j]
    return c
def phi(coef, S, N):   # sum_c coef(c) S^c / c!
    out=[Fr(0)]*(N+1); P=[Fr(1)]+[Fr(0)]*N
    for c in range(N+1):
        a=coef(c)
        if a:
            for i in range(N+1): out[i]+=a*P[i]/factorial(c)
        P=mul(P,S,N)
        if not any(P): break
    return out
def shiftx(S,N): return [Fr(0)]+S[:N]
def series(w, N):
    W=lambda m: w**m
    R=[Fr(0)]*(N+1)
    for it in range(N+1):
        R=shiftx(phi(lambda c: W(comb(c+1,2)), R, N), N)
    Q=shiftx(phi(lambda c: W(comb(c+2,2)), R, N), N)
    V=shiftx(phi(lambda c: W(comb(c,2)), R, N), N)
    R2=mul(R,R,N); T=[V[i]-R2[i]/2 for i in range(N+1)]     # unrooted trees (dissymmetry)
    U=[Fr(0)]*(N+1); QL=mul(Q,Q,N)
    for L in range(3,N+1):
        QL=mul(QL,Q,N)
        for i in range(N+1): U[i]+=QL[i]/(2*L)
    Q2=mul(Q,Q,N)
    return T,U,Q2
def connected(w, N, E):
    T,U,Q2=series(w,N+1)
    c=[Fr(0)]*(N+1); cA=[Fr(0)]*(N+1); cD=[Fr(0)]*(N+1)
    for k in range(1,N+1):
        cA[k]= Fr(1) if k==1 else Fr(2**(k-1),k+1)*T[k+1]*factorial(k+1)
        if k>=4:
            d=(2**(k-1)*U[k] + Fr(2**(k-2))*Q2[k]/2/w**2)*factorial(k)
            cD[k]= d/3 if k==4 else d
        c[k]=cA[k]+cD[k]+E.get(k,0)
    return c,cA,cD
def labeled(c,N):
    a=[Fr(1)]+[Fr(0)]*N
    for n in range(1,N+1): a[n]=sum(comb(n-1,k-1)*c[k]*a[n-k] for k in range(1,n+1))
    return a
if __name__=='__main__':
    N=int(sys.argv[1]) if len(sys.argv)>1 else 20
    # E constants from enumeration, weighted
    from collections import defaultdict
    H=defaultdict(int)
    for l in open('conn_hist.txt'):
        _,k,e,d,v=l.split(); H[(int(k),int(e),int(d))]+=int(v)
    edet={6:3,7:2,8:1}
    for w,name in [(Fr(1),'A114601'),(Fr(2,3),'A086215')]:
        E={k:sum(v*w**e for (kk,e,d),v in H.items() if kk==k and d==edet[k]) for k in edet}
        c,cA,cD=connected(w,N,E)
        ok=True
        for k in range(2,12):
            enumA=sum(v*w**e for (kk,e,d),v in H.items() if kk==k and d==k+1)
            enumD=sum(v*w**e for (kk,e,d),v in H.items() if kk==k and d==4 and k>=4) if k!=3 else 0
            if k==3: enumA=sum(v*w**e for (kk,e,d),v in H.items() if kk==3)
            if enumA!=cA[k] or (k>=4 and enumD!=cD[k]): ok=False; print('MISMATCH',name,k,enumA,cA[k],enumD,cD[k])
        print(name,'A/D parts match enumeration for k=2..11:',ok, ' E consts:',{k:E[k] for k in E})
        a=labeled(c,N)
        if name=='A086215': a=[a[n]*3**comb(n,2) for n in range(N+1)]
        assert all(x.denominator==1 for x in a)
        print(name, [int(x) for x in a[1:]])
