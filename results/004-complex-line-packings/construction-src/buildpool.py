import numpy as np, glob, os, re, collections, pickle
from core import load_txt, coh
tab={(r[0],r[1]):r for r in pickle.load(open('table.pkl','rb'))}
def ld(f,d,n):
    try: a=np.array([float(x) for x in open(f).read().replace(',',' ').split()])
    except Exception: return None
    if len(a)!=2*d*n or not np.all(np.isfinite(a)): return None
    U=(a[:d*n]+1j*a[d*n:]).reshape(n,d).T; return U/np.linalg.norm(U,axis=0)
pool=collections.defaultdict(list)
files=glob.glob('/home/user/prsubs/*.txt')+glob.glob('/home/user/GameofSloanes/CurrentBestPackings/*.txt')
for f in files:
    m=re.search(r"(\d+)x(\d+)_(\w+)\.txt$",os.path.basename(f))
    if not m: continue
    d,n=int(m[1]),int(m[2])
    if not(3<=d<=7 and d+1<=n<=50): continue
    U=ld(f,d,n)
    if U is None: continue
    pool[(d,n)].append((coh(U),os.path.basename(f),U))
out={}
for (d,n) in tab:
    c=[(x[0],x[1],x[2]) for x in pool.get((d,n),[])]
    for cc,name,U in pool.get((d,n+1),[]):
        g=np.abs(U.conj().T@U); np.fill_diagonal(g,0)
        best=(9,None)
        for k in range(n+1):
            m=np.delete(np.delete(g,k,0),k,1).max()
            if m<best[0]: best=(m,k)
        c.append((best[0],'drop1:'+name,np.delete(U,best[1],axis=1)))
    c.sort(key=lambda z:z[0])
    b=c[0]; out[(d,n)]=(b[0],b[1]); np.save(f'pool_best/{d}x{n}.npy',b[2])
    r=tab[(d,n)]
    print(f"{d} {n} pool={b[0]:.10f} src={b[1]:28s} official={r[5]:.10f}({r[4]}) lb={r[3]:.8f} gap={b[0]-r[3]:.5f} {'OPT' if r[6] else ''}")
pickle.dump(out,open('pooltab.pkl','wb'))
