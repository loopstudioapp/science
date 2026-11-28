#!/usr/bin/env python3
"""Arithmetic (cyclic-group) descriptions of four records; self-contained rebuild + exhaustive check."""
from collections import deque
def check(nv, E):
    adj = [set() for _ in range(nv)]
    for u, v in E:
        assert u != v and v not in adj[u]; adj[u].add(v); adj[v].add(u)
    degs = sorted(set(map(len, adj)))
    seen = {0}; dq = deque([0])
    while dq:
        u = dq.popleft()
        for w in adj[u]:
            if w not in seen: seen.add(w); dq.append(w)
    g = 10**9
    for r in range(nv):
        dist = {r: 0}; par = {r: -1}; dq = deque([r])
        while dq:
            u = dq.popleft()
            for w in adj[u]:
                if w not in dist: dist[w] = dist[u] + 1; par[w] = u; dq.append(w)
                elif w != par[u]: g = min(g, dist[u] + dist[w] + 1)
    vals = set()
    for (u, v) in E:
        cnt = 0; on = {u}
        def dfs(x, d):
            nonlocal cnt
            for w in adj[x]:
                if d == 0 and w == v: continue
                if w == v:
                    if d + 1 == g - 1: cnt += 1
                    continue
                if w in on or d + 1 >= g - 1: continue
                on.add(w); dfs(w, d + 1); on.discard(w)
        dfs(u, 0); vals.add(cnt)
    return degs, len(seen) == nv, g, sorted(vals)
def polycirc(m, t, loops, links):
    """vertices (x,i) -> i*m+x; loops[i] = list of +-steps inside orbit i; links[(i,j)] = list of s: (x,i)~(x+s,j)"""
    E = set()
    for x in range(m):
        for i, steps in loops.items():
            for s in steps:
                a, b = i*m + x, i*m + (x + s) % m; E.add((min(a, b), max(a, b)))
        for (i, j), ss in links.items():
            for s in ss:
                a, b = i*m + x, j*m + (x + s) % m; E.add((min(a, b), max(a, b)))
    return t*m, sorted(E)
cases = [
  ("(4,6,3) on 57: Z19 x {0,1,2}", polycirc(19, 3, {0: [1], 2: [2]}, {(0, 1): [0, 8], (1, 2): [0, 5]})),
  ("(4,6,5) on 60: Z20 x {0,1,2}", polycirc(20, 3, {0: [1], 2: [9]}, {(0, 1): [0, 5], (1, 2): [0, 17]})),
  ("(4,6,2) on 69: Z23 x {0,1,2}", polycirc(23, 3, {0: [1], 2: [2]}, {(0, 1): [0, 5], (1, 2): [0, 11]})),
  ("(5,5,6) on 44: Z22 x {0,1}",   polycirc(22, 2, {0: [10], 1: [3]}, {(0, 1): [0, 1, 5]})),
]
for name, (nv, E) in cases:
    degs, conn, g, vals = check(nv, E)
    print(name, "| vertices", nv, "edges", len(E), "degrees", degs, "connected", conn, "girth", g, "girth-cycles per edge", vals)
