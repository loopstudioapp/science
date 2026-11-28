#!/usr/bin/env python3
"""Search a(n) for k colours with method 2 (sf_sat2 encoding, kissat), starting from the
divisor-lift lower bound and increasing m until UNSAT. Prints lines in method-1 format too.
usage: search2.py k n1 n2 knownfile[,knownfile]"""
import sys, re, time, subprocess
k, n1, n2 = map(int, sys.argv[1:4])
A = {1: 0}
for f in sys.argv[4].split(','):
    for l in open(f):
        m = re.search(rf"^k={k} n=(\d+) a=(\d+) ", l)
        if m: A[int(m[1])] = int(m[2])
sys.path.insert(0, '.')
from sf_sat2 import cnf
from pysat.solvers import Solver
def test(n, m):
    C, S, B, nb = cnf(k, n, m)
    with Solver(name='kissat404', bootstrap_with=C) as sv:
        r = sv.solve()
        wit = None
        if r:
            mod = set(l for l in sv.get_model() if l > 0)
            col = lambda i: sum(1 << j for j in range(nb) if B[i, j] in mod)
            wit = [[i for i in range(1, n) if S[i] in mod and col(i) == v] for v in range(k)]
        return r, wit
for n in range(n1, n2 + 1):
    L = max([(n // d) * A[d] for d in range(1, n) if n % d == 0 and d in A] + [1])
    t0 = time.time(); m = L; best = None
    while True:
        t = time.time(); r, wit = test(n, m); dt = time.time() - t
        print(f"k={k} n={n} m>={m} {'SAT' if r else 'UNSAT'} time={dt:.1f}s solver=kissat404 witness={wit}", flush=True)
        if not r: break
        best = (sum(map(len, wit)), wit); m = best[0] + 1
    A[n] = best[0]
    print(f"k={k} n={n} a={best[0]} unsat_time={dt:.1f}s total={time.time()-t0:.1f}s witness={best[1]}  [method2-search, lift_lb={L}]", flush=True)
