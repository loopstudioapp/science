#!/usr/bin/env python3
"""Standalone checker for (k,g,g+1)-graphs: k-regular, girth exactly g, no cycle of length g+1.

Usage: python3 check_nog1.py FILE k g

FILE is an edge list: first line "n m", then m lines "u v" with 0-based vertex ids.
Checks: header/format, simple graph (no loops, no multi-edges), every degree equal to k,
girth exactly g, and no (g+1)-cycle.

No (g+1)-cycle: for odd g the canonical double cover G x K2 is bipartite, and its girth is
min(shortest even cycle of G, 2 * shortest odd cycle of G). With girth(G) = g odd, the cycles
of G of length <= g+1 are the g-cycles (odd) and the (g+1)-cycles (even). So G has no
(g+1)-cycle iff girth(G x K2) > g+1. For even g, a (g+1)-cycle is odd and G x K2 does not
detect it; then the checker uses a direct test: G has an odd cycle of length g+1 iff some
BFS from a vertex finds an edge joining two vertices at equal depth d with 2d+1 = g+1
(it reports the shortest odd cycle length of G, which must be > g+1).
Pure Python, no dependencies.
"""
import sys
from collections import deque


def read_graph(path):
    with open(path) as f:
        tok = f.read().split()
    if len(tok) < 2:
        sys.exit("FAIL: empty file")
    n, m = int(tok[0]), int(tok[1])
    if len(tok) != 2 + 2 * m:
        sys.exit("FAIL: header says m=%d edges but file has %d numbers after header" % (m, len(tok) - 2))
    adj = [[] for _ in range(n)]
    seen = set()
    for i in range(m):
        u, v = int(tok[2 + 2 * i]), int(tok[3 + 2 * i])
        if not (0 <= u < n and 0 <= v < n):
            sys.exit("FAIL: vertex out of range in edge %d: %d %d" % (i, u, v))
        if u == v:
            sys.exit("FAIL: loop at %d" % u)
        e = (min(u, v), max(u, v))
        if e in seen:
            sys.exit("FAIL: multi-edge %d %d" % e)
        seen.add(e)
        adj[u].append(v)
        adj[v].append(u)
    return n, m, adj


def short_cycle(adj, limit, odd_only=False):
    """Length of the shortest cycle of length <= limit (shortest odd cycle if odd_only), else None.
    BFS from every vertex, truncated at depth (limit+1)//2; exact for lengths <= limit."""
    n = len(adj)
    best = None
    maxd = (limit + 1) // 2
    for s in range(n):
        dist = {s: 0}
        par = {s: -1}
        q = deque([s])
        while q:
            u = q.popleft()
            du = dist[u]
            if best is not None and 2 * du + 1 >= best:
                break
            if du >= maxd:
                break
            for w in adj[u]:
                if w == par[u]:
                    continue
                if w in dist:
                    dw = dist[w]
                    if odd_only and dw != du:
                        continue
                    L = du + dw + 1
                    if L <= limit and (best is None or L < best):
                        best = L
                else:
                    dist[w] = du + 1
                    par[w] = u
                    q.append(w)
    return best


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    path, k, g = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    n, m, adj = read_graph(path)
    ok = True
    degs = set(len(a) for a in adj)
    if degs != {k}:
        print("FAIL: degrees %s, expected all %d" % (sorted(degs), k)); ok = False
    gr = short_cycle(adj, g)
    if gr != g:
        print("FAIL: girth is %s (searched up to %d), expected exactly %d" % (gr, g, g)); ok = False
    if g % 2 == 1:
        # canonical double cover: vertex (v,0) -> 2v, (v,1) -> 2v+1
        cdc = [[] for _ in range(2 * n)]
        for v in range(n):
            for w in adj[v]:
                cdc[2 * v].append(2 * w + 1)
                cdc[2 * v + 1].append(2 * w)
        c = short_cycle(cdc, g + 1)
        cdc_str = "> %d" % (g + 1) if c is None else str(c)
        if c is not None:
            print("FAIL: canonical double cover has a cycle of length %d <= g+1 = %d" % (c, g + 1)); ok = False
        detail = "CDC girth %s" % cdc_str
    else:
        c = short_cycle(adj, g + 1, odd_only=True)
        if c is not None:
            print("FAIL: odd cycle of length %d <= g+1" % c); ok = False
        detail = "shortest odd cycle > %d" % (g + 1)
    print("%s: n=%d m=%d %d-regular=%s girth=%s %s -> %s"
          % (path, n, m, k, degs == {k}, gr, detail, "PASS" if ok else "FAIL"))
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
