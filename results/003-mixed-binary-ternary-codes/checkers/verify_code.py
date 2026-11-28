#!/usr/bin/env python3
"""Independent checker for a (possibly mixed-alphabet) code.
usage: verify_code.py CODEFILE SPEC d [M]
SPEC like "2x7,3x5" (7 binary coordinates then 5 ternary) or "4x10".
Each line of CODEFILE is one codeword written as digits.
Checks: right length, symbols in range, distinct words, all pairwise Hamming distances >= d.
Prints size, min distance and distance distribution."""
import sys, itertools, collections
f, spec, d = sys.argv[1], sys.argv[2], int(sys.argv[3])
Q = []
for part in spec.split(','):
    q, r = map(int, part.split('x')); Q += [q] * r
n = len(Q)
words = [l.strip() for l in open(f) if l.strip()]
for w in words:
    assert len(w) == n, ("bad length", w)
    for c, ch in enumerate(w):
        assert 0 <= int(ch) < Q[c], ("bad symbol", w, c)
assert len(set(words)) == len(words), "duplicate words"
dist = collections.Counter()
mind = n + 1
for a, b in itertools.combinations(words, 2):
    x = sum(1 for u, v in zip(a, b) if u != v)
    dist[x] += 1
    mind = min(mind, x)
print(f"M={len(words)} n={n} spec={spec} min distance={mind} distribution={dict(sorted(dist.items()))}")
ok = mind >= d and (len(sys.argv) < 5 or len(words) >= int(sys.argv[4]))
print("OK" if ok else "FAIL")
sys.exit(0 if ok else 1)
