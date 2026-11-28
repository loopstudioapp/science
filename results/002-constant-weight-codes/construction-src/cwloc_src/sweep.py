#!/usr/bin/env python3
# sweep.py jobfile ncpu ; jobfile lines: n d w L groupfile T  (L = current table lb)
import sys,subprocess,os,glob,time,random,re
jobs=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
ncpu=int(sys.argv[2]); os.makedirs('found',exist_ok=True); os.makedirs('logs',exist_ok=True)
def size(gf): return sum(1 for _ in open(gf))
procs=[]
log=open('logs/sweep_%s.log'%os.path.basename(sys.argv[1]),'a')
k=0
def launch(j):
    global k
    n,d,w,L,gf,T=j[:6]; n,d,w,L=map(int,(n,d,w,L)); g=size(gf); tgt=L+1
    B=tgt//g; F=tgt-B*g
    if F>20 and F>g/3: B+=1; F=0
    k+=1
    tag=f"{n}_{d}_{w}_{os.path.basename(gf)[:-4]}"
    extra=j[6:]
    cmd=['./gts',str(n),str(d),str(w),'-g',gf,'-B',str(B),'-F',str(F),'-inc','f','-t',T,'-r',str(random.randrange(10**9)),'-o',f'found/{tag}','-R','300000']+extra
    lf=open(f'logs/{tag}.log','w')
    return (subprocess.Popen(cmd,stdout=lf,stderr=subprocess.STDOUT),tag,L,j)
i=0
while i<len(jobs) or procs:
    while len(procs)<ncpu and i<len(jobs):
        procs.append(launch(jobs[i])); i+=1
    time.sleep(1)
    for p in procs[:]:
        if p[0].poll() is not None:
            procs.remove(p)
            txt=open(f'logs/{p[1]}.log').read()
            sizes=[int(x) for x in re.findall(r'FOUND (\d+)',txt)]
            best=max(sizes) if sizes else 0
            flag='RECORD!!' if best>p[2] else ''
            log.write(f"{time.strftime('%H:%M:%S')} {p[1]} L={p[2]} best={best} {flag}\n"); log.flush()
