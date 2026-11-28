# Method 2 (independent implementation): numpy frontier DP over symmetry orbits, column-major order,
# compact frontier (no slot reuse), arithmetic modulo a prime. Returns residues of cumulative counts.
import numpy as np, sys
def group(n,t):
    I=lambda r,c:(r,c)
    H=lambda r,c:(r,n-1-c); V=lambda r,c:(n-1-r,c); D=lambda r,c:(c,r); AD=lambda r,c:(n-1-c,n-1-r)
    R2=lambda r,c:(n-1-r,n-1-c); R1=lambda r,c:(c,n-1-r)
    gens={0:[],1:[H],2:[H,V],3:[D],4:[D,AD],5:[R2],6:[R1],7:[D,R1]}[t]
    # close group as permutations of cells
    cells=[(r,c) for r in range(n) for c in range(n)]
    ident=tuple(cells); G={ident}; frontier=[ident]
    while frontier:
        nf=[]
        for g in frontier:
            for h in gens:
                ng=tuple(h(*g[i]) for i in range(len(cells)))  # h o g
                if ng not in G: G.add(ng); nf.append(ng)
        frontier=nf
    return cells,G
def orbitgraph(n,t):
    cells,G=group(n,t)
    idx={x:i for i,x in enumerate(cells)}
    orb={}
    for i,x in enumerate(cells):
        o=frozenset(g[i] for g in G)
        orb[x]=o
    reps={}
    for o in set(orb.values()):
        reps[o]=min(o,key=lambda rc:(rc[1],rc[0]))   # column-major representative
    order=sorted(set(orb.values()),key=(lambda o:(reps[o][0],-reps[o][1])) if t in (1,2,4,7) else (lambda o:(reps[o][1],reps[o][0])))
    pos={o:i for i,o in enumerate(order)}
    m=len(order); selfw=[0]*m; W={}
    for (r,c) in cells:
        for dr in (-1,0,1):
            for dc in (-1,0,1):
                if (dr,dc)==(0,0): continue
                R,C=r+dr,c+dc
                if 0<=R<n and 0<=C<n and (r,c)<(R,C):
                    a,b=pos[orb[(r,c)]],pos[orb[(R,C)]]
                    if a==b: selfw[a]+=1
                    else:
                        key=(min(a,b),max(a,b)); W[key]=W.get(key,0)+1
    return m,selfw,W
def count(n,t,kmax,p):
    if n==0: return [1]*(kmax+1)
    m,selfw,W=orbitgraph(n,t)
    nb=[dict() for _ in range(m)]
    for (a,b),w in W.items(): nb[a][b]=w; nb[b][a]=w
    lastn=[max([a]+list(nb[a].keys())) for a in range(m)]
    KP=kmax+1
    A=np.zeros((1,KP),dtype=np.int64); A[0,0]=1
    F=[]  # frontier list; vertex F[i] is bit i
    for v in range(m):
        f=len(F); size=1<<f
        add=np.full(size,selfw[v],dtype=np.int64)
        ar=np.arange(size,dtype=np.int64)
        for i,u in enumerate(F):
            if v in nb[u]: add+=nb[u][v]*((ar>>i)&1)
        B=np.zeros((2*size,KP),dtype=np.int64)
        B[:size]=A
        for a in range(KP):
            sel=np.nonzero(add==a)[0]
            if len(sel): B[size+sel,a:]=A[sel,:KP-a]
        A=B; F.append(v); del B
        # remove finished vertices (highest bit first so indices stay valid)
        rem=[i for i,u in enumerate(F) if lastn[u]<=v]
        for i in sorted(rem,reverse=True):
            f=len(F); A=A.reshape(1<<(f-1-i),2,1<<i,KP)
            A=(A[:,0]+A[:,1])%p
            A=A.reshape(1<<(f-1),KP); F.pop(i)
    assert len(F)==0
    tot=A[0]%p
    out=[];acc=0
    for x in tot: acc=(acc+int(x))%p; out.append(acc)
    return out
if __name__=='__main__':
    n,t,kmax,p=map(int,sys.argv[1:5])
    print(' '.join(map(str,count(n,t,kmax,p))))
