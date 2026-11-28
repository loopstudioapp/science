#!/usr/bin/env python3
"""Method 1: max size of a subset of Z/nZ partitionable into k sum-free sets.
CNF (pysat) + cardinality constraint (totalizer / seqcounter), solver CaDiCaL.
Usage: sf_sat.py k n [lo]   -> prints a(n), witness, and UNSAT time for a(n)+1.
Sum-free: no x,y,z in the set (not necessarily distinct) with x+y=z mod n.
"""
import sys, time, os
UNITLEX = os.environ.get('UNITLEX','0')=='1'
from pysat.formula import CNF, IDPool
from pysat.card import CardEnc, EncType
from pysat.solvers import Solver

def build(n, k, m, pool=None, symbreak=True):
    pool = IDPool()
    v = lambda c, i: pool.id(('x', c, i))
    cl = []
    elems = list(range(1, n))  # 0 can never be in a sum-free set (0+0=0)
    for i in elems:
        for c1 in range(k):
            for c2 in range(c1 + 1, k):
                cl.append([-v(c1, i), -v(c2, i)])
    for c in range(k):
        seen = set()
        for x in elems:
            for y in elems:
                if y < x: continue
                z = (x + y) % n
                if z == 0: continue
                t = tuple(sorted(set((x, y, z))))
                if t in seen: continue
                seen.add(t)
                cl.append([-v(c, e) for e in t])
    # color symmetry breaking (value precedence): colors appear in order of first use
    if symbreak and k > 1:
        # u[c][i]: color c used among elements <= i
        for c in range(1, k):
            for i in elems:
                # x(c,i) -> some element j<i has color c-1
                prev = [v(c - 1, j) for j in elems if j < i]
                cl.append([-v(c, i)] + prev)
    if UNITLEX:
        # membership indicator s_i <-> OR_c x(c,i)
        sv = {i: pool.id(('s', i)) for i in elems}
        for i in elems:
            cl.append([-sv[i]] + [v(c, i) for c in range(k)])
            for c in range(k): cl.append([sv[i], -v(c, i)])
        from math import gcd
        for u in range(2, n):
            if gcd(u, n) != 1: continue
            # lex-leader: (s_1..s_{n-1}) >=_lex (s_{u*1}..s_{u*(n-1)})
            A = [sv[i] for i in elems]; B = [sv[(u * i) % n] for i in elems]
            eq_prev = None  # literal meaning 'all previous positions equal'
            for j in range(len(A)):
                a, b_ = A[j], B[j]
                if a == b_: continue
                # if eq_prev then a >= b
                cl.append(([-eq_prev] if eq_prev else []) + [a, -b_])
                e = pool.id(('eq', u, j))
                # e -> eq_prev and (a==b) ; we only need e <- (eq_prev and a==b) direction
                cl.append(([-eq_prev] if eq_prev else []) + [-a, -b_, e])
                cl.append(([-eq_prev] if eq_prev else []) + [a, b_, e])
                eq_prev = e
    lits = [v(c, i) for c in range(k) for i in elems]
    card = CardEnc.atleast(lits=lits, bound=m, vpool=pool, encoding=EncType.seqcounter)
    cl.extend(card.clauses)
    return cl, v

def solve(n, k, m, solver='cadical195'):
    cl, v = build(n, k, m)
    t = time.time()
    with Solver(name=solver, bootstrap_with=cl) as s:
        r = s.solve()
        model = set(l for l in s.get_model() if l > 0) if r else None
    dt = time.time() - t
    wit = None
    if r:
        wit = [[i for i in range(1, n) if v(c, i) in model] for c in range(k)]
    return r, wit, dt

def amax(n, k, lo=None, solver='cadical195'):
    m = lo if lo else 1
    best = None
    while True:
        r, wit, dt = solve(n, k, m, solver)
        if r:
            m = sum(len(w) for w in wit)
            best = (m, wit)
            m += 1
        else:
            return best, dt

if __name__ == '__main__':
    k = int(sys.argv[1]); n = int(sys.argv[2]); lo = int(sys.argv[3]) if len(sys.argv) > 3 else None
    t0 = time.time()
    (m, wit), dtu = amax(n, k, lo)
    print(f"k={k} n={n} a={m} unsat_time={dtu:.1f}s total={time.time()-t0:.1f}s witness={wit}", flush=True)
