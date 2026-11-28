# Rebuild + verify ({5,7};7)-graph of order 152.  Construction: delete edge 42-43 (both ends at distance 6 from vertex 40), join 40 to 42 and 43
# Seed: https://github.com/tiboat/biregGirthGraphs calcMaxAtMinDist/data/regularGraphs.s6 line 53 (sha256 of line f220a65ecbbc6275b34badce7c783ac02ec513bc443304082bbc7c5415ef4bb5)
import networkx as nx
from collections import deque
SEED=':~?AWdGgdWifGwfWyh???_G@c?A?SBC?B__Cc?D?kE?s_?wF`?Gc@?gI@{@AGUB[@BgaCxI_GgDgqE{@F?|GPF_OE@WLHCAAOVBHM_O]CWd_OgDorEkAF?}GXD_WF@GMHkBAWTBPH_W^CGeIcBD?nEGu_WwFx@GsOBgmF{PB_nFsQBwkFh[aW]Dg{JkWCovGkXCwuG`_bOcEhFbWdE`EKSSCWpGSTCOoG[UCGrG@daw_EP@KcCBgpGkCAGtGKCAgdDG|__XCGlFKDB_rGsDA?uGXh_gVCohFcDBObD_x_o^EPCLcEAWsGSEAocDG~_oWCOnFKFBooGxg_wQEx?MKFA_fDG}_wZC?mFKGCWvF{GAWfEWz`?VDxF`?ZBwjG[HCOtF`w`GOCgqF[HAokGkHBG[DXA`O`E_}`OQC_pF[IAgmG`y`OWBojGKJC?uFi?`WPCooF[JA_lGp}`WYBgjGCKComGSKAOaDPE`_UBouFSKBOqFsLCwkGKLA?`DPF`gTB_vFSLBWpFcMC_lGYG`oPCWiGcMAw\\E_y`oWEW|P{NCgnGAK`wRC?iGkNA_^Egy`wXE?~P^'
R={"copies":1,"del_vertices":[],"del_edges":[[0,42,43]],"new_vertices":0,"add_edges":[[[0,40],[0,42]],[[0,40],[0,43]]],"identify":[],"r":5,"m":7,"g":7,"order":152}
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
