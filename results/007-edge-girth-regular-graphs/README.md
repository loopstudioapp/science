# 007: Edge-girth-regular graphs n(k,g,λ)

An edge-girth-regular graph egr(v,k,g,λ) is a connected k-regular graph on v vertices with
girth g in which every edge lies on exactly λ cycles of length g. n(k,g,λ) is the smallest v
for which one exists. We give 29 graphs that improve the upper bound on n(k,g,λ) (or give the
first known graph) compared with Goedgebeur and Jooken, "Exhaustive generation of
edge-girth-regular graphs", arXiv:2401.08271v2 (2024), and their GitHub data, as checked on
2026-11-28. 14 of the 29 are the first known graph for that (k,g,λ).

## Claims

Previous upper bounds and their exact sources are in `previous_bounds.tsv` ("GJ2024" =
arXiv:2401.08271v2). ∞ means no graph was known: for g >= 9 / λ in Table 5 this is the
absence from the paper's census of vertex-transitive (Table 5(a), up to 1280 vertices) or
arc-transitive (Table 5(b), up to 640 vertices) egr graphs.

| (k,g,λ) | previous upper bound | GJ2024 table | new order | construction (group) | file stem in `graphs/` |
|---|---|---|---|---|---|
| (3,9,4) | 408 | Table 5(a) | 108 | bicayley, SmallGroup(54,6) = C9 : C6 | `begr_108_3_9_4` (.edges, .rb.edges, .perms) |
| (3,10,8) | ∞ (no graph known) | Table 5(a) | 110 | bicayley, SmallGroup(55,1) = C11 : C5 | `begr_110_3_10_8` (.edges, .rb.edges, .perms) |
| (3,12,20) | 234 | Table 5(a) | 216 | bicayley, SmallGroup(108,19) = (C2 x C2) : (C9 : C3) | `begr_216_3_12_20` (.edges, .rb.edges, .perms) |
| (4,5,4) | ∞ (no graph known) | Table 2 | 40 | bicayley, SmallGroup(20,4) = D20 | `begr_40_4_5_4` (.edges, .rb.edges, .perms) |
| (4,6,1) | 84 | Table 2 | 72 | tricayley, SmallGroup(24,1) = C3 : C8 | `tegr_72_4_6_1` (.edges, .rb.edges, .perms) |
| (4,6,2) | 96 | Table 2 | 69 | tricayley, SmallGroup(23,1) = C23 | `tegr_69_4_6_2` (.edges, .rb.edges, .perms) |
| (4,6,3) | 60 | Table 2 | 57 | tricayley, SmallGroup(19,1) = C19 | `tegr_57_4_6_3` (.edges, .rb.edges, .perms) |
| (4,6,5) | 81 | Table 2 | 60 | tricayley, SmallGroup(20,2) = C20 | `tegr_60_4_6_5` (.edges, .rb.edges, .perms) |
| (4,6,6) | 64 | Table 2 | 48 | cayley, SmallGroup(48,1) = C3 : C16 | `egr_48_4_6_6` (.edges, .rb.edges, .perms) |
| (4,6,7) | 60 | Table 2 | 54 | cayley, SmallGroup(54,11) = C2 x (C9 : C3) | `egr_54_4_6_7` (.edges, .rb.edges, .perms) |
| (4,7,7) | 160 | Table 5(b) | 125 | cayley, SmallGroup(125,4) = C25 : C5 | `egr_125_4_7_7` (.edges, .rb.edges, .perms) |
| (4,8,33) | 160 | Table 5(b) | 128 | cayley, SmallGroup(128,1557) = ((C2 x (C4 : C4)) : C2) : C2 | `egr_128_4_8_33` (.edges, .rb.edges, .perms) |
| (4,8,34) | ∞ (no graph known) | Table 5(b) | 128 | cayley, SmallGroup(128,145) = C2 . ((C4 x C4) : C4) = (C4 x C4) . (C4 x C2) | `egr_128_4_8_34` (.edges, .rb.edges, .perms) |
| (4,8,35) | ∞ (no graph known) | Table 5(b) | 128 | cayley, SmallGroup(128,1363) = (C4 x C4) : D8 | `egr_128_4_8_35` (.edges, .rb.edges, .perms) |
| (4,8,38) | ∞ (no graph known) | Table 5(b) | 128 | cayley, SmallGroup(128,101) = C4 . (C8 : C4) = C8 . (C8 x C2) | `egr_128_4_8_38` (.edges, .rb.edges, .perms) |
| (4,8,44) | ∞ (no graph known) | Table 5(b) | 126 | cayley, SmallGroup(126,2) = C2 x (C7 : C9) | `egr_126_4_8_44` (.edges, .rb.edges, .perms) |
| (4,8,45) | 128 | Table 5(b) | 120 | cayley, SmallGroup(120,6) = C3 x (C5 : C8) | `egr_120_4_8_45` (.edges, .rb.edges, .perms) |
| (4,8,56) | ∞ (no graph known) | Table 5(b) | 108 | cayley, SmallGroup(108,31) = C2 x C2 x (C9 : C3) | `egr_108_4_8_56` (.edges, .rb.edges, .perms) |
| (5,5,2) | 60 | Table 3 | 56 | cayley, SmallGroup(56,11) = (C2 x C2 x C2) : C7 | `egr_56_5_5_2` (.edges, .rb.edges, .perms) |
| (5,5,4) | 66 | Table 3 | 48 | bicayley, SmallGroup(24,1) = C3 : C8 | `begr_48_5_5_4` (.edges, .rb.edges, .perms) |
| (5,5,6) | ∞ (no graph known) | Table 3 | 44 | bicayley, SmallGroup(22,2) = C22 | `begr_44_5_5_6` (.edges, .rb.edges, .perms) |
| (6,5,1) | ∞ (no graph known) | Table 4 | 120 | cayley, SmallGroup(120,5) = SL(2,5) | `egr_120_6_5_1` (.edges, .rb.edges, .perms) |
| (6,5,2) | 7620 | Table 4 | 120 | cayley, SmallGroup(120,34) = S5 | `egr_120_6_5_2` (.edges, .rb.edges, .perms) |
| (6,5,4) | 910 | Table 4 | 110 | cayley, SmallGroup(110,1) = C11 : C10 | `egr_110_6_5_4` (.edges, .rb.edges, .perms) |
| (6,5,5) | ∞ (no graph known) | Table 4 | 80 | bicayley, SmallGroup(40,11) = C5 x Q8 | `begr_80_6_5_5` (.edges, .rb.edges, .perms) |
| (6,5,6) | ∞ (no graph known) | Table 4 | 125 | cayley, SmallGroup(125,3) = (C5 x C5) : C5 | `egr_125_6_5_6` (.edges, .rb.edges, .perms) |
| (6,5,7) | ∞ (no graph known) | Table 4 | 100 | cayley, SmallGroup(100,9) = C5 x (C5 : C4) | `egr_100_6_5_7` (.edges, .rb.edges, .perms) |
| (6,5,9) | ∞ (no graph known) | Table 4 | 155 | cayley, SmallGroup(155,1) = C31 : C5 | `egr_155_6_5_9` (.edges, .rb.edges, .perms) |
| (6,5,10) | ∞ (no graph known) | Table 4 | 64 | cayley, SmallGroup(64,15) = C8 : C8 | `egr_64_6_5_10` (.edges, .perms) |

