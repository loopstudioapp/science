import sys,time,numpy as np,glob,pickle,os
from core import *
d,n=int(sys.argv[1]),int(sys.argv[2])
rng=np.random.default_rng(0)
tab={(r[0],r[1]):r for r in pickle.load(open('table.pkl','rb'))}
def best_of(d,n):
    # current best known (our improved if available)
    cands=[]
    for p in [f'subs_best/{d}x{n}.npy']:
        if os.path.exists(p): cands.append(np.load(p))
    fs=glob.glob(f'/home/user/GameofSloanes/CurrentBestPackings/{d}x{n}_*.txt')
    if fs: cands.append(load_txt(fs[0],d,n))
    if not cands: return None
    return min(cands,key=coh)
recv=tab[(d,n)][5]
t0=time.time(); out=[]
Up=best_of(d,n+1)
if Up is not None:
    cs=[]
    for k in range(n+1):
        V=np.delete(Up,k,axis=1); cs.append((coh(V),k))
    cs.sort()
    for c,k in cs[:3]:
        V=np.delete(Up,k,axis=1); V2,c2=slp(V,r=1e-2,iters=300); out.append((c2,'drop',V2))
Um=best_of(d,n-1)
if Um is not None and n-1>d:
    for t in range(3):
        # add vector: sample many random, choose least max overlap
        X=rng.normal(size=(d,4000))+1j*rng.normal(size=(d,4000)); X/=np.linalg.norm(X,axis=0)
        ov=np.abs(Um.conj().T@X).max(0); x=X[:,np.argsort(ov)[t]]
        V=np.concatenate([Um,x[:,None]],axis=1)
        V2,c2=slp(V,r=1e-2,iters=300); out.append((c2,'add',V2))
out.sort(key=lambda z:z[0])
if out:
    c,how,V=out[0]
    print(f"{d} {n} neighbor best={c:.10f} via {how} rec={recv:.10f} diff={recv-c:.3e} t={time.time()-t0:.0f}",flush=True)
    np.save(f'res/N_{d}x{n}.npy',V)
