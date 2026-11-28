#!/usr/bin/env python3
"""Second independent checker (numpy / bitmask), written separately from check.py.
usage: check2.py matrix spec... ; specs as in gen.py (Kst:s,t  B:n  Ke:4  K:k  Oct:0)."""
import sys, itertools
import numpy as np
M = [l.strip() for l in open(sys.argv[1]) if l.strip()]; N = len(M)
bad = []
for c, sp in enumerate(sys.argv[2:]):
    A = np.array([[1 if (i != j and int(M[i][j]) == c) else 0 for j in range(N)] for i in range(N)], dtype=np.int64)
    assert (A == A.T).all()
    t, arg = sp.split(':'); ar = list(map(int, arg.split(',')))
    masks = [sum(1 << j for j in range(N) if A[i, j]) for i in range(N)]
    pc = lambda x: bin(x).count('1')
    if t == 'Kst':
        s, tt = ar
        if s == 1: ok = A.sum(1).max() <= tt - 1
        elif s == 2:
            A2 = A @ A; np.fill_diagonal(A2, 0); ok = A2.max() <= tt - 1
        else:
            ok = all(pc(np.bitwise_and.reduce([masks[u] for u in S])) <= tt - 1 for S in itertools.combinations(range(N), s))
    elif t in ('B', 'Ke'):
        n = ar[0] if t == 'B' else ar[0] - 2
        A2 = A @ A; ok = (A2 * A).max() <= n - 1
    elif t == 'K':
        k = ar[0]
        def ext(cl, cand, d):
            if d == k: return True
            while cand:
                v = cand.bit_length() - 1; cand &= ~(1 << v)
                if ext(cl + [v], cand & masks[v], d + 1): return True
            return False
        ok = not ext([], (1 << N) - 1, 0)
    elif t == 'Oct':
        ok = True
        for S in itertools.combinations(range(N), 4):
            a, b, cc, d = S
            if any(A[p, q] and A[q, r] and A[r, s_] and A[s_, p] for p, q, r, s_ in [(a, b, cc, d), (a, b, d, cc), (a, cc, b, d)]):
                if pc(masks[a] & masks[b] & masks[cc] & masks[d]) >= 2: ok = False; break
    else: raise SystemExit('unknown spec')
    if not ok: bad.append(sp)
print('N=%d %s' % (N, 'GOOD' if not bad else 'BAD ' + ' '.join(bad)))
