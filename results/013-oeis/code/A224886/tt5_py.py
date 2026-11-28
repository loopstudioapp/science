# Method 2 for A224886 (independent): pure-Python augmentation of TT_K-free tournaments,
# isomorphism rejection by invariant bucketing + networkx DiGraphMatcher. No nauty.
import sys, itertools, networkx as nx
from networkx.algorithms.isomorphism import DiGraphMatcher
K=int(sys.argv[1]); MAXN=int(sys.argv[2])
def has_tt(out, cand, k):
    # out[v]: bitmask of out-neighbours; is there a transitive k-subtournament within cand?
    if k==0: return True
    if bin(cand).count('1')<k: return False
    c=cand
    while c:
        v=(c&-c).bit_length()-1; c&=c-1
        if has_tt(out, out[v]&cand, k-1): return True
    return False
def invariant(out,n):
    sc=[bin(o).count('1') for o in out]
    # vertex invariant: own score, multiset of out-neighbour scores, number of 3-cycles through v
    vi=[]
    for v in range(n):
        ons=sorted(sc[u] for u in range(n) if out[v]>>u&1)
        c3=sum(1 for u in range(n) for w in range(n) if out[v]>>u&1 and out[u]>>w&1 and out[w]>>v&1)
        vi.append((sc[v],tuple(ons),c3))
    return tuple(sorted(vi))
def to_nx(out,n):
    G=nx.DiGraph(); G.add_nodes_from(range(n))
    G.add_edges_from((i,j) for i in range(n) for j in range(n) if out[i]>>j&1); return G
levels={1:[[0]]}
counts={0:1,1:1}
for n in range(1,MAXN):
    buckets={}; new=[]
    for out in levels[n]:
        for S in range(1<<n):
            o=[out[i] | ((0 if S>>i&1 else 1)<<n) for i in range(n)]+[S]
            # any TT_K must use new vertex (old part is TT_K-free); new vertex at position p in the TT order
            # simply test the whole thing (independent of method 1's shortcut-free test anyway)
            if has_tt(o,(1<<(n+1))-1,K): continue
            key=invariant(o,n+1)
            lst=buckets.setdefault(key,[])
            G=to_nx(o,n+1)
            if any(DiGraphMatcher(G,H).is_isomorphic() for H in lst): continue
            lst.append(G); new.append(o)
    levels[n+1]=new; counts[n+1]=len(new)
    print(n+1,len(new),flush=True)
    if not new: break
print('counts',counts,'total',sum(counts.values()))
