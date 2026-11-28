# Labeled graphs with lambda_max <= 2 (2I - A PSD) / < 2 (PD) via exponential formula.
# Connected graphs with lambda_max < 2: Dynkin A_n, D_n, E6, E7, E8; with lambda_max = 2: Smith graphs
# (extended Dynkin: cycles C_m, D~_n, E~6, E~7, E~8)  [Smith 1970; Cvetkovic-Rowlinson-Simic].
from fractions import Fraction as F
from math import factorial
import sys
def conn(N, psd, weight):   # list c[m] = sum over connected labeled graphs on m vertices of weight^edges
    c=[0]*(N+1)
    def add(m, lab, e):
        if m<=N: c[m]+=lab*weight**e
    for m in range(1,N+1):            # A_m paths
        add(m, 1 if m==1 else factorial(m)//2, m-1)
    add(4, 4, 3)                       # D_4 = K_{1,3}
    for m in range(5,N+1): add(m, factorial(m)//2, m-1)   # D_m, m>=5
    add(6, factorial(6)//2, 5); add(7, factorial(7), 6); add(8, factorial(8), 7)  # E6,E7,E8
    if psd:
        for m in range(3,N+1): add(m, factorial(m-1)//2, m)   # cycles C_m
        add(5, 5, 4)                                          # D~_4 = K_{1,4}
        for m in range(6,N+1): add(m, factorial(m)//8, m-1)   # D~_{m-1}, m>=6 vertices
        add(7, factorial(7)//6, 6); add(8, factorial(8)//2, 7); add(9, factorial(9), 8)  # E~6,E~7,E~8
    return c
def labeled(N, psd, weight=1):
    c=conn(N,psd,weight)
    # a(n) = sum_{k=1..n} C(n-1,k-1) c(k) a(n-k)
    from math import comb
    a=[1]+[0]*N
    for n in range(1,N+1): a[n]=sum(comb(n-1,k-1)*c[k]*a[n-k] for k in range(1,n+1))
    return a[1:]
N=int(sys.argv[1]) if len(sys.argv)>1 else 16
print('A084552 PD  ', labeled(N,False))
print('A084553 PSD ', labeled(N,True))
print('A127503 PSD w2', labeled(N,True,2))
print('PD w2 (A127502?)', labeled(N,False,2))
