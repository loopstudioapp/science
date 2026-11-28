#!/usr/bin/env python3
"""Three cheap independent spot checks of the OEIS results (written separately from code/).
1. A071303 / A071900: brute-force |O_n(Z/4)| (n<=4) and |O_n(Z/8)| (n<=3) by row-by-row backtracking,
   compared with the closed formulas 2^(n(n+1)/2) N(n) and 2^(n^2+1) N(n) of writeups/A071303.md.
   (A071303(n) = |O_n(Z/4)|/2, A071900(n) = |O_n(Z/8)|/4 per that write-up.)
2. A332872: brute force over ordered set partitions for n<=9, compared with a(n) = 4a(n-1) - 2a(n-2) (n>=3).
3. A122223 a(13) = 104: the saved witness path (code/A122223/hex_all.json) is re-checked numerically
   (mpmath, 60 digits): simple, unit steps between honeycomb vertices, all vertices in the closed disk of diameter 13.
   The upper bound 104 is NOT re-checked here.
"""
import itertools, json, os, sys
from math import comb
HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
fails = 0

# ---- 1. orthogonal matrices
def r(m):
    return sum(comb(m, w) for w in range(1, m) if w % 4 == 1)
def Nn(n):
    p = 1
    for m in range(2, n + 1):
        p *= r(m)
    return p
def count_orth(n, q):
    vecs = list(itertools.product(range(q), repeat=n))
    unit = [v for v in vecs if sum(x * x for x in v) % q == 1]
    def rec(rows):
        if len(rows) == n:
            return 1
        return sum(rec(rows + [v]) for v in unit
                   if all(sum(a * b for a, b in zip(v, u)) % q == 0 for u in rows))
    return rec([])
for q, nmax, f in ((4, 4, lambda n: 2 ** (n * (n + 1) // 2) * Nn(n)), (8, 3, lambda n: 2 ** (n * n + 1) * Nn(n))):
    for n in range(1, nmax + 1):
        bf = count_orth(n, q); fo = f(n) if n > 1 else None
        ok = (fo is None) or bf == fo
        fails += not ok
        print(f"{'OK  ' if ok else 'FAIL'} |O_{n}(Z/{q})| brute force {bf}  formula {fo}")

# ---- 2. A332872
def a332872(n):
    if n == 0:
        return 1
    cnt = 0
    els = list(range(1, n + 1))
    # assign each element a block index 0..k-1, all blocks non-empty, ordered
    for k in range(1, n + 1):
        for lab in itertools.product(range(k), repeat=n):
            if len(set(lab)) != k:
                continue
            blocks = [[e for e, l in zip(els, lab) if l == b] for b in range(k)]
            if all(max(blocks[i]) < min(blocks[j]) for i in range(k) for j in range(i + 2, k)):
                cnt += 1
    return cnt
bf = [a332872(n) for n in range(0, 9)]
rec = [1, 1, 3]
while len(rec) < len(bf):
    rec.append(4 * rec[-1] - 2 * rec[-2])
ok = bf == rec; fails += not ok
print(f"{'OK  ' if ok else 'FAIL'} A332872 brute force a(0..8) = {bf}; recurrence {rec}")

# ---- 3. A122223 a(13)
import mpmath as mp
mp.mp.dps = 60
S3 = mp.sqrt(3)
E = lambda p: (p[0] + mp.mpf(p[1]) / 2, p[1] * S3 / 2)
w = json.load(open(os.path.join(HERE, "code/A122223/hex_all.json")))["13"]
q, s, seq = w["wit"]["q"], w["wit"]["s"], [tuple(p) for p in w["wit"]["seq"]]
n = 13; R = mp.mpf(n) / 2
b = E((1, 0)); e = E((q[0] + 1, q[1]))      # two lattice points on the circle (convention of the saved witness)
dx, dy = e[0] - b[0], e[1] - b[1]; d = mp.sqrt(dx * dx + dy * dy); h = mp.sqrt(R * R - d * d / 4)
cx, cy = (b[0] + e[0]) / 2 - s * h * dy / d, (b[1] + e[1]) / 2 + s * h * dx / d
errs = []
if len(set(seq)) != len(seq): errs.append("not simple")
if any((p[0] - p[1]) % 3 == 0 for p in seq): errs.append("point not on honeycomb")
if any((E(p)[0] - cx) ** 2 + (E(p)[1] - cy) ** 2 > R * R + mp.mpf(10) ** -40 for p in seq): errs.append("point outside disk")
for a, c in zip(seq, seq[1:]):
    if abs((E(a)[0] - E(c)[0]) ** 2 + (E(a)[1] - E(c)[1]) ** 2 - 1) > mp.mpf(10) ** -40: errs.append(f"non-unit step {a}->{c}"); break
ok = not errs and len(seq) - 1 == 104; fails += not ok
print(f"{'OK  ' if ok else 'FAIL'} A122223 n=13 witness: {len(seq)} vertices, {len(seq)-1} unit segments in closed disk of diameter 13 {errs}")
print(f"spot checks: {fails} failures"); sys.exit(1 if fails else 0)
