import sys, itertools
sys.path.insert(0,'.')
from symdp import symmetry, count
def brute(kind,a,b):
    g,k=symmetry(kind,a,b); cells=[(x,y) for y in range(b) for x in range(a)]; tot=0
    for m in range(1,1<<(a*b)):
        S={cells[i] for i in range(a*b) if m>>i&1}
        if {g(*c) for c in S}!=S: continue
        st=[next(iter(S))]; seen={st[0]}
        while st:
            x,y=st.pop()
            for q in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
                if q in S and q not in seen: seen.add(q); st.append(q)
        tot+= len(seen)==len(S)
    return tot
bad=0
for a in range(1,5):
    for b in range(1,5):
        if a*b>16: continue
        for kind in ['id','v','h','r180']+(['r90','d'] if a==b else []):
            x,y=brute(kind,a,b),count(kind,a,b)
            if x!=y: print('MISMATCH',kind,a,b,x,y); bad+=1
print('bad',bad)
