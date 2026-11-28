# 013: OEIS results (formulas, proofs, new terms, suspected errors)

New terms, closed formulas and proofs for sequences in the On-Line Encyclopedia of Integer
Sequences (https://oeis.org). We also list four existing OEIS values that look wrong. The live
entries were read on 2026-11-28. **Nothing has been submitted to the OEIS.**

Each sequence has a write-up in `writeups/A######.md`, with its method, the two-method range and
the new terms. The code is in `code/A######/`. `SUMMARY.md` holds the original working summary.

## Novelty caveat: check the OEIS draft pages before submitting

Many OEIS draft pages (https://oeis.org/draft/A######) were checked on 2026-11-28 and showed no
pending edits. However, oeis.org blocked our IP twice during the session, so **many final draft
re-checks are still pending**. Re-check the draft page of every sequence before submitting
anything. A GitHub repository search found nothing for any claimed A-number. GitHub code search
was partly rate-limited.

## Claims: proofs and formulas

| sequence(s) | previous state | new |
|---|---|---|
| A071303, A071900, A071307, A071310 (orthogonal n x n matrices mod 4, 8, 9, 12) | terms to n=5..7; conjectured formulas in A071900 and A071307 | closed formulas with proofs. This **proves the conjectures stated in A071900 and A071307**. New terms (b-files to n=60). |
| A084552, A084553, A127502, A127503 | few terms | exact EGF via Smith/Dynkin graphs; enumeration agrees for n <= 15 |
| A085657, A085656 | few terms | closed formula, matching enumeration for n <= 14 |
| A085658, A038379, A083029 | few terms | n=9..12 by two methods, n=13 by one |
| A086215 | few terms | closed formula; enumeration a(8..11) |
| A332872 | conjecture: equals A007052 shifted | conjecture **proved** (transfer matrix); a(10..30) |
| A321729, A321728 | | a(14..50); the conjecture in the entry follows from the Fulkerson-Hoffman-McAndrew theorem (citation to double-check) |
| A366127 | | new proved formula; a(12..100) |
| A381865 | | new a(5) (two methods) and a(6) (one method); the existing a(4) looks wrong (see below) |

## Claims: term extensions

All new terms were computed by two independent methods unless the write-up says otherwise.

- Kings with at most k mutual attacks: A143871 to A143893 except A143892. That is 22 sequences,
  with 8 to 25 new terms each, all by two methods.
- Triangular honeycomb queen graph: A289878 a(7), A289884 a(8), A289876 a(10), A289874 a(8),
  A289865 a(8).
- Bishop graphs: A290769 a(12), A290719 a(12), A289169 a(11..12), A289145 a(11..12), A295899 a(11),
  A287897 a(11), A286886 a(11). One method only: A295899, A287897 and A286886 a(12..13); A303229;
  A303230; A321674 a(10).
- No-three-in-line up to symmetry: A235454 (86 new terms), A235455 (36), A235456 (16; n=25..30 by
  one method), A235457 a(15), A234351 (83), A234352 (61), A234353 (25).
- Graph sequences: A224886 a(5)=1660; A290872 a(6); A339585-A339589 a(17..18); A334123 a(7..9);
  A324840 a(21..29); A324765 a(21..24); A316471 a(21..27); A324764 a(23..26); A316475 a(27..28);
  A324768 a(21..23); A324838 a(18..23); A324843 a(31..35); A358453 a(16..27); A245898 a(9..17);
  A245901 a(6..9); A338279 a(7..9). One method only: A324843 a(36..45); A358453 to n=50 (by DP);
  A338279 to n=20 (by formula); A338296 a(13).
- Further extensions: A320921 a(9..53); A324166 a(13..18); A382214 a(12..37); A382216 a(11..23);
  A326245, A326246, A326249, A326335, A326336 and A361864 to n=15; A319781 a(13..60); A320449
  a(13..49); A324328 a(7..10); A384391 a(16..61) (the DATA line of the entry looks shifted by one).
- Also: A288817 a(19..25); A374678 and A374518 to n=70; A374640 to n=100; A384318 a(31..100);
  A384317 a(31..53); A383707 (1,323 terms, to 10^12); A278614 and A278616 (16 terms each).
- Polyominoes by bounding box: A268371 rows 8-10 (26 new entries), A268416 a(8..10), A268311
  a(9..10). Also A234007 a(19) and A234009 a(15..19), by two routes, though part of a(19) is by one
  method only. A379627 and A379628 a(19..20) have one full method only.
- Longest self-avoiding path in a circle of diameter n: A122223 (honeycomb) a(14..21);
  A122224 (square) a(12..19), plus a(20..30) by one method; A122226 (triangular) a(9..45), which
  agree with the conjecture a(n) = A125852(n).
- A006614 (Zarankiewicz variant z(12,12;2,4)): new a(12) = 74 in the entry's convention. It is
  found by SAT: a witness, plus a chain of UNSAT cases whose key 10x12 case was proved by two
  encodings and solvers. The 9x12 input was re-checked by one method only.
- A396815 a(42..70), with n=68 and 70 by one method; A396816 a(41..45), plus a(46..56) by one method.

## Suspected errors in existing OEIS data

| entry | OEIS value | our value | evidence |
|---|---|---|---|
| A381865 a(4) | 20447648974223714249697186722386536049691073 | **20447648974223714473796825583352915497357409** | Two exact methods agree. The OEIS value matches only its first 17 digits, which suggests a floating-point error. |
| A268371 T(7,6) | 15256715219 | **15256715212** | two independent polyomino counts |
| A268416 a(7) | 592830103236 | **592830103229** | follows from the T(7,6) correction (row sum) |
| A122223 a(13) | 103 | **104** | Explicit path with 105 vertices and 104 unit segments in the closed disk, checked exactly. The upper bound 104 comes from two independent codes. |

## How it was found

Exhaustive enumeration, transfer matrices, dynamic programming and SAT/CP-SAT, as described in
each write-up. For most sequences a second, separately written method checks the two-method range.

## How to verify

We did not re-run the full computations for this repository. Three cheap independent spot checks
are included:

```sh
python3 checkers/spotcheck.py
```

1. A071303 / A071900: brute-force counts of |O_n(Z/4)| for n <= 4 and |O_n(Z/8)| for n <= 3 agree
   with the closed formulas (2, 16, 384, 24576 and 4, 64, 6144).
2. A332872: a brute force over ordered set partitions gives a(0..8) = 1, 1, 3, 10, 34, 116, 396,
   1352, 4616. This equals the recurrence a(n) = 4a(n-1) - 2a(n-2), i.e. A007052 shifted.
3. A122223 a(13): the saved witness path (`code/A122223/hex_all.json`) is simple, uses unit steps
   on the honeycomb, and lies in the closed disk of diameter 13 (checked numerically at 60 digits),
   so a(13) >= 104. The upper bound is not re-checked by this script.

Result on 2026-11-28 (`VERIFY_LOG.txt`): all checks OK. To reproduce a full sequence, see the
commands in its write-up and `code/A######/`.

## Files

- `SUMMARY.md`: original summary.
- `writeups/`: one write-up per sequence, plus notes on abandoned targets.
- `code/`: code and b-files per sequence.
- `checkers/spotcheck.py`: spot checks.
- `VERIFY_LOG.txt`: spot-check output.

## Credits and prior work

Computations by Loop. We credit the original OEIS entries and their authors, and the people who
stated the conjectures in A071900 and A071307 (Michel Marcus) and in A332872. The A071310 formula
via the CRT is already in the entry (Max Alekseyev). We dropped some results that others already
have: A114601 (in guillochon/oeis-results), A383710 (in harinaralasetty/math-experiments), and
A143892 and A143870 (already extended).

## Status

Partly checked: independent spot checks only, plus the two-method checks described in the
write-ups. Nothing has been submitted to the OEIS. Re-check the draft pages first.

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
