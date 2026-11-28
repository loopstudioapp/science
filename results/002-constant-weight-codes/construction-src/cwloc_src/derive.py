#!/usr/bin/env python3
# derive.py seedfile n t mode(a=avoid,b=contain) p L tag [p2 mode2]  -> derived seed on n-1 points + exact fill
import sys,subprocess,re,os
f,n,t,mode,p,L,tag=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4],int(sys.argv[5]),int(sys.argv[6]),sys.argv[7]
W=[list(map(int,l.split())) for l in open(f) if l.strip() and l[0]!='#']
def der(W,n,mode,p):
    rl=lambda x: x if x<p else x-1
    if mode=='a': return [[rl(x) for x in c] for c in W if p not in c]
    return [[rl(x) for x in c if x!=p] for c in W if p in c]
D=der(W,n,mode,p); n2=n-1; t2=t if mode=='a' else t-1
if len(sys.argv)>8:
    p2=int(sys.argv[8]); m2=sys.argv[9]; D=der(D,n2,m2,p2); n2-=1; t2=t2 if m2=='a' else t2-1
os.makedirs(f'der/{tag}',exist_ok=True)
ff=f'der/{tag}/fix.txt'; open(ff,'w').write(''.join(' '.join(map(str,c))+'\n' for c in D))
out=subprocess.run(['./oc',str(n2),'12',str(t2),f'grp/id{n2}.txt',str(L),f'der/{tag}/o','-fix',ff,'-p0','-1','-K','60000','-t','60'],capture_output=True,text=True)
m=re.search(r'clique=(\d+).*total=(\d+)',out.stdout); k=re.search(r'K=(\d+)',out.stdout)
tot=int(m.group(2)) if m else len(D)
print(f"{tag}: n={n2} w={t2} base={len(D)} K={k.group(1) if k else 0} add={m.group(1) if m else 0} total={tot} L={L} {'RECORD' if tot>L else ''}",flush=True)
