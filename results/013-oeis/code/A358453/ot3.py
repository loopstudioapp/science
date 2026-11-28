# Method 3 for A358453 (independent, polynomial DP). For a valid prefix t_1..t_j let S be the set of distinct trees used.
# Every element of S has all its branches in S, so it is itself a word over S. Hence the number of choices for the next
# child of size m is w_S(m-1) = number of sequences over S with total size m-1; exactly c_m of them repeat an element
# of S. The count therefore depends only on the size-profile c of S.
import sys
from collections import defaultdict
N=int(sys.argv[1]); M=N-1
def words(c,k):
    w=[1]+[0]*k
    for t in range(1,k+1):
        w[t]=sum(c[i]*w[t-i] for i in range(1,t+1) if i<len(c))
    return w
layer=[defaultdict(int) for _ in range(M+1)]
layer[0][tuple([0]*(M+1))]=1
for t in range(M+1):
    for c,ways in layer[t].items():
        w=words(c,M-t)
        for m in range(1,M-t+1):
            W=w[m-1]
            if c[m]: layer[t+m][c]+=ways*c[m]
            if W-c[m]>0:
                c2=list(c); c2[m]+=1; layer[t+m][tuple(c2)]+=ways*(W-c[m])
for t in range(M+1):
    print(t+1, sum(layer[t].values()))
