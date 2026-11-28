# Method 2: count nonempty g-invariant edge-connected subsets of an a x b grid by a frontier DP on
# the actual grid cells (no quotient, no voltages): orbits of <g> are decided one at a time
# (all cells of an orbit get the same occupancy) and plain connectivity partitions of the
# lifted frontier cells are tracked.
import sys
def symmetry(kind,a,b):
    if kind=='id': return lambda x,y:(x,y)
    if kind=='v': return lambda x,y:(a-1-x,y)
    if kind=='h': return lambda x,y:(x,b-1-y)
    if kind=='r180': return lambda x,y:(a-1-x,b-1-y)
    if kind=='r90': return lambda x,y:(a-1-y,x)
    if kind=='r270': return lambda x,y:(y,a-1-x)
    if kind=='d': return lambda x,y:(y,x)
    if kind=='ad': return lambda x,y:(a-1-y,a-1-x)
def count(kind,a,b):
    if a<=0 or b<=0: return 0
    g=symmetry(kind,a,b)
    cells=[(x,y) for y in range(b) for x in range(a)]
    orb={}; orbits=[]
    for c in cells:
        if c in orb: continue
        o=[c]; p=g(*c)
        while p!=c: o.append(p); p=g(*p)
        for q in o: orb[q]=len(orbits)
        orbits.append(o)
    # order orbits by their min row-major index
    key=lambda o: min(y*a+x for x,y in o)
    orbits.sort(key=key)
    pos={}
    for i,o in enumerate(orbits):
        for q in o: pos[q]=i
    def nbrs(c):
        x,y=c
        for q in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
            if 0<=q[0]<a and 0<=q[1]<b: yield q
    last={c:max([pos[c]]+[pos[q] for q in nbrs(c)]) for c in cells}
    front=[]  # list of cells
    states={((),0):1}  # (labels tuple over front, 0=empty else label>=1), done
    for t,o in enumerate(orbits):
        newfront=front+o
        fidx={c:i for i,c in enumerate(newfront)}
        keep=[i for i,c in enumerate(newfront) if last[c]>t]
        new={}
        for (lab,done),cnt in states.items():
            for occ in (0,1):
                if occ and done: continue
                L=list(lab)
                if not occ:
                    L+= [0]*len(o)
                else:
                    base=max(L+[0])+1
                    L+= list(range(base,base+len(o)))
                    # union over edges from orbit cells to occupied front cells and within orbit
                    par={}
                    def f(x):
                        while par.get(x,x)!=x: x=par[x]
                        return x
                    for c in o:
                        for q in nbrs(c):
                            j=fidx.get(q)
                            if j is None: continue
                            if L[j]==0: continue
                            u,v=f(L[j]),f(L[fidx[c]])
                            if u!=v: par[max(u,v)]=min(u,v)
                    L=[f(x) if x else 0 for x in L]
                # close components
                kept=set(L[i] for i in keep if L[i])
                allL=set(x for x in L if x)
                closed=allL-kept
                nd=done
                if closed:
                    if len(closed)>1 or kept or done: continue
                    nd=1
                m={}; out=[]
                for i in keep:
                    x=L[i]
                    if x==0: out.append(0)
                    else:
                        if x not in m: m[x]=len(m)+1
                        out.append(m[x])
                s=(tuple(out),nd)
                new[s]=new.get(s,0)+cnt
        states=new
        front=[newfront[i] for i in keep]
    return sum(c for (l,d),c in states.items() if d)
if __name__=='__main__':
    print(count(sys.argv[1],int(sys.argv[2]),int(sys.argv[3])))
