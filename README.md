# Readme

[![DOI](https://zenodo.org/badge/github/1475695293.svg)](https://doi.org/10.5281/zenodo.24630884)

This repository contains new records and exact values in combinatorics, coding theory and discrete geometry, together with the witnesses, certificates and independent checkers needed to verify them. The results were obtained by Loop on 27–28 November 2026 using large computer searches.

Each result improves an entry in a public table or a published paper, which is named in its folder. Every claimed object is included in full, including codes, graphs, colourings, point sets and networks, so anyone can check a claim without trusting our search code.

This collection includes results at different stages of verification. Some results have Lean 4 proofs. Others were checked by two independent programs, and a few are marked **unconfirmed** below. None of these results has been submitted to the table maintainers yet. Corrections will be recorded in the [history](history.md).

In our view, this collection is best understood as raw research data, not a polished paper. Previous best values were checked against the live tables and against pending or unmerged submissions on 28 November 2026. We defer to the community on matters of credit, precedence and concurrent work. Where a result was refined from someone else's configuration, its folder says so.

## Navigating the collection

- The [result map](CONTENTS.md) describes every family, with links to its folder.
- Each folder in [`results/`](results/) has a `README.md` covering the claim, the previous value and its source, the method, how to verify it, credits, and a citation block.
- The [Lean library](lean/README.md) has machine-checked proofs for 7 of the codes (4 linear codes and 3 mixed binary/ternary codes).
- [`verify/run_all.sh`](verify/run_all.sh) re-runs the independent checkers on every claimed witness.
- Updates to the repository are described in the [history](history.md).

## Summary of claims

| # | Family | Table or source improved | Claims | Example (old → new) | Verification |
|---|---|---|---|---|---|
| 001 | [Linear codes over GF(5), GF(7), GF(8)](results/001-linear-codes/) | codetables.de (Grassl) | 12 lower bounds on d | [110,8,d]₈: 82 → **83**; [33,12,d]₇: 15 → **16** | exhaustive min-distance (2 programs); Lean 4 for 4 codes |
| 002 | [Binary constant-weight codes A(n,d,w)](results/002-constant-weight-codes/) | Brouwer's A(n,d,w) table | 13 lower bounds | A(24,10,10): 72 → **78**; A(32,12,15): 629 → **639** | 2 independent pairwise checkers |
| 003 | [Mixed binary/ternary codes N(a,b,d)](results/003-mixed-binary-ternary-codes/) | Brouwer's mixed-code table | 3 lower bounds | N(5,9,7): 73 → **78**; N(4,10,7): 86 → **89** | 2 checkers + Lean 4 (kernel `decide`) |
| 004 | [Complex line packings (min coherence)](results/004-complex-line-packings/) | Game of Sloanes leaderboard, incl. pending PRs | 21 configurations | 6×48: 0.4624656 → **0.4620495** | 40-digit all-pairs coherence |
| 005 | [Biregular cages ({r,m};g)](results/005-biregular-cages/) | Goedgebeur–Jooken–Van den Eede, arXiv:2411.17351 / AMC 2027 | 130 upper bounds | ({5,7};7): 290 → **152**; ({5,11};8): 236342 → **494** | simple, degrees {r,m}, girth exactly g |
| 006 | [Max edges with girth ≥ 7, ≥ 8](results/006-girth-extremal-graphs/) | Abajo–Balbuena–Diánez, DAM 2010; Abajo–Diánez, DAM 2010 | 85 lower bounds | girth 8, n=64: 114 → **115** | girth by BFS from every vertex |
| 007 | [Edge-girth-regular graphs n(k,g,λ)](results/007-edge-girth-regular-graphs/) | Goedgebeur–Jooken, arXiv:2401.08271v2 | 29 upper bounds | (6,5,2): 7620 → **120**; (4,5,4): ∞ → **40** | rebuild from group data, count girth cycles per edge |
| 008 | [Rectilinear crossing number of K_n](results/008-rectilinear-crossing-number/) | Aichholzer; Özdemir (Zenodo); Chappell (GitHub) | 5 upper bounds | n=96: 1238544 → **1238541** | exact count of convex 4-subsets |
| 009 | [(1,1,k)-mixed graphs, k=8](results/009-mixed-graphs/) | Dalfó et al., DAM 2024; ADAM 2025 | 2 records | general: 72 → **80**; bipartite: 54 → **64** | standalone checkers |
| 010 | [Regular graphs of girth g with no (g+1)-cycles](results/010-cages-without-long-cycles/) | arXiv:2511.07247; Eze–Jajcay–Jooken 2025 | 2 upper bounds | (4,9): 972 → **708** | regularity, girth, no (g+1)-cycle |
| 011 | [Zarankiewicz z(m,n;2,3)](results/011-zarankiewicz/) | Guy's table (blank cells); OEIS A006613/A006617/A006623 | 10 exact values | z(12,12;2,3) = **60** | witness check + DRAT-checked UNSAT cases |
| 012 | [Green–Tao numbers](results/012-green-tao-numbers/) | Kullmann, arXiv:1004.0653 | 5 exact core values, 1 new lower bound, 151 transversal values | grt(2⁷;3,3): ≥60 → **= 60**; grt(2⁵;3,4): ≥142 → **= 142** | witness check + drat-trim |
| 013 | [OEIS sequences](results/013-oeis/) | OEIS | ~120 sequences extended or proved, 4 suspected data errors | A071900, A071307: conjectures proved | 2 independent methods per term (unless noted) |
| 014 | [Circles in a rectangle, variable aspect ratio](results/014-circle-packings-rectangle/) | Packomania crc_var (Specht) | 4 densities | N=393: 0.877455 → **0.878083** | exact integer arithmetic |
| 015 | [Harmonic energy on spheres](results/015-harmonic-energy/) | Cohn's harmonic-energy table | 4 energies | (n,N)=(13,48): 38.7317 → **38.5500** | interval arithmetic on exact rational points |
| 016 | [Median selection networks](results/016-median-networks/) | Dobbelaere's median-network list | 9 (size, depth) points | 51 inputs: (282,19) → **(268,19)** | exact 0-1 principle checkers |
| 017 | [Ramsey number of book graphs](results/017-ramsey-book-graphs/) | Radziszowski DS1 rev. 18 | 1 lower bound (+ confirmations) | R(B₄,B₁₀) ≥ **28** (cell was blank) | 2 independent colouring checkers |

### Unconfirmed items (not claimed as results)

- **Green–Tao grt(2¹¹;3,3) = 73** and **grt(2¹²;3,3) = 82**: the solver reported these values, but there is no checked DRAT proof. For 73, the saved witness proves only the lower bound ≥ 73. (grt(2⁵;3,4) = 142 was certified in v1.2.)
- **Green–Tao transversal terms for k = 3 and for k = 4, m ≥ 33**: exact by MaxSAT, not certified.
- **OEIS entries marked "one method"** in [013](results/013-oeis/) have not been cross-checked.

The following were left out of this release on purpose: the non-existence of a K₁₆ decomposition into graph n6 (only one search was run), partial work on Erdős problems, and any result we later found had been claimed by someone else first.

## How the results were produced

The searches were run on 27–28 November 2026 by AI agents (Claude, by Anthropic), working under Loop's direction. The methods were Construction X and quasi-twisted code searches, large-neighbourhood local search, symmetry-restricted (group orbit) searches, SAT solving with DRAT proof logging, MaxSAT, basin hopping with sequential linear programming, and exact rational or interval verification. The record-checking (prior-art) protocol for each family was to check the live table, its pending or unmerged pull requests, arXiv, GitHub code and repository search, Zenodo, and AI-claim aggregators. Its date and outcome are given in each folder.

The search code that produced each result is included where it is small (`construction-src/`, `src/`, `code/`). The checkers in `checkers/` were written separately from the search code.

## Versions and citations

We will preserve the release history. Corrections and revisions will be released as new versions, with earlier versions remaining accessible. Each GitHub release is archived on Zenodo with a DOI.

Zenodo archive: concept DOI [10.5281/zenodo.24630884](https://doi.org/10.5281/zenodo.24630884) (all versions, resolves to the latest). Version 1.2: [10.5281/zenodo.24641243](https://doi.org/10.5281/zenodo.24641243). Version 1.0: [10.5281/zenodo.24630885](https://doi.org/10.5281/zenodo.24630885).

To cite the collection, use [CITATION.cff](CITATION.cff) (GitHub's "Cite this repository" button) or:

```bibtex
@misc{loop2026science,
  author       = {Loop},
  title        = {New records in combinatorics and discrete geometry (November 2026)},
  year         = {2026},
  publisher    = {Zenodo},
  doi          = {10.5281/zenodo.24630884},
  howpublished = {\url{https://github.com/loopstudioapp/science}}
}
```

## License

Data, witnesses and documentation: [CC BY 4.0](LICENSE). Code (checkers, search code, Lean): [MIT](LICENSE-CODE).
