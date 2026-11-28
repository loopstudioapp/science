# 006: Maximum number of edges in graphs of girth at least 7 and at least 8

Let f_g(n) be the largest number of edges in a graph on n vertices with girth at least g (no
cycles of length less than g). We give 85 graphs that improve the best known lower bounds on
f_7(n) and f_8(n), as checked on 2026-11-28:

- girth >= 7, n = 57–64, 69, 87–159, 299 (83 values), against Table 3 of
  Abajo, Balbuena, Diánez, Discrete Appl. Math. 158 (2010) 1127–1135 ("ABD2010");
- girth >= 8, n = 64 (114 -> 115) and n = 65 (117 -> 118), against Theorem 7 of
  Abajo, Diánez, Discrete Appl. Math. 158 (2010) 1869–1878 ("AD2010").

Gains are +1 to +10 edges. Where a known cage gives a better lower bound by deleting vertices
(Exoo's (4,7)-graph on 67 vertices, the (5,7)-graph on 152 vertices), that bound (at most the value shown) was also
compared and is noted in the `previous_source` column; the new values beat it too.

## Claims

The full list (85 rows) is in `claims.tsv`. Highlights:

| girth >= | n | previous lower bound | new lower bound | source of previous bound |
|---|---|---|---|---|
| 7 | 156 | 391 | 401 | ABD2010 Table 3 |
| 7 | 154 | 383 | 392 | ABD2010 Table 3 |
| 7 | 155 | 387 | 396 | ABD2010 Table 3 |
| 7 | 153 | 379 | 388 | ABD2010 Table 3; (5,7)-graph on 152 vertices gives <= 381 |
| 7 | 148 | 361 | 369 | ABD2010 Table 3; (5,7)-graph on 152 vertices gives <= 363 |
| 7 | 57 | 105 | 107 | ABD2010 Table 3 |
| 7 | 60 | 112 | 115 | ABD2010 Table 3; Exoo (4,7)-graph on 67 vertices gives <= 113 |
| 7 | 69 | 137 | 138 | ABD2010 Table 3 |
| 7 | 299 | 909 | 912 | ABD2010 Table 3 |
| 8 | 64 | 114 | 115 | AD2010 Thm 7 |
| 8 | 65 | 117 | 118 | AD2010 Thm 7 |

Each new value is a lower bound only (an explicit graph); no upper bounds are claimed.

## How it was found

Computer search for edge-dense graphs of the required girth. The search code is not part of
this folder; the graphs are checked directly from the files.

## How to verify

From the repository root (needs Python 3):

```sh
sh verify/run_all.sh 006
```

For each row of `claims.tsv` this runs `checkers/check_independent.py FILE`, which parses the
edge list ("n m" header, then m pairs, 0-based), asserts a simple graph, and prints
`file n m girth` (girth by BFS from every vertex). The row passes if n equals the claimed n,
m >= the new lower bound, and girth >= the required girth. Single graph:

```sh
python3 results/006-girth-extremal-graphs/checkers/check_independent.py results/006-girth-extremal-graphs/graphs/g7_n57.txt
```

## Files

- `claims.tsv`: 85 claims (girth_at_least, n, previous_lower_bound, previous_source,
  new_lower_bound, graph_file).
- `graphs/gG_nN.txt`: the 85 graphs (edge lists).
- `REPORT_graphs.txt`: per-graph summary with checker line and sparse6 string.
- `girth_results.txt`: checker output during the search.
- `checkers/check_independent.py`: standalone checker written separately from the search code.
- `VERIFY_LOG.txt`: output of `sh verify/run_all.sh 006` for this release.

## Credits and prior work

- Baselines: E. Abajo, C. Balbuena, A. Diánez, DAM 158 (2010) 1127–1135, Table 3 (girth 7);
  E. Abajo, A. Diánez, DAM 158 (2010) 1869–1878, Theorem 7 (girth 8).
- Cage-derived comparison bounds use G. Exoo's (4,7)-graph on 67 vertices and the
  (5,7)-graph on 152 vertices (Exoo; Abreu et al.).

## Status

- All 85 graphs pass `checkers/check_independent.py` (see `VERIFY_LOG.txt`). No second
  checker and no formal proof.
- Not yet submitted to the authors of the baseline tables or to any table.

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
