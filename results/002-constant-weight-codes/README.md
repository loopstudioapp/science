# 002: Binary constant-weight codes

A(n,d,w) is the largest size of a set of binary words of length n and weight w with pairwise
Hamming distance at least d. We give 13 codes that raise lower bounds in Andries Brouwer's
table of constant-weight codes (https://aeb.win.tue.nl/codes/Andw.html, live page checked on
2026-11-28; the page was unchanged when re-fetched at 14:38 UTC that day).

## Claims

| Cell | previous lower bound | new lower bound | construction | file |
|---|---|---|---|---|
| A(38,6,5) | 714 | 735 | lengthen an A(37,6,5) code by one coordinate, then local search | codes/cwd6_Andw_38_6_5_735.txt |
| A(44,6,6) | 6020 | 6105 | lengthen an A(43,6,6) group code, then local search | codes/cwd6_Andw_44_6_6_6105.txt |
| A(32,8,7) | 515 | 517 | lengthen A(31,8,7), greedy fill, local search | codes/cwlnsb_Andw_32_8_7_517.txt |
| A(24,10,10) | 72 | 78 | union of orbits of a cyclic group Z18 (cycle type [18,6]), max-weight independent set of orbits | codes/covmix_Andw_24_10_10_78.txt |
| A(32,12,13) | 434 | 438 | coset of extended BCH [32,11,12], exhaustive fill, repair | codes/cwloc_Andw_32_12_13_438.txt |
| A(32,12,15) | 629 | 639 | coset of extended BCH [32,11,12], exhaustive fill, clique search | codes/cwloc_Andw_32_12_15_639.txt |
| A(25,4,8) | 47285 | 47295 | partition product with a better J(13,6) packing | codes/cwd4_Andw_A25_4_8.txt |
| A(29,4,7) | 57943 | 57978 | partition product with a better J(15,5) partial colouring | codes/cwd4_Andw_A29_4_7.txt |
| A(29,4,11) | 1266121 | 1266174 | partition product with a better J(15,9) term | codes/cwd4_Andw_A29_4_11.txt.gz |
| A(25,4,9) | 89748 | 89760 | partition product with a better 11-class J(13,6) packing | codes/cwd4_Andw_A25_4_9.txt.gz |
| A(26,4,9) | 129734 | 129786 | partition product with an improved J(13,6) ingredient | codes/cwd4_Andw_A26_4_9.txt.gz |
| A(26,4,10) | 222827 | 222931 | partition product with an improved J(13,6) ingredient | codes/cwd4_Andw_A26_4_10.txt.gz |
| A(30,4,13) | 4326477 | 4326517 | Race's 14+16 product with a re-optimised J(16,8) term | codes/cwd4_Andw_A30_4_13.txt.gz |

The same rows are in `claims.tsv`. Each code file starts with `#` comment lines giving the
construction details and the table value at the time of the check.

## How it was found

- d = 6 (A(38,6,5), A(44,6,6)) and A(32,8,7): take the table code for length n-1 (A(37,6,5) = 676,
  A(43,6,6) = 5719 group code, A(31,8,7) = 480), add one coordinate, fill greedily, then
  large-neighbourhood / tabu local search at fixed size (`construction-src/cwd6_src/`).
- A(24,10,10): the code is a union of orbits of a cyclic group of order 18 acting on 24 points
  with cycle type [18,6] (generator in `codes/covmix_Andw_24_10_10_78.group.txt`); orbits are
  chosen by a tabu maximum-weight independent set on the orbit conflict graph.
- d = 12 (n = 32): start from the weight-w words of an odd coset of the extended BCH [32,11,12]
  code (these are automatically at distance >= 12), enumerate every word compatible with that
  set, then max-clique local search and exact repair moves (`construction-src/cwloc_src/`).
- d = 4: the partition-product construction of Brouwer, Shearer, Sloane and Smith (BSSS): split
  the n coordinates into two parts and combine partitions of the two Johnson graphs into
  constant-weight codes of distance 4. We kept the terms of the table's construction (Race's
  constructions, as credited in the table) and improved one ingredient each time: a larger
  packing of J(13,6) by codes of distance 4 (`construction-src/cwlns_ingredient_13_6_*.col`), a
  13-class partial colouring of J(15,5) covering 2765 of 3003 words (was 2760), 13 disjoint
  (15,4,9) codes covering 4645 of 5005 words (was 4636), or a J(16,8) packing re-optimised by
  weighted PartialCol tabu search (`construction-src/cwd4_src/`, seeds in `seeds/`).

