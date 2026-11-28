# Closed formulas for orthogonal-matrix counts mod 4, 8, 9, 12 (worker A, 2026-11-28)
from math import comb, factorial
import sys
def r(m):   # number of x in F2^m, wt(x)=1 mod 4, wt(x)<m  (possible first rows)
    return sum(comb(m,w) for w in range(1,m,4)) if m>=2 else 1
def N(n):   # |image of O_n(Z/4) in GL_n(F2)|
    p=1
    for m in range(2,n+1): p*=r(m)
    return p
def O4(n): return N(n)*2**(n*(n+1)//2)
def O8(n): return N(n)*2**(n*n+1)
def A071302(n):
    if n%2: k=n//2; p=3**k
    else:
        k=n//2; p=3**k+(-1)**(k+1)
        for i in range(1,k): p*=3**(2*k)-3**(2*i)
        return p
    for i in range(k): p*=3**(2*k)-3**(2*i)
    return p
def A071303(n): return O4(n)//2
def A071900(n): return O8(n)//4
def A071307(n): return 3**(n*(n-1)//2)*A071302(n)
def A071310(n): return A071302(n)*A071303(n)
if __name__=='__main__':
    M=int(sys.argv[1]) if len(sys.argv)>1 else 15
    for f in [A071302,A071303,A071900,A071307,A071310]:
        print(f.__name__, ','.join(str(f(n)) for n in range(1,M+1)))
    print('N', [N(n) for n in range(1,M+1)])
    print('N/n!', [N(n)//factorial(n) if N(n)%factorial(n)==0 else None for n in range(1,M+1)])
