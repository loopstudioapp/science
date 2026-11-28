import sys, json, time
from cover import distinct_sets
from longest import graph, solve
from ub import ub
lat = sys.argv[1]; lo, hi = int(sys.argv[2]), int(sys.argv[3]); TL = float(sys.argv[4]) if len(sys.argv)>4 else 60
out = sys.argv[5] if len(sys.argv)>5 else f'{lat}2_{lo}_{hi}.json'
res = {}
for n in range(lo, hi+1):
    t=time.time()
    ds = distinct_sets(lat, n)
    items = []
    for key, (q, s, pts) in ds.items():
        pts = list(pts); adj = [[] for _ in pts]
        for i, j in graph(lat, pts): adj[i].append(j); adj[j].append(i)
        items.append((ub(lat, pts, adj), len(pts), q, s, pts))
    items.sort(key=lambda x: (-x[0], x[1]))   # smaller sets first among equal UB (easier)
    T = items[0][0]; wit = None; log = []
    while wit is None and T > 0:
        cands = [it for it in items if it[0] >= T]
        unknown = 0
        for (u, npts, q, s, pts) in cands:
            st, val, seq, closed = solve(lat, pts, mode='longest', lb=T, ub=T, time=TL)
            log.append((T, q, s, st))
            if val is not None and val >= T:
                wit = dict(q=q, s=s, npts=npts, seq=seq, closed=closed); break
            if st != 'INFEASIBLE': unknown += 1
        if wit is None:
            if unknown: break
            T -= 1
    print(n, 'value', T if wit else None, 'maxUB', items[0][0], 'sets', len(items), 'tried', len(log), 'unknown', sum(1 for l in log if l[3] not in ('INFEASIBLE','OPTIMAL','FEASIBLE')), round(time.time()-t,1), flush=True)
    res[n] = dict(value=T if wit else None, maxUB=items[0][0], wit=wit, log=log)
    json.dump(res, open(out,'w'))
