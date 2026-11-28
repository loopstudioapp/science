# 001: Linear codes over GF(5), GF(7) and GF(8)

We give generator matrices of 12 linear [n,k,d]_q codes whose minimum distance d is one more than
the lower bound in Markus Grassl's tables of bounds on the minimum distance of linear codes
(https://www.codetables.de). The live table entries were checked on 2026-11-28 (the first three
GF(5) codes were first checked on 2026-11-27). Nine codes are new constructions; the three
GF(8) codes of length 107-109 are punctured from the [110,8,83]_8 code. Upper bounds are those
shown in the table.

## Claims

| Code | previous lower bound | new d | upper bound | construction | generator |
|---|---|---|---|---|---|
| [33,8]_5 | 18 | 19 | 21 | Construction X on a quasi-twisted [32,8,18] code | generators/q5_33_8_19_w2.txt |
| [43,9]_5 | 24 | 25 | 28 | two-step Construction X (aug2v) on QT [40,7,25] | generators/q5_43_9_25_r2w3.txt |
| [46,9]_5 | 26 | 27 | 30 | Construction X, block-constant augmentation of QT [45,8,27] | generators/q5_46_9_27_w3.txt |
| [80,9]_5 | 51 | 52 | 57 | Construction X, augmentation of QC [78,8,52] by the all-ones vector | generators/q5_80_9_52_w3.txt |
| [91,11]_5 | 55 | 56 | 64 | Construction X (augx) on QT [90,10,56] | generators/q5_91_11_56_r2w2.txt |
| [33,12]_7 | 15 | 16 | 19 | Construction X (augx) on QT [32,11,16] | generators/q7_33_12_16_r3w1.txt |
| [66,9]_7 | 43 | 44 | 49 | Construction X (augx) on QT [64,8,44] | generators/q7_66_9_44_r2b.txt |
| [77,9]_7 | 52 | 53 | 59 | Construction X (augx) on QT [75,8,53] | generators/q7_77_9_53_r2d.txt |
| [110,8]_8 | 82 | 83 | 90 | two-step Construction X (aug2v) on QT [105,6,83] | generators/q8_110_8_83_r2w1.txt |
| [109,8]_8 | 81 | 82 | 89 | puncture [110,8,83]_8 (last coordinate) | generators/q8_109_8_82_punctured.txt |
| [108,8]_8 | 80 | 81 | 88 | puncture [110,8,83]_8 twice | generators/q8_108_8_81_punctured.txt |
| [107,8]_8 | 79 | 80 | 88 | puncture [110,8,83]_8 three times | generators/q8_107_8_80_punctured.txt |

The same rows are in `claims.tsv`. Number of minimum-weight codewords (from `verify.py`):
A19 = 1040 ([33,8,19]_5), A25 = 1488 ([43,9,25]_5), A27 = 1332 ([46,9,27]_5),
A52 = 1976 ([80,9,52]_5), A56 = 1356 ([91,11,56]_5), A16 = 5880 ([33,12,16]_7),
A44 = 3744 ([66,9,44]_7), A53 = 5250 ([77,9,53]_7), A83 = 5096 ([110,8,83]_8),
A82 = 2303 ([109,8,82]_8), A81 = 2156 ([108,8,81]_8), A80 = 1862 ([107,8,80]_8).

## How it was found

1. Random search over one-generator quasi-twisted (QT) and quasi-cyclic codes of length m*ell
   (`construction-src/qt.c`), keeping codes of dimension k-1 or k-2 with large minimum distance.
2. Construction X style extension of such a base code:
   - `augx.c` / `augx2.c`: add one block-constant vector j = (b_1^ell | ... | b_m^ell) to the base
     code and append s columns, giving [m*ell + s, k0 + 1, >= T] when every coset c + t j has
     weight >= T - s;
   - `aug2v.c`: the same with two block-constant vectors and an [s,2] auxiliary code, giving
     [m*ell + s, k0 + 2, >= T];
   - `subx.c`: for [33,8,19]_5, append a column that is nonzero on every low-weight codeword.
   Minimum distances during the search were computed with a Brouwer-Zimmermann routine
   (`checkers/md.h`).
3. The three GF(8) codes of length 107-109 delete the last one, two or three coordinates of the
   [110,8,83]_8 generator matrix (puncturing lowers d by at most one per coordinate).

Fields: GF(5) and GF(7) are integers mod p. GF(8) elements are written as integers 0..7, the
bits being coefficients of 1, x, x^2 modulo x^3 + x + 1.

## How to verify

From this folder (needs Python 3 with numpy, and a C compiler):

