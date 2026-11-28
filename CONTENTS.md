# Result map

**17 result families, about 500 individual claims.** The [README](README.md) has the summary table and the list of unconfirmed items. Each family links to its folder, which has the full claims table, the witnesses, the checkers and a citation block.

## Coding theory

**001. Linear codes over GF(5), GF(7) and GF(8).** Twelve improvements to the lower bound on the minimum distance in Grassl's codetables.de: [33,8,19]₅, [43,9,25]₅, [46,9,27]₅, [80,9,52]₅, [91,11,56]₅, [33,12,16]₇, [66,9,44]₇, [77,9,53]₇, [110,8,83]₈ and its three punctured codes [109,8,82]₈, [108,8,81]₈, [107,8,80]₈. The codes were found by Construction X and two-step Construction X on quasi-twisted base codes. Lean 4 proofs of the minimum distance cover four of the GF(5) codes. → [results/001-linear-codes](results/001-linear-codes/)

**002. Binary constant-weight codes.** Thirteen new lower bounds in Brouwer's A(n,d,w) table, for d = 4, 6, 8, 10, 12. Methods were lengthening plus local search, cyclic-group orbit searches, BCH cosets, and partition products with re-optimised ingredients. → [results/002-constant-weight-codes](results/002-constant-weight-codes/)

**003. Mixed binary/ternary codes.** N(5,9,7) ≥ 78, N(4,10,7) ≥ 89 and N(5,8,7) ≥ 40 in Brouwer's mixed binary/ternary table. Each has a Lean 4 certificate checked by the kernel. → [results/003-mixed-binary-ternary-codes](results/003-mixed-binary-ternary-codes/)

## Discrete geometry

**004. Complex line packings.** Twenty-one packings of n lines in ℂᵈ with smaller coherence than every published or pending entry on the Game of Sloanes leaderboard. The margins run from 4×10⁻⁴ down to 4×10⁻⁸. Each packing was refined from the best known configuration, which is credited per entry. → [results/004-complex-line-packings](results/004-complex-line-packings/)

**008. Rectilinear crossing number of K_n.** New upper bounds for n = 91 and 96–99, polished from point sets by Özdemir and Chappell. → [results/008-rectilinear-crossing-number](results/008-rectilinear-crossing-number/)

**014. Circles in a rectangle with variable aspect ratio.** Denser packings of N = 393, 411, 421 and 453 equal circles (Packomania crc_var), with exact certificates. → [results/014-circle-packings-rectangle](results/014-circle-packings-rectangle/)

**015. Harmonic energy.** Lower harmonic energy for (n,N) = (13,47), (13,48), (19,53) and (19,54) in Cohn's table, with certified upper bounds. → [results/015-harmonic-energy](results/015-harmonic-energy/)

## Extremal graph theory

**005. Biregular cages.** 130 new upper bounds on the order of ({r,m};g)-graphs, against Tables 5–14 of arXiv:2411.17351. → [results/005-biregular-cages](results/005-biregular-cages/)

**006. Maximum number of edges with girth at least 7 or 8.** 85 new lower bounds, for girth 7 at n = 57–64, 69, 87–159 and 299, and for girth 8 at n = 64 and 65. → [results/006-girth-extremal-graphs](results/006-girth-extremal-graphs/)

**007. Edge-girth-regular graphs.** 29 new upper bounds on n(k,g,λ), several of them the first known graphs, all built as Cayley, bi-Cayley or tri-Cayley graphs. → [results/007-edge-girth-regular-graphs](results/007-edge-girth-regular-graphs/)

**009. (1,1,8)-mixed graphs.** A general mixed graph of order 80 and a bipartite one of order 64. → [results/009-mixed-graphs](results/009-mixed-graphs/)

**010. Regular graphs of girth g with no (g+1)-cycles.** (4,9): 708 vertices. (3,17): 5282 vertices. → [results/010-cages-without-long-cycles](results/010-cages-without-long-cycles/)

**011. Zarankiewicz numbers z(m,n;2,3).** Ten exact values for 11 ≤ m,n ≤ 16, filling blank cells of Guy's table. Each upper bound rests on DRAT-checked SAT cases. → [results/011-zarankiewicz](results/011-zarankiewicz/)

## Ramsey theory and arithmetic combinatorics

**012. Green–Tao numbers.** Five exact wildcard values, previously known only as lower bounds: grt(2^m;3,3) = 60, 62, 67, 71 for m = 7–10, and grt(2⁵;3,4) = 142. Also the new lower bound grt(2⁷;3,4) ≥ 160, and 151 certified new transversal values for k = 4–8. Two further values, 73 and 82, are unconfirmed. → [results/012-green-tao-numbers](results/012-green-tao-numbers/)

**017. Book-graph Ramsey numbers.** R(B₄,B₁₀) ≥ 28, filling a blank cell of Radziszowski's survey. Also independent confirmations of five unpublished values listed in that survey. → [results/017-ramsey-book-graphs](results/017-ramsey-book-graphs/)

## Sequences

**013. OEIS.** About 120 sequences were extended or given proved formulas, including proofs of the conjectures stated in A071900, A071307, A332872 and A321729. Four existing OEIS data values look wrong. Nothing has been submitted to the OEIS. → [results/013-oeis](results/013-oeis/)

## Networks

**016. Median selection networks.** Nine new (comparators, depth) points for 27–59 inputs in Dobbelaere's list. → [results/016-median-networks](results/016-median-networks/)
