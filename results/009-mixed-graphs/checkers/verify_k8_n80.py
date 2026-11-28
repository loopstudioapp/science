# Self-contained rebuild + check of a (1,1)-mixed graph of order 80 and diameter 8.
# Vertex set: {0,1,2,3} x AGL(1,5), AGL(1,5) = maps x -> a*x+b on Z_5 (a in Z_5^*, b in Z_5),
# product g*h = "apply g, then h":  (a,b)*(c,d) = (c*a, c*b+d)  (mod 5).
# Undirected edges: (0,g)~(0,g*s0), (1,g)~(1,g*s1), (2,g)~(3,g*x)
# Arcs: (0,g)->(2,g), (2,g)->(1,g), (1,g)->(3,g*y), (3,g)->(0,g)
# with s0=(4,0) [x->-x], s1=(4,1) [x->-x+1], x=(1,2) [x->x+2], y=(2,1) [x->2x+1].
from collections import deque, Counter
p=5
def mul(g,h): return ((h[0]*g[0])%p, (h[0]*g[1]+h[1])%p)
G=[(a,b) for a in range(1,p) for b in range(p)]
s0,s1,x,y=(4,0),(4,1),(1,2),(2,1)
V=[(v,g) for v in range(4) for g in G]
E=set(); A=set()
for g in G:
    for e in (((0,g),(0,mul(g,s0))), ((1,g),(1,mul(g,s1))), ((2,g),(3,mul(g,x)))):
        assert e[0]!=e[1]; E.add(frozenset(e))
    for a in (((0,g),(2,g)), ((2,g),(1,g)), ((1,g),(3,mul(g,y))), ((3,g),(0,g))):
        assert a[0]!=a[1] and a not in A; A.add(a)
assert len(E)==40 and len(A)==80
for (u,w) in A: assert (w,u) not in A and frozenset((u,w)) not in E   # no digons, no arc parallel to an edge
ud=Counter(v for e in E for v in e); od=Counter(u for u,w in A); idg=Counter(w for u,w in A)
assert all(ud[v]==1 and od[v]==1 and idg[v]==1 for v in V)            # totally (1,1)-regular
adj={v:[] for v in V}
for e in E: u,w=tuple(e); adj[u].append(w); adj[w].append(u)
for u,w in A: adj[u].append(w)
diam=0
for s in V:
    d={s:0}; q=deque([s])
    while q:
        u=q.popleft()
        for w in adj[u]:
            if w not in d: d[w]=d[u]+1; q.append(w)
    assert len(d)==len(V); diam=max(diam,max(d.values()))
print("order",len(V),"edges",len(E),"arcs",len(A),"diameter",diam)
assert diam==8
