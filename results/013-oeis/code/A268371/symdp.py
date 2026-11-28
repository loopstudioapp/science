# Generic frontier DP: count nonempty subsets S of an a x b grid with g(S)=S (g a grid symmetry
# generating a cyclic group of order k) whose union is edge-connected.  Works on the quotient graph
# with Z_k voltages: S connected <=> quotient set connected and some cycle has nonzero voltage
# (orbits smaller than k give self-loops), or k=1.
import sys
from functools import lru_cache

def symmetry(kind,a,b):
    if kind=='id': return (lambda x,y:(x,y)),1
    if kind=='v': return (lambda x,y:(a-1-x,y)),2
    if kind=='h': return (lambda x,y:(x,b-1-y)),2
    if kind=='r180': return (lambda x,y:(a-1-x,b-1-y)),2
    if kind=='r90':
        assert a==b; return (lambda x,y:(a-1-y,x)),4
    if kind=='d':
        assert a==b; return (lambda x,y:(y,x)),2
    raise ValueError

def quotient(kind,a,b):
    g,k=symmetry(kind,a,b)
    cid=lambda x,y:y*a+x
    rep={}; expo={}; osize={}
    for y in range(b):
        for x in range(a):
            c=cid(x,y)
            if c in rep: continue
            orb=[(x,y)]; p=(x,y)
            while True:
                p=g(*p)
                if p==(x,y): break
                orb.append(p)
            r=min(cid(*q) for q in orb)
            # exponents relative to rep
            rx,ry=r%a,r//a
            q=(rx,ry); i=0
            while True:
                cc=cid(*q)
                if cc not in rep: rep[cc]=r; expo[cc]=i
                q=g(*q); i+=1
                if q==(rx,ry): break
            osize[r]=len(orb)
    reps=sorted(set(rep.values()))
    idx={r:i for i,r in enumerate(reps)}
    edges=set()
    for y in range(b):
        for x in range(a):
            c=cid(x,y)
            for dx,dy in ((1,0),(0,1),(-1,0),(0,-1)):
                X,Y=x+dx,y+dy
                if 0<=X<a and 0<=Y<b:
                    d=cid(X,Y)
                    r,s=idx[rep[c]],idx[rep[d]]
                    w=(expo[d]-expo[c])%k
                    if r==s:
                        if w: edges.add((r,r,w))
                    else:
                        edges.add((r,s,w)); edges.add((s,r,(-w)%k))
    selfloop=[False]*len(reps)
    for r in reps:
        if osize[r]<k: selfloop[idx[r]]=True
    for (r,s,w) in edges:
        if r==s: selfloop[r]=True
    nb=[[] for _ in reps]
    for (r,s,w) in edges:
        if r!=s: nb[r].append((s,w))
    return len(reps),nb,selfloop,k

def count(kind,a,b):
    if a<=0 or b<=0: return 0
    V,nb,selfloop,k=quotient(kind,a,b)
    last=[max([v]+[u for u,_ in nb[v]]) for v in range(V)]
    front=[]   # list of vertex ids in frontier (processed, last>t)
    # state: (entries tuple (0 or (lab,pot)), twist tuple per label, done)
    states={((),(),0):1}
    for t in range(V):
        new={}
        nbf=[(front.index(u),w) for u,w in nb[t] if u<t]  # w: voltage t->u
        newfront=front+[t]
        keep=[i for i,u in enumerate(newfront) if last[u]>t]
        for (ent,tw,done),cnt in states.items():
            # option empty
            e2=ent+(0,)
            res=finish(e2,tw,done,keep,k)
            if res is not None: new[res]=new.get(res,0)+cnt
            if done: continue
            # option occupied: union-find over labels
            nl=len(tw)
            par=list(range(nl+1)); off=[0]*(nl+1)  # off: pot(label root frame) shift
            twl=list(tw)+[selfloop[t]]
            def find(x):
                # returns root, offset such that pot_in_root_frame = pot_in_x_frame + offset
                o=0
                while par[x]!=x:
                    o+=off[x]; x=par[x]
                return x,o%k
            # v gets label nl with pot 0
            for (i,w) in nbf:
                e=ent[i]
                if e==0: continue
                lu,pu=e
                # pot(v) = pot(u)+ (-w) since w is t->u voltage: pot(u)=pot(v)+w
                ru,ou=find(lu); rv,ov=find(nl)
                pu_root=(pu+ou)%k; pv_root=(0+ov)%k
                if ru==rv:
                    if (pv_root+w)%k!=pu_root: twl[ru]=True  # inconsistent cycle
                else:
                    # attach ru under rv: need pot_rv(u) such that pot_rv(u)=pot_rv(v)+w
                    # pot_rv(x)=pot_ru(x)+d ; d = pv_root + w - pu_root
                    d=(pv_root+w-pu_root)%k
                    par[ru]=rv; off[ru]=d
                    twl[rv]=twl[rv] or twl[ru]
            ent2=[]
            for e in ent:
                if e==0: ent2.append(0)
                else:
                    r,o=find(e[0]); ent2.append((r,(e[1]+o)%k))
            r,o=find(nl); ent2.append((r,o))
            res=finish(tuple(ent2),tuple(twl[find(i)[0]] for i in range(nl+1)),done,keep,k,remap=True)
            if res is not None: new[res]=new.get(res,0)+cnt
        states=new
        front=[newfront[i] for i in keep]
    return sum(c for (e,tw,d),c in states.items() if d)

def finish(ent,tw,done,keep,k,remap=False):
    # ent: entries over newfront; tw: twist flag indexed by label (labels may be non-canonical)
    kept=set(keep)
    labs_kept=set(ent[i][0] for i in keep if ent[i]!=0)
    labs_all=set(e[0] for e in ent if e!=0)
    closed=labs_all-labs_kept
    if closed:
        if len(closed)>1 or labs_kept: return None
        (L,)=closed
        if k>1 and not tw[L]: return None
        if done: return None
        return ((0,)*len(keep),(),1)
    # canonical relabel + potential normalisation
    m={}; base={}; out=[]; twn=[]
    for i in keep:
        e=ent[i]
        if e==0: out.append(0); continue
        L,p=e
        if L not in m:
            m[L]=len(m); base[L]=p; twn.append(tw[L])
        nl=m[L]
        out.append((nl,0 if tw[L] else (p-base[L])%k))
    return (tuple(out),tuple(twn),done)

if __name__=='__main__':
    kind=sys.argv[1]; a=int(sys.argv[2]); b=int(sys.argv[3])
    print(count(kind,a,b))
