#!/usr/bin/env python3
"""certify_comp.py k [workers] : certify every jump grt(2^m,k)=N of runs/transv_k<k>.txt.
Lower side (tau(N-1) <= m): the stored minimum transversal at N-1 is checked directly (size <= m, hits every k-AP).
Upper side (tau(N) > m): the k-AP hypergraph on the first N primes splits into connected components C_1..C_s;
any transversal T satisfies |T| >= sum_c tau(C_c). For each component we DRAT-prove (kissat + drat-trim) that
'every AP of C hit, at most t_c - 1 elements of C deleted' is UNSAT, and check sum t_c >= m+1.
t_c itself is only a target from RC2; soundness rests on the DRAT proofs. Components are cached across N.
APs are enumerated here independently of gen.py."""
import sys, os, subprocess, json, hashlib, time
from multiprocessing import Pool
from pysat.card import CardEnc, EncType
from pysat.examples.rc2 import RC2
from pysat.formula import WCNF
T = '/tmp/claude-0/s/tools'; KIS = f'{T}/kissat/build/kissat'; DT = f'{T}/drat-trim/drat-trim'
W = '/mnt/project-files/arith-ramsey'
k = int(sys.argv[1]); NW = int(sys.argv[2]) if len(sys.argv) > 2 else 3
CD = f'/tmp/claude-0/s/gt/comp_k{k}'; os.makedirs(CD, exist_ok=True)

def primes(n):
    out = []; c = 2
    while len(out) < n:
        if all(c % p for p in out if p * p <= c): out.append(c)
        c += 1
    return out

def kaps(S, k):
    s = set(S); res = []
    for a in S:
        for b in S:
            if b <= a: continue
            d = b - a
            if a + (k - 1) * d > S[-1]: break
            if all(a + j * d in s for j in range(k)): res.append(tuple(a + j * d for j in range(k)))
    return res

def components(A):
    par = {}
    def f(x):
        while par.setdefault(x, x) != x:
            par[x] = par.setdefault(par[x], par[x]); x = par[x]
        return x
    for ap in A:
        for x in ap[1:]:
            a, b = f(ap[0]), f(x)
            if a != b: par[b] = a
    comps = {}
    for ap in A: comps.setdefault(f(ap[0]), []).append(ap)
    return [tuple(sorted(c)) for c in comps.values()]

def prove(comp):
    """returns (key, t, ok, info). t = RC2 optimum; ok = DRAT proof of 'at most t-1' UNSAT verified."""
    key = hashlib.sha1(repr(comp).encode()).hexdigest()[:16]
    fn = f'{CD}/{key}.json'
    if os.path.exists(fn): return json.load(open(fn))
    el = sorted({x for ap in comp for x in ap}); idx = {x: i + 1 for i, x in enumerate(el)}; n = len(el)
    w = WCNF()
    for ap in comp: w.append([idx[x] for x in ap])
    for i in range(n): w.append([-(i + 1)], weight=1)
    with RC2(w) as r: r.compute(); t = r.cost
    cl = [[idx[x] for x in ap] for ap in comp]
    if t - 1 == 0: cl += [[-(i + 1)] for i in range(n)]; nv = n
    else:
        enc = CardEnc.atmost(lits=list(range(1, n + 1)), bound=t - 1, top_id=n, encoding=EncType.seqcounter)
        cl += enc.clauses; nv = max(n, enc.nv)
    cnf = f'{CD}/{key}.cnf'; pr = f'{CD}/{key}.drat'
    with open(cnf, 'w') as f:
        f.write(f'p cnf {nv} {len(cl)}\n'); f.write(''.join(' '.join(map(str, c)) + ' 0\n' for c in cl))
    t0 = time.time()
    p = subprocess.run([KIS, '-q', '--no-binary', cnf, pr], capture_output=True, text=True)
    q = subprocess.run([DT, cnf, pr, '-t', '50000'], capture_output=True, text=True)
    ok = 's UNSATISFIABLE' in p.stdout and 's VERIFIED' in q.stdout
    res = {'key': key, 't': t, 'ok': ok, 'n': n, 'aps': len(comp), 'sec': round(time.time() - t0, 1)}
    json.dump(res, open(fn, 'w'))
    os.remove(pr); os.remove(cnf)
    return res

if __name__ == '__main__':
    rows = [l.split() for l in open(f'{W}/runs/transv_k{k}.txt')]
    tr = {int(r[0]): list(map(int, r[2:])) for r in rows}; tau = {int(r[0]): int(r[1]) for r in rows}
    jumps = []; p = 0
    for r in rows:
        n, t = int(r[0]), int(r[1])
        while t > p: jumps.append((p, n)); p += 1
    P = primes(max(n for _, n in jumps))
    L = open(f'{W}/runs/transv_certcomp_k{k}.log', 'a')
    L.write(f"{time.strftime('%H:%M', time.gmtime())} START k={k} jumps={len(jumps)}\n"); L.flush()
    todo = {}; plan = []
    for m, N in jumps:
        cs = components(kaps(P[:N], k)); plan.append((m, N, cs))
        for c in cs: todo[c] = 1
    # small components first
    with Pool(NW) as pool:
        res = {}
        for c, r in zip(sorted(todo, key=len), pool.imap(prove, sorted(todo, key=len), chunksize=1)):
            res[c] = r
    allok = True; summary = []
    for m, N, cs in plan:
        S = P[:N - 1]; ts = set(tr[N - 1])
        lower = len(ts) <= m and ts <= set(S) and all(any(x in ts for x in ap) for ap in kaps(S, k))
        tot = sum(res[c]['t'] for c in cs); proofs = all(res[c]['ok'] for c in cs)
        ok = lower and proofs and tot >= m + 1
        allok &= ok
        line = {'m': m, 'N': N, 'lower_ok': lower, 'comps': len(cs), 'sum_t': tot, 'drat_all': proofs, 'pass': ok}
        summary.append(line); L.write(json.dumps(line) + '\n'); L.flush()
    D = f'{W}/results/transv_k{k}_certcomp'; os.makedirs(D, exist_ok=True)
    json.dump({'k': k, 'jumps': summary, 'components': list(res.values()), 'all_pass': allok}, open(f'{D}/summary.json', 'w'))
    L.write(f"{time.strftime('%H:%M', time.gmtime())} END k={k} pass={sum(s['pass'] for s in summary)} fail={sum(not s['pass'] for s in summary)}\n")
    print('all_pass', allok)
