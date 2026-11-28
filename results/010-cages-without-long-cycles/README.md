# 010: (k,g)-graphs with no (g+1)-cycles

A (k,g,g+1)-graph is a k-regular graph of girth exactly g that contains no cycle of length g+1.
Following Eze, Jajcay and Jooken, n(k,g,g+1) denotes the smallest order of such a graph. We
give two graphs that improve the best known upper bounds, as checked on 2026-11-28:

- (k,g) = (4,9), no 10-cycles: 972 -> 708, against Table 7 of arXiv:2511.07247 (the earlier
  bound 1518 is from Eze–Jajcay–Jooken, arXiv:2411.19023 = Appl. Math. Comput. 508 (2025)
  129645; their lower bound is 377);
- (k,g) = (3,17), no 18-cycles: 5456 -> 5282, against arXiv:2411.19023 = Appl. Math. Comput.
  508 (2025), Section 5.2 (not improved in Table 7 of arXiv:2511.07247).

## Claims

| k | g | forbidden | previous upper bound | new order | file |
|---|---|---|---|---|---|
| 4 | 9 | 10-cycles | 972 (arXiv:2511.07247 Table 7) | 708 | graphs/k4_g9_nog10_n708.el |
| 3 | 17 | 18-cycles | 5456 (arXiv:2411.19023, Sec. 5.2) | 5282 | graphs/k3_g17_nog18_n5282.el |

## How it was found

Both graphs are obtained by surgery on a bipartite graph of larger girth, so all short
cycles created are odd:

- (4,9): start from the (4,12)-cage on 728 vertices (incidence graph of the generalized hexagon
  GH(3,3), bipartite, girth 12); delete the closed neighbourhoods of 4 pairwise opposite vertices
  of the same colour class (20 vertices), then add 24 edges inside one colour class, chosen by
  simulated annealing so that the girth is 9 and no 10-cycle appears.
- (3,17): start from a bipartite (3,20)-graph on 5376 vertices; delete a ball of radius 5
  (94 vertices) and add 48 edges inside one colour class among the 96 vertices at depth 6,
  chosen by simulated annealing.

## How to verify

From the repository root (needs Python 3, no other dependencies):

```sh
sh verify/run_all.sh 010
```

which runs

```sh
python3 checkers/check_nog1.py graphs/k4_g9_nog10_n708.el 4 9
python3 checkers/check_nog1.py graphs/k3_g17_nog18_n5282.el 3 17
```

in this folder. `checkers/check_nog1.py FILE k g` (written for this release) reads the edge list
("n m" header, then m pairs, 0-based; the header and the number of pairs are checked), checks
that the graph is simple and k-regular, that its girth is exactly g, and that it has no cycle of
length g+1. Girth is computed exactly by BFS from every vertex (truncated at the depth needed).
For odd g the (g+1)-cycle test uses the canonical double cover G x K_2: its girth is
min(shortest even cycle of G, 2 x shortest odd cycle of G), and since girth(G) = g is odd the
only possible even cycles of length <= g+1 have length g+1; so G has no (g+1)-cycle iff the
double cover has girth > g+1. Output: `CDC girth > 10` and `CDC girth > 18` and `PASS` (the
search-side check found CDC girth exactly 12 and 20). Runtime about 7 s in total.

## Files

- `graphs/k4_g9_nog10_n708.el`, `graphs/k3_g17_nog18_n5282.el`: the graphs.
- `graphs/MANIFEST.tsv`: claim, source of the previous bound, construction, and the
  search-side check (C + Python, girth and double-cover girth).
- `checkers/check_nog1.py`: standalone checker.
- `VERIFY_LOG.txt`: output of `sh verify/run_all.sh 010` for this release.

## Credits and prior work

- Problem and earlier bounds: Eze, Jajcay, Jooken, arXiv:2411.19023 = Appl. Math. Comput. 508
  (2025) 129645; later bounds: arXiv:2511.07247, Table 7.
- The starting graphs are known: the (4,12)-cage (incidence graph of GH(3,3)) and a known
  bipartite (3,20)-graph on 5376 vertices. The new graphs are small modifications of them.

## Status

- Both graphs pass `checkers/check_nog1.py` (see `VERIFY_LOG.txt`); during the search they were
  also checked by a C program and a separate Python script (girth and double-cover girth).
- Not yet submitted to the authors of arXiv:2411.19023 or arXiv:2511.07247.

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
