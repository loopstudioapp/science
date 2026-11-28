import subprocess,sys
def orbits_bound(n,t):
    N=n*n; div={0:1,1:2,2:4,3:2,4:4,5:2,6:4,7:8}[t]
    return N//div + 2*n + 2
def runall(n,k,t):
    import math
    ob=n*n/{0:1,1:2,2:4,3:2,4:4,5:2,6:4,7:8}[t]+n
    need=0.43*ob+5*math.log2(ob+2)+8
    for K in [K for K in (1,2,3,4,6,8,12,16) if 64*K>=need or K==16]:
        import os; env=dict(os.environ); env['ORD']='1' if t==4 else '0'
        out=subprocess.run(['nice','-n','10','./kfront%d'%K,str(n),str(k),str(t)],capture_output=True,text=True,env=env)
        if out.returncode==3: continue
        if out.returncode: raise Exception(out.stderr)
        return [int(x,16) for x in out.stdout.split()]
def run(n,k,t):
    return runall(n,k,t)[k]
if __name__=='__main__':
    k=int(sys.argv[1]);t=int(sys.argv[2]);n0=int(sys.argv[3]);n1=int(sys.argv[4])
    for n in range(n0,n1+1):
        print(n,run(n,k,t),flush=True)