Notes on previous bounds: (6,5,2) 7620 and (6,5,4) 910 are literature bounds from
Jajcay–Kiss–Miklavič (2018, Th. 5.3); (4,6,1) 84 was the paper's own improvement of 1658880;
(4,6,3) 60 and (5,5,2) 60 are Droogendijk (private communication, 2024) as cited in GJ2024.
Lower bounds from GJ2024 are listed in `previous_bounds.tsv`; none of the new values is shown to
be optimal.

An earlier 84-vertex Cayley graph for (4,6,2) (egr_84_4_6_2) was superseded by the 69-vertex
tri-Cayley graph above and is not part of this release.

## How it was found

Search over Cayley graphs, bi-Cayley graphs (two orbits) and tri-Cayley graphs (three orbits)
of small groups: for a group G, choose connection sets, build the graph, and keep it if it is
k-regular with girth g and constant λ. Each record is stored as permutation generators of G
plus the connection sets.

## How to verify

From the repository root (needs Python 3, no other dependencies):

```sh
sh verify/run_all.sh 007
```

This runs `checkers/verify_records.py`, a self-contained rebuild: for each of the 29 records it
generates G from the permutations stored in the script, builds the Cayley / bi-Cayley /
tri-Cayley graph, and checks simple, connected, k-regular, girth g (BFS from every vertex) and,
for every edge, the number of g-cycles through it (DFS enumeration of all paths of length g-1
avoiding the edge). It prints one `VERIFIED egr(v,k,g,λ)` line per record and `ALL OK`.
Its expected output is `verify_records.out`.

`checkers/verify_cyclic.py` rebuilds four of the records ((4,6,3), (4,6,5), (4,6,2), (5,5,6))
from arithmetic descriptions over cyclic groups and checks them the same way:

```sh
python3 results/007-edge-girth-regular-graphs/checkers/verify_cyclic.py
```

## Files

- `previous_bounds.tsv`: previous upper bound and source for each (k,g,λ).
- `graphs/STEM.edges`: edge list (one "u v" per line, 0-based, no header) of each graph;
  `graphs/STEM.rb.edges`: the same graph relabelled (absent for egr_64_6_5_10);
  `graphs/STEM.perms`: group generators and connection sets. Stem prefix egr = Cayley,
  begr = bi-Cayley, tegr = tri-Cayley; the numbers are v_k_g_λ.
- `checkers/verify_records.py`, `checkers/verify_cyclic.py`: self-contained rebuild + check.
- `checkers/check_edges.py`: direct check of the edge-list files.
- `verify_records.out`: expected checker output.
- `VERIFY_LOG.txt`: output of `sh verify/run_all.sh 007` for this release.

## Credits and prior work

- Baseline: J. Goedgebeur, J. Jooken, arXiv:2401.08271v2 (2024), Tables 2–5, and their data on
  GitHub; literature bounds cited there (Jajcay, Kiss, Miklavič 2018; Droogendijk 2024).
- Group names are SmallGroup identifiers of the GAP small groups library.

## Status

- All 29 records pass `checkers/verify_records.py` (ALL OK, see `VERIFY_LOG.txt`). This
  checker was written by the same worker as the search, separately from the search code; it is
  not an independent third-party check.
- Additionally, all 57 `.edges` / `.rb.edges` files were checked directly with
  `checkers/check_edges.py` (written for this release, independent of the group descriptions:
  vertex count, connected, k-regular, girth g, and λ for every edge counted as the number of
  shortest u–v paths in G − uv); all 57 OK (appended to `VERIFY_LOG.txt`):

  ```sh
  cd results/007-edge-girth-regular-graphs && python3 checkers/check_edges.py graphs/*.edges
  ```
- Not yet submitted to the authors of arXiv:2401.08271 or to the House of Graphs.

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
