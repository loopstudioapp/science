#!/usr/bin/env python3
"""Check egr edge-list files directly (independent of the group descriptions).

Usage: python3 check_edges.py graphs/*.edges

File name: [b|t]egr_V_K_G_LAM[.rb].edges; content: one edge "u v" per line, 0-based, no header.
Checks: simple graph on exactly V vertices 0..V-1, connected, K-regular, girth G, and every edge
on exactly LAM cycles of length G. For an edge uv in a graph of girth G, the G-cycles through uv
correspond to the u-v paths of length G-1 in G - uv, which are then shortest paths, so LAM is
the number of shortest u-v paths in G - uv (BFS path counting) when dist(u,v) = G-1 there.
"""
import os
import re
import sys
from collections import deque

bad = 0
for p in sys.argv[1:]:
    mt = re.match(r"[bt]?egr_(\d+)_(\d+)_(\d+)_(\d+)(\.rb)?\.edges$", os.path.basename(p))
    if not mt:
        print("%s: SKIP (name)" % p); continue
    n, k, g, lam = map(int, mt.groups()[:4])
    E = [tuple(map(int, l.split())) for l in open(p) if l.strip()]
    adj = [set() for _ in range(n)]
    ok = True
    for u, v in E:
        if not (0 <= u < n and 0 <= v < n) or u == v or v in adj[u]:
            ok = False; break
        adj[u].add(v); adj[v].add(u)
    degs = sorted({len(a) for a in adj})
    seen = {0}; q = deque([0])
    while q:
        x = q.popleft()
        for y in adj[x]:
            if y not in seen: seen.add(y); q.append(y)
    conn = len(seen) == n
    girth = None; lams = set()
    if ok:
        for u, v in E:
            dist = {u: 0}; cnt = {u: 1}; q = deque([u])
            while q:
                x = q.popleft()
                for y in adj[x]:
                    if (x == u and y == v) or (x == v and y == u):
                        continue
                    if y not in dist:
                        dist[y] = dist[x] + 1; cnt[y] = cnt[x]; q.append(y)
                    elif dist[y] == dist[x] + 1:
                        cnt[y] += cnt[x]
            L = dist.get(v, 10 ** 9) + 1
            girth = L if girth is None else min(girth, L)
            lams.add((L, cnt.get(v, 0)))
    good = ok and conn and degs == [k] and girth == g and lams == {(g, lam)}
    bad += not good
    print("%s: v=%d simple=%s connected=%s degrees=%s girth=%s (cycle length, count) per edge=%s -> %s"
          % (p, n, ok, conn, degs, girth, sorted(lams), "OK" if good else "FAIL"))
print("%d files, %d failures" % (len(sys.argv) - 1, bad))
sys.exit(1 if bad else 0)
