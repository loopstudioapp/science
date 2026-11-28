# Independent cross-check of worker A's A071303 / A071900 / A071307 / A071310 results (scout, 2026-11-28 13:50 UTC)

Scout derived and implemented the same family independently (before seeing worker A's files) and gets
IDENTICAL values for n = 1..40 for all of A071302, A071303, A071307, A071310, A071900
(compared programmatically against /mnt/project-files/oeis/code/A071303/formulas.py).
Code: /mnt/project-files/oeis/code/scout_mm_crosscheck/ (not touching worker A's files).

Independent ingredients that add to worker A's checks:
- frames.c: brute-force count of G_n = {B in GL_n(F_2): B B^T = I, row weights = 1 mod 4} for n <= 10
  (only S_n symmetry on the first row used): 1,2,6,24,120,1440,40320,2580480,348364800,94755225600
  (n=10 took 30 s CPU). Matches Prod c_k, so A071303(n) = 2^(n(n+1)/2-1)|G_n| is brute-force-confirmed for n = 8,9,10.
- frames.c chi: for every B in G_n, n <= 9 (n=9: 3.48e8 elements, ~7 s CPU), builds an explicit Z/4 lift M1 = B + 2UB,
  checks M1 M1^T = I mod 4, and checks tr(M1 M1^T) = n mod 8 (i.e. the obstruction to lifting to Z/8 with all row
  norms 1 mod 8 vanishes). All chi = 0, confirming |O_n(Z/8)| = 2^(n^2+1)|G_n| (A071900 = 2^(n(n-1)/2) A071303) for n <= 9.
  (Scout's proof that chi is trivial in general: chi is a homomorphism O_n(Z/4) -> Z/2 trivial on the kernel; G_n is generated
  by permutation matrices and reflections x -> x + (x.u)u with wt(u) = 6, whose lift I+J_6 satisfies (I+J)(I+J)^T = I + 8J.)
- groupcheck.py: |G_n| equals classical group orders for n = 1..60: n odd: |O^eps_{n-1}(2)| (eps=+ iff n = +-1 mod 8);
  n = 2 mod 4: 2|Sp_{n-2}(2)|; n = 0 mod 4: 2^(n-2)|O^eps_{n-2}(2)| (eps=+ iff n = 0 mod 8).
- witt9.py: |O_n(Z/9)| = Prod_{j<=n} #{v in (Z/9)^j: v.v = 1} (Witt, exact DP over coordinates) equals
  3^(n(n-1)/2)|O_n(F_3)| for n = 1..30 (same for Z/3), an independent check of A071307.
- direct.c: direct row-backtracking counts of O_n(Z/m) reproduce all formula values for m=4 (n<=5), 8 (n<=4), 9 (n<=4), 12 (n<=4).
