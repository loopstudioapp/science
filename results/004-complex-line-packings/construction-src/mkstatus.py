import pickle,glob,os,numpy as np,re
from core import load_txt,coh
R='/mnt/project-files/new-problems-1128/sloanes/results'
pt=pickle.load(open('pooltab.pkl','rb'))
tab={(r[0],r[1]):r for r in pickle.load(open('table.pkl','rb'))}
rows=[]
for f in sorted(glob.glob(f'{R}/*_lpcl.txt')):
    d,n=map(int,re.match(r'(\d+)x(\d+)',os.path.basename(f)).groups())
    c=coh(load_txt(f,d,n)); r=tab[(d,n)]; pv,ps=pt[(d,n)]
    rows.append((d,n,r[5],r[4],pv,ps,c,r[5]-c,pv-c))
rows.sort()
with open('records_table.txt','w') as fh:
    fh.write(f"{'dxn':6s} {'official':>14s} {'cr':5s} {'pending_pool_best':>18s} {'pool_src':30s} {'ours':>16s} {'m_official':>10s} {'m_pool':>10s} status\n")
    for d,n,o,cr,pv,ps,c,mo,mp_ in rows:
        st='NEW RECORD vs pool' if mp_>=1e-8 else 'superseded/tied by pending PR'
        fh.write(f"{d}x{n:<4d} {o:14.10f} {cr:5s} {pv:18.12f} {ps:30s} {c:16.12f} {mo:10.3e} {mp_:10.3e} {st}\n")
print(open('records_table.txt').read())
