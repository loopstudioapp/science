#!/usr/bin/env python3
"""cnc2.py CNF depth jobs outdir : march_cu cubes; each cube: kissat DRAT + drat-trim; then final step:
F + negated cubes must be UNSAT (kissat DRAT + drat-trim). All verified => F UNSAT. Resumable via outdir/log.txt."""
import sys,subprocess,os,time,collections
from concurrent.futures import ThreadPoolExecutor
K='/tmp/claude-0/s/tools/kissat/build/kissat'; DT='/tmp/claude-0/s/tools/drat-trim/drat-trim'; M='/tmp/claude-0/s/tools/CnC/march_cu/march_cu'
cnf,depth,jobs,out=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4]
os.makedirs(out,exist_ok=True)
L=open(cnf).read().splitlines(); hdr=L[0].split(); nv,nc=int(hdr[2]),int(hdr[3]); body='\n'.join(L[1:])+'\n'
cf=os.path.join(out,'cubes.txt')
if not os.path.exists(cf):
    subprocess.run([M,cnf,'-o',cf,'-d',str(depth)],capture_output=True)
cubes=[list(map(int,l.split()[1:-1])) for l in open(cf) if l.startswith('a')]
done={}
lf=os.path.join(out,'log.txt')
if os.path.exists(lf):
    for l in open(lf):
        p=l.split();
        if len(p)>=3: done[p[0]]=(p[1],p[2])
print(len(cubes),'cubes,',len(done),'done',flush=True)
def solve(name,extra):
    with open(name+'.cnf','w') as f:
        f.write(f"p cnf {nv} {nc+len(extra)}\n"+body+''.join(' '.join(map(str,c))+' 0\n' for c in extra))
    r=subprocess.run([K,'-q','--no-binary',name+'.cnf',name+'.drat'],capture_output=True,text=True).stdout
    st='SAT' if 's SATISFIABLE' in r else ('UNSAT' if 'UNSAT' in r else 'UNK')
    ver='-'
    if st=='UNSAT':
        q=subprocess.run([DT,name+'.cnf',name+'.drat','-t','200000'],capture_output=True,text=True).stdout
        ver='VERIFIED' if 's VERIFIED' in q else 'CHECKFAIL'
    if ver=='VERIFIED':
        for e in ('.cnf','.drat'): os.remove(name+e)
    return st,ver
def run(i):
    key=f"c{i}"
    if key in done: return done[key]
    t=time.time(); st,ver=solve(os.path.join(out,key),[[l] for l in cubes[i]])
    line=f"{key} {st} {ver} {time.time()-t:.1f}s"; open(lf,'a').write(line+'\n'); print(line,flush=True)
    return st,ver
t0=time.time()
with ThreadPoolExecutor(jobs) as ex: res=list(ex.map(run,range(len(cubes))))
if 'fin' in done: fr=done['fin']
else:
    t=time.time(); fr=solve(os.path.join(out,'fin'),[[-l for l in c] for c in cubes])
    open(lf,'a').write(f"fin {fr[0]} {fr[1]} {time.time()-t:.1f}s\n")
ok=all(r==('UNSAT','VERIFIED') for r in res) and fr==('UNSAT','VERIFIED')
c=collections.Counter(res)
print(('ALL CUBES + FINAL UNSAT VERIFIED' if ok else 'NOT ALL '+str(c)+' fin '+str(fr)), f"{time.time()-t0:.0f}s wall",flush=True)
if any(r[0]=='SAT' for r in res): print('SAT FOUND',flush=True)
