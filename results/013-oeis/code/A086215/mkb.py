import sys
sys.argv=['x','60']
src=open('a086215_formula.py').read().split("if __name__=='__main__':")[0]
exec(src)
from collections import defaultdict
from math import comb
H=defaultdict(int)
for l in open('conn_hist.txt'):
    _,k,e,d,v=l.split(); H[(int(k),int(e),int(d))]+=int(v)
N=int(sys.argv[1]); w=Fr(2,3); edet={6:3,7:2,8:1}
E={k:sum(v*w**e for (kk,e,d),v in H.items() if kk==k and d==edet[k]) for k in edet}
c,cA,cD=connected(w,N,E); a=labeled(c,N)
with open('b086215.txt','w') as f:
    for n in range(1,N+1):
        x=a[n]*3**comb(n,2); assert x.denominator==1; f.write(f"{n} {x.numerator}\n")
print('ok')
