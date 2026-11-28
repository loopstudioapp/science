import sys, json
from cover import distinct_sets
from longest import graph
from ub import ub, color
lat='hex'
for n in map(int, sys.argv[1:]):
    ds = distinct_sets(lat, n); rows=[]
    for key,(q,s,pts) in ds.items():
        pts=list(pts); adj=[[] for _ in pts]
        for i,j in graph(lat,pts): adj[i].append(j); adj[j].append(i)
        u=ub(lat,pts,adj)
        degs=[len(a) for a in adj]
        b=sum(color(lat,p)==0 for p in pts)
        rows.append((u,len(pts),b,len(pts)-b,degs.count(0),degs.count(1),degs.count(2),q,s))
    rows.sort(reverse=True)
    for r in rows[:4]: print(n, r)
