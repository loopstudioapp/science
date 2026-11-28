#!/usr/bin/env python3
"""Third check for odd n in A396815: a(n) = 2*A211316(n) (proved in the entry),
A211316 via the Green-Ruzsa / Diananda-Yap formula for Z/nZ."""
import sys, re
from sympy import primefactors
def mu(n):
    ps = [p for p in primefactors(n) if p % 3 == 2]
    if ps: p = min(ps); return n * (p + 1) // (3 * p)
    if n % 3 == 0: return n // 3
    return (n - 1) // 3
ok = True
for l in open(sys.argv[1]):
    m = re.search(r"k=2 n=(\d+) a=(\d+)", l)
    if not m: continue
    n, a = int(m[1]), int(m[2])
    if n % 2 == 1:
        good = (a == 2 * mu(n)); ok &= good
        print(n, a, 2 * mu(n), good)
    else:
        good = a <= n - 1 and a <= 2 * mu(n); ok &= good
print("ODD_FORMULA_OK" if ok else "MISMATCH")
