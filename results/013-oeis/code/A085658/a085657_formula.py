# Exact formula for A085657 (w=1) and A085656 (w=2): labeled graphs with lambda_min > -2, weight w^edges.
# Connected pieces = balanced root bases of irreducible root lattices (one 0/1 matrix per balanced switching class):
#  A_k (k>=1): line graphs of trees: (1/(k+1)) * sum over trees on k+1 vertices of w^(sum_v C(deg,2))
#  D_k (k>=4, /3 for k=4): odd-unicyclic line graphs  k![x^k] sum_{L odd>=3} Q^L/(2L)
#                          + leaf-double-edge GLGs     k![x^k] x Q /(2w)
#  E6/E7/E8: constants from exhaustive enumeration (connected PD graphs of det 3, 2, 1).
from fractions import Fraction as Fr
from math import comb, factorial
import sys
src=open('a086215_formula.py').read().split("def connected")[0]
exec(src)   # mul, phi, shiftx, series helpers
def pieces(w,N):
    W=lambda m: w**m
    R=[Fr(0)]*(N+2)
    for it in range(N+2): R=shiftx(phi(lambda c: W(comb(c+1,2)), R, N+1), N+1)
    Q=shiftx(phi(lambda c: W(comb(c+2,2)), R, N+1), N+1)
    V=shiftx(phi(lambda c: W(comb(c,2)), R, N+1), N+1)
    R2=mul(R,R,N+1); T=[V[i]-R2[i]/2 for i in range(N+2)]
    U=[Fr(0)]*(N+2); QL=Q[:]
    for L in range(2,N+2):
        QL=mul(QL,Q,N+1)
        if L>=3 and L%2==1:
            for i in range(N+2): U[i]+=QL[i]/(2*L)
    xQ=shiftx(Q,N+1)
    cA=[Fr(0)]*(N+1); cD=[Fr(0)]*(N+1)
    for k in range(1,N+1):
        cA[k]=Fr(1) if k==1 else T[k+1]*factorial(k+1)/(k+1)
        if k>=4:
            d=(U[k]+xQ[k]/(2*w))*factorial(k); cD[k]= d/3 if k==4 else d
    return cA,cD
def labeled(c,N):
    a=[Fr(1)]+[Fr(0)]*N
    for n in range(1,N+1): a[n]=sum(comb(n-1,k-1)*c[k]*a[n-k] for k in range(1,n+1))
    return a
if __name__=='__main__':
    N=int(sys.argv[1]); KMAX=int(sys.argv[2]) if len(sys.argv)>2 else 13
    from collections import defaultdict
    H=defaultdict(int)
    for l in open('connpd_hist.txt'):
        _,k,e,d,v=l.split(); H[(int(k),int(e),int(d))]+=int(v)
    out={}
    for w,name in [(Fr(1),'A085657'),(Fr(2),'A085656')]:
        cA,cD=pieces(w,N)
        E={k:sum(v*w**e for (kk,e,d),v in H.items() if kk==k and d==dd) for k,dd in [(6,3),(7,2),(8,1)]}
        ok=True
        for k in range(2,KMAX+1):
            eA=sum(v*w**e for (kk,e,d),v in H.items() if kk==k and (d==k+1 or (k==3)))
            eD=sum(v*w**e for (kk,e,d),v in H.items() if kk==k and d==4) if k>=4 else 0
            if eA!=cA[k] or eD!=cD[k]: ok=False; print('MISMATCH',name,k,eA,cA[k],eD,cD[k])
        print(name,'A/D parts == enumeration for k<=%d:'%KMAX,ok,' E:',E)
        c=[cA[k]+cD[k]+E.get(k,0) for k in range(N+1)]
        a=labeled(c,N); assert all(x.denominator==1 for x in a[1:])
        out[name]=[int(x) for x in a[1:]]
        print(name,out[name][:16])
    import json; json.dump(out,open('a085657_formula_out.json','w'))
