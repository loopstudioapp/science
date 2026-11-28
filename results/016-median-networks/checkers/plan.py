# Proposes a wire partition for sncheck (soundness does not depend on this file).
import sys,re,math
import numpy as np
def parse(fn):
    s=open(fn).read()
    return [(int(a),int(b)) for a,b in re.findall(r'[\(\[]\s*(\d+)\s*,\s*(\d+)\s*[\)\]]',s)]
def split(net,blk):
    cont=set(); pre={}; 
    for a,b in net:
        if blk[a]==blk[b] and a not in cont and b not in cont: pre.setdefault(blk[a],[]).append((a,b))
        else: cont.add(a); cont.add(b)
    return pre
def count(wires,comps):
    m=len(wires); loc={w:i for i,w in enumerate(wires)}
    x=np.arange(1<<m,dtype=np.int64)
    for a,b in comps:
        a=loc[a];b=loc[b]
        sw=((x>>a)&1)&(1-((x>>b)&1))
        x=x^((sw<<a)|(sw<<b))
    return len(np.unique(x))
def plan(net,n,MAXB=22):
    best=None
    for k in range(1,8):
        lvl=[0]*n; par=list(range(n))
        def f(x):
            while par[x]!=x: par[x]=par[par[x]]; x=par[x]
            return x
        for a,b in net:
            d=max(lvl[a],lvl[b])
            if d<k:
                lvl[a]=lvl[b]=d+1
                par[f(a)]=f(b)
            else:
                lvl[a]=lvl[b]=max(d,k)+1  # block further
        groups={}
        for w in range(n): groups.setdefault(f(w),[]).append(w)
        G=list(groups.values())
        if max(len(g) for g in G)>MAXB: break
        blk={}
        for i,g in enumerate(G):
            for w in g: blk[w]=i
        pre=split(net,blk)
        lp=sum(math.log10(count(g,pre.get(i,[]))) for i,g in enumerate(G))
        # greedy merge
        improved=True
        while improved:
            improved=False
            pre=split(net,blk)
            cont=set(); cands=set()
            for a,b in net:
                if blk[a]!=blk[b] or a in cont or b in cont:
                    if a not in cont and b not in cont and blk[a]!=blk[b]:
                        cands.add((min(blk[a],blk[b]),max(blk[a],blk[b])))
                    cont.add(a); cont.add(b)
            cnt={i:count(g,pre.get(i,[])) for i,g in enumerate(G) if g}
            bestm=None
            for i,j in cands:
                if len(G[i])+len(G[j])>MAXB: continue
                nb=dict(blk)
                for w in G[j]: nb[w]=i
                p2=split(net,nb)
                c=count(G[i]+G[j],p2.get(i,[]))
                delta=math.log10(c)-math.log10(cnt[i])-math.log10(cnt[j])
                if bestm is None or delta<bestm[0]: bestm=(delta,i,j)
            if bestm and bestm[0]<-1e-9:
                _,i,j=bestm
                for w in G[j]: blk[w]=i
                G[i]=G[i]+G[j]; G[j]=[]
                lp+=bestm[0]; improved=True
        if best is None or lp<best[0]: best=(lp,[g for g in G if g])
    return best
if __name__=='__main__':
    net=parse(sys.argv[1]); n=int(sys.argv[2]) if len(sys.argv)>2 else max(max(c) for c in net)+1
    lp,G=plan(net,n)
    print('log10 patterns',round(lp,3),file=sys.stderr)
    for g in G: print(' '.join(map(str,g)))
