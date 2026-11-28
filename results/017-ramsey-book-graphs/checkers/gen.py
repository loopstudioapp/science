#!/usr/bin/env python3
"""Generic CNF generator for small Ramsey numbers R(G_1,...,G_c) on K_N.
Colour c of edge uv: 2 colours -> one var e(u,v) (true = colour 0); >2 colours -> one-hot x(u,v,c).
Forbidden graph spec per colour (string):
  Kst:s,t   complete bipartite K_{s,t} (s<=t): every s-set has <= t-1 common nbrs in that colour
  B:n       book B_n=K2+nK1: every edge of the colour has <= n-1 common nbrs of the colour (B:1 = K3)
  K:k       clique K_k (k=3,4 supported directly; general k by enumerating k-sets)
  Ke:k      K_k - e (k=4: same as B:2)
Symmetry breaking: --lex : Codish row-lex A[i] <=lex A[j] (cols != i,j) for consecutive i<j on colour-0 adjacency
(2 colours only; sound). --d0 D --maxdeg : vertex 0 has max colour-0 degree D, nbrs {1..D}; lex inside the two classes.
"""
import argparse, itertools, sys
from pysat.card import CardEnc, EncType
from pysat.formula import IDPool
ap = argparse.ArgumentParser()
ap.add_argument('N', type=int); ap.add_argument('specs', nargs='+')
ap.add_argument('--lex', action='store_true'); ap.add_argument('--d0', type=int); ap.add_argument('--maxdeg', action='store_true')
ap.add_argument('--enc', default='seqcounter'); ap.add_argument('-o', default='-')
ap.add_argument('--aut', type=str, default=None, help='automorphism cycle type e.g. 5x4+1x1 : 4 cycles of length 5 and 1 fixed point')
ap.add_argument('--genfile', type=str, default=None, help='file: each line = explicit vertex permutation (N ints) [; colour perm]')
ap.add_argument('--cperm', type=str, default=None, help='colour permutation applied with --aut, e.g. 1,2,3,4,0')
ap.add_argument('--ecount', action='append', default=[], help='c:lo:hi number of edges of colour c')
ap.add_argument('--degrange', action='append', default=[], help='c:lo:hi degree of every vertex in colour c')
ap.add_argument('--circ', type=str, default=None, help='impose circulant structure: "n" for Z_N circulant')
a = ap.parse_args()
N = a.N; C = len(a.specs); enc = getattr(EncType, a.enc)
pool = IDPool(); cl = []
P = list(itertools.combinations(range(N), 2))
def key(u, v): return (u, v) if u < v else (v, u)
if C == 2:
    for (u, v) in P: pool.id(('e', u, v))
    def lit(u, v, c):
        x = pool.id(('e',) + key(u, v)); return x if c == 0 else -x
else:
    for (u, v) in P:
        for c in range(C): pool.id(('x', u, v, c))
    for (u, v) in P:
        xs = [pool.id(('x', u, v, c)) for c in range(C)]
        cl.append(xs)
        for i, j in itertools.combinations(xs, 2): cl.append([-i, -j])
    def lit(u, v, c): return pool.id(('x',) + key(u, v) + (c,))
def amk(lits, k):
    if k < 0: raise SystemExit('neg')
    if k >= len(lits): return
    if k == 0: cl.extend([[-l] for l in lits]); return
    cl.extend(CardEnc.atmost(lits, bound=k, vpool=pool, encoding=enc).clauses)
for c, sp in enumerate(a.specs):
    t, arg = sp.split(':'); ar = [int(z) for z in arg.split(',')]
    if t == 'Kst':
        s, tt = ar
        for S in itertools.combinations(range(N), s):
            aux = []
            for w in range(N):
                if w in S: continue
                y = pool.id(('cn', c, S, w)); aux.append(y)
                cl.append([-lit(u, w, c) for u in S] + [y])
            amk(aux, tt - 1)
    elif t in ('B', 'Ke'):
        n = ar[0] if t == 'B' else ar[0] - 2
        for (u, v) in P:
            aux = []
            for w in range(N):
                if w in (u, v): continue
                y = pool.id(('bk', c, u, v, w)); aux.append(y)
                cl.append([-lit(u, w, c), -lit(v, w, c), y])
            if n - 1 == 0:
                for w in range(N):
                    if w in (u, v): continue
                    cl.append([-lit(u, v, c), -lit(u, w, c), -lit(v, w, c)])
            else:
                # e(uv) in colour c -> at most n-1 aux true. encode by atmost on aux, guarded
                sub = CardEnc.atmost(aux, bound=n - 1, vpool=pool, encoding=enc).clauses if n - 1 < len(aux) else []
                g = -lit(u, v, c)
                cl.extend([cls + [g] for cls in sub])
    elif t == 'Oct':
        # octahedron K_{2,2,2}: some 4-cycle whose 4 vertices have >= 2 common nbrs (all of colour c)
        for S in itertools.combinations(range(N), 4):
            a_, b_, c_, d_ = S
            Y = pool.id(('oY', c, S))
            for (p, q, r, s_) in [(a_, b_, c_, d_), (a_, b_, d_, c_), (a_, c_, b_, d_)]:
                cl.append([-lit(p, q, c), -lit(q, r, c), -lit(r, s_, c), -lit(s_, p, c), Y])
            zs = []
            for w in range(N):
                if w in S: continue
                z = pool.id(('oZ', c, S, w)); zs.append(z)
                cl.append([-lit(u, w, c) for u in S] + [z])
            sub = CardEnc.atmost(zs, bound=1, vpool=pool, encoding=EncType.seqcounter).clauses
            cl.extend([cls + [-Y] for cls in sub])
    elif t == 'K':
        k = ar[0]
        for S in itertools.combinations(range(N), k):
            cl.append([-lit(u, v, c) for u, v in itertools.combinations(S, 2)])
    else:
        raise SystemExit('bad spec ' + sp)
