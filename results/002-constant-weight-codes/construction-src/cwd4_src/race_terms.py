import sys,os,json,itertools,subprocess
from multiprocessing import Pool
R='/home/user/cwd4/ext/bt011-constant-weight-codes'
sys.path.insert(0,R)
import verify_bt011_standalone as V
sys.path.insert(0,'/home/user/cwd4/src')
from pkcol import colex
OUT='/home/user/cwd4/race'; os.makedirs(OUT,exist_ok=True)
ls_data=json.load(open(os.path.join(R,"corpora","ls13_ls15.json")))
def get_partition(n,w,name):
    ew=w; comp=False
    if ew>n-ew: ew=n-ew; comp=True
    if ew==0: classes=[[0]]
    elif ew==1: classes=[[1<<i] for i in range(n)]
    elif ew==2: classes=V.build_1_factorization(n)
    elif name=="LS13": classes=[[(1<<a)|(1<<b)|(1<<c) for a,b,c in s] for s in ls_data["LS13"]]
    elif name=="LS13m1": classes=[[(1<<a)|(1<<b)|(1<<c) for a,b,c in s if 12 not in (a,b,c)] for s in ls_data["LS13"]]
    elif name=="LS15": classes=[[(1<<a)|(1<<b)|(1<<c) for a,b,c in s] for s in ls_data["LS15"]]
    elif name=="LS15m1": classes=[[(1<<a)|(1<<b)|(1<<c) for a,b,c in s if 14 not in (a,b,c)] for s in ls_data["LS15"]]
    elif name.startswith("PK_"): classes=V.load_pk_classes(os.path.join(R,"results_pk",f"part{n}.{ew}_{name[3:]}.pk"),n,ew)
    elif name.startswith("NEW_"): classes=json.load(open(os.path.join(R,"results_asym",name[4:]+".json")))["classes"]
    else: classes=V.load_pk_classes(os.path.join(R,"corpora","brouwer_2010_pk",f"part{n}.{ew}_{name}.pk"),n,ew)
    if comp:
        full=(1<<n)-1; classes=[[full^m for m in g] for g in classes]
    classes=[sorted(g) for g in classes if g]
    classes.sort(key=lambda g:(-len(g),g[0]))
    return classes
def write_col(classes,n,w,fn):
    res={}
    for k,g in enumerate(classes):
        for m in g: res[m]=k
    with open(fn,'w') as f:
        for m in colex(n,w): f.write(f"{res.get(m,-1)}\n")
def job(args):
    key,secs,seed=args
    n1,w1,nm1,n2,w2,nm2,val=key
    fa=f"{OUT}/{n1}_{w1}_{nm1}.col"; fb=f"{OUT}/{n2}_{w2}_{nm2}.col"
    if not os.path.exists(fa): write_col(get_partition(n1,w1,nm1),n1,w1,fa)
    if not os.path.exists(fb): write_col(get_partition(n2,w2,nm2),n2,w2,fb)
    K=max(n1,n2)+2
    out=f"{OUT}/t_{n1}_{w1}_{nm1}__{n2}_{w2}_{nm2}_s{seed}"
    env=dict(os.environ,OUT=out,T0='0.3',T1='0.01',PER='30')
    p=subprocess.run(['/home/user/cwd4/src/jpack',str(n1),str(w1),str(n2),str(w2),str(K),str(secs),str(seed),fa,fb],capture_output=True,text=True,env=env)
    try: v=int(p.stdout.strip())
    except: v=-1; print(p.stderr[-300:],flush=True)
    return key,v,out
if __name__=='__main__':
    secs=float(sys.argv[1]); seed=int(sys.argv[2]); filt=sys.argv[3] if len(sys.argv)>3 else ''
    specs=json.load(open(os.path.join(R,"results_asym","bt011_candidate_records_spec.json")))
    keys={}
    for s in specs:
        if filt and str(s['n']) not in filt.split(','): continue
        for w1,nm1,w2,nm2,val in s['terms']:
            if min(w1,s['n1']-w1)<=1 and min(w2,s['n2']-w2)<=1: continue
            if min(w1,s['n1']-w1)<=2 and min(w2,s['n2']-w2)<=2: continue
            keys.setdefault((s['n1'],w1,nm1,s['n2'],w2,nm2,val),[]).append(s['cell'])
    ks=sorted(keys,key=lambda k:-k[-1])
    print(len(ks),'terms',flush=True)
    res={}
    with Pool(4) as P:
        for key,v,out in P.imap_unordered(job,[(k,secs,seed) for k in ks]):
            tag='IMPROVED +%d'%(v-key[-1]) if v>key[-1] else ''
            print(key,v,tag,keys[key],flush=True)
            res[str(key)]=(v,out,keys[key])
            json.dump(res,open(f'{OUT}/res_s{seed}.json','w'))
