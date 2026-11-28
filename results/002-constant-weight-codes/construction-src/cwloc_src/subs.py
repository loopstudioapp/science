#!/usr/bin/env python3
# sample subgroups of a permutation group given by an element file (all elements) ; output subgroup files
# usage: subs.py bigfile n lo hi maxcount outprefix [seed]
import sys,random
fn,n,lo,hi,maxc,pref=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4]),int(sys.argv[5]),sys.argv[6]
random.seed(int(sys.argv[7]) if len(sys.argv)>7 else 1)
E=[tuple(map(int,l.split())) for l in open(fn)]
I=tuple(range(n))
def mul(a,b): return tuple(a[b[x]] for x in range(n))  # a after b
def order(a):
    k=1; x=a
    while x!=I: x=mul(a,x); k+=1
    return k
def closure(gens,limit):
    els=[I]; seen={I}; i=0
    while i<len(els):
        a=els[i]; i+=1
        for g in gens:
            c=mul(g,a)
            if c not in seen:
                seen.add(c); els.append(c)
                if len(els)>limit: return None
    return els
def orbits(els):
    seen=set(); L=[]
    for x in range(n):
        if x in seen: continue
        o={e[x] for e in els}; seen|=o; L.append(len(o))
    return tuple(sorted(L))
sigs={}; out=0; tries=0
ords={}
while out<maxc and tries<20000:
    tries+=1
    a=random.choice(E)
    if random.random()<0.3: gens=[a]
    else:
        b=random.choice(E); gens=[a,b]
    H=closure(gens,hi)
    if H is None or len(H)<lo: continue
    # element order profile
    prof={}
    for h in H:
        o=order(h); prof[o]=prof.get(o,0)+1
    sig=(len(H),orbits(H),tuple(sorted(prof.items())))
    if sig in sigs: continue
    sigs[sig]=1
    fnm=f"{pref}_{out}.txt"
    with open(fnm,'w') as f:
        for h in H: f.write(' '.join(map(str,h))+'\n')
    print(fnm,len(H),'orbits',sig[1],'orders',sig[2])
    out+=1
