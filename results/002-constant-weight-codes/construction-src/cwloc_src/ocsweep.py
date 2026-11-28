#!/usr/bin/env python3
# ocsweep.py jobfile ncpu ; lines: n d w L groupfile T [extra args]
import sys,subprocess,os,time,re
jobs=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
ncpu=int(sys.argv[2]); os.makedirs('found',exist_ok=True); os.makedirs('logs',exist_ok=True)
log=open('logs/ocsweep_%s.log'%os.path.basename(sys.argv[1]),'a')
procs=[]; i=0
def launch(j):
    n,d,w,L,gf,T=j[:6]
    tag=f"oc_{n}_{d}_{w}_{os.path.basename(gf)[:-4]}"
    cmd=['./oc',n,d,w,gf,L,f'found/{tag}','-t',T,'-K','25000']+j[6:]
    lf=open(f'logs/{tag}.log','w')
    return (subprocess.Popen(cmd,stdout=lf,stderr=subprocess.STDOUT),tag,int(L),j,time.time())
while i<len(jobs) or procs:
    while len(procs)<ncpu and i<len(jobs):
        procs.append(launch(jobs[i])); i+=1
    time.sleep(1)
    for p in procs[:]:
        if p[0].poll() is None and time.time()-p[4]>float(p[3][5])*1.5+60: p[0].kill()
        if p[0].poll() is not None:
            procs.remove(p)
            txt=open(f'logs/{p[1]}.log').read()
            m=re.search(r'RESULT.*total=(\d+)',txt); best=int(m.group(1)) if m else -1
            K=re.search(r'K=(\d+)',txt)
            log.write(f"{time.strftime('%H:%M:%S')} {p[1]} L={p[2]} total={best} K={K.group(1) if K else '?'} {'RECORD!!' if best>p[2] else ''}\n"); log.flush()
