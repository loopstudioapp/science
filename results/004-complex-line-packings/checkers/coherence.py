#!/usr/bin/env python3
"""Independent check of complex line packings (Game of Sloanes file format: 2*d*n numbers,
first d*n real parts then d*n imaginary parts, vector k = entries k*d .. k*d+d-1).
Coherence = max_{i<j} |<u_i,u_j>| / (|u_i||u_j|), computed for ALL pairs in 40-digit arithmetic.
usage: coherence.py claims.tsv      (checks each row: computed coherence <= new_coherence + 1e-10
                                      and < previous_best)"""
import sys, csv
from mpmath import mp, mpf, mpc, sqrt, fabs
mp.dps = 40
def coherence(fn, d, n):
    a = open(fn).read().split(); assert len(a) == 2*d*n, (fn, len(a))
    re_, im = [mpf(x) for x in a[:d*n]], [mpf(x) for x in a[d*n:]]
    V = [[mpc(re_[k*d+i], im[k*d+i]) for i in range(d)] for k in range(n)]
    nr = [sqrt(sum(abs(x)**2 for x in v)) for v in V]
    best = mpf(0)
    for i in range(n):
        for j in range(i+1, n):
            s = abs(sum(V[i][t].conjugate()*V[j][t] for t in range(d))) / (nr[i]*nr[j])
            if s > best: best = s
    return best
bad = 0
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t'):
    d, n = int(r['d']), int(r['n']); c = coherence(r['file'], d, n)
    ok = c <= mpf(r['new_coherence']) + mpf('1e-10') and c < mpf(r['previous_best'])
    bad += not ok
    print(f"{d}x{n} coherence={mp.nstr(c, 15)} claimed={r['new_coherence']} previous={r['previous_best']} {'OK' if ok else 'FAIL'}")
print('failures', bad); sys.exit(1 if bad else 0)
