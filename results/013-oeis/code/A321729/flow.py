# A321729/A321728 method 2: decide existence of a 0/1 matrix with row sums lam and column sums lam
# (rows of the Young diagram -> sections, at most one cell per row per section) by max-flow, no Gale-Ryser.
import sys, networkx as nx
def partitions(n, m=None):
    if m is None: m=n
    if n==0: yield (); return
    for p in range(min(n,m),0,-1):
        for r in partitions(n-p,p): yield (p,)+r
def ok(l):
    G=nx.DiGraph(); k=len(l)
    for i in range(k):
        G.add_edge('s',('r',i),capacity=l[i]); G.add_edge(('c',i),'t',capacity=l[i])
        for j in range(k): G.add_edge(('r',i),('c',j),capacity=1)
    return nx.maximum_flow_value(G,'s','t')==sum(l)
for n in range(int(sys.argv[1]),int(sys.argv[2])+1):
    y=sum(1 for l in partitions(n) if ok(l)) if n>0 else 1
    from math import comb
    print(n,y,flush=True)
