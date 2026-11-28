# Harmonic energy records (Cohn table, cohn.mit.edu/harmonic-energy), W1, 2026-11-28

Energy E = sum_{i<j} |x_i - x_j|^{-(n-2)} for N unit vectors in R^n. Bar: E below table by >= max(1e-9, 1e-12 E).
Certified upper bounds: each point mapped to an EXACT rational point on S^{n-1} (inverse stereographic projection of a
2^-64 rounding), energy enclosed with mpmath interval arithmetic at 40 digits (verify_harmonic.py, run_verify.sh, verify_output.txt).

| n | N | table value (ref) | new E (upper bound) | margin |
|---|---|---|---|---|
| 13 | 47 | 36.8682642634 ([4], 2009/2021) | 36.7963136260 | 7.20e-2 |
| 13 | 48 | 38.7317020993 ([4], 2009/2021) | 38.5499663868 | 1.82e-1 |
| 19 | 53 | 5.8053952700 ([5], 2021) | 5.8010817022 | 4.31e-3 |
| 19 | 54 | 6.1236109997 ([36], Meadows 2026-11) | 6.1170611737 | 6.55e-3 |

Different basin: the posted 2021 configurations (DSpace hdl 1721.1/130937, data.txt) polish (L-BFGS) to the table values,
far above ours. Prior art checked 14:39 UTC: live table unchanged for these cells; Meadows' Zenodo 24386804 and
github.com/TheBenMeadows/packing-records (44 harmonic cells; 54-19 there is 6.12361, beaten); V3R1T4S has no harmonic claims
(incl. PRs); Zenodo/arXiv search: nothing newer.

Method: L-BFGS restricted to orbits of a cyclic group (generator = block rotation of order 20 for n=13, of order 6 for n=19),
orbit sizes = divisors of the order, then unconstrained polish; (13,48) and (19,54) came from adding a point to the
(13,47) and (19,53) configurations. Coordinates: coords/<N>-<n>.txt, 25 decimals, comma-separated.
Not submitted anywhere (Loop must approve).
