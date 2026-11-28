#!/usr/bin/env python3
# expand Brouwer cwc file formats into support sets (0-based), one per line
import sys,re
def parse(fn,n,rev=False):
    L=[l.strip() for l in open(fn) if l.strip()]
    words=[]
    if L[0].startswith('$BASE=16'):
        for l in L[1:]:
            v=int(l,16); words.append(frozenset(i for i in range(v.bit_length()) if v>>i&1))
        return words
    if L[0].startswith('$EXEC cycle'):
        parts=L[0].split()[2:]
        lens=[int(x) for x in parts] if parts else [n]
        perm=[0]*n; s=0
        for c in lens:
            for i in range(c): perm[s+i]=s+(i+1)%c
            s+=c
        gens=[perm]; reps=L[1:]
    elif L[0].startswith('$EXEC orbit'):
        i=1; gens=[]
        while L[i]!='..':
            p=list(range(n))
            for cyc in re.findall(r'\(([^)]*)\)',L[i]):
                c=[int(x) for x in cyc.split(',')]
                for k in range(len(c)): p[c[k]]=c[(k+1)%len(c)]
            gens.append(p); i+=1
        reps=L[i+1:]
    else:
        return [frozenset(j for j,ch in enumerate(l) if ch=='1') for l in L]
    out=set()
    for r in reps:
        st=[frozenset(j for j,ch in enumerate(r[::-1] if rev else r) if ch=='1')]
        seen=set(st)
        while st:
            x=st.pop()
            for g in gens:
                y=frozenset(g[j] for j in x)
                if y not in seen: seen.add(y); st.append(y)
        out|=seen
    return list(out)
if __name__=='__main__':
    fn,n=sys.argv[1],int(sys.argv[2])
    W=parse(fn,n,rev=open(fn).readline().startswith('$EXEC orbit'))
    for x in sorted(W, key=sorted): print(' '.join(map(str,sorted(x))))
