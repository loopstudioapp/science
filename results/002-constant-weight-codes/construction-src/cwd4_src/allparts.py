import sys,os,json,glob,re
sys.path.insert(0,'/home/user/cwd4')
import race_terms as RT
from drive import seed_list
R=RT.R
extra={}  # (n,w)-> list of (sizes, name)
def add(n,w,name):
    try: cl=RT.get_partition(n,w,name)
    except Exception as e: print('fail',n,w,name,e); return
    extra.setdefault((n,w),[]).append(([len(g) for g in cl],name))
# Race's own
for f in glob.glob(R+'/results_asym/asym_*.json'):
    b=os.path.basename(f)[:-5]; m=re.match(r'asym_(\d+)_(\d+)_',b); n,w=int(m.group(1)),int(m.group(2))
    for ww in {w,n-w}: add(n,ww,'NEW_'+b)
for f in glob.glob(R+'/results_pk/*.pk'):
    m=re.match(r'part(\d+)\.(\d+)_(.*)\.pk',os.path.basename(f)); n,w,nm=int(m.group(1)),int(m.group(2)),m.group(3)
    for ww in {w,n-w}: add(n,ww,'PK_'+nm)
for nm,N in (('LS13',13),('LS15',15)):
    for ww in (3,N-3): add(N,ww,nm)
def plist(n,w):
    if w<0 or w>n: return []
    out=[(s,f) for s,f in seed_list(n,w)] if n<=15 else []
    if n==16:
        ew=min(w,16-w)
        if ew==0: out=[([1],'t')]
        elif ew==1: out=[([1]*16,'t')]
        elif ew==2: out=[([8]*15,'t')]
        elif ew==3: out=[]  # no J(16,3) partition available here (could use LS-derived)
    return out+extra.get((n,w),[])
cache={}
def tval(n1,i,n2,j):
    k=(n1,i,n2,j)
    if k in cache: return cache[k]
    best=(0,None)
    for a,fa in plist(n1,i):
        for b,fb in plist(n2,j):
            v=sum(x*y for x,y in zip(a,b))
            if v>best[0]: best=(v,(fa,fb))
    cache[k]=best; return best
def cell(n,w):
    best=(0,None)
    for n1 in range(max(1,n-16),n//2+1):
        n2=n-n1; T=[]
        for i in range(w+1):
            j=w-i
            T.append(tval(n1,i,n2,j)[0] if i<=n1 and j<=n2 else 0)
        dp=[0]*(len(T)+2)
        for k in range(len(T)): dp[k+2]=max(dp[k+1],dp[k]+T[k])
        if dp[-1]>best[0]: best=(dp[-1],(n1,n2,T))
    return best
if __name__=='__main__':
    from evalc import TB
    for n in range(24,31):
        for w in range(6,n//2+1):
            v,info=cell(n,w); tb=TB.get((n,w),(0,''))
            print(n,w,v,'table',tb[1],info[0:2] if info else '', '<<< RECORD' if v>tb[0] else '',flush=True)
