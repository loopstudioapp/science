# a(n) = Euler transform of A000421 with the n=1 term (theta graph = two identical hyperedges) removed.
c=[0,0,2,6,20,91,509,3608,31856,340416,4269971,61133757,978098997,17228295555,330552900516,6853905618223,152626436936272,
   3631575281503404,91928898608055819,2466448432564961852,69907637101781318907]  # c[n]=A000421(n), c[1] set to 0
N=len(c)-1
from fractions import Fraction
# standard Euler transform: b(n) = (1/n) sum_{k=1}^n d(k) b(n-k), d(k)=sum_{e|k} e*c(e)
d=[0]*(N+1)
for k in range(1,N+1): d[k]=sum(e*c[e] for e in range(1,k+1) if k%e==0)
b=[1]+[0]*N
for n in range(1,N+1): b[n]=sum(d[k]*b[n-k] for k in range(1,n+1))//n
print(b[1:])
