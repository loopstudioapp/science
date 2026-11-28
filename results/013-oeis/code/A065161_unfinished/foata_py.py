# Reference (slow) implementation: cycle structure of Foata's fundamental transformation on S_n
import itertools, sys
from math import lcm
def foata(p):  # p tuple, p[i] = image of i (0-based). cycles start with max, ordered by increasing max
    n=len(p); seen=[False]*n; cyc=[]
    for i in range(n):
        if not seen[i]:
            c=[]; j=i
            while not seen[j]: seen[j]=True; c.append(j); j=p[j]
            m=c.index(max(c)); cyc.append(c[m:]+c[:m])
    cyc.sort(key=lambda c:c[0])
    return tuple(x for c in cyc for x in c)
for n in range(1,int(sys.argv[1])+1):
    perms=list(itertools.permutations(range(n))); idx={p:i for i,p in enumerate(perms)}
    f=[idx[foata(p)] for p in perms]; seen=[False]*len(f); cnt=0; mx=0; L=1; fixed=0
    for s in range(len(f)):
        if not seen[s]:
            cnt+=1; l=0; j=s
            while not seen[j]: seen[j]=True; j=f[j]; l+=1
            mx=max(mx,l); L=lcm(L,l); fixed+= (l==1)
    print(n,cnt,mx,L,fixed)
