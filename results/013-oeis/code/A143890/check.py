import json,sys
from drive import run
M={143870:(1,0),143871:(1,1),143872:(1,3),143873:(1,4),143874:(1,5),143875:(2,0),143876:(2,1),143877:(2,2),143878:(2,3),143879:(2,4),143880:(2,5),
143881:(3,0),143882:(3,1),143883:(3,3),143884:(3,4),143885:(3,5),143886:(4,0),143887:(4,1),143888:(4,2),143889:(4,3),143890:(4,4),143891:(4,7),143892:(4,6),143893:(4,5)}
for a,(k,t) in M.items():
    d=json.load(open('../A%d.json'%a)); r=d[0] if isinstance(d,list) else d['results'][0]
    data=list(map(int,r['data'].split(',')))
    mine=[run(n,k,t) for n in range(min(len(data),19))]
    ok = mine==data[:len(mine)]
    print('A%d'%a,k,t,len(data),'OK' if ok else 'MISMATCH', '' if ok else [ (i,x,y) for i,(x,y) in enumerate(zip(mine,data)) if x!=y][:3],flush=True)
