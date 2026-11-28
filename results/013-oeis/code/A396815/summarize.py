#!/usr/bin/env python3
"""Collect method-1 values and method-2 (SAT at a, UNSAT at a+1) confirmations.
usage: summarize.py k m1file[,m1file...] m2file[,m2file...]"""
import sys, re
k = int(sys.argv[1])
A = {}; T1 = {}
for f in sys.argv[2].split(','):
    for l in open(f):
        m = re.search(rf"^k={k} n=(\d+) a=(\d+) unsat_time=([\d.]+)s total=([\d.]+)s", l)
        if m: A[int(m[1])] = int(m[2]); T1[int(m[1])] = float(m[4])
S = {}; U = {}; T2 = {}
for f in sys.argv[3].split(','):
    for l in open(f):
        m = re.search(rf"^k={k} n=(\d+) m>=(\d+) (SAT|UNSAT) time=([\d.]+)s", l)
        if not m: continue
        n, mm, r, t = int(m[1]), int(m[2]), m[3], float(m[4])
        if r == 'SAT': S.setdefault(n, set()).add(mm)
        else: U.setdefault(n, set()).add(mm)
        T2[n] = T2.get(n, 0) + t
for n in sorted(A):
    a = A[n]
    ok2 = (a in S.get(n, ())) and (a + 1 in U.get(n, ()))
    print(f"n={n} a={a} m1_time={T1[n]:.1f}s m2_confirmed={ok2} m2_time={T2.get(n,0):.1f}s")
