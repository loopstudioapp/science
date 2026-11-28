# 009: (1,1,k)-mixed graphs with k = 8 (general and bipartite)

A totally (1,1)-regular mixed graph has, at every vertex, exactly one undirected edge, one
outgoing arc and one incoming arc. Its diameter k is the largest directed distance (edges usable
in both directions, arcs only forwards). We give two such graphs of diameter 8 that are larger
than the largest known ones, as checked on 2026-11-28 (larger order is better):

- general: order 80 > 72, against Table 4 of Dalfó et al., Discrete Appl. Math. 356 (2024),
  arXiv:2306.04521;
- bipartite (underlying graph bipartite): order 64 > 54, against Table 1 of Dalfó et al.,
  Art Discrete Appl. Math. 8 (2025) #P3.08.

The combinatoricswiki table of mixed graphs could not be reached when checking.

## Claims

| family | k | previous largest order | new order | checker |
|---|---|---|---|---|
| (1,1,k)-mixed graphs | 8 | 72 | 80 | checkers/verify_k8_n80.py |
| bipartite (1,1,k)-mixed graphs | 8 | 54 | 64 | checkers/verify_bip_k8_n64.py |

## How it was found

Computer search over lifts of a 4-vertex base mixed graph by small groups (group-voltage
constructions). The two graphs are:

- order 80: vertex set {0,1,2,3} x AGL(1,5) (affine maps x -> ax+b on Z_5, |AGL(1,5)| = 20);
- order 64: vertex set {0,1,2,3} x QD16 (quasidihedral group of order 16).

The edges and arcs are written out in the first lines of each checker.

## How to verify

From the repository root (needs Python 3, no other dependencies):

```sh
sh verify/run_all.sh 009
```

Each checker rebuilds its graph from the group description, asserts that it has no digons and
no arc parallel to an edge, that every vertex has undirected degree 1, out-degree 1 and
in-degree 1, that it is strongly connected, and computes the diameter by BFS from every vertex
(asserting diameter 8); the bipartite checker also 2-colours the underlying graph. Expected
output: `order 80 edges 40 arcs 80 diameter 8` and
`order 64 edges 32 arcs 64 diameter 8 bipartite True`.

## Files

- `checkers/verify_k8_n80.py`, `checkers/verify_bip_k8_n64.py`: self-contained rebuild + check.
- `graphs/h80.json`, `graphs/hb64.json`: the search output (group order M, generator
  permutations and voltage data for edges `ev` and arcs `av`). The checkers do not read these
  files; they rebuild the graphs from the closed-form descriptions above.
- `VERIFY_LOG.txt`: output of `sh verify/run_all.sh 009` for this release.

## Credits and prior work

- Baselines: C. Dalfó et al., Discrete Appl. Math. 356 (2024), arXiv:2306.04521, Table 4
  (general); C. Dalfó et al., Art Discrete Appl. Math. 8 (2025) #P3.08, Table 1 (bipartite).

## Status

- Both graphs pass their checkers (see `VERIFY_LOG.txt`). The checkers were written by the same
  worker as the search, separately from the search code; no third-party check.
- Not yet submitted to the authors or to combinatoricswiki.

## Citation

```bibtex
@misc{loop2026science,
  author = {Loop},
  title  = {New records in combinatorics and discrete geometry (November 2026)},
  year   = {2026},
  howpublished = {\url{https://github.com/loopstudioapp/science}},
  doi    = {10.5281/zenodo.24630884}
}
```
