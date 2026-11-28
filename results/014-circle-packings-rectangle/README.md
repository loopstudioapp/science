# 014: Equal circles in a rectangle of variable aspect ratio (Packomania crc_var)

Packings of N equal circles in a rectangle whose aspect ratio is free. The goal is to maximise the
density, which is the circles' total area over the rectangle's area. We give four packings that are
denser than the records in E. Specht's Packomania table "circles in rectangles with variable aspect
ratio" (https://www.packomania.com/crc_var/crc.html; the page was last updated 10 Dec 2011). We
checked the table and its pending-requests page, which has no crc_var entries, on 2026-11-28.

## Claims

| N | previous record density | new density (lower bound) | gain | certificate |
|---|---|---|---|---|
| 393 | 0.877454666747 | **0.878083381626** | +6.29e-4 | `crcvar_N393.txt` |
| 411 | 0.879345528105 | **0.879525338066** | +1.80e-4 | `crcvar_N411.txt` |
| 421 | 0.879521458213 | **0.879529624559** | +8.17e-6 | `crcvar_N421.txt` |
| 453 | 0.879919886579 | **0.880086875582** | +1.67e-4 | `crcvar_N453.txt` |

## How it was found

Each packing was made by **deleting one circle from the Packomania record configuration for N+1
circles**, that is, for N = 394, 412, 422 and 454. We then re-optimised the centres, the radius and
the rectangle height with an LP trust-region method. These packings are therefore derived from the
N+1 record holders' configurations. We also ran screens deleting one or two circles for every other
N in 2..500, and free multistart runs for N = 10..66. None of them beat a record.

## How to verify

```sh
python3 verify.py crcvar_N*.txt        # or: sh ../../verify/run_all.sh 014
```

Certificate format: the header gives the radius R and the height H as integers in units of 2^-64,
and the rectangle is [-2^63, 2^63] x [-H/2, H/2]. Each further line gives the integer centre (x, y)
of one circle. `verify.py` uses exact integer arithmetic to check that every circle lies inside the
rectangle and that every pair of circles has squared centre distance >= 4R^2. It then prints the
density, computed with 50-digit decimals.

Result on 2026-11-28 (`VERIFY_LOG.txt`): all four files are `valid`. The densities are
0.878083381626972, 0.879525338066021, 0.879529624559674 and 0.880086875582465, with gains as in the
table.

## Files

- `crcvar_N393.txt`, `crcvar_N411.txt`, `crcvar_N421.txt`, `crcvar_N453.txt`: certificates.
- `verify.py`: exact checker.
- `RECORDS.md`: original working notes.
- `VERIFY_LOG.txt`: checker output.

## Credits and prior work

Packings by Loop, obtained from the N+1 record configurations on Packomania, which is maintained by
Eckard Specht. Credit for those configurations goes to the authors that Packomania lists for
N = 394, 412, 422 and 454. Prior art checked on 2026-11-28: the live table, the Packomania pending
list, public packing-record repositories (V3R1T4S, TheBenMeadows/packing-records) and a web search.
None of them had crc_var improvements.

## Status

Checked by an exact independent checker. Not yet submitted to Packomania.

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
