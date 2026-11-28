# A321729 / A321728 method 1: by Gale-Ryser, the Young diagram of lam splits into vertical sections of sizes lam
# iff a 0/1 matrix with row sums lam and column sums lam exists iff lam is dominated by its conjugate lam'.
import sys
def partitions(n, m=None):
    if m is None: m=n
    if n==0: yield (); return
    for p in range(min(n,m),0,-1):
        for r in partitions(n-p,p): yield (p,)+r
def conj(l):
    return tuple(sum(1 for x in l if x>i) for i in range(l[0])) if l else ()
def dominated(a,b): # a <= b in dominance
    sa=sb=0
    for i in range(max(len(a),len(b))):
        sa+= a[i] if i<len(a) else 0; sb+= b[i] if i<len(b) else 0
        if sa>sb: return False
    return True
lo,hi=int(sys.argv[1]),int(sys.argv[2])
for n in range(lo,hi+1):
    yes=no=0
    for l in partitions(n):
        if dominated(l,conj(l)): yes+=1
        else: no+=1
    print(n,yes,no,flush=True)
