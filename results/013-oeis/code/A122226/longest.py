# Longest self-avoiding path/cycle (in segments) on the induced nearest-neighbour graph of a point set,
# via OR-tools CP-SAT AddCircuit (optional nodes + a dummy node for open paths).
from ortools.sat.python import cp_model

NB = {'sq': [(1, 0), (-1, 0), (0, 1), (0, -1)],
      'tri': [(1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1)],
      'hex': [(1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1)]}

def graph(lat, pts):
    idx = {p: i for i, p in enumerate(pts)}
    edges = set()
    for p, i in idx.items():
        for d in NB[lat]:
            j = idx.get((p[0] + d[0], p[1] + d[1]))
            if j is not None and i < j:
                edges.add((i, j))
    return sorted(edges)

def solve(lat, pts, mode='longest', lb=None, ub=None, time=60, workers=1, hint=None):
    """mode 'ham': Hamiltonian cycle; 'longest': max segments over open paths and cycles.
    returns (status, value, list of vertex sequence, closed?)"""
    pts = list(pts)
    N = len(pts)
    E = graph(lat, pts)
    m = cp_model.CpModel()
    arcs = []
    real = []
    lits = {}
    for (i, j) in E:
        for (a, b) in ((i, j), (j, i)):
            v = m.NewBoolVar('')
            lits[(a, b)] = v
            arcs.append((a + 1, b + 1, v))
            real.append(v)
    if mode == 'ham':
        m.AddCircuit(arcs)
    else:
        skip = [m.NewBoolVar('') for _ in range(N + 1)]
        for k in range(N + 1):
            arcs.append((k, k, skip[k]))
        for k in range(N):
            a = m.NewBoolVar(''); b = m.NewBoolVar('')
            arcs.append((0, k + 1, a)); arcs.append((k + 1, 0, b))
        m.AddCircuit(arcs)
        # no 2-cycles between real nodes (a cycle needs >=3 vertices)
        for (i, j) in E:
            m.AddBoolOr([lits[(i, j)].Not(), lits[(j, i)].Not()])
        obj = sum(real)
        if lb is not None:
            m.Add(obj >= lb)
        if ub is not None:
            m.Add(obj <= ub)
        m.Maximize(obj)
    s = cp_model.CpSolver()
    s.parameters.max_time_in_seconds = time
    s.parameters.num_workers = workers
    st = s.Solve(m)
    if st not in (cp_model.OPTIMAL, cp_model.FEASIBLE):
        return s.StatusName(st), None, None, None
    succ = {}
    for (a, b), v in lits.items():
        if s.Value(v):
            succ[a] = b
    # recover sequence
    preds = set(succ.values())
    starts = [a for a in succ if a not in preds]
    if starts:
        seq = [starts[0]]; closed = False
    else:
        seq = [next(iter(succ))] if succ else []; closed = True
    while seq and seq[-1] in succ and (not closed or succ[seq[-1]] != seq[0]):
        seq.append(succ[seq[-1]])
    val = len(succ)
    return s.StatusName(st), val, [pts[k] for k in seq], closed
