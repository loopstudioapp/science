import sys,time,numpy as np,pickle
from core import *
d,n=int(sys.argv[1]),int(sys.argv[2])
pt=pickle.load(open('pooltab.pkl','rb'))
U=np.load(f'pool_best/{d}x{n}.npy'); c0=coh(U); t=time.time()
U2,c=slp(U,r=1e-3,iters=3000,tol=1e-14,tmax=float(sys.argv[3]) if len(sys.argv)>3 else 90)
print(d,n,pt[(d,n)][1],f"{c0:.12f} -> {c:.12f} diff={c0-c:.3e} t={time.time()-t:.1f}",flush=True)
np.save(f'res/P_{d}x{n}.npy',U2)
