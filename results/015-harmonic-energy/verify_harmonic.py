"""Certify harmonic energy of N points on S^{n-1}.
Input: coordinates file (one point per line, comma or space separated, any precision).
Each point is mapped to an EXACT rational point on the unit sphere via inverse stereographic
projection of a rational approximation; then E = sum_{i<j} |x_i-x_j|^{-(n-2)} is enclosed with
mpmath interval arithmetic. Prints the exact-point file (optional) and an upper bound for E.
Usage: python3 certify.py coords.txt [table_value] [--write-exact out.txt]
"""
import sys
from fractions import Fraction
import mpmath
from mpmath import iv

def read_pts(fn):
    P = []
    for l in open(fn):
        l = l.strip()
        if not l or l[0] == '#': continue
        P.append([Fraction(t) for t in l.replace(',', ' ').split()])
    return P

def rationalize(P, den=2 ** 64):
    """Inverse stereographic projection from pole e_n (south pole -e_n used if point is near e_n)."""
    out = []
    for x in P:
        n = len(x)
        sgn = 1 if x[-1] <= 0 else -1          # project from pole sgn*e_n, away from the point
        # u = x[:-1] / (1 - sgn*x_n)
        dnm = 1 - sgn * x[-1]
        u = [Fraction(round(xi / dnm * den), den) for xi in x[:-1]]
        q = sum(ui * ui for ui in u)
        y = [2 * ui / (q + 1) for ui in u] + [sgn * (q - 1) / (q + 1)]
        assert sum(t * t for t in y) == 1
        out.append(y)
    return out

def energy_iv(Y, dps=40):
    iv.dps = dps
    n = len(Y[0]); s = n - 2; N = len(Y)
    E = iv.mpf(0)
    for i in range(N):
        for j in range(i + 1, N):
            d2 = 2 - 2 * sum(a * b for a, b in zip(Y[i], Y[j]))   # exact rational |xi-xj|^2
            D = iv.mpf(d2.numerator) / iv.mpf(d2.denominator)
            if s % 2 == 0:
                E += 1 / D ** (s // 2)
            else:
                E += 1 / (iv.sqrt(D) ** s)
    return E

if __name__ == '__main__':
    fn = sys.argv[1]
    P = read_pts(fn)
    Y = rationalize(P)
    E = energy_iv(Y)
    print('N=%d n=%d' % (len(Y), len(Y[0])))
    print('E in [%s, %s]' % (mpmath.nstr(E.a, 30), mpmath.nstr(E.b, 30)))
    if len(sys.argv) > 2 and not sys.argv[2].startswith('--'):
        Tv = mpmath.mpf(sys.argv[2])
        bar = max(mpmath.mpf('1e-9'), mpmath.mpf('1e-12') * Tv)
        margin = Tv - E.b
        print('table %s  margin(table - upper) = %s  required >= %s  ->  %s' % (sys.argv[2], mpmath.nstr(margin, 12), mpmath.nstr(bar, 3), 'RECORD' if margin >= bar else 'NOT ENOUGH'))
    if '--write-exact' in sys.argv:
        out = sys.argv[sys.argv.index('--write-exact') + 1]
        with open(out, 'w') as f:
            for y in Y: f.write(' '.join(str(t) for t in y) + '\n')