## How to verify

From this folder (needs Python 3 with numpy >= 2.0 for `bitwise_count`):

```sh
python3 checkers/vcw.py  codes/cwd6_Andw_38_6_5_735.txt     38 6 5
python3 checkers/vcw.py  codes/cwd6_Andw_44_6_6_6105.txt    44 6 6
python3 checkers/vcw.py  codes/cwlnsb_Andw_32_8_7_517.txt   32 8 7
python3 checkers/vcw.py  codes/covmix_Andw_24_10_10_78.txt  24 10 10
python3 checkers/vcw.py  codes/cwloc_Andw_32_12_13_438.txt  32 12 13
python3 checkers/vcw.py  codes/cwloc_Andw_32_12_15_639.txt  32 12 15
python3 checkers/vcw4.py codes/cwd4_Andw_A25_4_8.txt        25 8
python3 checkers/vcw4.py codes/cwd4_Andw_A29_4_7.txt        29 7
python3 checkers/vcw4.py codes/cwd4_Andw_A29_4_11.txt.gz    29 11
python3 checkers/vcw4.py codes/cwd4_Andw_A25_4_9.txt.gz     25 9
python3 checkers/vcw4.py codes/cwd4_Andw_A26_4_9.txt.gz     26 9
python3 checkers/vcw4.py codes/cwd4_Andw_A26_4_10.txt.gz    26 10
python3 checkers/vcw4.py codes/cwd4_Andw_A30_4_13.txt.gz    30 13
```

`vcw.py` checks weights, distinctness and the maximum intersection over all pairs
(distance = 2(w - max intersection)). `vcw4.py` uses that a weight-w code has distance >= 4 if and
only if no (w-1)-subset lies in two codewords, and checks this for all (w-1)-subsets. Each prints
the size and `OK`. The same commands, plus a check that the printed size equals the claimed
size, are run by `sh ../../verify/run_all.sh 002` from the repository root. Output is in
`VERIFY_LOG.txt`.

`checkers/covmix_src_cwcheck.py` / `.c` are the checkers of the search that found A(24,10,10).

## Files

- `claims.tsv`: one row per claim.
- `codes/`: the 13 codes. Formats: `cwd4_*` one 0/1 string per line; all others one codeword per
  line as 0-based support indices. Large files are gzipped.
- `codes/covmix_Andw_24_10_10_78.group.txt`: generator of the Z18 used for A(24,10,10).
- `checkers/vcw.py`, `checkers/vcw4.py`: checkers used for the claims.
- `construction-src/`: search code and ingredients (`cwd4_src/`, `cwd6_src/`, `cwloc_src/`,
  `cwlns_ingredient_13_6_*.col`). The orbit search used for A(24,10,10) is not included.
- `VERIFY_LOG.txt`: checker output for this release.

## Credits and prior work

- Table: A. E. Brouwer, table of lower bounds for constant-weight codes,
  https://aeb.win.tue.nl/codes/Andw.html.
- A. E. Brouwer, J. B. Shearer, N. J. A. Sloane, W. D. Smith, A new table of constant weight
  codes, IEEE Trans. Inform. Theory 36 (1990) 1334-1380 (partition-product construction).
- Seeds taken from the table: Dilker's A(37,6,5) >= 676 code; the A(43,6,6) >= 5719 group code;
  the A(31,8,7) >= 480 code (credited "Bo" in the table); Race's partition-product terms for the
  d = 4 cells, Brouwer's J(15,5) partition (part15.5) and J(14,5) partition class sizes
  (part14.5), and Race's J(16,8) packing as the seed for A(30,4,13). The previous A(32,8,7)
  bound 515 is credited to Ha in the table.
- Before release we searched V3R1T4S (main branch and all PR heads), GitHub repositories and code
  search, Zenodo and arXiv for prior claims of these cells on 2026-11-28; none was found (GitHub
  code search was rate-limited for some cells).

## Status

- All 13 codes pass the checkers above; during the search each code also passed the two
  checkers of the program that produced it.
- No Lean proofs for this family.
- Not yet submitted to the table maintainer.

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
