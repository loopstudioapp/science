# 008: Rectilinear crossing number of K_n, n = 91, 96, 97, 98, 99

The rectilinear crossing number cr̄(K_n) is the minimum number of crossings in a straight-line
drawing of K_n; for a point set in general position it equals the number of 4-point subsets in
convex position. We give five point sets that lower the best known upper bound on cr̄(K_n) by
1 to 3 crossings, as checked on 2026-11-28. The comparison baseline is the minimum over:

- O. Aichholzer's rectilinear crossing number page (2015 values);
- github.com/rhyschappell/rcn-records (R. Chappell);
- Zenodo record 23677013 (Özdemir, version 3);
- Zenodo record 24618870.

The margins are tiny: these are refinements of the previous best point sets, not new
constructions.

## Claims

| n | previous best upper bound | new upper bound | margin | file |
|---|---|---|---|---|
| 91 | 995422 | 995420 | 2 | point-sets/n091_cr995420.txt |
| 96 | 1238544 | 1238541 | 3 | point-sets/n096_cr1238541.txt |
| 97 | 1292220 | 1292218 | 2 | point-sets/n097_cr1292218.txt |
| 98 | 1347448 | 1347447 | 1 | point-sets/n098_cr1347447.txt |
| 99 | 1404446 | 1404444 | 2 | point-sets/n099_cr1404444.txt |

## How it was found

Local polishing of existing record point sets: each file is one of Özdemir's (Zenodo
23677013) or Chappell's (github.com/rhyschappell/rcn-records) point sets, improved by local
moves of individual points that lower the number of convex 4-subsets. The search code is not
part of this folder; the files are checked directly.

## How to verify

From the repository root (needs a C compiler with `__int128`, for example gcc or clang):

```sh
sh verify/run_all.sh 008
```

This compiles `checkers/check_bruteforce.c` and runs it on each point set. The checker reads
the file (first line n, then n lines "x y" with integer coordinates), checks that no three
points are collinear (exact orientation tests in 128-bit integers), and counts the 4-subsets in
convex position by brute force over all C(n,4) subsets. It prints `convex4=...`, which is the
number of crossings of the straight-line drawing of K_n on those points. Single file:

```sh
cc -O2 -o rcn results/008-rectilinear-crossing-number/checkers/check_bruteforce.c
./rcn results/008-rectilinear-crossing-number/point-sets/n091_cr995420.txt
```

## Files

- `point-sets/nNNN_crC.txt`: the five point sets (n, then integer coordinates); C is the
  crossing count.
- `checkers/check_bruteforce.c`: exact brute-force checker.
- `VERIFY_LOG.txt`: output of `sh verify/run_all.sh 008` for this release.

## Credits and prior work

These five records are small improvements of point sets found by others, and the credit for the
configurations belongs mainly to them:

- **The starting point sets are Özdemir's (Zenodo record 23677013, v3) and Chappell's
  (github.com/rhyschappell/rcn-records).** Our files are those configurations polished by a few
  local moves; their authors could likely obtain the same gains the same way.
- The baseline also includes O. Aichholzer's rectilinear crossing number tables (2015) and
  Zenodo record 24618870.

## Status

- All five files pass `checkers/check_bruteforce.c` (general position checked; crossing counts
  exactly as claimed; see `VERIFY_LOG.txt`). The checker was written separately from the search
  code. No second checker.
- Not yet submitted to Aichholzer's page, rcn-records or any table.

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
