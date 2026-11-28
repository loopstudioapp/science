#!/usr/bin/env python3
"""cnc.py CNF d jobs [outdir]: split on d most frequent vars (lookahead-free), solve each cube with kissat + DRAT,
check with drat-trim. Cube = unit clauses appended. Reports UNSAT only if all 2^d cubes VERIFIED."""
import sys,subprocess,os,itertools,collections,time
from concurrent.futures import ThreadPoolExecutor
K='/tmp/claude-0/s/tools/kissat/build/kissat'; DT='/tmp/claude-0/s/tools/drat-trim/drat-trim'
cnf,d,jobs=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]); out=sys.argv[4] if len(sys.argv)>4 else cnf+'.cnc'
os.makedirs(out,exist_ok=True)
L=open(cnf).read().splitlines(); hdr=L[0].split(); nv,nc=int(hdr[2]),int(hdr[3]); body=L[1:]
cnt=collections.Counter()
n=int(os.environ.get('NX','0')) or nv
for l in body:
    for x in l.split()[:-1]:
        v=abs(int(x))
        if v<=n: cnt[v]+=1
vs=[v for v,_ in cnt.most_common(d)]
print('split vars',vs,flush=True)
def run(bits):
    cube=[v if b else -v for v,b in zip(vs,bits)]
    name=os.path.join(out,'c'+''.join(map(str,bits)))
    with open(name+'.cnf','w') as f:
        f.write(f"p cnf {nv} {nc+len(cube)}\n"+'\n'.join(body)+'\n'+''.join(f"{l} 0\n" for l in cube))
    t=time.time()
    r=subprocess.run([K,'-q','--no-binary',name+'.cnf',name+'.drat'],capture_output=True,text=True).stdout
    st='SAT' if 's SATISFIABLE' in r else ('UNSAT' if 'UNSAT' in r else 'UNK')
    ver=''
    if st=='UNSAT':
        q=subprocess.run([DT,name+'.cnf',name+'.drat','-t','100000'],capture_output=True,text=True).stdout
        ver='VERIFIED' if 's VERIFIED' in q else 'CHECKFAIL'
        if ver=='VERIFIED': os.remove(name+'.drat'); os.remove(name+'.cnf')
    line=f"{''.join(map(str,bits))} {st} {ver} {time.time()-t:.1f}s"
    print(line,flush=True); open(os.path.join(out,'log.txt'),'a').write(line+'\n')
    return st,ver
t0=time.time()
with ThreadPoolExecutor(jobs) as ex: res=list(ex.map(run,itertools.product([0,1],repeat=d)))
ok=all(s=='UNSAT' and v=='VERIFIED' for s,v in res)
print('ALL CUBES UNSAT VERIFIED' if ok else 'NOT ALL: '+str(collections.Counter(res)), f"{time.time()-t0:.0f}s wall",flush=True)
