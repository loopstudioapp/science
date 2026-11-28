#!/usr/bin/env python3
import sys
L=[l.strip() for l in open(sys.argv[1]) if l.strip()]
base=16
out=[]
for l in L:
    if l.startswith('$'):
        if 'BASE' in l: base=int(l.split('=')[1])
        continue
    v=int(l,base); out.append([i for i in range(v.bit_length()) if v>>i&1])
for s in out: print(' '.join(map(str,s)))
