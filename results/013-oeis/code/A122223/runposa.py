# Lower bounds via Posa heuristic on pruned subgraphs; falls back to CP-SAT feasibility (lb=ub=T).
import sys, json, time
from itertools import combinations
from cover import distinct_sets
from longest import graph, solve
from ub import ub, prune, color
from posa import ham_cycle
lat = sys.argv[1]; ns = list(map(int, sys.argv[3:])); out_fn = sys.argv[2]
out = {}
def try_posa(pts, adj, T):
    N = len(pts); col = [color(lat, p) for p in pts]
    alive0 = set(v for v in range(N) if adj[v])
    leaves = [v for v in alive0 if len(adj[v]) == 1]
    cands = []
    core = prune(adj, range(N), set())
    cands.append((core, True))
    for k in range(0, min(2, len(leaves)) + 1):
        for K in combinations(leaves, k):
            cands.append((prune(adj, alive0, set(K)), False))
    for al, cyc in cands:
        al = sorted(al)
        if cyc and len(al) != T: continue
        if not cyc and len(al) - 1 != T: continue
        b = sum(1 for v in al if col[v] == 0); w = len(al) - b
        if lat != 'tri' and (abs(b - w) > (0 if cyc else 1)): continue
        loc = {v: i for i, v in enumerate(al)}
        sub = [[loc[w] for w in adj[v] if w in loc] for v in al]
        for seed in range(8):
            r = ham_cycle(sub, tries=4, steps=30 * len(al), seed=seed, want_cycle=cyc)
            if r: return [pts[al[i]] for i in r], cyc
    return None
for n in ns:
    t = time.time(); ds = distinct_sets(lat, n); items = []
    for key, (q, s, pts) in ds.items():
        pts = list(pts); adj = [[] for _ in pts]
        for i, j in graph(lat, pts): adj[i].append(j); adj[j].append(i)
        items.append((ub(lat, pts, adj), q, s, pts, adj))
    items.sort(key=lambda x: -x[0]); U = items[0][0]; got = None; how = None
    for (u, q, s, pts, adj) in items:
        if u < U: break
        r = try_posa(pts, adj, U)
        if r: got = dict(q=q, s=s, seq=r[0], closed=r[1]); how = 'posa'; break
    if not got:
        unknown = 0
        for (u, q, s, pts, adj) in items:
            if u < U: break
            st, val, seq, closed = solve(lat, pts, mode='longest', lb=U, ub=U, time=200)
            if val is not None: got = dict(q=q, s=s, seq=seq, closed=closed); how = 'cpsat'; break
            if st != 'INFEASIBLE': unknown += 1
        if not got: how = 'none (unknown=%d)' % unknown
    print(n, 'UB', U, 'witness at UB:', how, round(time.time() - t, 1), flush=True)
    if got: out[n] = dict(value=U, wit=got)
    json.dump(out, open(out_fn, 'w'))
