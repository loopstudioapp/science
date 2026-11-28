#!/usr/bin/env python3
"""Independent checker: reads a 0/1 matrix (lines of digits; other lines ignored),
reports #ones and whether it has an all-ones s x t submatrix (s rows, t columns),
by brute force over all s-subsets of rows and counting common columns."""
import sys, itertools
s, t = int(sys.argv[2]), int(sys.argv[3])
M = [list(map(int, l.strip())) for l in open(sys.argv[1]) if l.strip() and set(l.strip()) <= {'0', '1'}]
m, n = len(M), len(M[0])
assert all(len(r) == n for r in M)
ones = sum(map(sum, M))
bad = False
for rows in itertools.combinations(range(m), s):
    common = sum(1 for c in range(n) if all(M[r][c] for r in rows))
    if common >= t: bad = True; break
print(f"{m}x{n} ones={ones} contains_all_ones_{s}x{t}={bad}")
