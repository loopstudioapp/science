# Exact enumeration of all "maximal" lattice point sets covered by a closed disk of diameter n.
# Lattices (integer lattice coordinates):
#   sq  : square lattice, Euclidean = (x, y)
#   tri : triangular lattice, Euclidean = x*(1,0) + y*(1/2, sqrt3/2)
#   hex : honeycomb = triangular points with (x-y) mod 3 != 0 (edge length 1)
# Every set S(c) of points in a closed disk of radius R=n/2 is contained in a set S(c') where c'
# has two lattice points on its boundary; we enumerate all such c' (p fixed by translation symmetry).
# Exact predicate: x in D(c,R) with c = (p+q)/2 + s*t*perp(q-p), t = sqrt(n^2-D)/(2 sqrt D)
#   <=> A*sqrt(D) <= s*C*sqrt(E),  A=|x|^2 - x.q, C=cross(q,x), D=|q|^2, E=n^2-D  (p at origin)
import numpy as np

def lattice_points(lat, rad2, shift=(0, 0)):
    """lattice points x (relative to base point 'shift') with |x - shift|^2 <= rad2 (in lattice coords) """
    m = int(np.ceil(np.sqrt(rad2 * 4 / 3))) + 2
    xs, ys = np.meshgrid(np.arange(-m, m + 1), np.arange(-m, m + 1))
    xs = xs.ravel(); ys = ys.ravel()
    if lat == 'sq':
        q = xs * xs + ys * ys
    else:
        q = xs * xs + xs * ys + ys * ys
    keep = q <= rad2
    if lat == 'hex':
        keep &= ((xs + shift[0] - ys - shift[1]) % 3) != 0
    return xs[keep].astype(np.int64), ys[keep].astype(np.int64)

def candidate_sets(lat, n):
    """yield (q, s, set of relative points) for every two-point-boundary center; p = origin (shift P0)."""
    P0 = (1, 0) if lat == 'hex' else (0, 0)   # honeycomb base point in coset 1
    n2 = n * n
    X, Y = lattice_points(lat, n2, P0)        # all x with |x-p| <= n (others can't be in disk with p)
    out = []
    for i in range(len(X)):
        q1, q2 = int(X[i]), int(Y[i])
        if q1 == 0 and q2 == 0:
            continue
        if lat == 'sq':
            D = q1 * q1 + q2 * q2
            A = X * X + Y * Y - (X * q1 + Y * q2)          # A (integer)
            C = q1 * Y - q2 * X
            E = n2 - D
            L2 = A * A * D
            R2 = C * C * E
        else:
            D = q1 * q1 + q1 * q2 + q2 * q2
            # 2*(x.q) = 2x1q1 + x1q2 + x2q1 + 2x2q2
            A = 2 * (X * X + X * Y + Y * Y) - (2 * X * q1 + X * q2 + Y * q1 + 2 * Y * q2)  # = 2A
            C = q1 * Y - q2 * X                              # Euclidean cross = sqrt3/2 * C
            E = n2 - D
            L2 = A * A * D                                   # (2A)^2 D = 4 A^2 D
            R2 = 3 * C * C * E                               # 4 * (3/4) C^2 E
        if E < 0:
            continue
        for s in ((1,) if E == 0 else (1, -1)):
            Rs = s * C           # sign of right side (E>=0)
            sl = np.sign(A); sr = np.sign(Rs) if E > 0 else np.zeros_like(A)
            inside = np.where((sl <= 0) & (sr >= 0), True,
                     np.where((sl > 0) & (sr <= 0), False,
                     np.where((sl > 0), L2 <= R2, L2 >= R2)))
            out.append(((q1, q2), s, (X[inside] + P0[0], Y[inside] + P0[1])))
    return out

def canon(xs, ys):
    pts = sorted(zip(xs.tolist(), ys.tolist()))
    a, b = pts[0]
    return tuple((x - a, y - b) for x, y in pts)

def distinct_sets(lat, n):
    seen = {}
    for q, s, (xs, ys) in candidate_sets(lat, n):
        key = canon(xs, ys)
        if key not in seen:
            seen[key] = (q, s, tuple(zip(xs.tolist(), ys.tolist())))
    return seen

if __name__ == '__main__':
    import sys
    lat = sys.argv[1]; lo, hi = int(sys.argv[2]), int(sys.argv[3])
    for n in range(lo, hi + 1):
        ds = distinct_sets(lat, n)
        mx = max(len(k) for k in ds)
        print(n, mx, len(ds), flush=True)
