import sys,time,numpy as np,glob,pickle,os
from core import *
d,n,T,seed=int(sys.argv[1]),int(sys.argv[2]),float(sys.argv[3]),int(sys.argv[4])
B=int(sys.argv[5]) if len(sys.argv)>5 else 32
iters=int(sys.argv[6]) if len(sys.argv)>6 else 400
rng=np.random.default_rng(seed)
rec=[r for r in pickle.load(open('table.pkl','rb')) if r[0]==d and r[1]==n]
recv=rec[0][5] if rec else np.nan
t0=time.time(); pool=[]; nruns=0
while time.time()-t0<T:
    U,c=adam_batch(d,n,B,rng,iters=iters)
    nruns+=B
    for k in np.argsort(c)[:4]: pool.append((c[k],U[k]))
    pool.sort(key=lambda x:x[0]); pool=pool[:2]
tA=time.time()-t0
best=(1,None)
for c,U in pool:
    U2,c2=slp(U,r=1e-3,iters=400)
    if c2<best[0]: best=(c2,U2)
print(f"{d} {n} seed={seed} runs={nruns} adam_best={pool[0][0]:.9f} slp_best={best[0]:.10f} rec={recv:.10f} diff={recv-best[0]:.3e} tA={tA:.0f} tot={time.time()-t0:.0f}",flush=True)
np.save(f'res/S_{d}x{n}_{seed}.npy',best[1])
