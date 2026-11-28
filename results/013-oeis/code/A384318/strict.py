# A384318: strict partitions of n containing at least one part that is a sum of distinct non-parts
# (non-parts = numbers in 1..max(y) not in y), by direct enumeration (method 2),
# compared with A000009(n) - A179009(n) (formula in the entry; A179009 data from the OEIS entry).
import sys
def strict_parts(n, maxp=None):
    if maxp is None: maxp=n
    if n==0: yield (); return
    for p in range(min(n,maxp),0,-1):
        for rest in strict_parts(n-p, p-1): yield (p,)+rest
def notmax(y):
    if not y: return False
    M=y[0]; parts=set(y); bits=1; mask=(1<<(M+1))-1
    for x in range(1,M):
        if x not in parts: bits=(bits|(bits<<x))&mask
    return any((bits>>p)&1 for p in y)
N=int(sys.argv[1])
res=[]; q=[]
for n in range(N+1):
    c=t=0
    for y in strict_parts(n):
        t+=1; c+=notmax(y)
    res.append(c); q.append(t)
print('A384318 =',res); print('A000009 =',q)
