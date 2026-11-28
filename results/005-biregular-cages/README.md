# 005: Biregular cages ({r,m};g)

A biregular ({r,m};g)-graph is a simple graph of girth exactly g in which every vertex has degree
r or m (2 <= r < m) and both degrees occur. We give 130 graphs that are smaller than the upper
bound listed for the same (r, m, g) in Tables 5–14 of Goedgebeur, Jooken and Van den Eede,
arXiv:2411.17351 (= Ars Math. Contemp. 27 (2027) #P1.02, published online 2026-11-26; the
tables are the same in both versions), as checked on 2026-11-28. Each graph improves the
upper bound on the order of the smallest ({r,m};g)-graph. The parameter range is r = 3, 4, 5 and
g = 7–20.

The count is 128 graphs in their newest verified form plus two parameter sets,
({5,7};9) and ({5,12};9), for which the newest search output (1284 and 2339 vertices) FAILED
the independent check (a vertex of degree 6). For those two only the earlier verified versions
are claimed: ({5,7};9) on 1290 vertices and ({5,12};9) on 2348 vertices.

## Claims

The full list (130 rows: r, m, g, previous upper bound, new upper bound, file, construction) is
in `claims.tsv`. Highlights:

| ({r,m};g) | previous upper bound | new order | file |
|---|---|---|---|
| ({5,7};7) | 290 | 152 | graphs/r5_m7_g7_n152.el.gz |
| ({5,6};7) | 240 | 152 | graphs/r5_m6_g7_n152.el.gz |
| ({4,5};7) | 96 | 72 | graphs/r4_m5_g7_n72.el.gz |
| ({4,5};11) | 1260 | 718 | graphs/r4_m5_g11_n718.el.gz |
| ({5,11};8) | 236342 | 494 | graphs/r5_m11_g8_n494.el.gz |
| ({5,6};11) | 5351 | 2656 | graphs/r5_m6_g11_n2656.el.gz |
| ({5,7};11) | 8040 | 2656 | graphs/r5_m7_g11_n2656.el.gz |
| ({5,11};9) | 9567232 | 2326 | graphs/r5_m11_g9_n2326.el.gz |
| ({5,13};9) | 3802 | 2348 | graphs/r5_m13_g9_n2348.el.gz |
| ({5,7};9) | 3852 | 1290 (earlier verified version; 1284 not claimed) | graphs/r5_m7_g9_n1290.el.gz |
| ({5,12};9) | 3793 | 2348 (earlier verified version; 2339 not claimed) | graphs/r5_m12_g9_n2348.el.gz |

Several previous bounds for large m are from generic constructions in the paper (for example
236342 or 9567232), so the large ratios there say more about the baseline than about the new
graphs.

## How it was found

Every graph is built from known graphs of high girth ("seeds") made by others; see
"Credits and prior work". The construction of each graph is one line in `claims.tsv` / `MANIFEST.tsv`:

- excision: delete a few vertices from a (k,g)-seed and add edges between the freed
  neighbours, keeping the girth;
- add / delete: add one edge between two vertices at distance g-1, or remove an edge and join
  its ends to a third vertex, which creates the vertices of the second degree;
- glue, hub-glue, piece-glue, mixed glue: identify points of several copies of seeds (or of
  seeds and smaller biregular graphs) so that the identified vertices get degree m.

Edge choices in excision were made by simulated annealing / local search; the other recipes are
deterministic.

## How to verify

From the repository root (needs a C compiler and gzip):

```sh
sh verify/run_all.sh 005
```

This compiles `checkers/bireg.c` and runs it on every row of `claims.tsv`. For each graph it
checks: the file is a simple graph (no loops, no multi-edges, header matches), the degree set
is exactly {r, m} with both present, and the girth is exactly g (BFS from every vertex). A row
passes only if the reported order equals the claimed new value. Single graph:

```sh
cc -O2 -o bireg results/005-biregular-cages/checkers/bireg.c
gzip -dc results/005-biregular-cages/graphs/r4_m5_g7_n72.el.gz > g.el
./bireg g.el 4 5 7
```

File format: gzip-compressed edge list, first line "n m", then m lines "u v", 0-based.

## Files

- `claims.tsv`: the 130 claims (columns r, m, g, previous_upper_bound, new_upper_bound,
  graph_file, construction).
- `MANIFEST.tsv`: the same rows with the lower bound from the paper, the original file name and
  the check result, plus the definition used.
- `graphs/rR_mM_gG_nN.el.gz`: the 130 graphs.
- `checkers/bireg.c`: standalone checker (written separately from the search code).
- `bireg_results2.txt`: checker output during the search (130 rows, including the two FAILED
  newest versions of ({5,7};9) and ({5,12};9), which are not claimed).
- `VERIFY_LOG.txt`: output of `sh verify/run_all.sh 005` for this release.

## Credits and prior work

- Baseline tables: J. Goedgebeur, J. Jooken, T. Van den Eede, arXiv:2411.17351, Tables 5–14
  (Ars Math. Contemp. 27 (2027) #P1.02).
- Every graph here is local surgery on seeds made by others; the seeds carry most of the work.
  Seed sources, from the construction recipes (one JSON recipe per graph naming the seed's
  repository, file, line and SHA-256; all 130 recipes are in recipes/, plus 6 standalone construction scripts):
  - the (5,11)-graph on 2656 vertices from Zenodo record 24121626
    (https://zenodo.org/records/24121626): seed of 8 graphs, all with g = 10 or 11:
    ({5,6};11) 2656, ({5,7};11) 2656, ({5,7};10) 2650, ({5,9};11) 5290, ({5,10};11) 5289,
    ({5,11};11) 5304, ({5,12};11) 5304, ({5,13};11) 5384. The two 2656-vertex graphs are this
    graph with one edge added or one edge re-routed;
  - the (5,9)-graph on 1056 vertices from github.com/AGT-Kulak/smallRegGirthGraphs
    (genLifts/data/graphs/cage/n1056_k5_g9.g6): seed of ({5,9};9) 2096, ({5,10};9) 2096,
    ({5,11};9) 2326, ({5,12};9) 2348, ({5,13};9) 2348;
  - other (k,g)-graphs from github.com/AGT-Kulak/smallRegGirthGraphs (46 graphs use a seed
    from this repository in total);
  - regular and biregular graphs from github.com/tiboat/biregGirthGraphs, the data repository
    of the baseline paper (94 graphs use a seed from it, for example ({5,7};9) 1290).

## Status

- All 130 graphs pass `checkers/bireg.c` (see `VERIFY_LOG.txt`). The checker was written
  independently of the search code; no second checker and no formal proof.
- Not yet submitted to the authors of arXiv:2411.17351 or to any table.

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
