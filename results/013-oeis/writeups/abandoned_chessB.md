# chessB — abandoned / partially attempted targets (2026-11-28)
- A289878 a(8) (maximal matchings, triangular honeycomb queen graph, 36 vertices): transfer-matrix state space ~1e9; ~1700 hafnians of size <= 36 needed by the independent method. Not attempted. (a(7) done.)
- A289884 a(9) (45 vertices, near-perfect matchings): transfer matrix with one unmatched vertex ~1e8+ states; 45 hafnians of size 44. Not attempted. (a(8) done.)
- A289874 / A289865 a(9) (triangular honeycomb queen, 27 lines): line-set recursion feasible (~2 GB), but independent ranked-log method needs ~15 GB. Not run.
- A290769 / A290719 / A289169 / A289145 n=13: K = 24/26 lines; second method only fits for white. Not run (CPU budget).
- A304556 a(10) (total dominating sets, triangular honeycomb queen): two codes (td/tdA.c, tdB.c; IE over isolated-vertex independent sets x 3^(2n) sums) reproduce all 9 known terms, but the n=10 runs (~8 min CPU each) were killed by the container restart and the 14:50 stop. Not finished; code in /tmp/claude-0/oeis/chessB/td/.
- A158663/A307928/A158664/A308139 (queen-graph Hamiltonian cycles/paths), A225623, A062167/8, A260319/20: not attempted (brute-force scale beyond 45 min).
- A303229/A303230 a(10) second method (sft2.cpp transfer matrix) needs >4.4 GB at n=10; it did not finish before the stop.
