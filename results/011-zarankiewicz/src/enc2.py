#!/usr/bin/env python3
# INDEPENDENT second encoding for z(m,n;2,t) UNSAT checks (shares no code with enc.py/run.py):
# - forbidden pattern as direct clauses: for every 2 rows {a,b} and t columns J, OR of negations of the 2t cells
# - exactly E ones via cardinality network (EncType.cardnetwrk); degree lower bounds via totalizer
# - symmetry breaking: rows only, lexicographically non-increasing, encoded via "row a > row b or equal" with
#   a different (prefix-OR) formulation; columns sorted by nothing.
import sys, itertools
from pysat.formula import CNF, IDPool
from pysat.card import CardEnc, EncType
from pysat.solvers import Solver
def build2(m,n,t,E,rmin,cmin,collex=False):
    P=IDPool(start_from=1); F=CNF()
    X={(i,j):P.id(f"x{i}_{j}") for i in range(m) for j in range(n)}
    for a,b in itertools.combinations(range(m),2):
        for J in itertools.combinations(range(n),t):
            F.append([-X[a,j] for j in J]+[-X[b,j] for j in J])
    F.extend(CardEnc.equals([X[k] for k in sorted(X)],E,vpool=P,encoding=EncType.cardnetwrk).clauses)
    for i in range(m):
        if rmin>0: F.extend(CardEnc.atleast([X[i,j] for j in range(n)],rmin,vpool=P,encoding=EncType.totalizer).clauses)
    for j in range(n):
        if cmin>0: F.extend(CardEnc.atleast([X[i,j] for i in range(m)],cmin,vpool=P,encoding=EncType.totalizer).clauses)
    def lexge(A,B,nm):
        # d_k: "A and B differ somewhere in positions < k" ; require: for each k, d_k or (A_k >= B_k)
        # and at first difference A_k=1,B_k=0. d_{k+1} <-> d_k or (A_k xor B_k)
        d=None
        for k in range(len(A)):
            if d is None: F.append([A[k],-B[k]])
            else: F.append([d,A[k],-B[k]])
            nd=P.id(f"{nm}_d{k}")
            # nd -> d or A_k != B_k  (only this direction needed for soundness of the constraint)
            if d is None: F.append([-nd,A[k],B[k]]); F.append([-nd,-A[k],-B[k]])
            else: F.append([-nd,d,A[k],B[k]]); F.append([-nd,d,-A[k],-B[k]])
            d=nd
    for i in range(m-1): lexge([X[i,j] for j in range(n)],[X[i+1,j] for j in range(n)],f"r{i}")
    if collex:
        for j in range(n-1): lexge([X[i,j] for i in range(m)],[X[i,j+1] for i in range(m)],f"c{j}")
    return F
if __name__=='__main__':
    m,n,t,E,rmin,cmin=map(int,sys.argv[1:7]); slv=sys.argv[7] if len(sys.argv)>7 else 'glucose4'
    collex=len(sys.argv)>8 and sys.argv[8]=='collex'
    F=build2(m,n,t,E,rmin,cmin,collex)
    import time; t0=time.time()
    with Solver(name=slv,bootstrap_with=F.clauses) as s:
        r=s.solve()
    print(f"enc2 z({m},{n};2,{t}) E={E} rmin={rmin} cmin={cmin} solver={slv} collex={collex}: {'SAT' if r else 'UNSAT'} {time.time()-t0:.1f}s")

def build2_prof(m,n,t,R,Cv):
    """Independent encoding of one degree-profile case: exact row degrees R (non-increasing), exact column
    degrees Cv (non-increasing), rows lex non-increasing inside equal-degree row blocks, columns likewise."""
    P=IDPool(start_from=1); F=CNF()
    X={(i,j):P.id(f"x{i}_{j}") for i in range(m) for j in range(n)}
    for a,b in itertools.combinations(range(m),2):
        for J in itertools.combinations(range(n),t):
            F.append([-X[a,j] for j in J]+[-X[b,j] for j in J])
    for i in range(m): F.extend(CardEnc.equals([X[i,j] for j in range(n)],R[i],vpool=P,encoding=EncType.totalizer).clauses)
    for j in range(n): F.extend(CardEnc.equals([X[i,j] for i in range(m)],Cv[j],vpool=P,encoding=EncType.totalizer).clauses)
    def lexge(A,B,nm):
        d=None
        for k in range(len(A)):
            if d is None: F.append([A[k],-B[k]])
            else: F.append([d,A[k],-B[k]])
            nd=P.id(f"{nm}_d{k}")
            if d is None: F.append([-nd,A[k],B[k]]); F.append([-nd,-A[k],-B[k]])
            else: F.append([-nd,d,A[k],B[k]]); F.append([-nd,d,-A[k],-B[k]])
            d=nd
    for i in range(m-1):
        if R[i]==R[i+1]: lexge([X[i,j] for j in range(n)],[X[i+1,j] for j in range(n)],f"r{i}")
    for j in range(n-1):
        if Cv[j]==Cv[j+1]: lexge([X[i,j] for i in range(m)],[X[i,j+1] for i in range(m)],f"c{j}")
    return F
