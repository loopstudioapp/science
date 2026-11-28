# A379627 / A379628 via exact-bounding-box counts by cell number (qdp2) + Burnside over D4.
import sys, time, subprocess
NM=int(sys.argv[1]); prog=sys.argv[2] if len(sys.argv)>2 else '/tmp/claude-0/oeis/poly/area/qdp2'
import json, os
CACHE='/tmp/claude-0/oeis/poly/area/cache_%d.json'%NM
cache=json.load(open(CACHE)) if os.path.exists(CACHE) else {}
def q(kind,a,b):
    key='%s %d %d'%(kind,a,b)
    if key not in cache:
        cache[key]=q0(kind,a,b); json.dump(cache,open(CACHE,'w'))
    return cache[key]
def q0(kind,a,b):
    if a>b:  # keep the frontier (row width a) narrow: transpose
        a,b=b,a; kind={'v':'h','h':'v'}.get(kind,kind)
    return list(map(int,subprocess.run([prog,kind,str(a),str(b),str(NM)],capture_output=True,text=True,check=True).stdout.split()))
tot=[0]*(NM+1); cntfree=[0]*(NM+1); t0=time.time()
comp={k:[0]*(NM+1) for k in ['id','r180','r90','v+h','d']}
compA={k:[0]*(NM+1) for k in ['id','r180','r90','v+h','d']}
for w in range(1,NM+1):
    for h in range(1,w+1):
        if w+h-1>NM: continue
        if w!=h:
            parts=[(1,q('id',w,h)),(1,q('r180',w,h)),(1,q('v',w,h)),(1,q('h',w,h))]; d=4
        else:
            parts=[(1,q('id',w,w)),(1,q('r180',w,w)),(2,q('r90',w,w)),(1,q('v',w,w)),(1,q('h',w,w)),(2,q('d',w,w))]; d=8
        nm=['id','r180','v+h','v+h'] if w!=h else ['id','r180','r90','v+h','v+h','d']
        mult=2 if w!=h else 1   # orientations w x h and h x w
        for (c,v),name in zip(parts,nm):
            for n in range(NM+1): comp[name][n]+=mult*v[n]; compA[name][n]+=mult*v[n]*w*h
        for n in range(NM+1):
            s=sum(c*v[n] for c,v in parts); assert s%d==0,(w,h,n)
            f=s//d; tot[n]+=w*h*f; cntfree[n]+=f
    print('w',w,'%.0fs'%(time.time()-t0),file=sys.stderr,flush=True)
print('A000105',cntfree[1:])
print('A379627',tot[1:])
for kname in comp: print('fixed_'+kname,comp[kname][1:])
for kname in comp: print('area_'+kname,compA[kname][1:])
print('A379628',[tot[n]-n*cntfree[n] for n in range(1,NM+1)])
