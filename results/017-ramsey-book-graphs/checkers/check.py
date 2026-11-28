#!/usr/bin/env python3
"""Independent checker: reads a colouring matrix file (N lines of N chars, '.'/'-' diag, digits = colour)
and checks it avoids the given specs (same syntax as gen.py) by brute force over subsets."""
import sys, itertools
f, specs = sys.argv[1], sys.argv[2:]
M = [l.strip() for l in open(f) if l.strip()]
N = len(M)
for i in range(N):
    for j in range(N):
        if i != j: assert M[i][j] == M[j][i] and M[i][j].isdigit()
col = lambda u, v: int(M[u][v])
ok = True
for c, sp in enumerate(specs):
    t, arg = sp.split(':'); ar = [int(z) for z in arg.split(',')]
    nb = [set(w for w in range(N) if w != v and col(v, w) == c) for v in range(N)]
    if t == 'Kst':
        s, tt = ar
        for S in itertools.combinations(range(N), s):
            cn = set.intersection(*[nb[u] for u in S])
            if len(cn) >= tt: ok = False; print('colour', c, 'K%d,%d at' % (s, tt), S, sorted(cn)); break
    elif t in ('B', 'Ke'):
        n = ar[0] if t == 'B' else ar[0] - 2
        for u, v in itertools.combinations(range(N), 2):
            if col(u, v) == c and len(nb[u] & nb[v]) >= n: ok = False; print('colour', c, 'book at', u, v); break
    elif t == 'Oct':
        for S in itertools.combinations(range(N), 4):
            a_, b_, c_, d_ = S; e = lambda x, y: col(x, y) == c
            cyc = any(e(p, q) and e(q, r) and e(r, s_) and e(s_, p) for (p, q, r, s_) in [(a_, b_, c_, d_), (a_, b_, d_, c_), (a_, c_, b_, d_)])
            if cyc and len(set.intersection(*[nb[u] for u in S])) >= 2: ok = False; print('colour', c, 'octahedron at', S); break
    elif t == 'K':
        k = ar[0]
        for S in itertools.combinations(range(N), k):
            if all(col(u, v) == c for u, v in itertools.combinations(S, 2)): ok = False; print('colour', c, 'K%d' % k, S); break
print('N=%d' % N, 'GOOD' if ok else 'BAD')
