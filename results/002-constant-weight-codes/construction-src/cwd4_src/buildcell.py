import sys,os,json
sys.path.insert(0,'/home/user/cwd4'); sys.path.insert(0,'/home/user/cwd4/src')
import allparts as AP
import race_terms as RT
from pkcol import colex
def load_any(name,n,w):
    if name.startswith('COMP:'):
        full=(1<<n)-1
        return [[full^m for m in g] for g in load_any(name[5:],n,n-w)]
    if name.endswith('.col'):
        cl={}
        for m,l in zip(colex(n,w),open(name)):
            c=int(l)
            if c>=0: cl.setdefault(c,[]).append(m)
        return sorted(cl.values(),key=len,reverse=True)
    if name=='t':
        return RT.get_partition(n,w,'x')  # trivial handled by ew<=2
    return RT.get_partition(n,w,name)
def build(n,w,n1,overrides,outfn):
    """overrides: {i:(nameA,nameB)}; returns code list and per-term sizes"""
    n2=n-n1
    v,(a,b,T)=AP.cell(n,w)
    assert (a,b)==(n1,n2),(a,b)
    # recompute IS selection with overrides values
    code=[];sizes={}
    vals=list(T); src={}
    for i in range(w+1):
        if i>n1 or w-i>n2: continue
        if i in overrides: fa,fb=overrides[i]
        else:
            bv,ff=AP.tval(n1,i,n2,w-i)
            if ff is None: continue
            fa,fb=ff
        A=load_any(fa,n1,i); B=load_any(fb,n2,w-i)
        vals[i]=sum(len(x)*len(y) for x,y in zip(A,B)); src[i]=(A,B)
    dp=[0]*(len(vals)+2)
    for k in range(len(vals)): dp[k+2]=max(dp[k+1],dp[k]+vals[k])
    sel=[];k=len(vals)-1
    while k>=0:
        if dp[k+2]==dp[k+1]: k-=1
        else: sel.append(k); k-=2
    for i in sorted(sel):
        A,B=src[i]
        for x,y in zip(A,B):
            for p in x:
                for q in y: code.append(p|(q<<n1))
    with open(outfn,'w') as f:
        for c in code: f.write(f"{c:x}\n")
    return len(code),sorted(sel),vals
if __name__=='__main__':
    n,w,n1=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]); out=sys.argv[4]
    ov={}
    for a in sys.argv[5:]:
        i,fa,fb=a.split("@"); ov[int(i)]=(fa,fb)
    print(build(n,w,n1,ov,out))
