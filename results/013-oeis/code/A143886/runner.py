import sys,time,json,subprocess
from drive import runall
# usage: runner.py type n0 n1 kmax outfile
t,n0,n1,kmax=map(int,sys.argv[1:5]); out=sys.argv[5]
for n in range(n0,n1+1):
    s=time.time()
    try:
        v=runall(n,kmax,t)
    except Exception as e:
        print('stop',n,repr(e)[:200],flush=True); break
    with open(out,'a') as f: f.write(json.dumps({'n':n,'type':t,'cum':[str(x) for x in v],'sec':round(time.time()-s,2)})+'\n')
