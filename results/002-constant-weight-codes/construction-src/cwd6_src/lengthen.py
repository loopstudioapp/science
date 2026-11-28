#!/usr/bin/env python3
# lengthen.py codefile n w d : add a new point n; find max set of (w-1)-sets Q s.t. {n}uQ compatible.
import sys, itertools, random
fn,n,w,d=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4])
mi=w-d//2
code=[tuple(sorted(map(int,l.split()))) for l in open(fn) if l.strip()]
t=mi+1  # forbidden intersection size; covered t-sets
cov=set()
for W in code:
    for T in itertools.combinations(W,t): cov.add(T)
# new word {x}uQ vs old W: |Q∩W|<=mi  -> Q contains no covered (mi+1)-set
valid=[]
for Q in itertools.combinations(range(n),w-1):
    if all(T not in cov for T in itertools.combinations(Q,t)): valid.append(Q)
print("valid Q",len(valid),file=sys.stderr)
# conflicts between new words: |Q∩Q'| <= mi-1
best=[]
for rep in range(200):
    random.shuffle(valid); used=set(); sel=[]
    for Q in valid:
        if all(T not in used for T in itertools.combinations(Q,mi)):
            sel.append(Q); used.update(itertools.combinations(Q,mi))
    if len(sel)>len(best): best=sel
print("added",len(best),"total",len(code)+len(best),file=sys.stderr)
for W in code: print(' '.join(map(str,W)))
for Q in best: print(' '.join(map(str,Q+(n,))))
