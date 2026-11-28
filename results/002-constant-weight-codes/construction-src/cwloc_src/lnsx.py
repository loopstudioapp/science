#!/usr/bin/env python3
# exact-repair LNS: lnsx.py n d w L seedfile tag totalsecs [mode]
import sys,random,subprocess,os,re,time
n,d,w,L=map(int,sys.argv[1:5]); seedf=sys.argv[5]; tag=sys.argv[6]; T=float(sys.argv[7])
random.seed(os.getpid())
wd=f'/home/user/cwloc/lnsx/{tag}'; os.makedirs(wd,exist_ok=True)
def load(f):
    return [tuple(sorted(map(int,l.split()))) for l in open(f) if l.strip() and l[0]!='#']
C=load(seedf); best=len(C); t0=time.time(); it=0
print(f"start {len(C)} L={L}",flush=True)
while time.time()-t0<T:
    it+=1
    r=random.random()
    if r<0.4:
        p=random.randrange(n); keep=[c for c in C if p not in c]
    elif r<0.7:
        p,q=random.sample(range(n),2); keep=[c for c in C if not (p in c and q in c)]
        # also remove some random
        keep=[c for c in keep if random.random()>0.15]
    else:
        k=random.randint(3,max(4,len(C)//4)); keep=random.sample(C,len(C)-k)
    rem=len(C)-len(keep)
    ff=f'{wd}/fix.txt'
    open(ff,'w').write(''.join(' '.join(map(str,c))+'\n' for c in keep))
    for f in os.listdir(wd):
        if f.startswith('o_'): os.remove(f'{wd}/{f}')
    out=subprocess.run(['/home/user/cwloc/oc',str(n),str(d),str(w),f'/home/user/cwloc/grp/id{n}.txt','0',f'{wd}/o','-fix',ff,'-p0','-1','-K','20000','-t','8','-r',str(random.randrange(10**9))],capture_output=True,text=True)
    m=re.search(r'K=(\d+) clique=(\d+).*total=(\d+)',out.stdout)
    if not m: continue
    K,cl,tot=map(int,m.groups())
    fs=[f for f in os.listdir(wd) if f.startswith('o_')]
    if tot>=len(C) and fs:
        newC=load(f'{wd}/{fs[0]}')
        if tot>len(C): print(f"{time.time()-t0:.0f}s it={it} improved {len(C)} -> {tot} (removed {rem}, K={K})",flush=True)
        C=newC
        if len(C)>best:
            best=len(C)
            fn=f'/home/user/cwloc/found/lnsx_{tag}_{n}_{d}_{w}_{best}.txt'
            open(fn,'w').write(f'# A({n},{d},{w}) >= {best} lnsx\n'+''.join(' '.join(map(str,c))+'\n' for c in C))
            if best>L: print("RECORD",fn,flush=True)
    if it%20==0: print(f"{time.time()-t0:.0f}s it={it} size={len(C)} lastK={K} rem={rem} got={cl}",flush=True)
print("end best",best)
