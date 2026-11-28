# Method 2 for odd moduli (m = 3, 9): |O_n(Z/m)| = prod_{j=1..n} N_j(m), N_j = #{v in (Z/m)^j : v.v = 1 mod m}
# (Witt's extension theorem over the local ring Z/p^k, p odd: O_n acts transitively on unit vectors and the
#  stabilizer of e_1 is O_{n-1}).  N_j computed by exact DP over coordinates (no closed formula used).
import sys
sys.path.insert(0, '.')
from formula import O9, O_F3, O12, O4
def sphere_counts(m, nmax):
    sq = [0]*m
    for x in range(m): sq[x*x % m] += 1
    dist = [1] + [0]*(m-1)  # distribution of v.v over (Z/m)^0
    out = []
    for j in range(1, nmax+1):
        nd = [0]*m
        for a in range(m):
            if dist[a]:
                for b in range(m):
                    if sq[b]: nd[(a+b) % m] += dist[a]*sq[b]
        dist = nd; out.append(dist[1 % m])
    return out
N = int(sys.argv[1]) if len(sys.argv) > 1 else 20
for m, f in [(3, O_F3), (9, O9)]:
    s = sphere_counts(m, N); p = 1; ok = True
    for n in range(1, N+1):
        p *= s[n-1]
        if p != f(n): ok = False; print('MISMATCH', m, n)
    print(f'm={m}: Witt-product equals formula for n=1..{N}: {ok}')
