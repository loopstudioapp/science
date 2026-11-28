# Exhaustive Hamiltonian-cycle existence test (independent of CP-SAT): edge-state propagation + DFS.
import sys
sys.setrecursionlimit(100000)
def has_ham_cycle(V, adj):
    idx = {v: i for i, v in enumerate(V)}; N = len(V)
    E = []; inc = [[] for _ in range(N)]
    for v in V:
        for w in adj[v]:
            a, b = idx[v], idx[w]
            if a < b: inc[a].append(len(E)); inc[b].append(len(E)); E.append((a, b))
    st = [0] * len(E)  # 0 undecided, 1 in, -1 out
    nodes = [0]
    def comp_end(x, parent_of):  # unused
        pass
    def check_cycles():
        # chosen edges form paths/cycles; reject any cycle shorter than N
        seen = [False] * N
        for s in range(N):
            if seen[s]: continue
            # walk component
            stack = [s]; seen[s] = True; cnt = 0; edges = 0
            while stack:
                x = stack.pop(); cnt += 1
                for e in inc[x]:
                    if st[e] == 1:
                        edges += 1
                        a, b = E[e]; y = b if a == x else a
                        if not seen[y]: seen[y] = True; stack.append(y)
            edges //= 2
            if edges == cnt and cnt < N: return False
        return True
    def propagate():
        changed = True
        while changed:
            changed = False
            for x in range(N):
                i = sum(1 for e in inc[x] if st[e] == 1); u = [e for e in inc[x] if st[e] == 0]
                if i > 2 or i + len(u) < 2: return False
                if i == 2 and u:
                    for e in u: st[e] = -1
                    changed = True
                elif i + len(u) == 2 and u:
                    for e in u: st[e] = 1
                    changed = True
        return check_cycles()
    def rec():
        nodes[0] += 1
        saved = st[:]
        if not propagate():
            st[:] = saved; return False
        und = [e for e in range(len(E)) if st[e] == 0]
        if not und:
            ok = sum(1 for e in range(len(E)) if st[e] == 1) == N and check_cycles()
            st[:] = saved; return ok
        # branch on undecided edge at vertex with fewest undecided edges
        best = None
        for x in range(N):
            u = [e for e in inc[x] if st[e] == 0]
            if u and (best is None or len(u) < best[0]): best = (len(u), u[0])
        e = best[1]
        for val in (1, -1):
            st[e] = val
            if rec(): st[:] = saved; return True
            st[:] = saved[:]; 
            # re-apply propagation state is recomputed in recursion
        st[:] = saved; return False
    r = rec()
    return r, nodes[0]
if __name__ == '__main__':
    sys.path.insert(0, "/tmp/claude-0/oeis/geomB/v2"); from verify2 import enum_sets, ub2, nbrs
    tests = [(int(a.split(':')[0]), int(a.split(':')[1])) for a in sys.argv[1:]]
    for n, val in tests:
        sets = enum_sets('hex', n)
        bad = [S for S in sets if ub2('hex', S) > val]
        for S in bad:
            adj = nbrs('hex', S)
            assert len(S) == ub2('hex', S) and val == len(S) - 1
            r, nn = has_ham_cycle(list(S), adj)
            print(n, 'set size', len(S), 'Ham cycle exists:', r, 'search nodes', nn, flush=True)
        # sanity: a positive case
    if '--pos' in sys.argv[0:1] or True:
        pass
