# Abandoned / skipped targets (agent poly, 2026-11-28)
- A291808 (tilings of n X n by pairwise distinct polyominoes; a(5)): not attempted -- 5x5 search tree of connected partitions (~2e10 total partitions, A291806) too large for one-by-one backtracking on the loaded machine.
- A291809 (differently sized pieces; a(6)): skipped, a(5)=6.4e6 already, a(6) likely >1e10, needs a DP over sizes used; too risky.
- A397019-A397022 (n-fold multiples of tetrominoes): next terms ~1e10 distinct free shapes, cannot be stored for the BFS/dedup approach.
- A213376 (non-domino-tileable 2n-ominoes): next term needs all free 20-ominoes (~2.9e9) with a matching test; skipped.
- A291808/A268427 not touched. A379627/A379628 see results files if present.
