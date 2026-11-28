#!/usr/bin/env python3
"""Independent witness checker: reads lines 'k=.. n=.. a=.. ... witness=[[...],...]'
and verifies the colour classes are disjoint, inside Z/nZ, each sum-free
(no x,y,z, not necessarily distinct, with x+y=z mod n), and sizes sum to a."""
import sys, re, ast
ok = True
for line in open(sys.argv[1]):
    m = re.search(r"k=(\d+) n=(\d+) .*?a=(\d+).*witness=(\[\[.*?\]\])(?:\s|$)", line)
    if not m: continue
    k, n, a = int(m[1]), int(m[2]), int(m[3]); W = ast.literal_eval(m[4])
    assert len(W) == k
    allel = [e for w in W for e in w]
    good = len(allel) == len(set(allel)) == a and all(0 <= e < n for e in allel)
    for w in W:
        S = set(w)
        for x in S:
            for y in S:
                if (x + y) % n in S: good = False
    print(f"k={k} n={n} a={a} witness_ok={good}")
    ok &= good
print("ALL_OK" if ok else "FAIL")
