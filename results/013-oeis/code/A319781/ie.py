# A319781 method 1: inclusion-exclusion over the set S of values common to all blocks.
# a(n) = sum_{sigma} c(sigma) * E_sigma(n) for n>=1, where c = coefficients of prod_k (1-x^k) (pentagonal),
# E_sigma = Euler transform of b(w) = p(w - sigma) (blocks containing S, |S|-sum sigma).
import sys
N=int(sys.argv[1])
p=[0]*(N+1); p[0]=1
for k in range(1,N+1):
    for m in range(k,N+1): p[m]+=p[m-k]
c=[0]*(N+1); c[0]=1
for k in range(1,N+1):
    for m in range(N,k-1,-1): c[m]-=c[m-k]
def euler(b): # b[1..N] -> number of multisets of objects, weights, b[w] kinds of weight w
    a=[0]*(N+1); a[0]=1
    for w in range(1,N+1):
        if b[w]==0: continue
        # multiply by (1-x^w)^(-b[w]) via binomial series: coefficient of x^{w j} is C(b+j-1, j)
        new=[0]*(N+1)
        from math import comb
        for j in range(0,N//w+1):
            cj=comb(b[w]+j-1,j)
            for m in range(0,N+1-w*j): new[m+w*j]+=a[m]*cj
        a=new
    return a
res=[0]*(N+1)
for s in range(0,N+1):
    if c[s]==0: continue
    b=[0]*(N+1)
    for w in range(1,N+1):
        if w>=s: b[w]=p[w-s]
    if s==0: b=[0]+[p[w] for w in range(1,N+1)]
    E=euler(b)
    for n in range(1,N+1): res[n]+=c[s]*E[n]
res[0]=1
print(",".join(map(str,res)))
