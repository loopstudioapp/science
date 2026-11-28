# Compositions of n by leaders of maximal anti-runs (Wiseman, A374517/A374640 identical, A374518/A374678 distinct).
# Leaders = first part, plus every part c_{i+1} with c_{i+1} = c_i (a new maximal anti-run starts there).
import sys
from collections import defaultdict
def identical(N):
    # A374517(n): all leaders equal.  For each first part v: DP f[s][p] over sum s and last part p, a repeat is allowed only if p == v.
    tot=[0]*(N+1); tot[0]=1
    for v in range(1,N+1):
        f=[[0]*(N+1) for _ in range(N+1)]; f[v][v]=1
        for s in range(v,N+1):
            g=sum(f[s])
            if g==0: continue
            tot[s]+=g
            for p in range(1,N-s+1):
                f[s+p][p]+= g - f[s][p] + (f[s][v] if p==v else 0)
    return tot
def distinct(N):
    # A374518(n): leaders pairwise distinct.  State per sum: (last part, bitmask of leader values used).
    tot=[0]*(N+1); tot[0]=1
    D=[defaultdict(int) for _ in range(N+1)]
    for v in range(1,N+1): D[v][(v,1<<v)]+=1
    for s in range(1,N+1):
        for (last,L),c in D[s].items():
            tot[s]+=c
            for p in range(1,N-s+1):
                if p!=last: D[s+p][(p,L)]+=c
                elif not (L>>p)&1: D[s+p][(p,L|(1<<p))]+=c
        D[s]=None
    return tot
if __name__=='__main__':
    N=int(sys.argv[1]); which=sys.argv[2]
    t=identical(N) if which=='identical' else distinct(N)
    comp=[0]+[2**(n-1) for n in range(1,N+1)]
    print('a =',t); print('complement =',[comp[n]-t[n] for n in range(N+1)])
