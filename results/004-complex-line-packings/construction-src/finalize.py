# finalize.py d n npy : polish more, compare with existing subs_best, write submission if better
import sys,numpy as np,os,subprocess
from core import *
d,n,f=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3]
U=np.load(f); c0=coh(U)
U2,c=slp(U,r=1e-4,iters=1500,tol=1e-15,tmax=40)
if c>c0: U2,c=U,c0
p=f'subs_best/{d}x{n}.npy'
prev=coh(np.load(p)) if os.path.exists(p) else 9
print(f"{d}x{n}: input {c0:.12f} polished {c:.12f} prev_ours {prev:.12f}")
if c<prev-1e-13:
    np.save(p,U2)
    subprocess.run(['python3','mksub.py',str(d),str(n),p])
