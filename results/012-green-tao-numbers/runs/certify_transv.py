#!/usr/bin/env python3
"""certify_transv.py k N m : certify grt(2^m, k) = N, i.e. tau_k(N-1) <= m < tau_k(N), where tau_k(n) is the
minimum number of primes among the first n primes meeting every k-term AP contained in them.
 (a) N-1: take the transversal stored in runs/transv_k<k>.txt (or solve), check directly that it has size <= m
     and meets every k-AP among the first N-1 primes (APs enumerated independently of gen.py).
 (b) N: CNF 'R_i = prime i deleted; every k-AP has a deleted term; at most m deleted' -> kissat DRAT -> drat-trim.
(gen.py/certify.py with one colour omit the 'coloured or deleted' clause, so they cannot be used for this.)"""
import sys, os, subprocess, time, json
from pysat.card import CardEnc, EncType
T = '/tmp/claude-0/s/tools'; KIS = f'{T}/kissat/build/kissat'; DT = f'{T}/drat-trim/drat-trim'
k, N, m = map(int, sys.argv[1:4])

def primes(n):
    out = []; c = 2
    while len(out) < n:
        if all(c % p for p in out if p * p <= c): out.append(c)
        c += 1
    return out

def kaps(S, k):
    # independent enumeration: all (a, d>0) with a, a+d, ..., a+(k-1)d in S
    s = set(S); res = []
    for a in S:
        for b in S:
            if b <= a: continue
            d = b - a
            if a + (k - 1) * d > S[-1]: break
            if all(a + j * d in s for j in range(k)): res.append([a + j * d for j in range(k)])
    return res

tag = f"transv_k{k}_m{m}_N{N}"
D = f"/tmp/claude-0/s/gt/results/{tag}"; os.makedirs(D, exist_ok=True)
res = {'tag': tag}
P = primes(N)
# (a) lower bound at N-1
S = P[:N - 1]
tr = None
fn = f'/mnt/project-files/arith-ramsey/runs/transv_k{k}.txt'
for line in open(fn):
    f = line.split()
    if int(f[0]) == N - 1: tr = list(map(int, f[2:])); break
assert tr is not None, 'no stored transversal'
ts = set(tr)
res['lower_ok'] = len(ts) <= m and ts <= set(S) and all(any(x in ts for x in ap) for ap in kaps(S, k))
open(f'{D}/witness_N{N-1}.txt', 'w').write(json.dumps({'n': N - 1, 'k': k, 'deleted': sorted(ts)}) + '\n')
# (b) UNSAT at N
idx = {p: i + 1 for i, p in enumerate(P)}
cl = [[idx[x] for x in ap] for ap in kaps(P, k)]
enc = CardEnc.atmost(lits=list(range(1, N + 1)), bound=m, top_id=N, encoding=EncType.seqcounter)
cl += enc.clauses; nv = max(N, enc.nv)
with open(f'{D}/unsat.cnf', 'w') as f:
    f.write(f'p cnf {nv} {len(cl)}\n'); f.write(''.join(' '.join(map(str, c)) + ' 0\n' for c in cl))
t = time.time()
p = subprocess.run([KIS, '-q', '--no-binary', f'{D}/unsat.cnf', f'{D}/proof.drat'], capture_output=True, text=True)
res['solve_s'] = round(time.time() - t, 1); res['unsat'] = 's UNSATISFIABLE' in p.stdout
t = time.time()
q = subprocess.run([DT, f'{D}/unsat.cnf', f'{D}/proof.drat', '-t', '50000'], capture_output=True, text=True)
res['drat_s'] = round(time.time() - t, 1); res['drat'] = 's VERIFIED' in q.stdout
open(f'{D}/drat_check.txt', 'w').write(q.stdout[-2000:])
res['pass'] = res['lower_ok'] and res['unsat'] and res['drat']
print(json.dumps(res)); open(f'{D}/result.json', 'w').write(json.dumps(res) + '\n')
if res['drat']: os.remove(f'{D}/proof.drat')
