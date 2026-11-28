# Abandoned / skipped targets (scout)
- A068750-A068761, A068746, A068747 (potential flows, n X n arrays with bounded adjacent differences): actively extended by Hugo Thomas on Nov 5-7 2026 (whole family edited); risk of pending drafts/duplication. Frontier DP would work, but skipped.
- A071303, A071307, A071310, A071900 (orthogonal matrices mod 4, 9, 12, 8): solved by worker A; scout's independent re-derivation agrees (results/A071303_scout_crosscheck.md).
- A288970, A288971 (optimal multi-pivot quicksort comparisons): need re-implementation of the Aumueller-Dietzfelbinger optimal strategy (Krenn's Sage code); not attempted.
- A322070 (Sun, sum 1/(f(k)+f(k+1)) = 1): no DP with small state found (partial sums explode); p-adic pruning idea only (edges with a+b prime in (n,2n) are impossible). Not attempted.
- A085658: already being done by another agent (code/A085658 exists).
- A217799/A217830 (Lewis): need exact pattern from Lewis 2012 appendix; not attempted.
- A065161 a(14) and beyond: n! = 8.7e10 bitmap (11 GB) infeasible; only a(13) attempted.
- A065161 a(13) (Foata transform orbits on S_13): two programs (foataA.c lexicographic ranking, foataB.c Myrvold-Ruskey ranking,
  both agree with each other and with all known terms of A065161/A065162/A065163 for n <= 11) were running when the container restarted
  at 14:17; restarted 2-thread run (foataApar.c) could not finish before the 14:50 hard stop. Needs ~25 CPU-min per method on a quiet core.
  Code in /tmp/claude-0/oeis/scout/foata/ (not copied).
- A383710: PRIOR ART: github.com/harinaralasetty/math-experiments (stage3, 2026-10-21) already extended it to n=65 (also A383711, A374680-2).
- A288817 a(26): not attempted (second method needs > 3 GB).
