# Self-contained rebuild + check: bipartite totally (1,1)-regular mixed graph, order 64, diameter 8.
# Vertex set {0,1,2,3} x QD16, QD16 = <a,b | a^8=b^2=1, b a b = a^3>, element a^i b^e encoded (i,e);
# product (i,e)*(j,f) = (i + 3^e j mod 8, e+f mod 2).
# Edges: (0,g)~(0,g*b), (1,g)~(1,g*a^2 b), (2,g)~(3,g*a^2)
# Arcs:  (0,g)->(1,g), (1,g)->(2,g), (2,g)->(3,g*ab), (3,g)->(0,g)
from collections import deque, Counter
def mul(a,b):
    i,e=a; j,f=b
    return ((i + (3*j if e else j))%8, (e+f)%2)
G=[(i,e) for i in range(8) for e in (0,1)]
s,rs,r,r3=(0,1),(2,1),(2,0),(1,1)   # b, a^2 b, a^2, a b
V=[(v,g) for v in range(4) for g in G]
E=set(); A=set()
for g in G:
    for e in (((0,g),(0,mul(g,s))), ((1,g),(1,mul(g,rs))), ((2,g),(3,mul(g,r)))):
        assert e[0]!=e[1]; E.add(frozenset(e))
    for a in (((0,g),(1,g)), ((1,g),(2,g)), ((2,g),(3,mul(g,r3))), ((3,g),(0,g))):
        assert a[0]!=a[1] and a not in A; A.add(a)
for (u,w) in A: assert (w,u) not in A and frozenset((u,w)) not in E
ud=Counter(v for e in E for v in e); od=Counter(u for u,w in A); idg=Counter(w for u,w in A)
assert all(ud[v]==1 and od[v]==1 and idg[v]==1 for v in V)
adj={v:[] for v in V}
for e in E: u,w=tuple(e); adj[u].append(w); adj[w].append(u)
for u,w in A: adj[u].append(w)
diam=0
for src in V:
    d={src:0}; q=deque([src])
    while q:
        u=q.popleft()
        for w in adj[u]:
            if w not in d: d[w]=d[u]+1; q.append(w)
    assert len(d)==len(V); diam=max(diam,max(d.values()))
# bipartiteness of underlying graph
col={V[0]:0}; q=deque([V[0]]); und={v:set() for v in V}
for u in V:
    for w in adj[u]: und[u].add(w); und[w].add(u)
bip=True
while q:
    u=q.popleft()
    for w in und[u]:
        if w not in col: col[w]=1-col[u]; q.append(w)
        elif col[w]==col[u]: bip=False
print("order",len(V),"edges",len(E),"arcs",len(A),"diameter",diam,"bipartite",bip)
assert diam==8 and bip
