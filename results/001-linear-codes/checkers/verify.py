#!/usr/bin/env python3
"""Independent minimum-distance verifier for linear codes over GF(q), q in {2,3,4,5,7,8,9}.
Written separately from the C search engine. Field elements are integers a = sum a_i p^i
(polynomial basis). Moduli: GF(4): x^2+x+1, GF(8): x^3+x+1, GF(9): x^2+1.
Method: exhaustive enumeration of all projective messages (first nonzero coordinate = 1),
vectorised with numpy on base-p digit planes. Prints exact minimum distance and weight distribution.
usage: verify.py q matrixfile   (file: 'k n' then k rows of n integers)"""
import sys, numpy as np, itertools
PE={2:(2,1),3:(3,1),4:(2,2),5:(5,1),7:(7,1),8:(2,3),9:(3,2)}
MOD={4:[1,1],8:[1,1,0],9:[1,0]}   # x^e = -(sum c_i x^i) ; stored lower coeffs of monic modulus
def digits(a,p,e): return [(a//p**i)%p for i in range(e)]
def undig(v,p): return sum(c*p**i for i,c in enumerate(v))
def fmul(a,b,q):
    p,e=PE[q]
    if e==1: return a*b%p
    A,Bv=digits(a,p,e),digits(b,p,e); C=[0]*(2*e-1)
    for i in range(e):
        for j in range(e): C[i+j]=(C[i+j]+A[i]*Bv[j])%p
    M=MOD[q]
    for dgr in range(2*e-2,e-1,-1):
        c=C[dgr]; C[dgr]=0
        for i in range(e): C[dgr-e+i]=(C[dgr-e+i]-c*M[i])%p
    return undig(C[:e],p)
def check_field(q):
    for a in range(1,q):
        assert any(fmul(a,b,q)==1 for b in range(1,q)), "not a field"
def min_distance(q,G):
    p,e=PE[q]; k,n=len(G),len(G[0]); check_field(q)
    # S[i][s] = digit planes of s*g_i, shape (e,n)
    S=np.zeros((k,q,e,n),dtype=np.int16)
    for i in range(k):
        for s in range(q):
            v=[fmul(s,G[i][j],q) for j in range(n)]
            for t in range(e): S[i,s,t]=[(x//p**t)%p for x in v]
    wd=np.zeros(n+1,dtype=np.int64)
    for lead in range(k):
        free=list(range(lead+1,k)); base=S[lead,1].copy()
        # split free coords: enumerate first part in python, rest vectorised
        nf=len(free); vec=min(nf,6); outer=free[:nf-vec]; inner=free[nf-vec:]
        if inner:
            msgs=np.array(list(itertools.product(range(q),repeat=len(inner))),dtype=np.int64)
            Inner=np.zeros((len(msgs),e,n),dtype=np.int16)
            for c,i in enumerate(inner): Inner+=S[i][msgs[:,c]]
        else: Inner=np.zeros((1,e,n),dtype=np.int16)
        for om in itertools.product(range(q),repeat=len(outer)):
            v=base.copy()
            for c,i in enumerate(outer): v=v+S[i,om[c]]
            W=((Inner+v[None])%p).any(axis=1).sum(axis=1)
            wd+=np.bincount(W,minlength=n+1)
    wd*= (q-1)
    wd[0]=1
    d=min(w for w in range(1,n+1) if wd[w]>0)
    return d,wd
def rank(q,G):
    p,e=PE[q]; M=[r[:] for r in G]; k,n=len(M),len(M[0]); r=0
    inv={a:next(b for b in range(1,q) if fmul(a,b,q)==1) for a in range(1,q)}
    neg={a:next(b for b in range(q) if fadd(a,b,q)==0) for a in range(q)}
    for c in range(n):
        piv=next((i for i in range(r,k) if M[i][c]),None)
        if piv is None: continue
        M[r],M[piv]=M[piv],M[r]; iv=inv[M[r][c]]; M[r]=[fmul(x,iv,q) for x in M[r]]
        for i in range(k):
            if i!=r and M[i][c]:
                f=neg[M[i][c]]; M[i]=[fadd(M[i][j],fmul(f,M[r][j],q),q) for j in range(n)]
        r+=1
    return r
def fadd(a,b,q):
    p,e=PE[q]; return undig([(x+y)%p for x,y in zip(digits(a,p,e),digits(b,p,e))],p)
if __name__=='__main__':
    q=int(sys.argv[1]); L=open(sys.argv[2]).read().split()
    k,n=int(L[0]),int(L[1]); G=[[int(x) for x in L[2+i*n:2+(i+1)*n]] for i in range(k)]
    assert all(0<=x<q for r in G for x in r)
    rk=rank(q,G); d,wd=min_distance(q,G)
    print(f"[{n},{rk},{d}]_{q}  (rows={k})"); print("weights:",{w:int(c) for w,c in enumerate(wd) if c})
