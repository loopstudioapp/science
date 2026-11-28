# Compare sfdp exact values with sfexp residues (all residues of all primes; also full CRT reconstruction)
import re, glob, sys
from sympy.ntheory.modular import crt
exact={}
for line in open(sys.argv[1]):
    m=re.match(r'a\((\d+)\) = (\d+)',line)
    if m: exact[int(m.group(1))]=int(m.group(2))
res={}
for f in glob.glob(sys.argv[2]):
    for line in open(f):
        m=re.match(r'a\((\d+)\) mod (\d+) = (\d+)',line)
        if m: res.setdefault(int(m.group(1)),[]).append((int(m.group(2)),int(m.group(3))))
for n in sorted(res):
    ps=[p for p,_ in res[n]]; rs=[r for _,r in res[n]]
    x,M=crt(ps,rs)
    e=exact.get(n)
    print(n, 'primes',len(ps), 'CRT value',x, 'exact',e, 'MATCH' if e==x else ('NO EXACT' if e is None else 'MISMATCH'), 'CRT modulus bits',int(M).bit_length())
