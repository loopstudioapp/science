"""Independent exact check of a crc_var certificate file (Packomania 'circles in a rectangle with variable aspect ratio').
File: integer coordinates X,Y (units 2^-64), radius R, rectangle width 2^64, height H. Usage: python3 verify.py crcvar_N*.txt"""
import sys
from fractions import Fraction as F
from decimal import Decimal, getcontext
getcontext().prec=50
PI=Decimal('3.14159265358979323846264338327950288419716939937510')
for fn in sys.argv[1:]:
    L=open(fn).read().split('\n'); R=int(L[1].split('=')[1]); H=int(L[2].split('=')[1]); rec=L[3].split('record ')[1].rstrip(')')
    P=[tuple(map(int,l.split())) for l in L[4:] if l.strip()]
    W=1<<64; n=len(P)
    # rectangle [-W/2,W/2] x [-H/2,H/2]
    ok=all(abs(2*x)<=W-2*R and abs(2*y)<=H-2*R for x,y in P)
    ok&=all((P[i][0]-P[j][0])**2+(P[i][1]-P[j][1])**2>=4*R*R for i in range(n) for j in range(i+1,n))
    dens=Decimal(n)*PI*Decimal(R)*Decimal(R)/(Decimal(W)*Decimal(H))
    print(fn.split('/')[-1], 'N=',n,'valid' if ok else 'INVALID', 'density', f'{dens:.15f}', 'record', rec, 'gain', f'{dens-Decimal(rec):.3e}')
