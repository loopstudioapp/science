# usage: verify.py resfile outfile [nmin] [nmax]  -- recompute each line with m2 modulo two primes and compare
import sys,json,time,m2
P=[2305843009213693951]  # 2^61-1
res,out=sys.argv[1],sys.argv[2]
nmin=int(sys.argv[3]) if len(sys.argv)>3 else 0; nmax=int(sys.argv[4]) if len(sys.argv)>4 else 999
done=set()
try:
    for l in open(out): d=json.loads(l); done.add((d['type'],d['n']))
except FileNotFoundError: pass
for l in open(res):
    d=json.loads(l); n,t=d['n'],d['type']
    if (t,n) in done or not (nmin<=n<=nmax): continue
    cum=[int(x) for x in d['cum']]; ok=True; s=time.time()
    for p in P:
        r=m2.count(n,t,len(cum)-1,p)
        ok = ok and r==[x%p for x in cum]
    with open(out,'a') as f: f.write(json.dumps({'type':t,'n':n,'ok':ok,'sec':round(time.time()-s,1)})+'\n')
    print(t,n,ok,flush=True)
