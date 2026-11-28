import sys
sys.path.insert(0,'.')
from symdp import symmetry, count
def brute(kind,a,b):
    g,k=symmetry(kind,a,b); seen=set(); orbs=[]
    for y in range(b):
        for x in range(a):
            if (x,y) in seen: continue
            o=[(x,y)]; p=g(x,y)
            while p!=(x,y): o.append(p); p=g(*p)
            seen.update(o); orbs.append(o)
    tot=0; n=len(orbs)
    for m in range(1,1<<n):
        S=set()
        for i in range(n):
            if m>>i&1: S.update(orbs[i])
        st=[next(iter(S))]; vis={st[0]}
        while st:
            x,y=st.pop()
            for q in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
                if q in S and q not in vis: vis.add(q); st.append(q)
        tot+= len(vis)==len(S)
    return tot
for kind,a,b in [('r90',5,5),('d',5,5),('r90',6,6),('r180',5,5),('v',5,5),('r180',4,5),('r180',5,4),('d',6,6),('r90',7,7)]:
    print(kind,a,b,brute(kind,a,b),count(kind,a,b),flush=True)
