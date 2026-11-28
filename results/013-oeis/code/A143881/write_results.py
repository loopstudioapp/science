import json,sys,os,shutil
from gen import out,TN
novelty=open('../novelty_final.txt').read() if os.path.exists('../novelty_final.txt') else ''
import os
RES=os.environ.get('RES','/mnt/project-files/oeis/results/'); CODE=os.environ.get('CODE','/mnt/project-files/oeis/code/')
M3={0:'- Method 3 (different algorithm, rowtm.c): plain row-by-row transfer matrix over full rows (all 2^n rows with <=k horizontal attacks), counts mod 2^64; agrees with method 1 for n<=15.',1:'- Method 3 (different algorithm, rowtm.c): plain row-by-row transfer matrix over palindromic full rows, counts mod 2^64; agrees with method 1 for n<=24.'}
FAM='A143871-A143893 (kings with <= k mutual attacks family)'
for a,o in sorted(out.items()):
    new=[x for x in o['new'] if x[2] is True]
    if not new: continue
    # only keep verified terms contiguous from the first new index
    cont=[];
    for x in o['new']:
        if x[2] is True: cont.append(x)
        else: break
    if not cont: continue
    A='A%d'%a
    unver=[x for x in o['new'][len(cont):]]
    L=[]
    L.append('# %s: %s\n'%(A,o['name']))
    L.append('Agent: chessA. Parameters: at most k=%d attacking (king-adjacent) pairs in total; symmetry group: %s. Offset 0 (n = board side).\n'%(o['k'],TN[o['t']]))
    L.append('## Known terms (OEIS data as fetched 2026-11-28, n=0..%d)\n%s\n'%(len(o['data'])-1,', '.join(map(str,o['data']))))
    L.append('## NEW terms (n=%d..%d), each verified by two independent implementations\n'%(cont[0][0],cont[-1][0]))
    for n,v,_,s in cont: L.append('a(%d) = %d\n'%(n,v))
    L.append('\nData line continuation: %s\n'%(', '.join(str(v) for n,v,_,s in cont)))
    L.append('''
## Methods
- Interpretation: configurations = subsets S of the n X n cells invariant under the stated symmetry group, with the number of unordered pairs of king-adjacent cells both in S <= k (total over the board). Reproduces ALL known terms of all 24 sequences A143870-A143893 (and A143870's b-file, Hardin, n<=26, for k=1, checked up to the n we computed).
- Method 1 (C, exact multi-limb integers): kfront.c. Cells are grouped into orbits of the symmetry group (union-find); quotient graph with orbit self-weights (#adjacent pairs inside an orbit) and orbit-orbit weights (#adjacent pairs between them). Frontier (broken-profile) DP over orbits in row-major order of representatives (column order for the diagonal+antidiagonal group): state = choice bits of orbits still having unprocessed neighbours + running attack count (0..k). Exact unbounded counts using K 64-bit limbs with overflow detection (rerun with more limbs on overflow). Outputs cumulative counts for all k'<=k in one run.
- Method 2 (Python/numpy, independently written): m2.py. Different construction of the symmetry group (closure of cell permutations) and orbits (frozensets), different representative choice and processing order, compact frontier without slot reuse (vertex removal by reshape-and-sum), arithmetic modulo the prime p = 2^61-1. Every new term agrees with method 1 modulo p, and so do the cumulative counts for all k'=0..4 computed in the same run (i.e. also the sibling sequences).
%s
- Extra cross-check of the k=1, no-symmetry case: method 1 reproduces R. H. Hardin's b-file of A143870 for n=0..20.
- Run times (method 1, on a heavily loaded shared 4-core box): %s
''' % (M3.get(o['t'],''), ', '.join('n=%d: %ss'%(n,s) for n,v,_,s in cont)))
    L.append('## Code\n%s%s/ : kfront.c (method 1), drive.py, runner.py, m2.py (method 2), verify.py, gen.py, check.py; raw results res/*.jsonl, verification ver/*.jsonl.\n'%(CODE,A))
    L.append('\n## Novelty check (UTC)\n%s\n'%novelty)
    if unver: L.append('\n## Not claimed\nComputed by method 1 only (not yet independently verified, NOT claimed): %s\n'%(', '.join('a(%d)=%d'%(n,v) for n,v,_,s in unver)))
    L.append('\n## Uncertain\nNothing known. Method 2 is an independent reimplementation of the same frontier-DP idea (different ordering, group construction, data layout, arithmetic) rather than a different algorithm, and its agreement is modulo the 61-bit prime 2^61-1, not a second exact computation (chance agreement ~1e-18 per term).\n')
    open(RES+A+'.md','w').write(''.join(L))
    d=CODE+A+'/'; os.makedirs(d,exist_ok=True)
    shutil.copy('../ghsearch.txt',d); shutil.copy('../novelty_final.txt',d)
    for f in ['kfront.c','drive.py','runner.py','m2.py','verify.py','gen.py','check.py','write_results.py','rowtm.c','m3check.py']: shutil.copy(f,d)
    os.makedirs(d+'res',exist_ok=True); os.makedirs(d+'ver',exist_ok=True)
    for t in set([o['t']]):
        for f in os.listdir('res'):
            if f.startswith('t%d'%t): shutil.copy('res/'+f,d+'res/')
        for f in os.listdir('ver'):
            if f.startswith('t%d'%t): shutil.copy('ver/'+f,d+'ver/')
    with open(d+'terms_b.txt','w') as f:
        for i,v in enumerate(o['data']+[v for n,v,_,s in cont]): f.write('%d %d\n'%(i,v))
    print(A,'written',len(cont),'new')
