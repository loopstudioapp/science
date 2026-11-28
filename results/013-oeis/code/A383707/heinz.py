# A383707: Heinz numbers of maximally refined strict integer partitions, i.e. squarefree k such that
# no prime index of k is a sum of distinct non-prime-indices (non-parts in 1..max).
# method 1 ('bits'): subset-sum bitset of the non-parts;  method 2 ('enum'): every strict partition of each part
# must contain a part (enumerate strict partitions using only non-parts and check none sums to a part).
import sys
X=int(sys.argv[1]); method=sys.argv[2]
spf=list(range(X+1))
for i in range(2,int(X**0.5)+1):
    if spf[i]==i:
        for j in range(i*i,X+1,i):
            if spf[j]==j: spf[j]=i
pidx={}; c=0
for i in range(2,X+1):
    if spf[i]==i: c+=1; pidx[i]=c
def prime_indices(k):
    out=[]
    while k>1:
        p=spf[k]; k//=p
        if k%p==0: return None   # not squarefree
        out.append(pidx[p])
    return out
def ok_bits(y):
    if not y: return True
    M=max(y); s=set(y); bits=1; mask=(1<<(M+1))-1
    for x in range(1,M):
        if x not in s: bits=(bits|(bits<<x))&mask
    return not any((bits>>p)&1 for p in y)
def ok_enum(y):
    s=set(y)
    def has_nonpart_partition(rem,maxp):
        # strict partition of rem into parts <= maxp, none of which is in s
        if rem==0: return True
        for q in range(min(rem,maxp),0,-1):
            if q*(q+1)//2 < rem: break
            if q in s: continue
            if has_nonpart_partition(rem-q,q-1): return True
        return False
    return not any(has_nonpart_partition(p,p-1) for p in y)
f=ok_bits if method=='bits' else ok_enum
res=[1]
for k in range(2,X+1):
    y=prime_indices(k)
    if y is not None and f(y): res.append(k)
print(len(res)); print(','.join(map(str,res)))
