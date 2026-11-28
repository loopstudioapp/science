# Build per-sequence term lists from res/*.jsonl and verification files.
import json,glob,os,sys
M={143871:(1,1),143872:(1,3),143873:(1,4),143874:(1,5),143875:(2,0),143876:(2,1),143877:(2,2),143878:(2,3),143879:(2,4),143880:(2,5),
143881:(3,0),143882:(3,1),143883:(3,3),143884:(3,4),143885:(3,5),143886:(4,0),143887:(4,1),143888:(4,2),143889:(4,3),143890:(4,4),143891:(4,7),143893:(4,5)}
TN={0:'none',1:'horizontal reflection',2:'H+V reflection',3:'main diagonal',4:'diagonal+antidiagonal',5:'180-degree rotation',6:'90-degree rotation',7:'diagonal+90-degree rotation'}
res={}; sec={}
for f in glob.glob('res/t*.jsonl'):
    for l in open(f):
        d=json.loads(l); res[(d['type'],d['n'])]=[int(x) for x in d['cum']]; sec[(d['type'],d['n'])]=d['sec']
ver={}
for f in glob.glob('ver/*.jsonl'):
    for l in open(f):
        d=json.loads(l); ver[(d['type'],d['n'])]=d['ok']
out={}
for a,(k,t) in M.items():
    r=json.load(open('../A%d.json'%a)); r=r[0] if isinstance(r,list) else r['results'][0]
    data=list(map(int,r['data'].split(',')))
    new=[]; n=len(data)
    while (t,n) in res:
        new.append((n,res[(t,n)][k],ver.get((t,n)),sec[(t,n)])); n+=1
    out[a]=dict(name=r['name'],k=k,t=t,data=data,new=new)
if __name__=='__main__':
    for a,o in sorted(out.items()):
        nv=[x for x in o['new'] if x[2]]
        print('A%d t=%d k=%d known n<=%d new %d (verified %d) up to n=%s'%(a,o['t'],o['k'],len(o['data'])-1,len(o['new']),len(nv),o['new'][-1][0] if o['new'] else '-'))
