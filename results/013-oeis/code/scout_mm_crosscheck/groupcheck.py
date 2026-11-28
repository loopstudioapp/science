# Cross-check |G_n| = prod c_k against classical group orders over F_2:
#  n odd : G_n = O^eps_{n-1}(2), eps=+ iff n = +-1 mod 8   (isometry group of Q=wt/2 mod 2 on even-weight vectors)
#  n = 2 mod 4 : 2*|Sp_{n-2}(2)|      n = 0 mod 4 : 2^(n-2)*|O^eps_{n-2}(2)|, eps=+ iff n = 0 mod 8
from math import prod
import sys; sys.path.insert(0,'.')
from formula import G
q=2
def Oeps(two_m, eps):
    m=two_m//2
    if m==0: return 1
    return 2*q**(m*(m-1))*(q**m-eps)*prod(q**(2*i)-1 for i in range(1,m))
def Sp(two_m):
    m=two_m//2
    return q**(m*m)*prod(q**(2*i)-1 for i in range(1,m+1))
ok=True
for n in range(1,61):
    if n%2==1: g=Oeps(n-1, 1 if n%8 in (1,7) else -1)
    elif n%4==2: g=2*Sp(n-2)
    else: g=2**(n-2)*Oeps(n-2, 1 if n%8==0 else -1)
    if g!=G(n): ok=False; print('mismatch',n,g,G(n))
print('classical-group formula agrees with prod c_k for n=1..60:',ok)
