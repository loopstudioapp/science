# Abandoned / incomplete targets (geomA)
- A235458 (7 points, no 3 collinear, mod D4): a(15) needs a raw count of about 3.1e12 7-sets (A194192(15) = 3109294280324 is published). Fixed counts for n=15 are done and agree in 3 implementations (0,0,0,1633618,1633618,1944992,1944992), so a(15) = (3109294280324 + 7157220)/8 = 388662679693 IF Hardin's raw value holds. The in-house backtracking check (about 15 CPU-min) was killed by the 14:17 container restart and then by the project stop. UNVERIFIED (single external raw source).
- A234354 (6 points, triangular grid, mod D3): run for n>=18 relaunched after the restart, not finished by the stop. Known terms n=4..17 reproduced.
- A235457 beyond n=15, and A235456 backtracking cross-check for n=25..30: cut by the stop.
- A240443, A271906 (extremal no-square / no-right-isosceles sets): skipped as long shots (needs UNSAT proofs on 121-144 vars with weak cardinality structure).
