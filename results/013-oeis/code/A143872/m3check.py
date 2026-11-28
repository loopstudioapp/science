# compare method-3 row transfer matrix (mod 2^64) with method-1 results
import json,subprocess,sys
t=int(sys.argv[1]); nmax=int(sys.argv[2]); out='ver/m3_t%d.jsonl'%t
for l in open('res/t%d.jsonl'%t):
    d=json.loads(l); n=d['n']
    if n>nmax: continue
    r=subprocess.run(['nice','-n','10','./rowtm',str(n),'4',str(t)],capture_output=True,text=True).stdout.split()
    ok=[int(x) for x in r]==[int(x)%(1<<64) for x in d['cum']]
    open(out,'a').write(json.dumps({'type':t,'n':n,'ok':ok})+'\n'); print('m3',t,n,ok,flush=True)
