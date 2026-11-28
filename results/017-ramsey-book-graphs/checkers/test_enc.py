#!/usr/bin/env python3
"""test_enc.py mat specs... : take a good colouring matrix, make 200 variants (0-3 random edge flips),
check that (gen.py CNF without symmetry breaking + unit clauses) is SAT iff check.py says GOOD."""
import sys, random, subprocess, itertools, os, tempfile
from pysat.solvers import Cadical153
mat, specs = sys.argv[1], sys.argv[2:]
S = os.path.dirname(os.path.abspath(__file__))
M = [list(l.strip()) for l in open(mat) if l.strip()]; N = len(M); C = max(2, len(specs))
cnf = subprocess.run([sys.executable, S + '/gen.py', str(N)] + specs, capture_output=True, text=True).stdout.split('\n')
cls = [list(map(int, l.split()[:-1])) for l in cnf[1:] if l.strip()]
P = list(itertools.combinations(range(N), 2)); random.seed(1); agree = 0; goods = 0
for t in range(200):
    A = [r[:] for r in M]
    for _ in range(random.choice([0, 1, 1, 2, 3])):
        u, v = random.sample(range(N), 2); c = str(random.randrange(C)); A[u][v] = A[v][u] = c
    units = []
    for idx, (u, v) in enumerate(P):
        c = int(A[u][v])
        if C == 2: units.append([idx + 1] if c == 0 else [-(idx + 1)])
        else: units.append([idx * C + c + 1])
    with Cadical153(bootstrap_with=cls + units) as s: sat = s.solve()
    f = tempfile.NamedTemporaryFile('w', delete=False); f.write('\n'.join(''.join(r) for r in A)); f.close()
    good = 'GOOD' in subprocess.run([sys.executable, S + '/check.py', f.name] + specs, capture_output=True, text=True).stdout
    os.unlink(f.name); agree += (sat == good); goods += good
print('agree %d/200 (good %d)' % (agree, goods))
