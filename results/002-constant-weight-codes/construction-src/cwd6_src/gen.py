#!/usr/bin/env python3
# gen.py family args... -> prints generators (one permutation per line)
import sys, random
def unit_of_order(m,k):
    from math import gcd
    us=[a for a in range(1,m) if gcd(a,m)==1]
    res=[]
    for a in us:
        x=a;o=1
        while x!=1: x=x*a%m;o+=1
        if o==k: res.append(a)
    return res
def out(gens,n):
    for g in gens:
        assert sorted(g)==list(range(n)),g
        print(' '.join(map(str,g)))
a=sys.argv[1:]
fam=a[0]
if fam=='agl':  # agl m k f [mult choice idx]: Z_m with x->x+1 and x->u x (u order k), f fixed points
    m,k,f=map(int,a[1:4]); idx=int(a[4]) if len(a)>4 else 0
    n=m+f; gens=[[ (x+1)%m if x<m else x for x in range(n)]]
    if k>1:
        us=unit_of_order(m,k); u=us[idx%len(us)]
        gens.append([ (u*x)%m if x<m else x for x in range(n)])
    out(gens,n)
elif fam=='mult':  # mult m k f : only x->u x (no translation), f fixed
    m,k,f=map(int,a[1:4]); idx=int(a[4]) if len(a)>4 else 0
    n=m+f; us=unit_of_order(m,k); u=us[idx%len(us)]
    out([[ (u*x)%m if x<m else x for x in range(n)]],n)
elif fam=='blk':  # blk m b k s f: b copies of Z_m, translation simultaneous, multiplier u order k, cyclic shift of copies if s, f fixed
    m,b,k,s,f=map(int,a[1:6]); idx=int(a[6]) if len(a)>6 else 0
    n=m*b+f
    g1=[ (x//m)*m+((x%m)+1)%m if x<m*b else x for x in range(n)]
    gens=[g1]
    if k>1:
        u=unit_of_order(m,k)[idx%len(unit_of_order(m,k))]
        gens.append([ (x//m)*m+((x%m)*u)%m if x<m*b else x for x in range(n)])
    if s:
        gens.append([ ((x//m+1)%b)*m+(x%m) if x<m*b else x for x in range(n)])
    out(gens,n)
elif fam=='pslsub':  # pslsub p seed ngen f: random elements of PGL(2,p) on p+1 points (inf=p), plus f fixed
    p,seed,ng,f=map(int,a[1:5]); random.seed(seed)
    n=p+1+f
    def mob(A,B,Cc,D):
        g=[]
        for x in range(p+1):
            if x==p: y = p if Cc==0 else A*pow(Cc,p-2,p)%p
            else:
                num=(A*x+B)%p; den=(Cc*x+D)%p
                y = p if den==0 else num*pow(den,p-2,p)%p
            g.append(y)
        return g+list(range(p+1,n))
    gens=[]
    for _ in range(ng):
        while True:
            A,B,Cc,D=[random.randrange(p) for _ in range(4)]
            if (A*D-B*Cc)%p: break
        gens.append(mob(A,B,Cc,D))
    out(gens,n)
elif fam=='perm': # perm n cyclestructure e.g. "19,19" product of cycles of these lengths, rest fixed
    n=int(a[1]); ls=list(map(int,a[2].split(',')))
    g=list(range(n));pos=0
    for L in ls:
        for i in range(L): g[pos+i]=pos+(i+1)%L
        pos+=L
    out([g],n)
