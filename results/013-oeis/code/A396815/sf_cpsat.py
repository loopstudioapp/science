#!/usr/bin/env python3
"""Method 2 (independent): OR-tools CP-SAT optimisation model.
Integer colour variable per element: col[i] in {0..k} (0 = not in the set),
boolean channelling b[i][c] <-> col[i]==c, forbid monochromatic x+y=z mod n
via linear constraints b[x][c]+b[y][c]+b[z][c] <= 2 (or 2*b[x]+b[z]<=2 for x=y),
maximise sum of indicators. Single worker, no symmetry breaking.
Usage: sf_cpsat.py k n [timelimit]
"""
import sys, time
from ortools.sat.python import cp_model

def run(k, n, tl=3000.0):
    md = cp_model.CpModel()
    col = {i: md.NewIntVar(0, k, f"c{i}") for i in range(n)}
    md.Add(col[0] == 0)
    b = {}
    for i in range(n):
        for c in range(1, k + 1):
            b[i, c] = md.NewBoolVar(f"b{i}_{c}")
            md.Add(col[i] == c).OnlyEnforceIf(b[i, c])
            md.Add(col[i] != c).OnlyEnforceIf(b[i, c].Not())
    for c in range(1, k + 1):
        for x in range(n):
            for y in range(n):
                z = (x + y) % n
                if x == y:
                    md.Add(2 * b[x, c] + b[z, c] <= 2) if z != x else md.Add(b[x, c] == 0)
                else:
                    if z in (x, y):
                        continue  # x+y=x forces y=0, excluded by col[0]==0
                    md.Add(b[x, c] + b[y, c] + b[z, c] <= 2)
    obj = sum(b[i, c] for i in range(n) for c in range(1, k + 1))
    md.Maximize(obj)
    s = cp_model.CpSolver()
    s.parameters.num_search_workers = 1
    s.parameters.max_time_in_seconds = tl
    t = time.time()
    st = s.Solve(md)
    dt = time.time() - t
    wit = [[i for i in range(n) if s.Value(col[i]) == c] for c in range(1, k + 1)]
    return s.StatusName(st), int(s.ObjectiveValue()), int(s.BestObjectiveBound()), wit, dt

if __name__ == '__main__':
    k = int(sys.argv[1]); n = int(sys.argv[2]); tl = float(sys.argv[3]) if len(sys.argv) > 3 else 3000.0
    st, val, bd, wit, dt = run(k, n, tl)
    print(f"k={k} n={n} status={st} a={val} bound={bd} time={dt:.1f}s witness={wit}", flush=True)
