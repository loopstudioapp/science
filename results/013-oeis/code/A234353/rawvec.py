# Raw counts for k=3,4 via difference-vector sums (no line enumeration):
# T3 = #collinear triples = sum over unordered pairs of (g-1) interior points, Q4 = sum C(g-1,2).
# raw3 = C(N,3)-T3 ; raw4 = C(N,4) - T3*(N-3) + 3*Q4
import sys
from math import gcd, comb
def counts(t, n):
    m = n - 1; T3 = 0; Q4 = 0
    for a in range(-m, m + 1):
        for b in range(-m, m + 1):
            if (a, b) <= (0, 0): continue  # one of each +-v pair
            g = gcd(a, b)
            if g < 2: continue
            if t == 's': c = (n - abs(a)) * (n - abs(b))
            else:
                r = m - max(0, -a) - max(0, -b) - max(0, a + b)
                c = (r + 1) * (r + 2) // 2 if r >= 0 else 0
            T3 += c * (g - 1); Q4 += c * comb(g - 1, 2)
    N = n * n if t == 's' else n * (n + 1) // 2
    return N, T3, Q4
def raw(t, n, k):
    N, T3, Q4 = counts(t, n)
    return comb(N, 3) - T3 if k == 3 else comb(N, 4) - T3 * (N - 3) + 3 * Q4
if __name__ == '__main__':
    t, k, n0, n1 = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
    for n in range(n0, n1 + 1): print(n, raw(t, n, k))
