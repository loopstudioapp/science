import glob,numpy as np,os,subprocess,pickle,sys
sys.path.insert(0,'.')
from core import coh
pt=pickle.load(open('pooltab.pkl','rb'))
for f in sorted(glob.glob('res/[SNHP]_*.npy')):
    b=os.path.basename(f)[2:].split('_')[0].replace('.npy','')
    d,n=map(int,b.split('x'))
    U=np.load(f); c=coh(U)
    if c>pt[(d,n)][0]-1e-8: continue
    p=f'subs_best/{d}x{n}.npy'
    if os.path.exists(p) and coh(np.load(p))<=c+1e-13: continue
    print('finalizing',f,c,flush=True)
    subprocess.run(['python3','finalize.py',str(d),str(n),f])
