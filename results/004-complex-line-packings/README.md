# 004: Complex line packings (Game of Sloanes)

We give 21 packings of n unit vectors in C^d (lines in complex projective space CP^(d-1)) whose
coherence, max over i < j of |<u_i, u_j>|, is lower than the best packing known for the same
(d, n) in the Game of Sloanes collection (https://github.com/gnikylime/GameofSloanes), as checked
on 2026-11-28. "Best known" here is taken over the accepted board (`CurrentBestPackings`), every
pending pull request to Game of Sloanes, the pull-request heads of V3R1T4S
(github.com/elder-plinius/V3R1T4S), and the best drop-one-vector reduction of any of these for
(d, n+1). A row counts only if it beats that pool by at least 1e-8. Lower coherence is better.
Most margins are small (4e-8 to 4e-4); see "Credits and prior work".

## Claims

| d x n | previous best | new coherence | margin | previous best file (submitter tag) | file |
|---|---|---|---|---|---|
| 6 x 48 | 0.4624655547 | 0.4620495264 | 4.16e-04 | pr20__6x48_bmea.txt (bmea) | packings/6x48_lpcl.txt |
| 6 x 49 | 0.4658862139 | 0.4656792703 | 2.07e-04 | pr20__6x49_bmea.txt (bmea) | packings/6x49_lpcl.txt |
| 4 x 42 | 0.6241372717 | 0.6240956397 | 4.16e-05 | pr18__4x42_owhs.txt (owhs) | packings/4x42_lpcl.txt |
| 6 x 47 | 0.4590478477 | 0.4590082130 | 3.96e-05 | pr20__6x47_bmea.txt (bmea) | packings/6x47_lpcl.txt |
| 6 x 39 | 0.4221713378 | 0.4221581140 | 1.32e-05 | pr18__6x39_owhs.txt (owhs) | packings/6x39_lpcl.txt |
| 6 x 43 | 0.4406158559 | 0.4406041304 | 1.17e-05 | 6x43_grai.txt (grai) | packings/6x43_lpcl.txt |
| 5 x 34 | 0.4969730492 | 0.4969618284 | 1.12e-05 | pr18__5x34_owhs.txt (owhs) | packings/5x34_lpcl.txt |
| 5 x 37 | 0.4995521631 | 0.4995435060 | 8.66e-06 | 5x37_grai.txt (grai) | packings/5x37_lpcl.txt |
| 6 x 46 | 0.4554104373 | 0.4554075856 | 2.85e-06 | pr20__6x46_bmea.txt (bmea) | packings/6x46_lpcl.txt |
| 5 x 35 | 0.4985117841 | 0.4985098509 | 1.93e-06 | pr19__5x35_ARC.txt (ARC) | packings/5x35_lpcl.txt |
| 5 x 36 | 0.4992008037 | 0.4991989047 | 1.90e-06 | v3pr1183__5x36_v3v3pr1183.txt (v3v3pr1183) | packings/5x36_lpcl.txt |
| 7 x 18 | 0.3041191702 | 0.3041178743 | 1.30e-06 | pr16__7x18_yhua.txt (yhua) | packings/7x18_lpcl.txt |
| 5 x 33 | 0.4909037937 | 0.4909027434 | 1.05e-06 | pr20__5x33_bmea.txt (bmea) | packings/5x33_lpcl.txt |
| 6 x 45 | 0.4503506341 | 0.4503498085 | 8.26e-07 | v3pr1185__6x45_v3v3pr1185.txt (v3v3pr1185) | packings/6x45_lpcl.txt |
| 7 x 31 | 0.3485093139 | 0.3485089689 | 3.45e-07 | v3pr1184__7x31_v3v3pr1184.txt (v3v3pr1184) | packings/7x31_lpcl.txt |
| 5 x 49 | 0.5400835911 | 0.5400834057 | 1.85e-07 | pr14__5x49_sol.txt (sol) | packings/5x49_lpcl.txt |
| 4 x 49 | 0.6463195107 | 0.6463193276 | 1.83e-07 | pr19__4x49_ARC.txt (ARC) | packings/4x49_lpcl.txt |
| 5 x 38 | 0.4999809988 | 0.4999808158 | 1.83e-07 | pr20__5x38_bmea.txt (bmea) | packings/5x38_lpcl.txt |
| 7 x 26 | 0.3330718744 | 0.3330718070 | 6.74e-08 | pr20__7x26_bmea.txt (bmea) | packings/7x26_lpcl.txt |
| 6 x 38 | 0.4167504374 | 0.4167503922 | 4.52e-08 | pr20__6x38_bmea.txt (bmea) | packings/6x38_lpcl.txt |
| 4 x 44 | 0.6302826560 | 0.6302826113 | 4.47e-08 | 4x44_hlc.txt (hlc) | packings/4x44_lpcl.txt |

Previous-best file names: `prNN__...` is a file from pending Game of Sloanes pull request #NN;
`v3prNNNN__...` is a file from V3R1T4S pull request #NNNN; a name without prefix is the file on
the accepted Game of Sloanes board. The same rows are in `claims.tsv`.

## How it was found

Every packing here is a local refinement of the best packing known at the time for that (d, n);
none is a new construction from scratch.

- Basin hopping (`construction-src/hop.py`, with `core.py`): perturb the best known packing with
  small complex noise, run a short high-beta Adam descent on a log-sum-exp smoothing of
  max |<u_i,u_j>|^2 over several copies, then polish the best copy.
- Sequential LP polish (`core.slp`): linearise |<u_i,u_j>|^2 on the near-active pairs, solve a
  sparse LP (HiGHS) with an infinity-norm trust region, repeat. This reaches the local minimax
  optimum to about 1e-12.
- Six rows (6x39, 5x34, 5x35, 5x33, 6x38, 4x44) came from a later variant of the hop with
  smaller noise (0.002-0.03) and a high-beta, small-step Adam schedule before the LP polish; that
  script (`hop2.py`) is not included here.
- Four rows (5x37, 5x38, 7x18, 7x26) are sequential LP polish only of the previous-best file,
  with no hopping.
- `buildpool.py` builds the comparison pool described above; `polpool.py` / `polrec.py` polish
  pool entries; `search.py`, `neighbor.py` are the random-start and add/drop-one searches (not
  productive for these rows).

## How to verify

From this folder (needs Python 3 with mpmath):

```sh
python3 checkers/coherence.py claims.tsv
```

For each row it reads the packing file, recomputes the coherence over all pairs in 40-digit
arithmetic (vectors are normalised first), and checks that it is at most the claimed value
+ 1e-10 and strictly below the previous best. It prints one line per row and `failures 0`.
The same check is run by `sh ../../verify/run_all.sh 004` from the repository root.
Output of this check is in `VERIFY_LOG.txt`.

`checkers/chk2.py` is a second, numpy-based checker that compares each file with the accepted
board; it expects a local clone of GameofSloanes in `./GameofSloanes` and was used during the
search.

File format (as used by Game of Sloanes): 2*d*n numbers, one per line; first the d*n real parts,
then the d*n imaginary parts; vector k is entries k*d .. k*d+d-1 of each half.

## Files

- `claims.tsv`: one row per claim (d, n, new coherence, previous best, previous-best file and
  tag, margin, file).
- `packings/DxN_lpcl.txt`: the 21 packings (creator tag `lpcl`).
- `checkers/coherence.py`: all-pairs 40-digit coherence check (used for the claims).
- `checkers/chk2.py`: numpy + mpmath comparison against the accepted board.
- `construction-src/`: search and polish code (`core.py`, `hop.py`, `buildpool.py`,
  `polpool.py`, `polrec.py`, `search.py`, `neighbor.py`, `autofin.py`, `finalize.py`,
  `mksub.py`, `mkstatus.py`).
- `VERIFY_LOG.txt`: output of the checker run for this release.

## Credits and prior work

- Table: Game of Sloanes, https://github.com/gnikylime/GameofSloanes (board and pending pull
  requests as of 2026-11-28), and the V3R1T4S pull requests (github.com/elder-plinius/V3R1T4S).
