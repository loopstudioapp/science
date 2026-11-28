# Method 2: decompose a composition into its maximal anti-runs B_1..B_m (Carlitz compositions);
# consecutive blocks satisfy last(B_j) = first(B_{j+1}); leaders = first(B_j).
# C[a][s][b] = number of anti-runs with first part a, sum s, last part b.
import sys
from collections import defaultdict
def carlitz(N):
    C={}
    for a in range(1,N+1):
        h=[[0]*(N+1) for _ in range(N+1)]; h[a][a]=1
        for s in range(a,N+1):
            g=sum(h[s])
            if g==0: continue
            for p in range(1,N-s+1): h[s+p][p]+=g-h[s][p]
        C[a]=h
    return C
def count(N, mode):
    C=carlitz(N); tot=[0]*(N+1); tot[0]=1
    # state after completing some blocks: (sum, last part of last block, leader set or leader value)
    st=[defaultdict(int) for _ in range(N+1)]
    for a in range(1,N+1):
        for s in range(a,N+1):
            for b in range(1,s+1):
                c=C[a][s][b]
                if c: st[s][(b, (1<<a) if mode=='distinct' else a)]+=c
    for s in range(1,N+1):
        for (b,key),c in st[s].items():
            tot[s]+=c
            # next block must start with x = b (repeat), new leader b
            x=b
            if mode=='distinct':
                if (key>>x)&1: continue
                nkey=key|(1<<x)
            else:
                if x!=key: continue
                nkey=key
            for s2 in range(x,N-s+1):
                row=C[x][s2]
                for b2 in range(1,s2+1):
                    if row[b2]: st[s+s2][(b2,nkey)]+=c*row[b2]
        st[s]=None
    return tot
if __name__=='__main__':
    N=int(sys.argv[1]); mode=sys.argv[2]
    print('a =',count(N,mode))
