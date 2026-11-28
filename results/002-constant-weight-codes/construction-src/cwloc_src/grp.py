#!/usr/bin/env python3
# usage: grp.py n spec... > file ; outputs all group elements (identity first)
# specs: cyc:L1,L2,..  (one perm with cycles of given lengths on consecutive points starting at offset 0)
#        aff:q:a  (x->a*x and x->x+1 on GF(q), q prime or 32 or 27; points offset)
#        psl:q  (PSL(2,q) on q+1 points), pgl:q, frob:q (field automorphism on AG/PG points)
#        mul:q:a (x->a x only), add:q (x->x+1 only)  ; prefix with @off= to shift points
import sys, itertools
n=int(sys.argv[1]); specs=sys.argv[2:]
LIMIT=200000
class GF:
    def __init__(s,q):
        s.q=q
        if q in (2,3,5,7,11,13,17,19,23,29,31,37,41,43):
            s.p=q; s.k=1
            s.add=lambda a,b:(a+b)%q; s.mul=lambda a,b:(a*b)%q
            s.frob=lambda a:a
        else:
            if q==32: p,k,poly=2,5,[1,0,1,0,0]  # x^5 = x^2+1 -> coeffs of 1,x,x^2,x^3,x^4
            elif q==27: p,k,poly=3,3,[2,1,0]
            elif q==16: p,k,poly=2,4,[1,1,0,0]
            elif q==25: p,k,poly=5,2,[3,1] # x^2 = x+3 ?
            elif q==9: p,k,poly=3,2,[1,2]
            else: raise Exception(q)
            s.p,s.k=p,k
            def tov(a): return [(a//p**i)%p for i in range(k)]
            def toi(v): return sum(c*p**i for i,c in enumerate(v))
            def mul(a,b):
                A=tov(a);Bv=tov(b); r=[0]*(2*k)
                for i in range(k):
                    for j in range(k): r[i+j]=(r[i+j]+A[i]*Bv[j])%p
                for t in range(2*k-1,k-1,-1):
                    c=r[t]
                    if c:
                        r[t]=0
                        for i in range(k): r[t-k+i]=(r[t-k+i]+c*poly[i])%p
                return toi(r[:k])
            s.add=lambda a,b: toi([(x+y)%p for x,y in zip(tov(a),tov(b))])
            M=[[mul(a,b) for b in range(q)] for a in range(q)]
            s.mul=lambda a,b:M[a][b]
            s.frob=lambda a:M[M[a][a]][a] if p==3 else M[a][a]
        # check field: multiplicative group cyclic of order q-1
        s.inv={}
        for a in range(1,q):
            for b in range(1,q):
                if s.mul(a,b)==1: s.inv[a]=b
        assert len(s.inv)==q-1, "not a field"
        # primitive element
        for g in range(2 if q>2 else 1,q):
            x=1; o=0
            while True:
                x=s.mul(x,g); o+=1
                if x==1: break
            if o==q-1: s.prim=g; break
def perm_from(f,off,m):
    p=list(range(n))
    for x in range(m): p[off+x]=off+f(x)
    return p
gens=[]
for sp in specs:
    off=0
    if sp.startswith('@'):
        o,sp=sp.split(':',1); off=int(o[1:])
    t=sp.split(':')
    if t[0]=='cyc':
        p=list(range(n)); s=off
        for L in map(int,t[1].split(',')):
            for i in range(L): p[s+i]=s+(i+1)%L
            s+=L
        gens.append(p)
    elif t[0]=='prod':  # Z_a x Z_b on a*b grid at offset
        a,b=int(t[1]),int(t[2])
        p=list(range(n)); r=list(range(n))
        for i in range(a):
            for j in range(b):
                p[off+i*b+j]=off+((i+1)%a)*b+j; r[off+i*b+j]=off+i*b+(j+1)%b
        gens.append(p); gens.append(r)
    elif t[0]=='trans':  # translations of GF(2)^k
        q=int(t[1])
        k=q.bit_length()-1
        for i in range(k): gens.append(perm_from(lambda x,i=i:x^(1<<i),off,q))
    elif t[0]=='affz':  # x->x+1, x->m x mod N on points off..off+N-1
        N=int(t[1]); m=int(t[2])
        gens.append(perm_from(lambda x:(x+1)%N,off,N))
        if m!=1: gens.append(perm_from(lambda x:(m*x)%N,off,N))
    elif t[0]=='perm':  # explicit image list
        gens.append([int(x) for x in t[1].split(',')])
    elif t[0] in ('aff','mul','add','frob','affsub'):
        q=int(t[1]); F=GF(q)
        if t[0] in ('aff','add'): gens.append(perm_from(lambda x:F.add(x,1),off,q))
        if t[0] in ('aff','mul','affsub'):
            a=F.prim
            if len(t)>2:  # power of primitive
                e=int(t[2]); a=1
                for _ in range(e): a=F.mul(a,F.prim)
            gens.append(perm_from(lambda x:F.mul(a,x),off,q))
        if t[0]=='affsub': gens.append(perm_from(lambda x:F.add(x,1),off,q))
        if t[0]=='frob': gens.append(perm_from(F.frob,off,q))
    elif t[0] in ('psl','pgl','pgam','psltrans'):
        q=int(t[1]); F=GF(q); INF=q
        def mob(a,b,c,dd):
            def f(x):
                if x==INF: return INF if c==0 else F.mul(a,F.inv[c])
                num=F.add(F.mul(a,x),b); den=F.add(F.mul(c,x),dd)
                if den==0: return INF
                return F.mul(num,F.inv[den])
            return f
        g=F.prim
        if t[0]=='psl':
            sq = F.mul(g,g) if q%2 else g
            gens.append(perm_from(mob(sq,0,0,1),off,q+1))
        else:
            gens.append(perm_from(mob(g,0,0,1),off,q+1))
        gens.append(perm_from(mob(1,1,0,1),off,q+1))
        gens.append(perm_from(mob(0,1,q-1 if F.k==1 else F.add(0,0) ,0) if False else mob(0,1,1,0),off,q+1))  # x->1/x (det -1)
        if t[0]=='psl' and q%2==1:
            # x-> -1/x has det 1
            m1 = [x for x in range(q) if F.add(x,1)==0][0]
            gens[-1]=perm_from(mob(0,m1,1,0),off,q+1)
        if t[0]=='pgam': gens.append(perm_from(lambda x: INF if x==INF else F.frob(x),off,q+1))
    else: raise Exception(sp)
# closure
I=tuple(range(n)); els=[I]; seen={I}
gens=[tuple(g) for g in gens]
for g in gens: assert sorted(g)==list(range(n)), g
i=0
while i<len(els):
    a=els[i]; i+=1
    for g in gens:
        c=tuple(g[a[x]] for x in range(n))
        if c not in seen:
            seen.add(c); els.append(c)
            if len(els)>LIMIT: sys.exit("too big")
sys.stderr.write(f"group order {len(els)}\n")
for e in els: print(' '.join(map(str,e)))
