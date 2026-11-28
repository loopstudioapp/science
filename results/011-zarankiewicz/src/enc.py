#!/usr/bin/env python3
"""CNF encoder for z(m,n;2,t) >= E: m x n 0/1 matrix, no 2 x t all-ones submatrix
(2 rows, t columns), at least E ones. Rows and columns lexicographically non-increasing
(doubly lexical order, valid symmetry breaking)."""
import sys, itertools
from pysat.formula import CNF, IDPool
from pysat.card import CardEnc, EncType

def lex_geq(cnf, pool, a, b, tag):
    # a >=_lex b, a,b lists of literals (MSB first). Standard encoding with eq-prefix vars.
    # e_k : prefix a[0..k-1]==b[0..k-1]
    n=len(a)
    prev=None  # None means True
    for k in range(n):
        # if prefix equal then a[k] >= b[k]  i.e. not(b[k] and not a[k])
        cl=[-b[k], a[k]]
        if prev is not None: cl=[-prev]+cl
        cnf.append(cl)
        if k==n-1: break
        e=pool.id((tag,k))
        # e -> prev, e -> (a[k]==b[k]) ; we only need: (prev and a[k]==b[k]) -> e
        if prev is None:
            cnf.append([-a[k], -b[k], e]); cnf.append([a[k], b[k], e])
        else:
            cnf.append([-prev, -a[k], -b[k], e]); cnf.append([-prev, a[k], b[k], e])
        prev=e

def build(m,n,t,E,lex=True,rowdeg=None,coldeg=None):
    pool=IDPool()
    x=[[pool.id(('x',i,j)) for j in range(n)] for i in range(m)]
    cnf=CNF()
    for i,k in itertools.combinations(range(m),2):
        ys=[]
        for j in range(n):
            y=pool.id(('y',i,k,j)); ys.append(y)
            cnf.append([-x[i][j],-x[k][j],y])
        c=CardEnc.atmost(lits=ys,bound=t-1,vpool=pool,encoding=EncType.seqcounter)
        cnf.extend(c.clauses)
    allx=[v for r in x for v in r]
    c=CardEnc.atleast(lits=allx,bound=E,vpool=pool,encoding=EncType.kmtotalizer)
    cnf.extend(c.clauses)
    if lex:
        for i in range(m-1): lex_geq(cnf,pool,x[i],x[i+1],('lr',i))
        for j in range(n-1): lex_geq(cnf,pool,[x[i][j] for i in range(m)],[x[i][j+1] for i in range(m)],('lc',j))
    return cnf,x

if __name__=='__main__':
    m,n,t,E=map(int,sys.argv[1:5]); out=sys.argv[5]
    cnf,x=build(m,n,t,E)
    cnf.to_file(out)
    print(out, cnf.nv, len(cnf.clauses))
