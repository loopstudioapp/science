import sys
L=open(sys.argv[1]).read().split('\n')
s={'H1':0,'H2':0}
for l in L:
    p=l.split()
    if p and p[0] in s: s[p[0]]+=int(p[3])*3**int(p[1])*2**int(p[2])
    elif l.startswith('n='): print(l)
print('A086215 children-sum =',s['H1']); print('A086215 method2      =',s['H2'], 'MATCH' if s['H1']==s['H2'] else 'DIFF')
