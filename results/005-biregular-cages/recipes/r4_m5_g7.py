# Rebuild + verify ({4,5};7)-graph of order 72.  Construction: excision: delete 8 vertices from seed, add 12 edges
# Seed: https://github.com/tiboat/biregGirthGraphs calcMaxAtMinDist/data/regularGraphs.s6 line 34 (sha256 of line a34979b0187c74a558946589bf016f70f695c0ac16f9f6913a9dfb90e827bff3)
import networkx as nx
from collections import deque
SEED=':~?@O_GA?_I?D@_]YFP}ZF@yGB?uHA_mMCPINC@MTDpeSD`aGEP}GE@yQD`uRDpqHCPmHC@iKD@qKDPuLD`mLDpiICp}IC`yJB`qJBpuPD@}ODPyME@iNEPmDA?eDB`UDBpQFC`eFCpaECP]EC@YFAouEA_q@GACa_QOfIGCbHQYAIqoz_bcyOwGvMCICKbO|_rCrNGOlKB}BJa{}`ActOWKiLcB'
R={"copies":1,"del_vertices":[[0,6],[0,10],[0,12],[0,32],[0,64],[0,65],[0,67],[0,72]],"del_edges":[],"new_vertices":0,"add_edges":[[[0,2],[0,57]],[[0,5],[0,7]],[[0,16],[0,78]],[[0,17],[0,23]],[[0,22],[0,78]],[[0,35],[0,48]],[[0,36],[0,51]],[[0,47],[0,48]],[[0,52],[0,36]],[[0,58],[0,57]],[[0,68],[0,5]],[[0,79],[0,17]]],"identify":[],"r":4,"m":5,"g":7,"order":72}
G=nx.from_sparse6_bytes(SEED.encode()) if SEED.startswith(':') else nx.from_graph6_bytes(SEED.encode())
par={}
def f(x):
    while par.get(x,x)!=x: x=par[x]
    return x
K=lambda P:('w',P[1]) if P[0]=='w' else (P[0],P[1])
for grp in R.get('identify',[]):
    for P in grp[1:]: par[f(K(P))]=f(K(grp[0]))
dv={tuple(x) for x in R['del_vertices']}; de={(i,min(u,v),max(u,v)) for i,u,v in R['del_edges']}
H=nx.Graph(); E=[]
for i in range(R['copies']):
    for u,v in G.edges():
        if (i,u) in dv or (i,v) in dv or (i,min(u,v),max(u,v)) in de: continue
        E.append((f((i,u)),f((i,v))))
E+=[(f(K(P)),f(K(Q))) for P,Q in R['add_edges']]
for i in range(R['copies']): H.add_nodes_from(f((i,v)) for v in G if (i,v) not in dv)
H.add_nodes_from(f(('w',j)) for j in range(R.get('new_vertices',0)))
assert all(a!=b for a,b in E) and len(set(map(frozenset,E)))==len(E), 'not simple'
H.add_edges_from(E)
A={v:list(H[v]) for v in H}; best=10**9
for s in A:
    d={s:0}; p={s:None}; q=deque([s])
    while q:
        x=q.popleft()
        if 2*d[x]+1>=best: break
        for y in A[x]:
            if y not in d: d[y]=d[x]+1; p[y]=x; q.append(y)
            elif y!=p[x]: best=min(best,d[x]+d[y]+1)
degs=sorted(set(dict(H.degree()).values()))
print('order',H.number_of_nodes(),'edges',H.number_of_edges(),'degree set',degs,'girth(BFS)',best,'girth(nx)',nx.girth(H))
assert H.number_of_nodes()==R['order'] and degs==[R['r'],R['m']] and best==R['g']==nx.girth(H)
print('VERIFIED')
