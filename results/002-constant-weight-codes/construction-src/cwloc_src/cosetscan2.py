#!/usr/bin/env python3
# cosetscan.py n codefile t L ntrials ntop tag [parity]
import sys,random,subprocess,re,os
import numpy as np
n=int(sys.argv[1]); code=[int(x) for x in open(sys.argv[2])]; t=int(sys.argv[3]); L=int(sys.argv[4])
ntr=int(sys.argv[5]); ntop=int(sys.argv[6]); tag=sys.argv[7]
d=12
A=np.array(code,dtype=np.uint64)
random.seed(int(sys.argv[8]) if len(sys.argv)>8 else 1)
seen=set(); top=[]
for tr in range(ntr):
    k=random.randint(1,11)
    if (k%2)!=(t%2) and random.random()<0.0: pass
    v=sum(1<<x for x in random.sample(range(n),k))
    X=A^np.uint64(v)
    W=np.bitwise_count(X)
    cnt=int((W==t).sum())
    if cnt==0: continue
    canon=int(X.min())
    if canon in seen: continue
    seen.add(canon)
    top.append((cnt,v))
import collections
minc=int(os.environ.get('MINC','0')); maxc=int(os.environ.get('MAXC','99999'))
top=[x for x in top if minc<=x[0]<=maxc]; random.shuffle(top); top=top[:ntop]
print('levels',collections.Counter(c for c,_ in top))
print('top counts',[c for c,_ in top],flush=True)
os.makedirs(f'cos/{tag}',exist_ok=True)
best=0
for i,(cnt,v) in enumerate(top):
    X=A^np.uint64(v); Wd=[int(x) for x in X[np.bitwise_count(X)==t]]
    ff=f'cos/{tag}/fix_{i}.txt'
    open(ff,'w').write(''.join(' '.join(str(j) for j in range(n) if c>>j&1)+'\n' for c in Wd))
    out=subprocess.run(['./oc',str(n),str(d),str(t),f'grp/id{n}.txt',str(L),f'cos/{tag}/o{i}','-fix',ff,'-p0','-1','-K','60000','-t','60'],capture_output=True,text=True)
    m=re.search(r'K=(\d+) clique=(\d+).*total=(\d+)',out.stdout)
    tot=int(m.group(3)) if m else len(Wd)
    best=max(best,tot)
    print(f'coset {i} v={hex(v)} cnt={cnt} K={m.group(1) if m else 0} total={tot} {"RECORD" if tot>L else ""} best={best}',flush=True)
