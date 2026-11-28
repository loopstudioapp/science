# 017: Ramsey numbers of book graphs, and confirmations of small bipartite Ramsey values

New lower bound R(B_4, B_10) >= 28, where the book B_n = K_2 + nK_1 is n triangles sharing an
edge. We compare with S. Radziszowski, "Small Ramsey Numbers", Electronic Journal of
Combinatorics Dynamic Survey DS1, revision #18 (24 April 2026). This was checked on 2026-11-28.

## Claim

| graph pair | DS1 rev. #18 | new |
|---|---|---|
| R(B_4, B_10) | cell (4,10) of Table IXa is blank. The implied bounds are 27 <= R <= 30, from R(B_4, B_9) >= 27 and DS1 item 5.3.k. | **28 <= R(B_4, B_10) <= 30** |

The witness is `witness/B4-B10_n27.txt`. It is a 2-colouring of K_27 with no colour-0 B_4 and no
colour-1 B_10. The colour-0 graph is 10-regular, with a prescribed automorphism of cycle type 9x3.

## Confirmations

These are not new records. DS1 lists the following five values as unpublished (marked *). We
confirm each one independently.

| value | lower-bound witness | upper bound |
|---|---|---|
| R(K_{3,5}, K_{2,3}) = 17 | `witness/K3_5-K2_3_n16.txt` (K_16) | refutation on K_17 (`witness/K3_5-K2_3_n17_refutation.cnf`, Codish lex symmetry breaking); the DRAT proof was checked by drat-trim (VERIFIED) |
| R(K_{2,6}, K_{1,6}) = 15 | `witness/K2_6-K1_6_n14.txt` (K_14) | refutation on K_15 (`witness/K2_6-K1_6_n15_refutation.cnf`); DRAT VERIFIED |
| R(K_{2,9}, K_{2,5}) = 25 | `witness/K2_9-K2_5_n24.txt` (K_24) | Lortz-Mengersen R(K_{2,n-s}, K_{2,n}) <= 4n-2s-3 (DS1 3.3.2(j)) |
| R(K_{2,9}, K_{2,6}) = 27 | `witness/K2_9-K2_6_n26.txt` (K_26) | same theorem |
| R(K_{2,9}, K_{2,7}) = 29 | `witness/K2_9-K2_7_n28.txt` (K_28) | same theorem |

The DRAT proofs themselves are not stored. To re-check the two refutations, run a DRAT-producing
solver (kissat or CaDiCaL) on the `.cnf` files and check its output with drat-trim. We did not do
this in this repository's verification run, because no SAT solver was installed.

## How it was found

SAT search (`checkers/gen.py` writes the CNF) over colourings with a prescribed automorphism group
(`--aut`, cycle type 9x3 for the B_4/B_10 witness), solved with kissat. The encodings were
validated against known values (`checkers/test_enc.py`).

## How to verify

```sh
sh ../../verify/run_all.sh 017
# or by hand (two independent checkers; each prints GOOD or BAD):
python3 checkers/check.py  witness/B4-B10_n27.txt B:4 B:10
python3 checkers/check2.py witness/B4-B10_n27.txt B:4 B:10
python3 checkers/check.py  witness/K3_5-K2_3_n16.txt Kst:3,5 Kst:2,3
python3 checkers/check.py  witness/K2_6-K1_6_n14.txt Kst:2,6 Kst:1,6
python3 checkers/check.py  witness/K2_9-K2_5_n24.txt Kst:2,9 Kst:2,5
python3 checkers/check.py  witness/K2_9-K2_6_n26.txt Kst:2,9 Kst:2,6
python3 checkers/check.py  witness/K2_9-K2_7_n28.txt Kst:2,9 Kst:2,7
```

Witness format: N lines of N characters, where the character in row i and column j is the colour
of edge ij. The spec for colour c is given as the c-th argument: `B:n` for the book B_n, `Kst:s,t`
for K_{s,t}. `check.py` uses brute force over vertex subsets; `check2.py` uses numpy and bitmasks.

Result on 2026-11-28 (`VERIFY_LOG.txt`): both checkers report GOOD for all 6 witnesses. As a sanity
check on the B_4/B_10 witness, `check2.py` reports BAD for the stronger spec B:3 B:10, and `check.py` reports BAD
for B:4 B:9.

## Files

- `witness/`: the 6 witness colourings and the 2 refutation CNFs.
- `checkers/`: `check.py`, `check2.py`, `gen.py` (CNF generator), `test_enc.py`.
- `VERIFY_LOG.txt`: checker output.

## Credits and prior work

Computations by Loop. The table values and the five unpublished (*) values are from Radziszowski's
DS1. The upper bounds for the three K_{2,9} rows are the Lortz-Mengersen theorem. The symmetry
breaking follows Codish et al.

Prior-art check on 2026-11-28 for R(B_4, B_10). We searched DS1, the tables in Wesley
(arXiv:2410.03625), public GitHub repositories with book-Ramsey results (B_4 versus B_7 and B_9,
and others), and Zenodo, and found nothing for this pair. **GitHub code search was rate-limited
(HTTP 429) at the time of the check**, so re-run
`gh api -X GET search/code -f q='"B_4, B_{10}"'` before submitting. We also started sweeps on K_28
and K_29, which would give R >= 29 or R = 30. They were partial, with no hit, when the work
stopped.

## Status

The witnesses were checked by two independent checkers. Nothing has been submitted (DS1 has not
been notified).

## Citation

```bibtex
@misc{loop2026science,
  author = {Loop},
  title  = {New records in combinatorics and discrete geometry (November 2026)},
  year   = {2026},
  howpublished = {\url{https://github.com/loopstudioapp/science}},
  note   = {Zenodo DOI to be added}
}
```
