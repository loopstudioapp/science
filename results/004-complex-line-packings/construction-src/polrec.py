import sys,time,numpy as np,pickle
from core import *
d,n=int(sys.argv[1]),int(sys.argv[2])
import glob
f=glob.glob(f'/home/user/GameofSloanes/CurrentBestPackings/{d}x{n}_*.txt')[0]
U=load_txt(f,d,n); c0=coh(U); t=time.time()
U2,c=slp(U,r=1e-3,iters=150,verbose='-v' in sys.argv)
print(d,n,f.split('/')[-1],f"{c0:.12f} -> {c:.12f} diff={c0-c:.3e} t={time.time()-t:.1f}",flush=True)
np.save(f'res/rec_{d}x{n}.npy',U2)
