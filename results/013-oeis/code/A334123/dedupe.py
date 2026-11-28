# Method 2 part 2: dedupe maximizers by networkx isomorphism, |Aut| by counting self-isomorphisms, labeled = n!/|Aut|
import sys, math, networkx as nx
from networkx.algorithms.isomorphism import DiGraphMatcher
def d6(s):
    n=ord(s[1])-63; bits=[]
    for ch in s[2:]: v=ord(ch)-63; bits+= [(v>>(5-i))&1 for i in range(6)]
    G=nx.DiGraph(); G.add_nodes_from(range(n))
    for i in range(n):
        for j in range(n):
            if bits[i*n+j]: G.add_edge(i,j)
    return G
reps=[]; vals=set()
for line in sys.stdin:
    s,h=line.split(); vals.add(int(h)); G=d6(s)
    if not any(DiGraphMatcher(G,H).is_isomorphic() for H in reps): reps.append(G)
n=reps[0].number_of_nodes(); lab=0
for G in reps:
    a=sum(1 for _ in DiGraphMatcher(G,G).isomorphisms_iter()); lab+=math.factorial(n)//a
    print('class aut',a, 'scores',sorted(d for _,d in G.out_degree()))
print('n',n,'hp values',vals,'classes',len(reps),'labeled',lab)
