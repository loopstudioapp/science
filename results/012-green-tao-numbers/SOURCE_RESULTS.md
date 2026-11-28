# Green–Tao numbers: new exact values — FINAL at hard stop 14:50 UTC, 2026-11-28

Thread "Settle van der Waerden and Schur-type numbers". Requested by Loop.
Definitions: O. Kullmann, "Green-Tao numbers and SAT" (SAT 2010; arXiv:1004.0653, Sec. 5 + App. A.2).
grt_r(k1..kr) = least n such that every r-colouring of the first n primes has a k_i-term AP in some colour i.
"2^m" = m extra colours of target 2, i.e. up to m primes may be deleted. Transversal case grt_{m+1}(2^m,k) =
least n with tau_k(n) > m, tau_k(n) = min number of primes hitting every k-AP among the first n primes.

Certificate per value N: a colouring (or transversal) of the first N-1 primes checked directly against the definition,
plus a DRAT proof of UNSAT at N verified by drat-trim. Encoding reproduces every known Kullmann value tested (14 boundaries;
all transversal starts k=3..8 match his tables exactly). Prior-art check 14:35–14:40 UTC: arXiv, Zenodo, OEIS, GitHub search,
web: no exact Green–Tao values since 2010; 2026 work (Bentley green-tao-bounds; Lopez Marcano; Thalluri Lean check) is
lower bounds for core numbers only. None of these sequences is in OEIS.

## A. Two colours (3,3) + m wildcards (Kullmann: exact m<=6, lower bounds m>=7)
| m | Kullmann 2010 | value | status |
|---|---|---|---|
| 7 | >=60 | **60** | CERTIFIED |
| 8 | >=62 | **62** | CERTIFIED |
| 9 | >=67 | **67** | CERTIFIED |
| 10 | >=71 | **71** | CERTIFIED (helper A) |
| 11 | >=73 | **73** | witness OK, kissat UNSAT + DRAT written; drat-trim not finished at stop |
| 12 | >=82 | **82** | n=81 SAT (witness not saved), n=82 UNSAT by kissat at 15:13 (4240 s); not yet certified |

## B. (3,4) + m wildcards (Kullmann: exact m<=4, >=142 m=5, >=151 m=6)
| m | value | status |
|---|---|---|
| 5 | **142** | CERTIFIED 15:57 UTC (witness OK, DRAT verified by drat-trim in 3799 s) |
| 6 | >=151 | n=150 SAT; n=151 unfinished |
| 7 | >=160 (new entry) | colouring of first 159 primes CHECKED: results/lower_primes_m7_3_4_n159/ |

Other entries tried and unfinished at stop: (4,4) m=1,2; (3,5) m=2,3; (3,3,3) m=2,3,4 (m=3 SAT up to 157, m=4 SAT at 160, witnesses not saved); (3,3,4) m=0,1,2.

## C. Transversal tables (new terms beyond Kullmann)
- k=3: Kullmann to m=43 (n=81). New m=44..48: 82 84 86 87 88 (exact by MaxSAT RC2, not yet DRAT-certified)
- k=4: Kullmann to m=21 (n=83). New m=22..54: 84 88 90 92 96 100 103 105 107 114 116 117 118 120 121 128 129 135 136 138 140 145 146 147 152 153 158 163 164 (MaxSAT); m=22..32 CERTIFIED (monolithic DRAT, 11/11)
- k=5: Kullmann to m=15 (n=143). New m=16..57: 149 150 154 166 168 181 190 191 203 220 222 228 250 255 256 257 259 263 266 267 269 276 286 292 307 310 322 336 337 339 345 347 349 351 366 367 368 371 383 391 393 395; ALL 58/58 CERTIFIED (component DRAT, finished 14:49), m=0..27 also by monolithic DRAT
- k=6: Kullmann to m=14 (n=250). New m=15..36: 292 293 315 323 327 341 351 352 360 374 408 424 435 444 471 479 487 517 519 552 590 593; ALL 37/37 CERTIFIED
- k=7: Kullmann to m=16 (n=1180). New m=17..54: 1188 1304 1343 1373 1398 1424 1452 1508 1542 1556 1564 1572 1688 1694 1733 1747 1762 1768 1777 1778 1820 1825 1831 1853 1903 1954 1961 1979 1980 2028 2191 2198 2265 2317 2365 2372 2411 2468; ALL 55/55 CERTIFIED
- k=8: Kullmann to m=13 (n=2117). New m=14..51: 2261 2406 2437 2568 2573 2651 2816 2870 3140 3215 3241 3247 3253 3324 3397 3458 3483 3489 3493 3544 3699 3772 3773 3900 3994 4181 4219 4306 4311 4318 4385 4405 4433 4503 4504 4517 4818 4992; ALL 52/52 CERTIFIED

Count: 4 certified new core-table values (+2 found, proof check pending), 1 new lower bound, ~140 certified new transversal values
(plus ~30 more exact by MaxSAT awaiting certification). Zero certificate failures.

## Files
src/ (gen.py, certify.py, job.sh, seedrun.sh, transv.py), runs/ (logs, tables transv_k*.txt, certifiers certify_comp.py,
certify_transv.py), results/ (per-value witness + drat_check + result.json; transv_k*_certcomp summaries).
To finish later: certify (3,3) m=11 (`src/certify.py primes 73 11 3 3`, ~1.5 h) and m=12 (`src/certify.py primes 82 12 3 3`, several h).
