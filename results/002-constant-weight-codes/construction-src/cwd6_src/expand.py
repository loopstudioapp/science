#!/usr/bin/env python3
# expand Brouwer cwc file (orbit format or plain 0/1 list) -> support sets
import sys,re,os
REV=os.environ.get("REV")=="1"
L=[l.strip() for l in open(sys.argv[1]) if l.strip()]
gens=[];reps=[];n=None
mode='plain'
for l in L:
    if l.startswith('$'): mode='orbit'; continue
    if l.startswith('('):
        cyc=re.findall(r'\(([^)]*)\)',l); gens.append([list(map(int,c.split(','))) for c in cyc]); continue
    if l=='..': continue
    if set(l)<=set('01'): reps.append(l)
n=len(reps[0])
perms=[]
for g in gens:
    p=list(range(n))
    for c in g:
        for i in range(len(c)): p[c[i]]=c[(i+1)%len(c)]
    perms.append(p)
code=set()
for r in reps:
    s=frozenset((n-1-i if REV else i) for i,ch in enumerate(r) if ch=="1")
    st=[s];seen={s}
    while st:
        x=st.pop()
        for p in perms:
            y=frozenset(p[i] for i in x)
            if y not in seen: seen.add(y);st.append(y)
    code|=seen
for s in sorted(code,key=sorted): print(' '.join(map(str,sorted(s))))
print(len(code),n,file=sys.stderr)
