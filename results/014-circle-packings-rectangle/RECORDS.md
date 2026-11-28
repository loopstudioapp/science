# Packomania crc_var: equal circles in a rectangle with variable aspect ratio (maximise density)
Table: https://www.packomania.com/crc_var/crc.html (last update 10-Dec-2011; no crc_var entries in pending-requests.html, re-checked 2026-11-28 14:15 UTC).
Method: delete one circle from the N+1 record, then LP trust-region re-optimisation of centres, radius and height.
Certificates: crcvar_N*.txt (integer coordinates in units of 2^-64; width 2^64, height H, radius R). Check: python3 verify.py crcvar_N*.txt (exact integer arithmetic).

| N | old record | new density (lower bound) | gain |
|---|---|---|---|
| 393 | 0.877454666747 | 0.878083381626 | +6.29e-4 |
| 411 | 0.879345528105 | 0.879525338066 | +1.80e-4 |
| 453 | 0.879919886579 | 0.880086875582 | +1.67e-4 |
| 421 | 0.879521458213 | 0.879529624559 | +8.17e-6 |

Prior-art check 2026-11-28: live page, Packomania pending list, V3R1T4S (no crc_var entry), TheBenMeadows/packing-records (none), web search (no 2025-26 work). Not submitted.
Negative results: all other N in 2..500 (delete-one/two screens + free multistart N=10..66); Deeter roundest polyhedra (n=100..209 basin hopping, Thomson seeds at 400-500): no gains; Sloane hard-sphere clusters n=3 N<=~70 multistart: table reproduced, no gains.
