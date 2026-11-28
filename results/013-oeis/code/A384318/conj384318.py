# Check the conjecture in A384318: a(n) = #strict partitions of n with more than one way to choose
# pairwise disjoint strict partitions, one of each part.
import sys
src=open('disjoint.py').read().split('N=int(sys.argv[1])')[0]; exec(src)
lines=open('strict100.txt').read().splitlines(); A=eval(lines[0].split('=',1)[1])
N=int(sys.argv[1]); ok=True
for n in range(N+1):
    c=sum(1 for y in partitions(n) if len(set(y))==len(y) and ways(y)>=2)
    if c!=A[n]: ok=False; print('differs at',n,c,A[n])
print('conjecture holds for n=0..%d:'%N, ok)
