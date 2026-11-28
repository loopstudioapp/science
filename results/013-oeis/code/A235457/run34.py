# Driver for k=3,4: orbit count = (raw + sum of fixed)/|G| with
#  raw: method A = rawvec (difference-vector formula), method B = line inclusion-exclusion (verify.raw_ie, n<=ie_max),
#       also compared to published raw b-file where available;
#  fixed counts: method A = C program no3 (noraw), method B = verify.fixed (Python).
import sys, subprocess
sys.path.insert(0, '/tmp/claude-0/oeis/geomA/no3')
from rawvec import raw
import verify
def bf(a):
    d = {}
    for l in open('/tmp/claude-0/oeis/geomA/bfiles/b%s.txt' % a):
        l = l.strip()
        if l and not l.startswith('#'): x, y = l.split()[:2]; d[int(x)] = int(y)
    return d
t, k, n0, n1, ie_max, bname = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), sys.argv[6]
B = bf(bname)
for n in range(n0, n1 + 1):
    out = subprocess.run(['/tmp/claude-0/oeis/geomA/no3/no3', t, str(n), str(k), 'noraw'], capture_output=True, text=True).stdout
    FA = [int(x) for x in out.split('fixed:')[1].split()]
    P = verify.grid(t, n)
    if n <= 30: FB = [verify.fixed(P, g, k) for g in verify.syms(t, n)]; fsrc = 'fixPy'
    else:
        o2 = subprocess.run(['nice', '-n', '10', '/tmp/claude-0/oeis/geomA/no3/fixed2', t, str(n), str(k)], capture_output=True, text=True).stdout
        FB = [int(x) for x in o2.split('fixed2:')[1].split()]; fsrc = 'fixC2'
    rA = raw(t, n, k)
    rB = verify.raw_ie(P, k) if n <= ie_max else None
    rC = B.get(n)
    G = len(FA) + 1
    tot = rA + sum(FA)
    ok = (FA == FB) and (rB is None or rB == rA) and (rC is None or rC == rA) and tot % G == 0
    print(t, k, n, tot // G, 'OK' if ok else 'FAIL', 'rawIE' if rB is not None else '-', 'bfile' if rC is not None else '-', fsrc, FA, flush=True)
