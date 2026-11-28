import sys,time
sys.path.insert(0,'/home/user/work/zarankiewicz/src')
from enc import build
from pysat.solvers import Solver
m,n,t,E=map(int,sys.argv[1:5]); slv=sys.argv[5] if len(sys.argv)>5 else 'cadical195'
cnf,x=build(m,n,t,E)
t0=time.time()
with Solver(name=slv,bootstrap_with=cnf.clauses) as s:
    r=s.solve()
    dt=time.time()-t0
    if r:
        mod=set(v for v in s.get_model() if v>0)
        rows=[''.join('1' if x[i][j] in mod else '0' for j in range(n)) for i in range(m)]
        print(f"SAT z({m},{n};2,{t})>={E} time {dt:.1f}s ones={sum(r.count('1') for r in rows)}")
        print('\n'.join(rows))
    else: print(f"UNSAT z({m},{n};2,{t})>={E} time {dt:.1f}s")
