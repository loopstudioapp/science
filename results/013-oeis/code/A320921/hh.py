# Method 2b for A320921: independent Python implementation using Havel-Hakimi graphicality test
# (not Erdos-Gallai) + the connectivity criterion sum >= 2(k-1) for positive graphic sequences.
import sys
def partitions(n, m=None):
    if m is None: m=n
    if n==0: yield []; return
    for p in range(min(n,m),0,-1):
        for r in partitions(n-p,p): yield [p]+r
def havel_hakimi(seq):
    s=sorted(seq,reverse=True)
    while s and s[0]>0:
        d=s.pop(0)
        if d>len(s): return False
        for i in range(d):
            s[i]-=1
            if s[i]<0: return False
        s.sort(reverse=True)
    return True
for n in range(int(sys.argv[1]),int(sys.argv[2])+1):
    c=0
    for p in partitions(2*n):
        if 2*n>=2*(len(p)-1) and havel_hakimi(p): c+=1
    print(n,c,flush=True)
