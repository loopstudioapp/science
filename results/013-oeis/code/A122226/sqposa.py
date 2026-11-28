import sys, json, time
from cover import distinct_sets
from longest import graph
from ub import ub, prune, color
from posa import ham_cycle
lat='sq'; out={}
for n in map(int, sys.argv[1:]):
    t=time.time(); ds = distinct_sets(lat, n); items=[]
    for key,(q,s,pts) in ds.items():
        pts=list(pts); adj=[[] for _ in pts]
        for i,j in graph(lat,pts): adj[i].append(j); adj[j].append(i)
        items.append((ub(lat,pts,adj), q, s, pts, adj))
    items.sort(key=lambda x:-x[0]); U=items[0][0]; got=None
    for (u,q,s,pts,adj) in items:
        if u < U: break
        N=len(pts)
        # try Hamiltonian cycle (if u==N) or Hamiltonian path (u==N-1) on whole set
        for seed in range(20):
            if u == N:
                r = ham_cycle(adj, tries=5, steps=30*N, seed=seed, want_cycle=True); closed=True
            elif u == N-1:
                r = ham_cycle(adj, tries=5, steps=30*N, seed=seed, want_cycle=False); closed=False
            else: r=None; break
            if r: got=dict(q=q,s=s,seq=[pts[k] for k in r],closed=closed); break
        if got: break
    print(n, 'UB', U, 'found' if got else 'notfound', round(time.time()-t,1), flush=True)
    if got: out[n]=dict(value=U, wit=got)
    json.dump(out, open('sqposa_%s.json'%'_'.join(sys.argv[1:]),'w'))
