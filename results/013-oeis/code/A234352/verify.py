# Independent check: raw counts via line-multiplicity inclusion-exclusion (k<=5),
# fixed-set counts of each nontrivial symmetry by a separately written orbit search.
import sys
from math import gcd, comb
def grid(t, n):
    if t == 's': return [(x, y) for x in range(n) for y in range(n)]
    return [(i, j) for i in range(n) for j in range(n - i)]
def syms(t, n):
    m = n - 1
    if t == 's':
        return [lambda p: (p[1], m - p[0]), lambda p: (m - p[0], m - p[1]), lambda p: (m - p[1], p[0]),
                lambda p: (m - p[0], p[1]), lambda p: (p[0], m - p[1]), lambda p: (p[1], p[0]),
                lambda p: (m - p[1], m - p[0])]
    def bc(p): return (p[0], p[1], m - p[0] - p[1])
    perms = [(1, 2, 0), (2, 0, 1), (1, 0, 2), (0, 2, 1), (2, 1, 0)]
    return [(lambda pp: (lambda p: (bc(p)[pp[0]], bc(p)[pp[1]])))(pp) for pp in perms]
def col(a, b, c):
    return (b[0] - a[0]) * (c[1] - a[1]) == (b[1] - a[1]) * (c[0] - a[0])
def raw_ie(P, k):
    N = len(P)
    # per point: counts of other points in each primitive direction (line through P)
    S1 = 0; sumL = {3: 0, 4: 0, 5: 0}; sumL3off = 0; NV = 0
    for a in P:
        d = {}
        for b in P:
            if b == a: continue
            dx, dy = b[0] - a[0], b[1] - a[1]
            g = gcd(dx, dy); dx //= g; dy //= g
            if dx < 0 or (dx == 0 and dy < 0): dx, dy = -dx, -dy
            d[(dx, dy)] = d.get((dx, dy), 0) + 1
        SP = 0; SP2 = 0
        for c in d.values():
            m = c + 1
            # each line counted m times (once from each of its points)
            for r in (3, 4, 5): sumL[r] += comb(m, r) / 1.0 if False else 0
            cl = comb(c, 2); SP += cl; SP2 += cl * cl
        NV += (SP * SP - SP2) // 2
    # line sums computed exactly: collect lines globally
    lines = {}
    for a in P:
        for b in P:
            if b <= a: continue
            dx, dy = b[0] - a[0], b[1] - a[1]
            g = gcd(dx, dy); dx //= g; dy //= g
            if dx < 0 or (dx == 0 and dy < 0): dx, dy = -dx, -dy
            key = (dx, dy, dy * a[0] - dx * a[1])
            lines.setdefault(key, set()).update((a, b))
    ms = [len(s) for s in lines.values()]
    if k == 3: return comb(N, 3) - sum(comb(m, 3) for m in ms)
    if k == 4: return comb(N, 4) - sum(comb(m, 4) + comb(m, 3) * (N - m) for m in ms)
    if k == 5:
        return comb(N, 5) - sum(comb(m, 5) + comb(m, 4) * (N - m) + comb(m, 3) * comb(N - m, 2) for m in ms) + NV
    raise ValueError
def fixed(P, g, k):
    seen = set(); orbs = []
    for p in P:
        if p in seen: continue
        o = [p]; q = g(p)
        while q != p: o.append(q); q = g(q)
        seen.update(o); orbs.append(o)
    cnt = 0
    def go(i, cur):
        nonlocal cnt
        if len(cur) == k: cnt += 1; return
        for j in range(i, len(orbs)):
            o = orbs[j]
            if len(cur) + len(o) > k: continue
            new = list(cur); ok = True
            for p in o:
                for x in range(len(new)):
                    for y in range(x + 1, len(new)):
                        if col(new[x], new[y], p): ok = False; break
                    if not ok: break
                if not ok: break
                new.append(p)
            if ok: go(j + 1, new)
    go(0, [])
    return cnt
if __name__ == '__main__':
    t, n, k = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    raw = int(sys.argv[4]) if len(sys.argv) > 4 else None
    P = grid(t, n)
    F = [fixed(P, g, k) for g in syms(t, n)]
    if raw is None: raw = raw_ie(P, k)
    G = len(F) + 1
    tot = raw + sum(F)
    print(t, n, k, 'fixed', F, 'raw', raw, 'orbits', tot // G, 'rem', tot % G)
