#!/usr/bin/env python3
"""certify.py kind N m k1 k2 ... : proves grt/vdw-type number = N:
 (a) SAT at N-1: extract colouring, check it independently (direct definition).
 (b) UNSAT at N: cadical DRAT proof checked by drat-trim.
Writes results/<tag>/ files."""
import sys,subprocess,os,time,json
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import gen
CAD='/tmp/claude-0/s/tools/cadical/build/cadical'; DT='/tmp/claude-0/s/tools/drat-trim/drat-trim'; KIS='/tmp/claude-0/s/tools/kissat/build/kissat'
kind=sys.argv[1]; N=int(sys.argv[2]); m=int(sys.argv[3]); ks=list(map(int,sys.argv[4:]))
tag=f"{kind}_m{m}_"+'_'.join(map(str,ks))+f"_N{N}"
D=f"/tmp/claude-0/s/gt/results/{tag}"; os.makedirs(D,exist_ok=True)
def write(n,fn):
    S,nv,cl=gen.build(kind,n,m,ks)
    with open(fn,'w') as f:
        f.write(f"p cnf {nv} {len(cl)}\n"); f.write(''.join(' '.join(map(str,c))+' 0\n' for c in cl))
    return S
def check_colouring(S,col):
    # col[i] in {-1 (wildcard/removed), 0..r-1}
    assert sum(1 for c in col if c<0)<=m, "too many wildcards"
    s={v:i for i,v in enumerate(S)}
    for c,k in enumerate(ks):
        cls=[S[i] for i in range(len(S)) if col[i]==c]; cs=set(cls)
        for i,a in enumerate(cls):
            for b in cls[i+1:]:
                d=b-a
                if all(a+j*d in cs for j in range(k)): return False
    return True
res={}
# (a)
S=write(N-1,f"{D}/sat.cnf")
out=subprocess.run([KIS,'-q',f"{D}/sat.cnf"],capture_output=True,text=True).stdout
assert 's SATISFIABLE' in out
val=set(int(x) for l in out.splitlines() if l.startswith('v') for x in l.split()[1:])
n=N-1; r=len(ks)
col=[]
for i in range(n):
    if m>0 and (n*(1 if r==2 else r)+i+1) in val: col.append(-1); continue
    if r==2: col.append(0 if (i+1) in val else 1)
    else: col.append([c for c in range(r) if (i*r+c+1) in val][0])
ok=check_colouring(S,col)
open(f"{D}/witness_N{N-1}.txt",'w').write(json.dumps({'set':S,'colour':col})+'\n')
res['lower_ok']=ok
# (b)
write(N,f"{D}/unsat.cnf")
t=time.time()
p=subprocess.run([KIS,'-q','--no-binary',f"{D}/unsat.cnf",f"{D}/proof.drat"],capture_output=True,text=True)
res['solve_s']=round(time.time()-t,1); res['unsat']='UNSATISFIABLE' in p.stdout
t=time.time()
q=subprocess.run([DT,f"{D}/unsat.cnf",f"{D}/proof.drat",'-t','50000'],capture_output=True,text=True)
res['drat_s']=round(time.time()-t,1); res['drat']='s VERIFIED' in q.stdout
open(f"{D}/drat_check.txt",'w').write(q.stdout[-2000:])
res['tag']=tag
print(json.dumps(res)); open(f"{D}/result.json",'w').write(json.dumps(res)+'\n')
if res['drat']: os.remove(f"{D}/proof.drat")
