# Rebuild + verify ({5,11};8)-graph of order 494.  Construction: glue k=2 vertex-copies, l=0 edge-copies, p=1 pendant-copy, s=16 identified points
# Seed: https://github.com/tiboat/biregGirthGraphs calcMaxAtMinDist/data/regularGraphs.s6 line 37 (sha256 of line 59c04d0e652714b4121909377c34805f34543a5db56bca67231bb184299c999c)
import networkx as nx
from collections import deque
SEED=':~?Ai_C?_C?_DE?oF@?HfO|G@Bf_}GPDfW~GHC`OL@oNdoqE_we?rEovdwpEgxa?ZC?eaGYBgcaWXBofaOUBwbagVB_da_WCGa`WhDWl`_gDOk`OaCXB`OeCxC`OcChDb_]Ex?c?`FHAbg^F@@bghDxBc?kDpBbwgE@DcGlE@CbojDpDb_iDxCcwhEPAcOjEX@cogE`?cgkEH@cWiEpAc_lEh?awgFGzbGlF?}bWiF?yaokEw{bOjFG|b?hEw~`gOAX@`wPAhA`oQA`?`gUCGy`gYB_}`oXC?~`wZBoz`wWBw|`oVBg{a?SDxDaWTE@BaGQDpCbGdEo|bWaEg{aocEOzawfEWybObE_~b?eEG}`_OEO|`WPEGy`WRE_{`_QEW}`WSEoz`_TEg~_oI@WK_oUBGn_oYBWo_oVB?m`G[COq`?]CWp`?_C_r_w`Cgs`G\\Cou_w^Cwt_wOAGv`?SAgw`GQAWx`?LD?h`GND_l_wMDOj_HEGxGHK@HPJH`L_HNI@RIk@HpPIPS_PXJPZOsANHyNYR_PwN`~QkAMx|NqS_`]MY@PSDJxuOAJ_X`MiAPcCJ`sOYL_h\\MQCP{BK@pOiM_hbK`nO{CKpfLqH_XaKhoPCBIpgLIO_hWLPlQSCIxjLaP'
R={"copies":3,"del_vertices":[],"del_edges":[[2,56,91],[2,69,94],[2,32,115],[2,26,79],[2,5,162],[2,113,163],[2,148,157],[2,24,117]],"new_vertices":16,"add_edges":[[[2,56],["w",0]],[[2,91],["w",8]],[[2,69],["w",1]],[[2,94],["w",9]],[[2,32],["w",2]],[[2,115],["w",10]],[[2,26],["w",3]],[[2,79],["w",11]],[[2,5],["w",4]],[[2,162],["w",12]],[[2,113],["w",5]],[[2,163],["w",13]],[[2,148],["w",6]],[[2,157],["w",14]],[[2,24],["w",7]],[[2,117],["w",15]]],"identify":[[[0,5],[1,5],["w",0]],[[0,101],[1,101],["w",1]],[[0,102],[1,102],["w",2]],[[0,108],[1,108],["w",3]],[[0,125],[1,125],["w",4]],[[0,124],[1,124],["w",5]],[[0,70],[1,70],["w",6]],[[0,89],[1,89],["w",7]],[[0,121],[1,121],["w",8]],[[0,78],[1,78],["w",9]],[[0,74],[1,74],["w",10]],[[0,92],[1,92],["w",11]],[[0,94],[1,94],["w",12]],[[0,83],[1,83],["w",13]],[[0,105],[1,105],["w",14]],[[0,133],[1,133],["w",15]]],"r":5,"m":11,"g":8,"order":494}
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
