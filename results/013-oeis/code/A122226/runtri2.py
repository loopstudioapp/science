import sys, json, time
from cover import distinct_sets
from longest import graph
from posa import ham_cycle
lo, hi = int(sys.argv[1]), int(sys.argv[2])
res = {}
for n in range(lo, hi+1):
    t=time.time()
    ds = distinct_sets('tri', n)
    mx = max(len(k) for k in ds)
    best = [v for k, v in ds.items() if len(k) == mx]
    got = None
    for (q, s, pts) in best:
        pts = list(pts)
        adj = [[] for _ in pts]
        for i, j in graph('tri', pts): adj[i].append(j); adj[j].append(i)
        cyc = ham_cycle(adj, tries=50, steps=50*len(pts))
        if cyc:
            got = dict(n=n, q=q, s=s, npts=mx, cycle=[pts[k] for k in cyc]); break
    print(n, mx, len(best), 'HAM' if got else 'FAIL', round(time.time()-t,1), flush=True)
    if got: res[n] = got
    json.dump(res, open(f'tri_{lo}_{hi}.json','w'))