def row(v): return [lit(v, w, 0) for w in range(N) if w != v]
def lexle(i, j, cols):
    # A[i][cols] <=lex A[j][cols] with false<true
    prev = None
    for idx, k in enumerate(cols):
        x, y = lit(i, k, 0), lit(j, k, 0)
        cl.append(([-prev] if prev else []) + [-x, y])
        if idx == len(cols) - 1: break
        t = pool.id(('lq', i, j, k))
        # (prev & x==y) -> t : (prev & x & y)->t, (prev & -x & -y)->t
        cl.append(([-prev] if prev else []) + [-x, -y, t])
        cl.append(([-prev] if prev else []) + [x, y, t])
        prev = t
if a.d0 is not None:
    D = a.d0
    for w in range(1, N): cl.append([lit(0, w, 0)] if w <= D else [-lit(0, w, 0)])
    if a.maxdeg:
        for v in range(1, N): amk(row(v), D)
    for cls in [list(range(1, D + 1)), list(range(D + 1, N))]:
        for i, j in zip(cls, cls[1:]): lexle(j, i, [k for k in range(N) if k not in (i, j)])
elif a.lex:
    for i in range(N - 1):
        lexle(i + 1, i, [k for k in range(N) if k not in (i, i + 1)])
if a.circ:
    # circulant: colour of uv depends only on min(|u-v|, N-|u-v|)
    for (u, v) in P:
        d = (v - u) % N; d = min(d, N - d)
        if (u, v) != (0, d):
            for c in range(C if C > 2 else 1):
                x, y = lit(u, v, c), lit(0, d, c)
                cl.append([-x, y]); cl.append([x, -y])
if a.aut:
    perm = list(range(N)); pos = 0
    for part in a.aut.split('+'):
        L, m = map(int, part.split('x'))
        for _ in range(m):
            cyc = list(range(pos, pos + L)); pos += L
            for i in range(L): perm[cyc[i]] = cyc[(i + 1) % L]
    assert pos == N, 'aut cycle type must cover N'
    pi = list(map(int, a.cperm.split(','))) if a.cperm else list(range(C))
    for (u, v) in P:
        pu, pv = perm[u], perm[v]
        for c in range(C if C > 2 else 1):
            x = lit(u, v, c)
            y = lit(pu, pv, pi[c]) if C > 2 else (lit(pu, pv, 0) if pi[0] == 0 else -lit(pu, pv, 0))
            if x != y: cl.append([-x, y]); cl.append([x, -y])
def alk(lits, k):
    if k <= 0: return
    cl.extend(CardEnc.atleast(lits, bound=k, vpool=pool, encoding=EncType.seqcounter if k*len(lits) < 20000 else EncType.totalizer).clauses)
def amk2(lits, k):
    if k >= len(lits): return
    cl.extend(CardEnc.atmost(lits, bound=k, vpool=pool, encoding=EncType.seqcounter if k*len(lits) < 20000 else EncType.totalizer).clauses)
for e in a.ecount:
    c, lo, hi = map(int, e.split(':')); lits = [lit(u, v, c) for (u, v) in P]
    alk(lits, lo); amk2(lits, hi)
for e in a.degrange:
    c, lo, hi = map(int, e.split(':'))
    for v in range(N):
        lits = [lit(v, w, c) for w in range(N) if w != v]; alk(lits, lo); amk2(lits, hi)
if a.genfile:
    for line in open(a.genfile):
        if not line.strip(): continue
        parts_ = line.split(';'); perm = list(map(int, parts_[0].split()))
        assert sorted(perm) == list(range(N))
        pi = list(map(int, parts_[1].split())) if len(parts_) > 1 and parts_[1].strip() else list(range(C))
        for (u, v) in P:
            pu, pv = perm[u], perm[v]
            for c in range(C if C > 2 else 1):
                x = lit(u, v, c)
                y = lit(pu, pv, pi[c]) if C > 2 else (lit(pu, pv, 0) if pi[0] == 0 else -lit(pu, pv, 0))
                if x != y: cl.append([-x, y]); cl.append([x, -y])
out = sys.stdout if a.o == '-' else open(a.o, 'w')
out.write('p cnf %d %d\n' % (pool.top, len(cl)))
for c_ in cl: out.write(' '.join(map(str, c_)) + ' 0\n')
