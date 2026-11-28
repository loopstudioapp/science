# 011: Zarankiewicz numbers z(m,n;2,3), ten new exact values

z(m,n;2,3) is the largest number of 1s in an m x n 0/1 matrix with no 2 x 3 all-ones
submatrix (2 rows, 3 columns), i.e. no two rows have 1s in 3 common columns. We determine ten
values that are blank in Guy's 1967 table of k_{2,3}(m,n) = z(m,n;2,3) + 1 (R. K. Guy, Research
Paper 12, University of Calgary, 1967, Table 3). The OEIS sequences A006613, A006617, A006623
stop at n = 11. Checked on 2026-11-28.

Caveat: Guy's 1969 paper in Lecture Notes in Mathematics 110 was not read directly, so it is
possible that some of these values appear there.

## Claims

Each value is exact: the witness matrix gives the lower bound, the argument in the last column
gives the matching upper bound.

| (m,n) | z(m,n;2,3) | previous | witness | upper bound z <= value from |
|---|---|---|---|---|
| (11,13) | 58 | blank in Guy 1967 | results/z11_13_2_3.txt | SAT: no matrix with 59 ones (80 cases, DRAT-checked; second encoding agrees) |
| (11,14) | 61 | blank | results/z11_14_2_3.txt | row deletion: 62 - floor(62/11) = 57 > z(10,14) = 56 |
| (11,15) | 65 | blank | results/z11_15_2_3.txt | pair-counting bound 65 (also column deletion via z(11,14) = 61) |
| (11,16) | 66 | blank | results/z11_16_2_3.txt | SAT: no matrix with 67 ones (5 cases, DRAT-checked; no second encoding) |
| (12,11) | 58 | blank | results/z12_11_2_3.txt | column deletion: 59 - floor(59/11) = 54 > z(12,10) = 53 |
| (12,12) | 60 | blank | results/z12_12_2_3.txt | SAT: no matrix with 61 ones (34 cases, DRAT-checked; second encoding agrees, see note) |
| (12,13) | 63 | blank | results/z12_13_2_3.txt | row deletion: 64 - floor(64/12) = 59 > z(11,13) = 58 |
| (13,11) | 61 | blank | results/z13_11_2_3.txt | column deletion: 62 - floor(62/11) = 57 > z(13,10) = 56 |
| (13,12) | 64 | blank | results/z13_12_2_3.txt | SAT: no matrix with 65 ones (62 cases, DRAT-checked; second encoding agrees) |
| (13,13) | 67 | blank | results/z13_13_2_3.txt | SAT: no matrix with 68 ones (150 cases, DRAT-checked; second encoding agrees) |

Values used from smaller cells (z(10,14) = 56, z(10,16) = 61, z(12,10) = 53, z(13,10) = 56,
z(11,12) = 56, ...) are entries of Guy's table and were re-derived here as well; z(13,10) and
z(10,16) by DRAT-checked SAT (2004 and 2 cases), z(12,10) by SAT with both encodings
(no DRAT log for (12,10) is included).

Second SAT encoding (independent CNF, different solver: glucose4) was run for (11,13), (12,12),
(13,12), (13,13) and the auxiliary cell (12,10). For (12,12) the agreement is recorded in the
sprint notes but has no line in `crosscheck.log`. It was not run for (11,16) and the auxiliary
cell (13,10), so z(11,16) = 66 rests on one encoding (with DRAT proofs), and z(13,11) = 61 uses
z(13,10) = 56, which rests on one encoding plus Guy's table.

## How it was found

- Lower bounds: local search for dense matrices (`src/ls2t.c`), witnesses stored in `results/`.
- Upper bounds: for E = value + 1, the pair-counting bound and the deletion lemma
  (a matrix with E ones has a row with at most floor(E/m) ones, so E - floor(E/m) <= z(m-1,n);
  likewise for columns) settle three cells. Otherwise every row has at least E - z(m-1,n) ones
  and every column at least E - z(m,n-1) ones; the remaining cases are split by row/column
  degree profile and each case is shown UNSAT with CaDiCaL (CNF from `src/enc.py`, with
  doubly-lexical symmetry breaking), the DRAT proof checked with drat-trim.
- Cross-check: `src/enc2.py` is a second, independent CNF encoding (direct forbidden-pattern
  clauses, row-only symmetry breaking); `src/crosscheck.py` re-enumerates the case split
  independently and re-solves every case with glucose4. Results in `crosscheck.log`.
- `src/check_table.py` re-derives the whole table (162 cells) from witnesses, counting bound,
  deletion lemma and the SAT facts, and compares with Guy's table (`src/guy23.py`);
  `src/explain.py` prints the upper-bound argument per cell (source of the table above).

## How to verify

From the repository root (needs Python 3, no other dependencies):

```sh
sh verify/run_all.sh 011
```

which runs `python3 checkers/check_witness.py results/*.txt` in this folder. For each witness
file (one row per line as a 0/1 string) the checker confirms that m and n match the file name,
that no two rows share 1s in 3 columns (all pairs of rows), and prints the number of ones,
which is the lower bound. It then summarises the DRAT logs in `drat_checks/`.

Expected: 10/10 witnesses OK; 2345 `s VERIFIED` lines in `drat_checks/` (2337 distinct cases:
the (13,13) log lists 8 cases twice), no other lines.

Re-running the SAT part needs pysat, CaDiCaL and drat-trim; the scripts in `src/` contain the
original absolute paths (`/home/user/work/zarankiewicz`) and need them adjusted.

## Files

- `results/zM_N_2_3.txt`: the ten witness matrices.
- `drat_checks/zM_N_2_3_E.._r.._c...txt`: drat-trim result for each UNSAT case
  (`<case> s VERIFIED`); the CNF and DRAT files themselves are not included (size).
- `crosscheck.log`: second-encoding results.
- `db_2_3.json`: the whole computed table: for each cell (m,n), [lower, upper, witness rows,
  SAT facts (E, row minimum, column minimum, case directory, seconds)].
- `src/`: search, encoding, SAT and table-check code.
- `checkers/check_witness.py`: standalone witness checker (written for this release).
- `VERIFY_LOG.txt`: output of `sh verify/run_all.sh 011` for this release.

## Credits and prior work

- R. K. Guy, table of k_{2,3}(m,n), Research Paper 12, University of Calgary (1967); Guy's
  1969 paper in Lecture Notes in Mathematics 110 (not read directly, see caveat above).
- OEIS A006613, A006617, A006623.
- Tools: CaDiCaL and glucose (through PySAT), drat-trim.

## Status

- Lower bounds: all ten witnesses pass `checkers/check_witness.py`, and the earlier
  `src/verify_matrix.py`.
- Upper bounds: every UNSAT case of the SAT steps for (11,13), (11,16), (12,12), (13,12),
  (13,13) and the auxiliary cells (13,10), (10,16) has a drat-trim `s VERIFIED` line; the
  auxiliary cell (12,10) (a value of Guy's table, used for (12,11)) was solved by both
  encodings but its DRAT log is not included. Second encoding as listed above.
  `src/check_table.py` re-derives all upper bounds of the 162-cell table without using Guy's
  values and agrees with `db_2_3.json`; its one reported mismatch is a lower bound of the
  auxiliary cell (11,10): the stored witness has 49 ones while the table value is 50 (Guy's
  value; the 50-one witness was not stored). Lower bounds of auxiliary cells do not enter the
  claims. No formal proof.
- Not yet submitted to the OEIS.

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
