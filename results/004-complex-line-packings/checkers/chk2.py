import numpy as np, glob, os, re
from mpmath import mp, mpc, mpf, sqrt, fabs
mp.dps=40
def load(f,d,n):
    a=[x for x in open(f).read().split()]; assert len(a)==2*d*n,(f,len(a))
    return a
def coh_np(a,d,n):
    a=np.array([float(x) for x in a]); V=(a[:d*n]+1j*a[d*n:]).reshape(n,d)
    nr=np.abs(np.linalg.norm(V,axis=1)-1).max()
    V=V/np.linalg.norm(V,axis=1,keepdims=True); G=np.abs(V.conj()@V.T); np.fill_diagonal(G,0)
    i,j=np.unravel_index(G.argmax(),G.shape); return G.max(),nr,G
def coh_mp(a,d,n,G):
    # exact-ish check on top pairs
    re_=[mpf(x) for x in a[:d*n]]; im=[mpf(x) for x in a[d*n:]]
    V=[[mpc(re_[k*d+i],im[k*d+i]) for i in range(d)] for k in range(n)]
    V=[[x/sqrt(sum(abs(y)**2 for y in v)) for x in v] for v in V]
    idx=np.argsort(-G,axis=None)[:200]; best=mpf(0)
    for t in idx:
        i,j=divmod(int(t),n)
        if i<j:
            s=abs(sum(V[i][k].conjugate()*V[j][k] for k in range(d)))
            best=max(best,s)
    return best
recs={}
for f in glob.glob("GameofSloanes/CurrentBestPackings/*.txt"):
    m=re.match(r"(\d+)x(\d+)_(\w+)\.txt",os.path.basename(f))
    if m: recs[(int(m[1]),int(m[2]))]=(f,m[3])
ok=0
for f in sorted(glob.glob("/mnt/project-files/new-problems-1128/sloanes/results/*_lpcl.txt")):
    d,n=map(int,re.match(r"(\d+)x(\d+)",os.path.basename(f)).groups())
    a=load(f,d,n); c,nr,G=coh_np(a,d,n); cm=coh_mp(a,d,n,G)
    rf,cr=recs[(d,n)]; ra=load(rf,d,n); rc,_,_=coh_np(ra,d,n)
    good = rc-float(cm) > 1e-8
    ok+=good
    print(f"{d}x{n} rec={rc:.10f}({cr}) new={float(cm):.10f} np={c:.10f} margin={rc-float(cm):.3e} normerr={nr:.1e} {'OK' if good else 'FAIL'}")
print("ok",ok)
