import random, itertools, sys
import numpy as np
C=[]
for l in open('bch/ebch32_w12.txt'): C.append(sum(1<<int(x) for x in l.split()))
for l in open('bch/ebch32_w16.txt'): C.append(sum(1<<int(x) for x in l.split()))
C16=C[496:]
# build full code: weights 0,12,16,20,32 ; w20 = complements of w12
full=[0,(1<<32)-1]+C+[((1<<32)-1)^c for c in C[:496]]
assert len(full)==2048
A=np.array(full,dtype=np.uint64)
def wt(a): return np.bitwise_count(a)
random.seed(1)
best={13:0,15:0,11:0}
for trial in range(20000):
    k=random.choice([1,3,3,5,5,5,7,7,7,9])
    v=sum(1<<x for x in random.sample(range(32),k))
    W=wt(A^np.uint64(v))
    for t in (11,13,15):
        c=int((W==t).sum())
        if c>best[t]: best[t]=c; print(t,c,'coset leader wt',k,'v',hex(v),flush=True)
