# Independent second implementation (method 2):
#  (1) enumerates disk placements in Euclidean coordinates with mpmath (60 digits), for every pair of
#      lattice points at distance <= n (both on the circle), plus diametral pairs;
#  (2) computes for every resulting point set a simple upper bound on the longest self-avoiding path/cycle:
#      bipartite lattices: path uses <=2 degree-1 vertices, colour classes alternate;
#      non-bipartite (triangular): number of points;
#  (3) checks witness paths exactly with sympy (closed disk containment, unit steps, simplicity).
import sys, json, itertools
import mpmath as mp
mp.mp.dps = 60
S3 = mp.sqrt(3)
def euc(lat, p):
    if lat == 'sq': return (mp.mpf(p[0]), mp.mpf(p[1]))
    return (p[0] + mp.mpf(p[1]) / 2, p[1] * S3 / 2)
def pts_near(lat, n):
    m = 2 * n + 3; out = []
    for x in range(-m, m + 1):
        for y in range(-m, m + 1):
            if lat == 'hex' and (x - y) % 3 == 0: continue
            out.append((x, y))
    return out
def enum_sets(lat, n):
    P = pts_near(lat, n)
    base = (1, 0) if lat == 'hex' else (0, 0)
    E = {p: euc(lat, p) for p in P}
    R = mp.mpf(n) / 2; eps = mp.mpf(10) ** -40
    b = E[base]
    near = [p for p in P if (E[p][0] - b[0]) ** 2 + (E[p][1] - b[1]) ** 2 <= n * n + eps]
    sets = set()
    for q in near:
        if q == base: continue
        e = E[q]; dx, dy = e[0] - b[0], e[1] - b[1]; d2 = dx * dx + dy * dy
        h2 = R * R - d2 / 4
        if h2 < -eps: continue
        h = mp.sqrt(max(h2, 0)); d = mp.sqrt(d2)
        mx, my = (b[0] + e[0]) / 2, (b[1] + e[1]) / 2
        for sg in (1, -1):
            cx, cy = mx - sg * h * dy / d, my + sg * h * dx / d
            S = tuple(sorted(p for p in near if (E[p][0] - cx) ** 2 + (E[p][1] - cy) ** 2 <= R * R + eps))
            sets.add(S)
    return sets
def nbrs(lat, S):
    Ss = set(S); adj = {p: [] for p in S}
    for p in S:
        for d in ([(1,0),(-1,0),(0,1),(0,-1)] if lat == 'sq' else [(1,0),(-1,0),(0,1),(0,-1),(1,-1),(-1,1)]):
            r = (p[0]+d[0], p[1]+d[1])
            if r in Ss: adj[p].append(r)
    return adj
def ub2(lat, S):
    adj = nbrs(lat, S)
    if lat == 'tri': return len(S)
    col = lambda p: ((p[0]+p[1]) & 1) if lat == 'sq' else ((p[0]-p[1]) % 3 == 1)
    V = [p for p in S if adj[p]]
    L = [p for p in V if len(adj[p]) == 1]
    NL = [p for p in V if len(adj[p]) >= 2]
    Bn = sum(1 for p in NL if col(p)); Wn = len(NL) - Bn
    Bl = sum(1 for p in L if col(p)); Wl = len(L) - Bl
    best = 2 * min(Bn, Wn)              # cycle: no leaves
    for lb in range(0, min(2, Bl) + 1):
        for lw in range(0, min(2 - lb, Wl) + 1):
            B, W = Bn + lb, Wn + lw
            best = max(best, min(B + W, 2 * min(B, W) + 1) - 1)
    return best
def check_witness(lat, n, q, s, seq, closed):
    import sympy as sp
    s3 = sp.sqrt(3)
    def eu(p):
        return (sp.Integer(p[0]), sp.Integer(p[1])) if lat == 'sq' else (p[0] + sp.Rational(p[1], 2), p[1] * s3 / 2)
    base = (1, 0) if lat == 'hex' else (0, 0)
    b = eu(base); e = eu((q[0] + base[0], q[1] + base[1]))
    dx, dy = e[0] - b[0], e[1] - b[1]; d2 = sp.simplify(dx**2 + dy**2)
    R = sp.Rational(n, 2); h = sp.sqrt(R**2 - d2 / 4); d = sp.sqrt(d2)
    cx = (b[0] + e[0]) / 2 - s * h * dy / d; cy = (b[1] + e[1]) / 2 + s * h * dx / d
    assert len(set(map(tuple, seq))) == len(seq), 'not simple'
    for p in seq:
        ep = eu(p); f = sp.nsimplify(sp.expand(R**2 - (ep[0] - cx)**2 - (ep[1] - cy)**2))
        f = sp.radsimp(f)
        if lat == 'hex': assert (p[0] - p[1]) % 3 != 0
        assert f >= 0, ('outside', p, f)
    steps = list(zip(seq, seq[1:])) + ([(seq[-1], seq[0])] if closed else [])
    for a, c in steps:
        ea, ec = eu(a), eu(c)
        assert sp.simplify((ea[0]-ec[0])**2 + (ea[1]-ec[1])**2 - 1) == 0, ('not unit step', a, c)
    return len(steps)
if __name__ == '__main__':
    lat, lo, hi = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    for n in range(lo, hi + 1):
        sets = enum_sets(lat, n)
        print(n, 'maxpts', max(len(S) for S in sets), 'UB2', max(ub2(lat, S) for S in sets), 'nsets(raw)', len(sets), flush=True)