- Each packing was obtained by local refinement (basin hopping + sequential LP polish) starting
  from the best known packing at the time. The starting point for each row is the previous-best
  file named in the table above, submitted under the tag shown: bmea (6x38, 6x46, 6x47, 6x48,
  6x49, 5x33, 5x38, 7x26), owhs (4x42, 5x34, 6x39), grai (5x37, 6x43), ARC (4x49, 5x35),
  sol (5x49), yhua (7x18), hlc (4x44), v3v3pr1183 (5x36), v3v3pr1184 (7x31), v3v3pr1185 (6x45).
  For small margins the basin belongs to them: our file is the same configuration pushed further
  to its local optimum, and the original submitter could likely close the gap the same way.
- "Previous best" includes pending, unmerged Game of Sloanes submissions and V3R1T4S PRs, not
  only the accepted board, so several previous-best values are not yet on the board.

## Status

- All 21 files pass `checkers/coherence.py` (all-pairs, 40-digit mpmath); during the search each
  file was also checked by a separate numpy + top-pairs mpmath computation (`chk2.py`); vector
  norms are 1 to within 3e-16.
- No Lean or other formal proof (none is planned; these are numerical upper bounds on the
  optimal coherence, certified by direct computation from the file).
- Not yet submitted to Game of Sloanes.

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
