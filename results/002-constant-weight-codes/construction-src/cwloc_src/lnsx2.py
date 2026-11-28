#!/usr/bin/env python3
# exact-repair LNS v2 with random relabeling: lnsx2.py n d w L seedfile tag totalsecs
import sys,random,subprocess,os,re,time
from collections import Counter
n,d,w,L=map(int,sys.argv[1:5]); seedf=sys.argv[5]; tag=sys.argv[6]; T=float(sys.argv[7])
random.seed(os.getpid()*7+int(time.time()))
wd=f'/home/user/cwloc/lnsx/{tag}'; os.makedirs(wd,exist_ok=True)
def load(f): return [tuple(sorted(map(int,l.split()))) for l in open(f) if l.strip() and l[0]!='#']
C=load(seedf); best=len(C); t0=time.time(); it=0
print(f"start {len(C)} L={L}",flush=True)
while time.time()-t0<T:
    it+=1
    deg=Counter(x for c in C for x in c)
    low=sorted(range(n),key=lambda x:deg.get(x,0))[:3]
    r=random.random()
    cap=max(10,min(int(os.environ.get("LNS_CAP","45")),len(C)//6))
    if r<0.3:
        p=random.choice(low); S=[c for c in C if p in c]
        if len(S)>cap: S=random.sample(S,cap)
        extra=random.randint(0,max(1,cap-len(S)))
        rest=[c for c in C if c not in S]
        S=S+random.sample(rest,min(extra,len(rest)))
        Ss=set(S); keep=[c for c in C if c not in Ss]
    elif r<0.65:
        # ball around random word: remove words sharing many points with a random set
        z=set(random.sample(range(n),w))
        sc=sorted(C,key=lambda c:-len(z&set(c))+random.random())
        k=random.randint(3,cap); Ss=set(sc[:k]); keep=[c for c in C if c not in Ss]
    elif r<0.85:
        p,q=random.sample(range(n),2); S=[c for c in C if p in c and q in c]
        if len(S)>cap: S=random.sample(S,cap)
        Ss=set(S); keep=[c for c in C if c not in Ss]
    else:
        k=random.randint(3,cap); keep=random.sample(C,len(C)-k)
    rem=len(C)-len(keep)
    sig=list(range(n)); random.shuffle(sig); inv=[0]*n
    for i,s in enumerate(sig): inv[s]=i
    ff=f'{wd}/fix.txt'
    open(ff,'w').write(''.join(' '.join(str(sig[x]) for x in c)+'\n' for c in keep))
    for f in os.listdir(wd):
        if f.startswith('o_'): os.remove(f'{wd}/{f}')
    out=subprocess.run(['/home/user/cwloc/oc',str(n),str(d),str(w),f'/home/user/cwloc/grp/id{n}.txt','0',f'{wd}/o','-fix',ff,'-p0','-1','-K','20000','-t','6','-r',str(random.randrange(10**9))],capture_output=True,text=True)
    m=re.search(r'K=(\d+) clique=(\d+).*total=(\d+)',out.stdout)
    if not m: continue
    K,cl,tot=map(int,m.groups())
    fs=[f for f in os.listdir(wd) if f.startswith('o_')]
    if tot>=len(C) and fs:
        newC=[tuple(sorted(inv[x] for x in c)) for c in load(f'{wd}/{fs[0]}')]
        if tot>len(C): print(f"{time.time()-t0:.0f}s it={it} improved {len(C)} -> {tot} (removed {rem}, K={K})",flush=True)
        C=newC
        if len(C)>best:
            best=len(C)
            fn=f'/home/user/cwloc/found/lnsx_{tag}_{n}_{d}_{w}_{best}.txt'
            open(fn,'w').write(f'# A({n},{d},{w}) >= {best} lnsx2\n'+''.join(' '.join(map(str,c))+'\n' for c in C))
            if best>L: print("RECORD",fn,flush=True)
    if it%10==0: print(f"{time.time()-t0:.0f}s it={it} size={len(C)} lastK={K} rem={rem} got={cl}",flush=True)
print("end best",best)
