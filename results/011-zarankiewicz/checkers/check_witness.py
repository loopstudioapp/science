#!/usr/bin/env python3
"""Standalone checker for z(m,n;2,3) witness matrices.

Usage: python3 check_witness.py FILE [FILE ...]

Each FILE holds an m x n 0/1 matrix, one row per line as a string of 0/1 characters
(blank lines ignored). The file name zM_N_2_3.txt states m and n; they are checked against
the matrix. The checker verifies that no two rows have 1s in 3 common columns, i.e. the matrix
has no 2 x 3 all-ones submatrix (2 rows, 3 columns), and reports m, n and the number of ones,
which is then a lower bound z(m,n;2,3) >= ones.
Also prints a summary of the DRAT logs in ../drat_checks/ (lines "s VERIFIED" from drat-trim)
when that directory exists next to the checker's family folder.
"""
import os
import re
import sys
from itertools import combinations


def check(path):
    rows = [l.strip() for l in open(path) if l.strip()]
    if not rows:
        return False, "empty file"
    n = len(rows[0])
    for i, r in enumerate(rows):
        if len(r) != n or set(r) - set("01"):
            return False, "row %d malformed" % i
    m = len(rows)
    ones = sum(r.count("1") for r in rows)
    sets = [{j for j, c in enumerate(r) if c == "1"} for r in rows]
    worst = 0
    for a, b in combinations(range(m), 2):
        c = len(sets[a] & sets[b])
        worst = max(worst, c)
        if c >= 3:
            return False, "rows %d,%d share %d columns (2x3 all-ones submatrix)" % (a, b, c)
    mt = re.match(r"z(\d+)_(\d+)_2_3\.txt$", os.path.basename(path))
    if mt and (int(mt.group(1)), int(mt.group(2))) != (m, n):
        return False, "file name says %sx%s but matrix is %dx%d" % (mt.group(1), mt.group(2), m, n)
    return True, "m=%d n=%d ones=%d max common columns of two rows=%d -> OK: z(%d,%d;2,3) >= %d" % (
        m, n, ones, worst, m, n, ones)


def main():
    files = sys.argv[1:]
    if not files:
        sys.exit(__doc__)
    bad = 0
    for f in files:
        ok, msg = check(f)
        print("%s: %s" % (f, msg if ok else "FAIL: " + msg))
        bad += not ok
    d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "drat_checks")
    if os.path.isdir(d):
        total = distinct = 0
        for name in sorted(os.listdir(d)):
            lines = [l.strip() for l in open(os.path.join(d, name)) if l.strip()]
            ver = [l.split()[0] for l in lines if l.endswith("s VERIFIED")]
            other = len(lines) - len(ver)
            total += len(ver)
            distinct += len(set(ver))
            print("drat_checks/%s: %d 's VERIFIED' lines (%d distinct cases), %d other lines"
                  % (name, len(ver), len(set(ver)), other))
        print("drat_checks total: %d 's VERIFIED' lines, %d distinct cases" % (total, distinct))
    print("%d/%d witnesses OK" % (len(files) - bad, len(files)))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
