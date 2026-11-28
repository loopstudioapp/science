import sys,time,numpy as np,glob,pickle,os
from core import *
d,n,T,seed=int(sys.argv[1]),int(sys.argv[2]),float(sys.argv[3]),int(sys.argv[4])
rng=np.random.default_rng(seed)
tab={(r[0],r[1]):r for r in pickle.load(open('table.pkl','rb'))}
recv=pickle.load(open('pooltab.pkl','rb'))[(d,n)][0]
cands=[]
for p in [f'subs_best/{d}x{n}.npy',f'pool_best/{d}x{n}.npy']+sorted(glob.glob(f'res/S_{d}x{n}_*.npy')):
    if os.path.exists(p): cands.append(np.load(p))
fs=glob.glob(f'/home/user/GameofSloanes/CurrentBestPackings/{d}x{n}_*.txt')
cands.append(load_txt(fs[0],d,n))
cur=min(cands,key=coh); cbest=coh(cur); c_start=cbest
_U,_c=slp(cur,r=1e-3,iters=1000,tmax=40)
if _c<cbest: cur,cbest=_U,_c; print(f'  initial polish {cbest:.10f}',flush=True)
t0=time.time(); it=0
while time.time()-t0<T:
    it+=1
    noise=rng.choice([0.005,0.01,0.02,0.05,0.1])
    U,c=adam_batch(d,n,16,rng,U0=cur,noise=noise,betas=(400,1600,6400),iters=300,lr=0.003)
    k=np.argmin(c)
    if c[k]<cbest+1e-3:
        U2,c2=slp(U[k],r=1e-3,iters=300,tmax=20)
        if c2<cbest-1e-12:
            cur,cbest=U2,c2; print(f"  it{it} noise={noise} improved {cbest:.10f}",flush=True)
print(f"{d} {n} hop start={c_start:.10f} best={cbest:.10f} rec={recv:.10f} diff={recv-cbest:.3e} its={it} t={time.time()-t0:.0f}",flush=True)
np.save(f'res/H_{d}x{n}_{seed}.npy',cur)
