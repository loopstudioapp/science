# 012: Green-Tao numbers with wildcard colours

Exact values of mixed Green-Tao numbers grt(2^m; k_1, k_2) and of the transversal Green-Tao numbers
grt_{m+1}(2^m, k), extending the tables of O. Kullmann, "Green-Tao numbers and SAT" (SAT 2010;
arXiv:1004.0653, Section 5 and Appendix A.2). The tables were compared with Kullmann's paper on
2026-11-28. A prior-art search on 2026-11-28 (arXiv, Zenodo, OEIS, GitHub, web) found no exact
Green-Tao values published after 2010. Work from 2026 that we found (Bentley's green-tao-bounds,
Lopez Marcano, Thalluri's Lean check) gives lower bounds for the core numbers only. None of these
sequences is in the OEIS.

## Definitions

grt(2^m; k_1, k_2) is the least n such that, for every colouring of the first n primes with two
real colours (AP targets k_1, k_2) and m wildcard colours of target 2, some colour i contains a
k_i-term arithmetic progression of primes. A wildcard class may hold at most one prime, so the
wildcards amount to deleting up to m primes. The transversal number grt_{m+1}(2^m, k) is the least
n with tau_k(n) > m. Here tau_k(n) is the least number of primes that hit every k-term AP among the
first n primes (one real colour of target k plus m wildcards).

A value N is **certified** when two things hold. First, a colouring (or transversal) of the first
N-1 primes is checked directly against the definition. Second, a DRAT proof that the CNF at N is
UNSAT has been checked by drat-trim.

## Claims

### A. (3,3) plus m wildcards (Kullmann: exact for m <= 6, lower bounds for m >= 7)

| m | Kullmann 2010 | new | status |
|---|---|---|---|
| 7 | >= 60 | **60** | certified (witness + DRAT `s VERIFIED`) |
| 8 | >= 62 | **62** | certified |
| 9 | >= 67 | **67** | certified |
| 10 | >= 71 | **71** | certified |
| 11 | >= 73 | 73 | **UNCONFIRMED**. The witness gives >= 73 and is checked. kissat reported UNSAT at 73, but the DRAT check did not finish and the proof is lost. |
| 12 | >= 82 | >= 82 | no new claim |

### B. (3,4) plus m wildcards (Kullmann: exact for m <= 4, >= 142 for m = 5, >= 151 for m = 6)

| m | Kullmann 2010 | new | status |
|---|---|---|---|
| 5 | >= 142 | 142 | **UNCONFIRMED**. kissat found n=141 SAT and n=142 UNSAT. No witness is saved and no DRAT check was done. |
| 7 | (no entry) | **>= 160** | new lower bound. The colouring of the first 159 primes is checked: `results/lower_primes_m7_3_4_n159/witness.json` |

### C. Transversal numbers grt_{m+1}(2^m, k): new terms beyond Kullmann

| k | Kullmann's table ends at | new terms | status |
|---|---|---|---|
| 3 | m=43 (n=81) | m=44..48: 82 84 86 87 88 | exact by MaxSAT (RC2) only, **not certified**. The lower bounds (transversals) are checked. |
| 4 | m=21 (n=83) | m=22..29: 84 88 90 92 96 100 103 105 | **certified** (witness + monolithic DRAT) |
| 4 | | m=30..50: 107 114 116 117 118 120 121 128 129 135 136 138 140 145 146 147 152 153 158 163 164 | exact by MaxSAT only, **not certified**. The lower bounds (transversals) are checked. |
| 5 | m=15 (n=143) | m=16..57: 149 150 154 166 168 181 190 191 203 220 222 228 250 255 256 257 259 263 266 267 269 276 286 292 307 310 322 336 337 339 345 347 349 351 366 367 368 371 383 391 393 395 | **certified**: component DRAT for all of m=0..57, plus monolithic DRAT for m=0..27 |
| 6 | m=14 (n=250) | m=15..36: 292 293 315 323 327 341 351 352 360 374 408 424 435 444 471 479 487 517 519 552 590 593 | **certified** (component DRAT, all 37 jumps m=0..36) |
| 7 | m=16 (n=1180) | m=17..54: 1188 1304 1343 1373 1398 1424 1452 1508 1542 1556 1564 1572 1688 1694 1733 1747 1762 1768 1777 1778 1820 1825 1831 1853 1903 1954 1961 1979 1980 2028 2191 2198 2265 2317 2365 2372 2411 2468 | **certified** (component DRAT, all 55 jumps m=0..54) |
| 8 | m=13 (n=2117) | m=14..51: 2261 2406 2437 2568 2573 2651 2816 2870 3140 3215 3241 3247 3253 3324 3397 3458 3483 3489 3493 3544 3699 3772 3773 3900 3994 4181 4219 4306 4311 4318 4385 4405 4433 4503 4504 4517 4818 4992 | **certified** (component DRAT, all 52 jumps m=0..51) |

Summary: 152 new exact values are certified: 4 in table A, plus 8 + 42 + 22 + 38 + 38 transversal
values. One new lower bound (grt(2^7;3,4) >= 160) is checked. Two values are found but
unconfirmed: grt(2^11;3,3)=73 and grt(2^5;3,4)=142. The 26 transversal values for k=3 m=44..48
and k=4 m=30..50 are exact by MaxSAT only. The encoding reproduces every known Kullmann value we
tested (14 boundaries, and all transversal starts for k=3..8).

## How it was found

`src/gen.py` writes the CNF: one variable per prime for two colours, or one-hot for more colours,
plus a "removed" variable per prime under a sequential-counter at-most-m constraint. It has one
colour-symmetry-fixing unit clause when k_1 = k_2. For each N, `src/certify.py` solves N-1 with
kissat (SAT, giving the colouring), solves N with kissat and writes a DRAT proof, then checks that
proof with drat-trim. The transversal tables were computed by MaxSAT (RC2; `src/transv.py`). They
were then certified per jump, either monolithically or by splitting the AP hypergraph into
connected components and running one DRAT proof per component (`runs/certify_comp.py`,
`runs/certify_transv.py`). The component summaries are in `results/transv_k*_certcomp/summary.json`.

## How to verify

```sh
python3 checkers/check_witnesses.py          # or: sh ../../verify/run_all.sh 012
```

`checkers/check_witnesses.py` uses only the standard library and does not import `src/`. It
regenerates the first primes by trial division, then re-checks the following against the
definition:
- every `results/primes_m*_N*/witness_N*.txt` and `results/lower_primes_*/witness.json`. The set
  must be exactly the first N-1 primes, use at most m wildcards (-1), and have no colour-i class
  containing a k_i-term AP of primes.
- every `results/transv_k5_m*_N*/witness_N*.txt` (the deleted set has at most m primes and leaves
  no 5-AP).
- every row of `runs/transv_k3.txt` and `runs/transv_k4.txt` (the listed primes hit every k-AP).
  This proves the lower bounds of the MaxSAT-only values, but not their optimality.

It also reports which per-value `drat_check.txt` logs end in `s VERIFIED`, and how many component
jumps each `transv_k*_certcomp/summary.json` records as passed. The DRAT proofs themselves are not
stored, because they are too large. To re-check an UNSAT bound, regenerate the CNF and the proof,
for example `python3 src/certify.py primes 60 7 3 3` (this needs kissat and drat-trim; the paths
are set at the top of `src/certify.py`).

Result on 2026-11-28 (`VERIFY_LOG.txt`): 298 witnesses or transversals checked, 0 failures.

DRAT logs ending in `s VERIFIED`, per value:
- (3,3): m=7 (N=60), m=8 (62), m=9 (67), m=10 (71). There is no DRAT log for m=11.
- transversal k=4: m=22..29 (N=84, 88, 90, 92, 96, 100, 103, 105). m=30 (N=107) has a witness
  and no DRAT log.
- transversal k=5, monolithic: m=0..27. m=28..30 have witnesses only. All m=0..57 are covered by
  the component DRAT summary.
- transversal k=6, 7, 8: component DRAT summaries with 37/37, 55/55 and 52/52 jumps passed.

To finish the two unconfirmed values (about 1.5 h each): `python3 src/certify.py primes 73 11 3 3`
and `python3 src/certify.py primes 142 5 3 4`.

## Files

- `src/`: generator (`gen.py`), certifier (`certify.py`), MaxSAT transversal search (`transv.py`), cube-and-conquer helpers, job scripts.
- `runs/`: logs, transversal tables `transv_k*.txt` (format `n tau_k(n) deleted primes...`), component certifiers.
- `results/<tag>/`: per value `witness_N*.txt`, `sat.cnf` / `unsat.cnf`, `drat_check.txt`, `result.json`; `transv_k*_certcomp/summary.json`.
- `checkers/check_witnesses.py`: independent witness checker.
- `VERIFY_LOG.txt`: checker output.

## Credits and prior work

Computations by Loop. The definitions, the encoding approach and all earlier values are from
O. Kullmann, "Green-Tao numbers and SAT", SAT 2010, LNCS 6175, and arXiv:1004.0653. The tools used
are kissat, CaDiCaL, drat-trim and PySAT (RC2).

## Status

Witnesses were re-checked by an independent checker. The certified values also have drat-trim
`s VERIFIED` logs. Nothing has been submitted or published elsewhere.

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
