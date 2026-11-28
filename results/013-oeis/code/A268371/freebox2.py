# Method 2 driver: Burnside over D4 with all symmetric counts taken from liftdp (orbit-lift DP),
# using r270 in place of r90, the anti-diagonal in place of the diagonal, and the v/h mirror DPs
# directly (instead of the half-width formula used in method 1).
import sys, time
sys.path.insert(0,'.')
from liftdp import count
from functools import lru_cache
@lru_cache(None)
def A(kind,a,b):
    if a<=0 or b<=0: return 0
    return count(kind,a,b)
c3={0:1,1:-2,2:1}; c2={0:1,2:-1}
def C(a,b): return sum(c3[i]*c3[j]*A('id',a-i,b-j) for i in c3 for j in c3)
def Cv(a,b): return sum(c2[i]*c3[j]*A('v',a-i,b-j) for i in c2 for j in c3)
def Ch(a,b): return sum(c3[i]*c2[j]*A('h',a-i,b-j) for i in c3 for j in c2)
def C180(a,b): return sum(c2[i]*c2[j]*A('r180',a-i,b-j) for i in c2 for j in c2)
def C270(n): return A('r270',n,n)-A('r270',n-2,n-2)
def Cad(n): return A('ad',n,n)-2*A('ad',n-1,n-1)+A('ad',n-2,n-2)
def free(w,h):
    if w!=h:
        s=C(w,h)+C180(w,h)+Cv(w,h)+Ch(w,h); assert s%4==0; return s//4
    n=w; s=C(n,n)+C180(n,n)+2*C270(n)+Cv(n,n)+Ch(n,n)+2*Cad(n); assert s%8==0; return s//8
if __name__=='__main__':
    lo=int(sys.argv[1]); N=int(sys.argv[2])
    for n in range(lo,N+1):
        t=time.time()
        row=[free(n,k) for k in range(1,n+1)]
        fx=sum(C(i,j) for i in range(1,n+1) for j in range(1,n+1))
        print(n,row,'fixed_le_n=%d'%fx,'%.1fs'%(time.time()-t),flush=True)
