import sys, json, time
sys.path.insert(0,'.')
from symdp import count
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
def C90(n): return A('r90',n,n)-A('r90',n-2,n-2)
def Cd(n): return A('d',n,n)-2*A('d',n-1,n-1)+A('d',n-2,n-2)
def free(w,h):
    if w!=h:
        s=C(w,h)+C180(w,h)+Cv(w,h)+Ch(w,h); assert s%4==0; return s//4
    n=w; s=C(n,n)+C180(n,n)+2*C90(n)+Cv(n,n)+Ch(n,n)+2*Cd(n); assert s%8==0; return s//8
if __name__=='__main__':
    N=int(sys.argv[1])
    for n in range(1,N+1):
        t=time.time()
        row=[free(n,k) for k in range(1,n+1)]
        print(n,row,'%.1fs'%(time.time()-t),flush=True)