```sh
# exhaustive enumeration of all codewords (Python/numpy); prints [n,rank,d]_q and the weight distribution
python3 checkers/verify.py 5 generators/q5_33_8_19_w2.txt
python3 checkers/verify.py 5 generators/q5_43_9_25_r2w3.txt
python3 checkers/verify.py 5 generators/q5_46_9_27_w3.txt
python3 checkers/verify.py 5 generators/q5_80_9_52_w3.txt
python3 checkers/verify.py 5 generators/q5_91_11_56_r2w2.txt
python3 checkers/verify.py 7 generators/q7_33_12_16_r3w1.txt
python3 checkers/verify.py 7 generators/q7_66_9_44_r2b.txt
python3 checkers/verify.py 7 generators/q7_77_9_53_r2d.txt
python3 checkers/verify.py 8 generators/q8_110_8_83_r2w1.txt
python3 checkers/verify.py 8 generators/q8_109_8_82_punctured.txt
python3 checkers/verify.py 8 generators/q8_108_8_81_punctured.txt
python3 checkers/verify.py 8 generators/q8_107_8_80_punctured.txt

# Brouwer-Zimmermann minimum distance (C, separate code); prints d=...
cc -O2 -o mdcli checkers/mdcli.c
./mdcli 5 < generators/q5_33_8_19_w2.txt      # and likewise for the other files
```

`sh ../../verify/run_all.sh 001` from the repository root runs the `verify.py` commands and
compares each result with `claims.tsv`. `verify.py` on [33,12,16]_7 (7^12 codewords) and
[91,11,56]_5 takes several minutes; `mdcli` takes seconds. Outputs are in `VERIFY_LOG.txt`;
the `*.verify.txt` files next to some generators hold the `verify.py` output recorded at
discovery.

Generator file format: a line `k n`, then k rows of n field elements.

### Lean 4 proofs (4 of the 12 codes)

`../../lean/LinearCodes/` is a Lean 4 + Mathlib project proving, for [33,8,19]_5, [43,9,25]_5,
[46,9,27]_5 and [80,9,52]_5, that the code generated by `G` over `ZMod 5` has minimum distance
exactly d and that `G` has rank k (`minDist_eq`, `rank_G`). The matrices in the Lean files are
identical to the generator files here.

```sh
cd ../../lean/LinearCodes
lake exe cache get    # prebuilt Mathlib
lake build Codes
```

Toolchain `leanprover/lean4:v4.37.0-rc1`, Mathlib pinned in `lakefile.toml`. The build took
8.5 min for the first two codes and about 12-16 min per larger code on a shared 4-core machine;
build logs are `build_output.txt` and `build_output_43_9_25.txt`. Trust: the exhaustive loop
over all 5^k messages is evaluated with `native_decide` (one extra axiom per code, shown by
`#print axioms`); the link between `G` and the checked data, the minimum-weight witness and the
soundness of the loop are checked by the kernel. `unbuilt/Q5_91_11_56.lean` was generated for
[91,11,56]_5 but has never been built. There are no Lean proofs for the GF(7) and GF(8) codes.

## Files

- `claims.tsv`: one row per claim (q, n, k, d, generator, previous lower bound, upper bound,
  construction).
- `generators/*.txt`: generator matrices used for the claims.
- `generators/*_qc_form.txt`: the same codes as printed by the search, with the construction
  parameters.
- `generators/*.verify.txt`: `verify.py` output and search configuration recorded at discovery.
- `checkers/verify.py`: exhaustive checker (independent of the search code).
- `checkers/mdcli.c`, `md.h`, `gf.h`: Brouwer-Zimmermann minimum distance (shared with the search).
- `construction-src/`: `qt.c`, `augx.c`, `augx2.c`, `aug2v.c`, `subx.c`, `hc.h`.
- `VERIFY_LOG.txt`: checker output for this release.

## Credits and prior work

- Table: M. Grassl, Bounds on the minimum distance of linear codes and quantum codes,
  https://www.codetables.de (entries checked 2026-11-27/28). The previous [33,8]_5 entry
  (d >= 18) and [46,9]_5 entry (d >= 26) date from 2001; the previous [110,8]_8 bound 82 is
  due to Maruta (2004); the previous [33,12]_7 bound 15 is an algebraic-geometry code.
- Construction X and quasi-twisted / quasi-cyclic codes are standard. The block-constant
  augmentation step in `augx.c` follows the lemma used by Cochinescu (GitHub
  linear-code-records, arXiv 2611.14433) for other cells.
- Before release we checked other recent claims for these tables (Cannon on Zenodo, Cochinescu,
  Bolivar Centeno, vidigoat/optimization-records, V3R1T4S including PRs, and other GitHub
  repositories) on 2026-11-28; none of them claims any of these 12 cells.

## Status

- Every generator matrix passes two independent programs: `verify.py` (exhaustive enumeration,
  written separately from the search) and `mdcli` (Brouwer-Zimmermann).
- Lean 4 proofs for [33,8,19]_5, [43,9,25]_5, [46,9,27]_5, [80,9,52]_5 (using `native_decide`
  for the exhaustive loop). No Lean proof for the other 8 codes.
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
