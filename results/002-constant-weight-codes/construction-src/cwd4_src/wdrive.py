import sys,os,json,subprocess
sys.path.insert(0,'/home/user/cwd4')
import allparts as AP
from buildcell import load_any
from evalc import TB
from math import comb
from multiprocessing import Pool
WS='/home/user/cwd4/wseeds'; os.makedirs(WS,exist_ok=True); OUT='/home/user/cwd4/wout'; os.makedirs(OUT,exist_ok=True)
def colex(n,w):
    import itertools
    return [sum(1<<b for b in t) for t in sorted(itertools.combinations(range(n),w),key=lambda t:t[::-1])]
def prep(n,w,name):
    tag=os.path.basename(name).replace('.col','')
    fn=f"{WS}/{n}_{w}_{tag}.col"
    cl=load_any(name,n,w)
    if not os.path.exists(fn):
        res={}
        for k,g in enumerate(cl):
            for m in g: res[m]=k
        with open(fn,'w') as f:
            for m in colex(n,w): f.write(f"{res.get(m,-1)}\n")
    return fn,[len(g) for g in cl]
def jobs():
    J={}
    for n in range(24,31):
        for w in range(6,n//2+1):
            v,(n1,n2,T)=AP.cell(n,w)
            tb=TB.get((n,w),(0,''))[0]
            dp=[0]*(len(T)+2)
            for k in range(len(T)): dp[k+2]=max(dp[k+1],dp[k]+T[k])
            sel=[];k=len(T)-1
            while k>=0:
                if dp[k+2]==dp[k+1]: k-=1
                else: sel.append(k); k-=2
            slack=v-tb  # <=0 ; need gain > -slack
            for i in sel:
                j=w-i
                val,ff=AP.tval(n1,i,n2,j)
                for side in (0,1):
                    (na,wa,fa),(nb,wb,fb)=((n1,i,ff[0]),(n2,j,ff[1])) if side==0 else ((n2,j,ff[1]),(n1,i,ff[0]))
                    # optimize side b with weights from a
                    if min(wb,nb-wb)<=2: continue
                    if min(wa,na-wa)<=0: continue
                    key=(na,wa,fa,nb,wb,fb)
                    J.setdefault(key,[]).append((n,w,i,val,-slack))
    return J
def run(args):
    key,secs,seed=args
    na,wa,fa,nb,wb,fb=key
    _,A=prep(na,wa,fa); fnB,Bs=prep(nb,wb,fb)
    K=len(A)
    wf=f"{OUT}/w_{na}_{wa}_{os.path.basename(fa)}.txt"
    open(wf,'w').write('\n'.join(map(str,A))+'\n')
    base=sum(x*y for x,y in zip(A,Bs))
    out=f"{OUT}/o_{nb}_{wb}_{os.path.basename(fb)}__vs_{na}_{wa}_{os.path.basename(fa)}_s{seed}.col"
    p=subprocess.run(['/home/user/cwd4/src/wpcol',str(nb),str(wb),str(K),str(secs),str(seed),fnB,out],capture_output=True,text=True,env=dict(os.environ,WFILE=wf))
    try: v=int(p.stdout.strip())
    except: v=-1
    return key,base,v,out
if __name__=='__main__':
    secs=float(sys.argv[1]); seed=int(sys.argv[2]); par=int(sys.argv[3])
    J=jobs()
    ks=sorted(J,key=lambda k:-(comb(k[3],k[4])))
    if len(sys.argv)>4 and sys.argv[4]=='rev': ks=ks[::-1]
    print(len(ks),'jobs',flush=True)
    with Pool(par) as P:
        for key,base,v,out in P.imap_unordered(run,[(k,secs,seed) for k in ks]):
            gain=v-base
            flag=''
            for (n,w,i,val,need) in J[key]:
                if gain>need: flag+=f' RECORD A({n},4,{w}) +{gain-need}'
            print(key,base,v,'gain',gain,J[key],flag,out,flush=True)
