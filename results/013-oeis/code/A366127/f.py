# A366127 method 1 (formula). For a multiset y of total s, k is a subset sum iff s-k is, so the greatest
# non-subset-sum is s - l, l = least non-subset-sum. Sorting y, l = 1 + sum(P) where P is the longest "complete"
# prefix (each next part <= 1 + prefix sum) and every remaining part is > l. Hence
#   a(n) = sum_{l=1..n} C(l-1) * Q(n+1, l),
# C(m) = number of complete partitions of m (A126796, C(0)=1), Q(N,l) = partitions of N into parts > l.
import sys
from functools import lru_cache
N=int(sys.argv[1])
@lru_cache(maxsize=None)
def comp(S,last,target): # number of ways to extend a complete multiset with sum S, last part 'last', to sum target
    if S==target: return 1
    return sum(comp(S+q,q,target) for q in range(max(last,1),min(S+1,target-S)+1))
def C(m): return comp(0,1,m)
@lru_cache(maxsize=None)
def Q(Nn,l): # partitions of Nn into parts > l
    @lru_cache(maxsize=None)
    def P(r,mn):
        if r==0: return 1
        return sum(P(r-q,q) for q in range(mn,r+1))
    return P(Nn,l+1)
sys.setrecursionlimit(100000)
print(",".join(str(sum(C(l-1)*Q(n+1,l) for l in range(1,n+1))) for n in range(1,N+1)))
