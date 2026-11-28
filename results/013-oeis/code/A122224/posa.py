# Randomised Posa rotation-extension heuristic for Hamiltonian cycles / paths.
import random
def ham_cycle(adj, tries=200, steps=200000, seed=1, want_cycle=True):
    N = len(adj)
    rng = random.Random(seed)
    for t in range(tries):
        start = rng.randrange(N)
        path = [start]; pos = {start: 0}
        for it in range(steps):
            end = path[-1]
            if len(path) == N:
                if not want_cycle:
                    return path
                s0 = path[0]
                if s0 in adj[end]:
                    return path
                # cycle closing via rotation: find i with path[i] adj end and path[i+1] adj start
                for v in adj[end]:
                    i = pos[v]
                    if i + 1 < N - 1 and s0 in adj[path[i + 1]]:
                        newp = path[:i + 1] + path[i + 1:][::-1]
                        return newp
                # random rotation on either end
                if rng.random() < 0.5:
                    path.reverse(); pos = {v: k for k, v in enumerate(path)}; end = path[-1]
                cand = [v for v in adj[end] if v != path[-2]]
                v = rng.choice(cand)
                i = pos[v]
                seg = path[i + 1:][::-1]; path[i + 1:] = seg
                for k in range(i + 1, N): pos[path[k]] = k
                continue
            un = [v for v in adj[end] if v not in pos]
            if un:
                # Warnsdorff: fewest unvisited neighbours, random ties
                rng.shuffle(un)
                v = min(un, key=lambda u: sum(1 for w in adj[u] if w not in pos))
                pos[v] = len(path); path.append(v)
                continue
            if rng.random() < 0.3:
                path.reverse(); pos = {v: k for k, v in enumerate(path)}; end = path[-1]
                un = [v for v in adj[end] if v not in pos]
                if un: continue
            cand = [v for v in adj[end] if len(path) < 2 or v != path[-2]]
            if not cand: break
            v = rng.choice(cand); i = pos[v]
            seg = path[i + 1:][::-1]; path[i + 1:] = seg
            for k in range(i + 1, len(path)): pos[path[k]] = k
    return None
