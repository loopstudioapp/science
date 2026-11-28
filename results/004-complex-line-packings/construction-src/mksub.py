# usage: mksub.py d n file.npy  -> writes submission txt to results, verifies with mpmath, appends RECORDS
import sys,numpy as np,pickle,mpmath as mp,os
from core import *
mp.mp.dps=40
d,n,f=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3]
R='/mnt/project-files/new-problems-1128/sloanes/results'
os.makedirs(R,exist_ok=True)
rec=[r for r in pickle.load(open('table.pkl','rb')) if r[0]==d and r[1]==n][0]
_,_,listed,lb,cr,filev,opt=rec
pt=pickle.load(open('pooltab.pkl','rb')); poolv,poolsrc=pt[(d,n)]
U=np.load(f); assert U.shape==(d,n)
U=U/np.linalg.norm(U,axis=0)
loc=f'/home/user/sloanes_work/subs/{d}x{n}_lpcl.txt'; os.makedirs('subs',exist_ok=True)
write_txt(loc,U)
# independent verification from txt
a=[mp.mpf(s) for s in open(loc).read().split()]; assert len(a)==2*d*n
re_,im_=a[:d*n],a[d*n:]
V=[[mp.mpc(re_[k*d+i],im_[k*d+i]) for i in range(d)] for k in range(n)]
nrm=[mp.sqrt(sum(abs(x)**2 for x in v)) for v in V]
maxdev=max(abs(x-1) for x in nrm)
best=mp.mpf(0)
for i in range(n):
    for j in range(i+1,n):
        c=abs(sum(mp.conj(x)*y for x,y in zip(V[i],V[j])))/(nrm[i]*nrm[j])
        if c>best: best=c
cu=max(abs(sum(mp.conj(x)*y for x,y in zip(V[i],V[j]))) for i in range(n) for j in range(i+1,n))
new=float(best); margin=filev-new
pmargin=poolv-new
ok= maxdev<1e-15 and round(new,8)<round(listed,8) and margin>=1e-8 and pmargin>=1e-8
print(f"{d}x{n}: listed={listed:.8f} file={filev:.12f} new(mp,normalized)={mp.nstr(best,15)} unnormalized={mp.nstr(cu,15)} maxnormdev={mp.nstr(maxdev,3)} margin_official={margin:.3e} pool={poolv:.12f}({poolsrc}) margin_pool={pmargin:.3e} OK={ok}")
if ok:
    import shutil; shutil.copy(loc,f'{R}/{d}x{n}_lpcl.txt')
    with open(f'{R}/RECORDS.txt','a') as fh: fh.write(f"{d} {n} {filev:.12f} {cr} {mp.nstr(best,15)} {margin:.3e} | pool_best {poolv:.12f} {poolsrc} margin_vs_pool {pmargin:.3e}\n")
