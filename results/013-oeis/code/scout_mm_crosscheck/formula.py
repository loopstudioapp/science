# Formulas for |O_n(Z/m)| (number of n x n matrices M mod m with M M^T = I mod m), m = 3,4,8,9,12.
# A071302(n)=|O_n(F_3)|/2, A071303=|O_n(Z/4)|/2, A071307=|O_n(Z/9)|/2, A071310=|O_n(Z/12)|/4, A071900=|O_n(Z/8)|/4
from math import comb, prod
import sys

def O_F3(n, q=3):
    # order of orthogonal group of the form x1^2+...+xn^2 over F_q, q odd
    if n == 0: return 1
    if n % 2 == 1:
        m = n // 2
        return 2 * q**(m*m) * prod(q**(2*i) - 1 for i in range(1, m+1))
    m = n // 2
    disc = (-1)**m  # discriminant (-1)^m * det, det = 1
    # is disc a square in F_q?
    sq = pow(disc % q, (q-1)//2, q) == 1
    eps = 1 if sq else -1
    return 2 * q**(m*(m-1)) * (q**m - eps) * prod(q**(2*i) - 1 for i in range(1, m))

def c(k):  # number of v in F_2^k with wt(v) = 1 mod 4, minus 1 if k = 1 mod 4 (all-ones vector excluded)
    return sum(comb(k, w) for w in range(1, k+1, 4)) - (1 if (k % 4 == 1 and k > 1) else 0)

def G(n):  # |G_n| = image of O_n(Z/4) in GL_n(F_2)
    return prod(c(k) for k in range(1, n+1))

def O4(n): return 2**(n*(n+1)//2) * G(n)
def O8(n): return 2**(n*n+1) * G(n)
def O9(n): return 3**(n*(n-1)//2) * O_F3(n)
def O12(n): return O4(n) * O_F3(n)

seqs = {
 'A071302': lambda n: O_F3(n)//2,
 'A071303': lambda n: O4(n)//2,
 'A071307': lambda n: O9(n)//2,
 'A071310': lambda n: O12(n)//4,
 'A071900': lambda n: O8(n)//4,
}
known = {
 'A071302': [1,4,24,576,51840,13063680,9170703360,19808719257600,131569513308979200],
 'A071303': [1,8,192,12288,1966080,1509949440,5411658792960],
 'A071307': [1,12,648,419904,3061100160],
 'A071310': [1,32,4608,7077888,101921587200,19725496300339200,49628717475771816345600],
 'A071900': [1,16,1536,786432,2013265920],
}
if __name__ == '__main__':
    N = int(sys.argv[1]) if len(sys.argv) > 1 else 15
    for name, f in seqs.items():
        vals = [f(n) for n in range(1, N+1)]
        k = known[name]
        ok = vals[:len(k)] == k
        print(name, 'reproduces known terms:', ok)
        for n in range(len(k)+1, N+1):
            print(f'  {name} a({n}) = {vals[n-1]}')
    print('G_n:', [G(n) for n in range(1, 13)])
