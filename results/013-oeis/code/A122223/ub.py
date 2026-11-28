from itertools import combinations
def color(lat, p):
    if lat == 'sq': return (p[0] + p[1]) & 1
    return 0 if (p[0] - p[1]) % 3 == 1 else 1   # hex cosets 1 / 2
def prune(adj, alive, keep):
    """iteratively delete vertices of degree<=1 not in keep (and degree 0 always)."""
    alive = set(alive); changed = True
    while changed:
        changed = False
        for v in list(alive):
            d = sum(1 for w in adj[v] if w in alive)
            if d == 0 or (d == 1 and v not in keep):
                alive.discard(v); changed = True
    return alive
def ub(lat, pts, adj):
    N = len(pts)
    col = [color(lat, p) for p in pts]
    def bip(alive, open_):
        b = sum(1 for v in alive if col[v] == 0); w = len(alive) - b
        if open_:
            return min(len(alive) - 1, 2 * min(b, w))
        return min(len(alive), 2 * min(b, w))
    best = 0
    core = prune(adj, range(N), set())
    if len(core) >= 4: best = bip(core, False)
    alive0 = set(v for v in range(N) if adj[v])
    leaves = [v for v in alive0 if len(adj[v]) == 1]
    # open path: endpoints set K (<=2 vertices); any vertex can be an endpoint, but non-endpoint
    # vertices need degree>=2 within the path. Bound: choose K among all vertices is too many; we use
    # K subset of current leaves, plus allow up to 2 'free' endpoints which we model by not pruning
    # vertices adjacent... simple valid bound: prune with keep = K where K ranges over pairs of leaves,
    # then additionally allow the 2-K remaining endpoints to be anywhere: count those as +1 vertex each
    # attached outside the pruned set (valid relaxation: path minus its <=2 non-K endpoints... )
    for k in range(0, min(2, len(leaves)) + 1):
        for K in combinations(leaves, k):
            al = prune(adj, alive0, set(K))
            # vertices removed by pruning (non-K) can still be endpoints of the path; at most 2-k of them
            extra = 2 - k
            b = sum(1 for v in al if col[v] == 0); w = len(al) - b
            rb = sum(1 for v in alive0 - al if col[v] == 0); rw = len(alive0 - al) - rb
            eb = min(extra, rb); ew = min(extra, rw)
            # best total vertex count with <= extra extra vertices of chosen colors
            cand = 0
            for xb in range(0, eb + 1):
                for xw in range(0, min(ew, extra - xb) + 1):
                    B, W = b + xb, w + xw
                    cand = max(cand, min(B + W, 2 * min(B, W) + 1) - 1)
            best = max(best, cand)
    return best
