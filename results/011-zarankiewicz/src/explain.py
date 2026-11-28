import json, math, sys, os
sys.path.insert(0,'/home/user/work/zarankiewicz/src')
from guy23 import guyz
exec(open('/home/user/work/zarankiewicz/src/check_table.py').read().split("L={};U={}")[0])
db=json.load(open('/home/user/work/zarankiewicz/db_2_3.json'))
cells=sorted(tuple(map(int,k.split(','))) for k in db)
Z={}
for (m,n) in cells: Z[m,n]=db[f"{m},{n}"][0]
def z(m,n):
    if m==1 or n<=2: return m*n
    return Z[m,n]
for (m,n) in cells:
    if guyz(m,n) is not None or m<4: continue
    rec=db[f"{m},{n}"]; v=rec[0]
    if rec[0]!=rec[1]: print(f"({m},{n}): OPEN [{rec[0]},{rec[1]}]"); continue
    E=v+1; why=[]
    pb=pairbound(m,n)
    if E>pb: why.append(f"counting bound {pb}")
    if E-E//m>z(m-1,n): why.append(f"row deletion: {E}-floor({E}/{m})={E-E//m} > z({m-1},{n})={z(m-1,n)}")
    if E-E//n>z(m,n-1): why.append(f"column deletion: {E}-floor({E}/{n})={E-E//n} > z({m},{n-1})={z(m,n-1)}")
    if not why:
        u=[x for x in rec[3] if x[0]==E]
        why.append(f"SAT-UNSAT at E={E} with rows>={u[0][1]} (=E-z({m-1},{n})), cols>={u[0][2]} (=E-z({m},{n-1})); certificate dir {u[0][3]}")
    print(f"z({m},{n};2,3) = {v}  [k={v+1}]  UB reason: {'; '.join(why)}")
