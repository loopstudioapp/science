# Driver for k=5,6,7: orbit count = (raw + sum fixed)/|G|.
#  raw: IE = line inclusion-exclusion (Python, k=5 only); BT = C bitset backtracking (n<=bt_max); BF = published raw b-file.
#  fixed: C program (no3) vs Python (verify.fixed).
import sys, subprocess
sys.path.insert(0, '/tmp/claude-0/oeis/geomA/no3')
import verify
def bf(a):
    d = {}
    for l in open('/tmp/claude-0/oeis/geomA/bfiles/b%s.txt' % a):
        l = l.strip()
        if l and not l.startswith('#'): x, y = l.split()[:2]; d[int(x)] = int(y)
    return d
t, k, n0, n1, bt_max, bname = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), sys.argv[6]
B = bf(bname)
for n in range(n0, n1 + 1):
    mode = [] if n <= bt_max else ['noraw']
    Np = n * n if t == 's' else n * (n + 1) // 2; Wd = (Np + 63) // 64
    exe = '/tmp/claude-0/oeis/geomA/no3/' + ('no3_w%d' % Wd if 3 <= Wd <= 12 and not mode else 'no3')
    out = subprocess.run(['nice', '-n', '10', exe, t, str(n), str(k)] + mode, capture_output=True, text=True).stdout
    FA = [int(x) for x in out.split('fixed:')[1].split('\n')[0].split()]
    rBT = int(out.split('raw=')[1].split()[0]) if 'raw=' in out else None
    P = verify.grid(t, n)
    if n <= 30: FB = [verify.fixed(P, g, k) for g in verify.syms(t, n)]; fsrc = 'fixPy'
    else:
        o2 = subprocess.run(['nice', '-n', '10', '/tmp/claude-0/oeis/geomA/no3/fixed2', t, str(n), str(k)], capture_output=True, text=True).stdout
        FB = [int(x) for x in o2.split('fixed2:')[1].split()]; fsrc = 'fixC2'
    rIE = verify.raw_ie(P, k) if k == 5 else None
    rBF = B.get(n)
    vals = {nm: v for nm, v in (('IE', rIE), ('BT', rBT), ('BF', rBF)) if v is not None}
    if not vals: print(t, k, n, 'NO RAW'); continue
    rr = set(vals.values()); r = list(rr)[0]
    G = len(FA) + 1; tot = r + sum(FA)
    ok = len(rr) == 1 and FA == FB and tot % G == 0
    print(t, k, n, tot // G, 'OK' if ok else 'FAIL', 'raw=%d' % r, '+'.join(sorted(vals)), fsrc, FA, flush=True)
