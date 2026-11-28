import sys,os,json,itertools,subprocess,glob,re
from math import comb
from multiprocessing import Pool
sys.path.insert(0,'/home/user/cwd4'); sys.path.insert(0,'/home/user/cwd4/src')
from pkcol import colex, pk_classes
W='/home/user/cwd4/w'; SEED=W+'/seeds'; os.makedirs(SEED,exist_ok=True)
LS=json.load(open('/home/user/cwd4/ext/bt011-constant-weight-codes/corpora/ls13_ls15.json'))
def norm(n,w): return (n,min(w,n-w))
_seeds={}
def seed_list(n,w):
    """list of (sizes, colfile) for J(n,w) (actual w, complement handled)"""
    key=(n,w)
    if key in _seeds: return _seeds[key]
    out=[]
    ew=min(w,n-w); full=(1<<n)-1
    def emit(classes,tag):  # classes: list of lists of masks of weight ew
        classes=sorted([c for c in classes if c],key=len,reverse=True)
        res={}
        for k,g in enumerate(classes):
            for m in g: res[(full^m) if ew!=w else m]=k
        fn=f"{SEED}/{n}_{w}_{tag}.col"
        if not os.path.exists(fn):
            with open(fn,'w') as f:
                for m in colex(n,w): f.write(f"{res.get(m,-1)}\n")
        out.append(([len(c) for c in classes],fn))
    if ew==0: emit([[0]],'t')
    elif ew==1: emit([[1<<i] for i in range(n)],'t')
    elif ew==2:
        if n%2==0:
            m=n-1; cl=[]
            for r in range(m):
                e=[(1<<r)|(1<<m)]+[(1<<((r+k)%m))|(1<<((r-k)%m)) for k in range(1,(m-1)//2+1)]
                cl.append(e)
        else:
            cl=[[(1<<((r+k)%n))|(1<<((r-k)%n)) for k in range(1,(n-1)//2+1)] for r in range(n)]
        emit(cl,'t')
    else:
        for f in sorted(glob.glob(f'/home/user/cwd4/pk/part{n}.{ew}/*.pk')):
            raw="".join(open(f).read().split())
            from base import char_to_col
            verts=colex(n,ew); cl={}
            for ch,m in zip(raw,verts): cl.setdefault(char_to_col(ch),[]).append(m)
            emit(list(cl.values()),'pk'+os.path.basename(f)[:-3])
        if ew==3:
            for nm,N in (('LS13',13),('LS15',15)):
                if N>=n and N-n<=3:
                    drop=set(range(n,N))
                    cl=[[sum(1<<x for x in t) for t in sts if not (set(t)&drop)] for sts in LS[nm]]
                    emit(cl,f'{nm}m{N-n}')
    _seeds[key]=out
    return out
def canon(n1,i,n2,j):
    a=norm(n1,i); b=norm(n2,j)
    # term value invariant under complementing each side independently and swapping
    return tuple(sorted([a,b]))
def run_term(args):
    (n1,i,n2,j),secs,tag=args
    sa=seed_list(n1,i); sb=seed_list(n2,j)
    pairs=[]
    for a,fa in sa or [([],'-')]:
        for b,fb in sb or [([],'-')]:
            pairs.append((sum(x*y for x,y in zip(a,b)),fa,fb))
    pairs.sort(reverse=True)
    base=pairs[0][0]
    K=max(n1,n2)+2
    best=(base,None)
    secs=min(secs,1.5+(comb(n1,i)+comb(n2,j))/600)
    for r,(v,fa,fb) in enumerate(pairs[:1]):
        out=f"{W}/terms/{n1}_{i}_{n2}_{j}_{tag}{r}"
        os.makedirs(W+'/terms',exist_ok=True)
        env=dict(os.environ,OUT=out)
        p=subprocess.run(['/home/user/cwd4/src/jpack',str(n1),str(i),str(n2),str(j),str(K),str(secs),str(hash(out)%100000),fa,fb],capture_output=True,text=True,env=env)
        val=int(p.stdout.strip())
        if val>best[0] or best[1] is None and val>=best[0]: best=(val,out)
    return ((n1,i,n2,j),base,best[0],best[1])
if __name__=='__main__':
    ns=[int(x) for x in sys.argv[1].split(',')]; secs=float(sys.argv[2]); tag=sys.argv[3]
    terms=set(); jobs=[]
    for n in ns:
        for n1 in range(max(6,n-15,n//2-2),n//2+1):
            n2=n-n1
            for w in range(6,n//2+1):
                for i in range(0,w+1):
                    j=w-i
                    if i>n1 or j>n2: continue
                    if min(i,n1-i)<=1 and min(j,n2-j)<=1: continue
                    c=canon(n1,i,n2,j)
                    if c in terms: continue
                    terms.add(c); jobs.append(((n1,i,n2,j),secs,tag))
    print(len(jobs),'jobs',flush=True)
    res={}
    fn=f'{W}/terms_{tag}.json'
    with Pool(4) as P:
        for r in P.imap_unordered(run_term,jobs):
            k,base,val,out=r
            res[str(k)]=(base,val,out)
            if val>base: print('IMPROVED',k,base,val,flush=True)
            json.dump(res,open(fn,'w'))
    print('done')
