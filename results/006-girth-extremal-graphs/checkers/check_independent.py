import sys
from collections import deque
def load(fn):
    L=open(fn).read().split()
    n,m=int(L[0]),int(L[1]); E=set()
    for i in range(m):
        a,b=int(L[2+2*i]),int(L[3+2*i])
        assert a!=b and 0<=a<n and 0<=b<n
        e=(min(a,b),max(a,b)); assert e not in E; E.add(e)
    assert len(L)==2+2*m
    return n,E
def girth(n,E):
    adj=[[] for _ in range(n)]
    for a,b in E: adj[a].append(b); adj[b].append(a)
    best=10**9
    for s in range(n):
        d=[-1]*n; p=[-1]*n; d[s]=0; q=deque([s])
        while q:
            u=q.popleft()
            for v in adj[u]:
                if d[v]<0: d[v]=d[u]+1; p[v]=u; q.append(v)
                elif p[u]!=v: best=min(best,d[u]+d[v]+1)
    return best
for fn in sys.argv[1:]:
    n,E=load(fn); print(fn.split('/')[-1], n, len(E), girth(n,E))
