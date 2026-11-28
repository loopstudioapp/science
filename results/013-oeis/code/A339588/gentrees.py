# Method 2 generator: networkx WROM free-tree generator, prints "n u1 v1 u2 v2 ..." per tree
import sys, networkx as nx
n=int(sys.argv[1]); out=sys.stdout; c=0
for T in nx.nonisomorphic_trees(n):
    out.write(str(n)+' '+' '.join(f'{u} {v}' for u,v in T.edges())+'\n'); c+=1
sys.stderr.write(f'{c} trees\n')
