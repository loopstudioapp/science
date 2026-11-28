#!/usr/bin/env python3
"""Generate a permutation group on n points (element list) from a random recipe.
usage: gen_group.py n seed outfile [cap]  -> prints recipe description"""
import sys, random
n=int(sys.argv[1]); seed=int(sys.argv[2]); out=sys.argv[3]; cap=int(sys.argv[4]) if len(sys.argv)>4 else 3000
rng=random.Random(seed)
def closure(gens):
    idt=tuple(range(n)); S={idt}; frontier=[idt]
    while frontier:
        nf=[]
        for g in frontier:
            for h in gens:
                c=tuple(h[g[i]] for i in range(n))
                if c not in S:
                    S.add(c); nf.append(c)
                    if len(S)>cap: return None
        frontier=nf
    return S
def isprime(p): return p>1 and all(p%k for k in range(2,int(p**.5)+1))

def gfield(q):
    # returns (elements as ints 0..q-1, add, mul) for prime power q via polynomial basis
    p=next(k for k in range(2,q+1) if q%k==0); k=0; t=q
    while t>1: t//=p; k+=1
    if k==1:
        return p,(lambda a,b:(a+b)%p),(lambda a,b:(a*b)%p)
    def digits(a): return [(a//p**i)%p for i in range(k)]
    def num(ds): return sum(d*p**i for i,d in enumerate(ds))
    # find monic irreducible of degree k: x^k + c
    import itertools
    for cs in itertools.product(range(p),repeat=k):
        poly=list(cs)  # x^k = -sum cs_i x^i
        def mulp(a,b):
            A=digits(a);B=digits(b);r=[0]*(2*k-1)
            for i in range(k):
                for j in range(k): r[i+j]=(r[i+j]+A[i]*B[j])%p
            for dgr in range(2*k-2,k-1,-1):
                c=r[dgr]
                if c:
                    r[dgr]=0
                    for i in range(k): r[dgr-k+i]=(r[dgr-k+i]-c*poly[i])%p
            return num(r[:k])
        # irreducible iff multiplicative group cyclic of order q-1 has an element of order q-1 and no zero divisors
        ok=True
        for a in range(1,q):
            for b in range(1,q):
                if mulp(a,b)==0: ok=False;break
            if not ok: break
        if ok:
            addp=lambda a,b:num([(x+y)%p for x,y in zip(digits(a),digits(b))])
            return p,addp,mulp
    raise Exception
def field_recipe():
    qs=[q for q in [5,7,8,9,11,13,16,17,19,23,25,27] if q<=n]
    close=[q for q in qs if n-q<=4]
    q=rng.choice(close if (close and rng.random()<0.8) else qs); pr,add,mul=gfield(q)
    inv={a:b for a in range(1,q) for b in range(1,q) if mul(a,b)==1}
    proj = rng.random()<0.5 and q+1<=n
    m = q+1 if proj else q; f=n-m
    gens=[]
    # translation (by 1, or an additive generator)
    tr=list(range(n))
    for x in range(q): tr[x]=add(x,1)
    gens.append(tuple(tr))
    if rng.random()<0.5 and q!=pr:
        tr2=list(range(n))
        b=rng.randrange(1,q)
        for x in range(q): tr2[x]=add(x,b)
        gens.append(tuple(tr2))
    if rng.random()<0.8:
        a=rng.randrange(2,q) if q>2 else 1
        e=rng.choice([1,1,2,3])
        aa=1
        for _ in range(e): aa=mul(aa,a)
        g=list(range(n))
        for x in range(q): g[x]=mul(aa,x)
        gens.append(tuple(g))
    if proj and rng.random()<0.6:
        g=list(range(n)); INF=q
        for x in range(q): g[x]= INF if x==0 else (q-1 if False else None)
        neg=lambda v: next(y for y in range(q) if add(v,y)==0)
        for x in range(1,q): g[x]=neg(inv[x])
        g[0]=INF; g[INF]=0
        gens.append(tuple(g))
    if q!=pr and rng.random()<0.3:
        g=list(range(n))
        for x in range(q):
            y=1
            for _ in range(pr): y=mul(y,x)
            g[x]=y
        gens.append(tuple(g))
    if f>=2 and rng.random()<0.3:
        g=list(range(n))
        for i in range(m,n): g[i]=m+((i-m+1)%f)
        gens.append(tuple(g))
    return f'field q={q} proj={proj} f={f} ngens={len(gens)}',gens


def cyc1_recipe():
    # single permutation: k cycles of length m (or divisors of m) + fixed points  (Brouwer-table "cycle m" style)
    m=rng.choice([3,4,5,6,7,8,9,10,11,12,13,14,15,16,18,20,21,22,24,26])
    if m>n: return None
    divs=[x for x in range(1,m) if m%x==0]
    parts=[]; rem=n
    kmax=rem//m; k=rng.randint(1,kmax) if kmax>=1 else 0
    if rng.random()<0.6: k=kmax
    parts=[m]*k; rem-=m*k
    while rem>0:
        c=rng.choice([x for x in divs if x<=rem]); parts.append(c); rem-=c
    pts=list(range(n)); g=list(range(n)); pos=0
    for c in parts:
        cyc=pts[pos:pos+c]; pos+=c
        for i in range(c): g[cyc[i]]=cyc[(i+1)%c]
    gens=[tuple(g)]; desc=f'cyc1 {sorted(parts,reverse=True)}'
    if rng.random()<0.25 and k>=1:
        # multiplier on all full m-cycles
        import math
        units=[a for a in range(2,m) if math.gcd(a,m)==1]
        if units:
            a=rng.choice(units); h=list(range(n)); pos=0
            for c in parts:
                if c==m:
                    for i in range(c): h[pos+i]=pos+(a*i)%m
                pos+=c
            gens.append(tuple(h)); desc+=f' mult={a}'
    return desc,gens

def recipe():
    r_=rng.random()
    if r_<0.55: return cyc1_recipe()
    if r_<0.7: return field_recipe()
    kind=rng.choice(['cyc','cyc','agl','psl','rand2','prod'])
    if kind=='cyc':
        f=rng.choice([0,0,1,1,2,3,4]); m_opts=[m for m in range(3,n-f+1) if (n-f)%m==0]
        if not m_opts: return None
        m=rng.choice(m_opts); k=(n-f)//m
        gens=[]
        p=list(range(n))
        for c in range(k):
            for i in range(m): p[c*m+i]=c*m+(i+1)%m
        gens.append(tuple(p))
        units=[a for a in range(2,m) if __import__('math').gcd(a,m)==1]
        desc=f'cyc m={m} k={k} f={f}'
        if units and rng.random()<0.7:
            a=rng.choice(units); q=list(range(n))
            for c in range(k):
                for i in range(m): q[c*m+i]=c*m+(a*i)%m
            gens.append(tuple(q)); desc+=f' mult={a}'
        if k>1 and rng.random()<0.5:
            s=list(range(n)); sh=rng.randrange(m)
            for c in range(k):
                for i in range(m): s[c*m+i]=((c+1)%k)*m+(i+sh*(c==k-1))%m
            gens.append(tuple(s)); desc+=' cycperm'
        if f>=2 and rng.random()<0.4:
            t=list(range(n)); t[n-1],t[n-2]=t[n-2],t[n-1]; # swap two fixed pts with an involution on cycles: x->-x
            for c in range(k):
                for i in range(m): t[c*m+i]=c*m+(-i)%m
            gens.append(tuple(t)); desc+=' inv'
        return desc,gens
    if kind=='agl':
        ps=[p for p in range(5,n+1) if isprime(p)]; p=rng.choice(ps); f=n-p
        units=list(range(1,p)); a=rng.choice(units)
        g1=list(range(n)); g2=list(range(n))
        for i in range(p): g1[i]=(i+1)%p; g2[i]=(a*i)%p
        gens=[tuple(g1),tuple(g2)]
        if f>=2 and rng.random()<0.3:
            g3=list(range(n)); 
            for i in range(p,n): g3[i]=p+((i-p+1)%f)
            gens.append(tuple(g3))
        return f'agl p={p} a={a} f={f}',gens
    if kind=='psl':
        ps=[p for p in range(5,n) if isprime(p) and p+1<=n]; p=rng.choice(ps); f=n-p-1
        inf=p
        def mob(a,b,c,d):
            g=list(range(n))
            for x in range(p+1):
                if x==inf: y = inf if c==0 else (a*pow(c,-1,p))%p
                else:
                    den=(c*x+d)%p
                    y=inf if den==0 else ((a*x+b)*pow(den,-1,p))%p
                g[x]=y
            return tuple(g)
        gens=[mob(1,1,0,1),mob(0,p-1,1,0)]
        if rng.random()<0.5: gens=[mob(1,1,0,1),mob(rng.randrange(2,p),0,0,1)]  # Borel subgroup
        return f'psl p={p} f={f}',gens
    if kind=='prod':
        # two disjoint blocks with cyclic actions
        a=rng.randrange(3,n-2); b=n-a
        g1=list(range(n)); g2=list(range(n))
        for i in range(a): g1[i]=(i+1)%a
        for i in range(b): g2[a+i]=a+(i+1)%b
        return f'prod {a}+{b}',[tuple(g1),tuple(g2)]
    # rand2: random permutation with few cycles, paired with a conjugate-ish
    ct=[]; rem=n
    while rem>0:
        c=rng.choice([1,2,3,4,5,6,7,8,9,10,11,12,13]); c=min(c,rem); ct.append(c); rem-=c
    pts=list(range(n)); rng.shuffle(pts); g=list(range(n)); pos=0
    for c in ct:
        cyc=pts[pos:pos+c]; pos+=c
        for i in range(c): g[cyc[i]]=cyc[(i+1)%c]
    return f'rand1 {ct}',[tuple(g)]
for attempt in range(200):
    r=recipe()
    if not r: continue
    desc,gens=r
    S=closure(gens)
    if S is None or len(S)<3: continue
    with open(out,'w') as f:
        f.write(f'{len(S)}\n')
        for g in S: f.write(' '.join(map(str,g))+'\n')
    print(desc,'|G|=',len(S)); break
