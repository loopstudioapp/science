# OEIS sprint results (2026-11-28, 13:15–14:50 UTC)

Nothing has been submitted to the OEIS. Per-sequence write-ups are in results/A######.md, code is in code/A######/, and abandoned targets are in results/abandoned_*.md.

## Novelty status (applies to everything below)
- OEIS draft pages: checked at 13:25–13:52 and 14:11 for many targets, with no pending edits. oeis.org blocked our shared IP at 13:48 and again at about 14:38, so **many final draft re-checks are still pending**. Re-check https://oeis.org/draft/A###### for each one before submitting.
- GitHub repository search found nothing for any claimed A-number. Code search was partly rate-limited. guillochon/oeis-results overlaps only on A114601, which is dropped.
- lefttosolve.com: no OEIS-term overlaps. The g.f.s of A278614 and A278616 are already proved there in Lean, so those terms are low value.

## Strongest results (proofs or formulas)
- A071303, A071900, A071307, A071310 (orthogonal matrices mod 4/8/9/12): closed formulas with proofs. These **prove the conjectures stated in A071900 and A071307**. Brute-force checks to n=11, plus an independent cross-check by the scout. [worker A]
- A084552, A084553, A127502, A127503: exact EGF via Smith/Dynkin graphs; enumeration agrees for n<=15. [worker A]
- A085657, A085656: closed formula, matching enumeration for n<=14. A085658, A038379, A083029: n=9..12 by two methods, n=13 by one. Also 4 new unlabeled sequences. [worker A]
- A086215: closed formula, with enumeration a(8..11). [worker A]
- A332872: the entry's conjecture (= A007052 shifted) is **PROVED** by a transfer matrix. [worker B]
- A321729 and A321728: a(14..50); the entry's conjecture is true by the Fulkerson–Hoffman–McAndrew theorem (citation to double-check). [worker B]
- A366127: new proven formula, a(12..100). [worker B]
- A381865: **the existing a(4) looks wrong** (two exact methods agree; the OEIS value matches only its first 17 digits, which suggests a float error). New a(5) by two methods, a(6) by one. [graphs]

## Term extensions (two independent methods unless noted)
- A143871–A143893 except A143892, 22 sequences (kings with at most k mutual attacks, with symmetry variants): 8–25 new terms each, all by two methods. [chessA]
- Triangular honeycomb queen graph: A289878 a(7), A289884 a(8), A289876 a(10), A289874 a(8), A289865 a(8). Bishop graphs: A290769 a(12), A290719 a(12), A289169 a(11..12), A289145 a(11..12), A295899 a(11) (a(12..13) one method), A287897 and A286886 a(11) (a(12..13) one method). One method only: A303229, A303230, A321674 a(10). [chessB]
- No-three-in-line up to symmetry: A235454 (86 new terms), A235455 (36), A235456 (16, n=25..30 one method), A235457 a(15), A234351 (83), A234352 (61), A234353 (25). [geomA]
- A224886 a(5)=1660; A290872 a(6); A339585–A339589 a(17..18); A334123 a(7..9); A324840 a(21..29); A324765 a(21..24); A316471 a(21..27); A324764 a(23..26); A316475 a(27..28); A324768 a(21..23); A324838 a(18..23); A324843 a(31..35) (a(36..45) one method); A358453 a(16..27) (to n=50 by DP only); A245898 a(9..17); A245901 a(6..9); A338279 a(7..9) (to n=20 by formula); A338296 a(13) (one method). [graphs]
- A320921 a(9..53); A324166 a(13..18); A382214 a(12..37); A382216 a(11..23); A326245, A326246, A326249, A326335, A326336, A361864 to n=15; A319781 a(13..60); A320449 a(13..49); A324328 a(7..10); A384391 a(16..61) (the DATA line looks shifted by one). The two-method range is in each file. [worker B]
- A288817 a(19..25); A374678 and A374518 to n=70; A374640 to n=100; A384318 a(31..100); A384317 a(31..53); A383707 (1,323 terms to 10^12); A278614 and A278616 (16 terms each, low value). [scout]
- Polyominoes by bounding box: A268371 rows 8–10 (26 new entries), A268416 a(8..10), A268311 a(9..10), all by two methods. **Two existing OEIS values look wrong: A268371 T(7,6) should be 15256715212 (OEIS has ...219), so A268416 a(7) should be 592830103229 (OEIS has ...236).** A234007 a(19) and A234009 a(15..19), two routes (part of a(19) one method). A379627 and A379628 a(19..20), one full method only. [poly]
- Longest self-avoiding path inside a circle of diameter n: **A122223 (honeycomb) has an error in its data: a(13) is 104, not 103** (explicit witness plus two upper-bound codes). New a(14..21), two methods. A122224 (square): a(12..19) two methods, a(20..30) one method. A122226 (triangular): a(9..45) agree with the conjecture a(n)=A125852(n); witnesses for n<=23 checked two ways. An unverified Lean pull request on lefttosolve claims the general proof. [geomB]
- A006614 (Zarankiewicz variant z(12,12;2,4)): new a(12)=74 (the entry's convention). Witness with 73 ones checked independently; upper bound via a chain of UNSAT cases, with the key 10x12 case proved by two SAT encodings and solvers. The 9x12 input was re-checked by one method only. A396815 a(42..70) (n=68, 70 by one method); A396816 a(41..45) two methods, a(46..56) one method. All by SAT. [extremal]

## Dropped as not new
A114601 (guillochon/oeis-results), A383710 (harinaralasetty/math-experiments), A143892 and A143870 (already extended by others).
