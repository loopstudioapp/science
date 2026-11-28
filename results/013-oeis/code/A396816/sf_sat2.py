#!/usr/bin/env python3
r"""Method 2 (separately written, different encoding & solver):
membership var s_i plus a log-encoded colour (bits) per element of Z/nZ \ {0};
for every Schur triple {x,y,z} (x+y=z mod n, x=y allowed) and every colour value v,
clause: not(all of x,y,z in set with colour v). Totalizer at-least-m on s.
Solver: kissat (pysat 'kissat404') by default. No symmetry breaking at all.
Finds the max by scanning m downward from an upper bound until SAT:
  a(n) = largest m with SAT; proof = UNSAT at m+1.
Usage: sf_sat2.py k n m_check   -> SAT/UNSAT for '>= m_check'
"""
import sys, time
from pysat.formula import IDPool
from pysat.card import CardEnc, EncType
from pysat.solvers import Solver

def bits_needed(k):
    b = 0
    while (1 << b) < k: b += 1
    return max(b, 1)

def cnf(k, n, m):
    P = IDPool()
    S = {i: P.id(f"s{i}") for i in range(1, n)}
    nb = bits_needed(k)
    B = {(i, j): P.id(f"b{i}_{j}") for i in range(1, n) for j in range(nb)}
    C = []
    def is_col(i, v):  # literals that are all true iff colour(i)==v ; return negation clause part
        return [(-B[i, j] if (v >> j) & 1 else B[i, j]) for j in range(nb)]
    # forbid unused colour codes v >= k
    for i in range(1, n):
        for v in range(k, 1 << nb):
            C.append(is_col(i, v))
    triples = set()
    for x in range(1, n):
        for y in range(x, n):
            z = (x + y) % n
            if z == 0: continue
            triples.add(frozenset((x, y, z)))
    for T in triples:
        for v in range(k):
            cl = []
            for e in T:
                cl.append(-S[e]); cl += is_col(e, v)
            C.append(cl)
    C += CardEnc.atleast([S[i] for i in range(1, n)], bound=m, vpool=P, encoding=EncType.totalizer).clauses
    return C, S, B, nb

if __name__ == '__main__':
    k, n, m = map(int, sys.argv[1:4]); solver = sys.argv[4] if len(sys.argv) > 4 else 'kissat404'
    C, S, B, nb = cnf(k, n, m)
    t = time.time()
    with Solver(name=solver, bootstrap_with=C) as sv:
        r = sv.solve()
        wit = None
        if r:
            mod = set(l for l in sv.get_model() if l > 0)
            col = lambda i: sum(1 << j for j in range(nb) if B[i, j] in mod)
            wit = [[i for i in range(1, n) if S[i] in mod and col(i) == v] for v in range(k)]
    print(f"k={k} n={n} m>={m} {'SAT' if r else 'UNSAT'} time={time.time()-t:.1f}s solver={solver} witness={wit}", flush=True)
