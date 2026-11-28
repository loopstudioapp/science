#!/usr/bin/env python3
"""Zarankiewicz z(m,n; 2,t): max ones in an m x n 0/1 matrix with no all-ones
2 x t submatrix (2 rows, t columns)  <=>  any two rows share <= t-1 columns.
Decision: exists matrix with >= e ones?
enc=card  : y_{r,s,c} <- x_rc & x_sc, atmost(t-1) per row pair (seqcounter); atleast(e) totalizer
enc=clause: one clause per row pair and t-subset of columns; atleast(e) via seqcounter
Symmetry breaking: rows and columns in lexicographically non-increasing order (double lex).
Usage: zar.py m n t e [enc] [solver]
"""
import sys, time, itertools
from pysat.formula import IDPool
from pysat.card import CardEnc, EncType
from pysat.solvers import Solver

def lex_ge(A, B, pool, cl, tag):
    """Clauses for A >=_lex B (lists of literals)."""
    eq_prev = None
    for j, (a, b) in enumerate(zip(A, B)):
        pre = [-eq_prev] if eq_prev else []
        cl.append(pre + [a, -b])
        e = pool.id((tag, j))
        cl.append(pre + [-a, -b, e])
        cl.append(pre + [a, b, e])
        eq_prev = e

def build(m, n, t, e, enc='card', dlex=True, rmin=0, cmin=0):
    pool = IDPool()
    X = [[pool.id(('x', i, j)) for j in range(n)] for i in range(m)]
    cl = []
    if enc == 'card':
        for r, s in itertools.combinations(range(m), 2):
            ys = []
            for c in range(n):
                y = pool.id(('y', r, s, c)); ys.append(y)
                cl.append([-X[r][c], -X[s][c], y])
            cl.extend(CardEnc.atmost(ys, bound=t - 1, vpool=pool, encoding=EncType.seqcounter).clauses)
        ce = EncType.totalizer
    else:
        for r, s in itertools.combinations(range(m), 2):
            for cs in itertools.combinations(range(n), t):
                cl.append([-X[r][c] for c in cs] + [-X[s][c] for c in cs])
        ce = EncType.seqcounter
    if dlex:
        for i in range(m - 1):
            lex_ge(X[i], X[i + 1], pool, cl, ('rl', i))
        for j in range(n - 1):
            lex_ge([X[i][j] for i in range(m)], [X[i][j + 1] for i in range(m)], pool, cl, ('cl', j))
    if rmin > 0:  # implied lower bound on every row degree (justified externally)
        for i in range(m):
            cl.extend(CardEnc.atleast(X[i], bound=rmin, vpool=pool, encoding=EncType.seqcounter).clauses)
    if cmin > 0:  # implied lower bound on every column degree (justified externally)
        for j in range(n):
            cl.extend(CardEnc.atleast([X[i][j] for i in range(m)], bound=cmin, vpool=pool, encoding=EncType.seqcounter).clauses)
    allx = [x for row in X for x in row]
    cl.extend(CardEnc.atleast(allx, bound=e, vpool=pool, encoding=ce).clauses)
    return cl, X, pool

def solve(m, n, t, e, enc='card', solver='cadical195', rmin=0, cmin=0):
    cl, X, pool = build(m, n, t, e, enc, rmin=rmin, cmin=cmin)
    t0 = time.time()
    with Solver(name=solver, bootstrap_with=cl) as S:
        r = S.solve()
        M = None
        if r:
            mod = set(l for l in S.get_model() if l > 0)
            M = [[1 if X[i][j] in mod else 0 for j in range(n)] for i in range(m)]
    return r, M, time.time() - t0

if __name__ == '__main__':
    m, n, t, e = map(int, sys.argv[1:5])
    enc = sys.argv[5] if len(sys.argv) > 5 else 'card'
    solver = sys.argv[6] if len(sys.argv) > 6 else 'cadical195'
    rmin = int(sys.argv[7]) if len(sys.argv) > 7 else 0
    cmin = int(sys.argv[8]) if len(sys.argv) > 8 else 0
    r, M, dt = solve(m, n, t, e, enc, solver, rmin, cmin)
    print(f"m={m} n={n} t={t} e={e} enc={enc} solver={solver} rmin={rmin} cmin={cmin} {'SAT' if r else 'UNSAT'} time={dt:.1f}s", flush=True)
    if M:
        print('\n'.join(''.join(map(str, row)) for row in M), flush=True)
