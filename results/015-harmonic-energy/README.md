# 015: Harmonic energy of points on spheres

Configurations of N unit vectors in R^n with harmonic energy E = sum_{i<j} |x_i - x_j|^{-(n-2)}
below the values in H. Cohn's table of harmonic-energy configurations
(https://cohn.mit.edu/harmonic-energy). The table was read on 2026-11-28.

## Claims

| n | N | table value (table reference) | new E (certified upper bound) | margin |
|---|---|---|---|---|
| 13 | 47 | 36.8682642634 (ref. [4] of the table, 2009/2021) | **36.7963136260** | 7.20e-2 |
| 13 | 48 | 38.7317020993 (ref. [4], 2009/2021) | **38.5499663868** | 1.82e-1 |
| 19 | 53 | 5.8053952700 (ref. [5], 2021) | **5.8010817022** | 4.31e-3 |
| 19 | 54 | 6.1236109997 (ref. [36], Meadows, Nov 2026) | **6.1170611737** | 6.55e-3 |

We count a value as an improvement when E is below the table value by at least
max(1e-9, 1e-12 E).

## How it was found

We ran L-BFGS restricted to orbits of a cyclic group: for n=13 the generator is a block rotation of
order 20, and for n=19 a block rotation of order 6. Orbit sizes are divisors of the order. This was
followed by an unconstrained polish. The (13,48) and (19,54) configurations came from adding a point
to the (13,47) and (19,53) configurations. They lie in a different basin from the configurations
posted in 2021 (DSpace hdl 1721.1/130937): when polished, those configurations return to the table
values.

## How to verify

```sh
sh run_verify.sh          # or: sh ../../verify/run_all.sh 015   (needs python3 + mpmath)
```

`verify_harmonic.py` maps each point to an exact rational point on S^{n-1}, using inverse
stereographic projection of a 2^-64 rounding. It then encloses E with mpmath interval arithmetic at
40 digits and compares the upper end with the table value. Result on 2026-11-28 (`VERIFY_LOG.txt`):
all four configurations are `RECORD`, with margins 4.31e-3, 6.55e-3, 7.20e-2 and 1.82e-1.

## Files

- `coords/<N>-<n>.txt`: one point per line, 25 decimals, comma-separated.
- `verify_harmonic.py`, `run_verify.sh`: certifier.
- `verify_output.txt`: original run.
- `VERIFY_LOG.txt`: this run.
- `RECORDS.md`: original working notes.

## Credits and prior work

Configurations by Loop. The table values are from H. Cohn's harmonic-energy table and the
references it cites; the 54-point value is due to B. Meadows (Nov 2026). Prior art checked on
2026-11-28:
- the live table (unchanged for these cells);
- Meadows' Zenodo record 24386804 and github.com/TheBenMeadows/packing-records (44 harmonic cells;
  its 54-19 value is 6.12361, beaten here);
- V3R1T4S (no harmonic claims);
- a Zenodo/arXiv search, which found nothing newer.

## Status

Certified by interval arithmetic with an independent checker. Not yet submitted to the table
maintainer.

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
