# 016: Median selection networks

Nine comparator networks that output the median of n inputs on wire (n-1)/2. Each gives a new
(size, depth) point that is not dominated by Bert Dobbelaere's list "Smallest and fastest median
selection networks" (https://bertdobbelaere.github.io/median_networks.html). The live list was
checked on 2026-11-28.

## Claims

| inputs n | listed at the same depth (comparators, depth) | new (comparators, depth) | file |
|---|---|---|---|
| 27 | (102, 14) | **(101, 14)** | `networks/median_27_101_14.txt` |
| 29 | (118, 14) | **(116, 14)** | `networks/median_29_116_14.txt` |
| 31 | (128, 14) | **(127, 14)** | `networks/median_31_127_14.txt` |
| 49 | (265, 19) | **(257, 19)** | `networks/median_49_257_19.txt` |
| 51 | (282, 19) | **(268, 19)** | `networks/median_51_268_19.txt` |
| 53 | (296, 19) | **(287, 19)** | `networks/median_53_287_19.txt` |
| 55 | (315, 19) | **(299, 19)** | `networks/median_55_299_19.txt` |
| 57 | none at depth 19 (minimum listed depth 20) | **(311, 19)** | `networks/median_57_311_19.txt` |
| 59 | none at depth 19 (minimum listed depth 20) | **(322, 19)** | `networks/median_59_322_19.txt` |

Networks are written as layers of comparators `(a,b)` with a < b, where the minimum goes to a.
They are applied left to right. The median is output on wire (n-1)/2.

## How it was found

- n = 27, 29, 31: local search seeded from the networks on the list.
- n = 49 to 59: we trimmed the newest depth-19 sorting networks (posted 20-25 Nov 2026). We fixed
  0 to 2 inputs to -infinity and pruned the network down to the cone of the median output.

## How to verify

```sh
sh ../../verify/run_all.sh 016
# or by hand:
cc -O2 -fopenmp -o sncheck checkers/sncheck.c -lm
cc -O2 -o nwcheck checkers/nwcheck.c
./sncheck networks/median_59_322_19.txt partitions/median_59_322_19.part 59 median
{ echo 27; cat networks/median_27_101_14.txt; } | ./nwcheck -m 13
```

The repository has two checkers, written separately. Both are exact and both rely on the 0-1
principle.
- `checkers/sncheck.c` (block-prefix reduction). It computes the exact output set of each wire
  block's prefix by brute force, then pushes the product of those sets through the rest of the
  network bit-parallel. Usage: `sncheck <net> <partition> <n> median`. The partition only affects
  speed, not soundness: sncheck works out the prefix itself. The partitions in `partitions/` were
  made by `checkers/plan.py <net> <n>`.
- `checkers/nwcheck.c`: tracks exact reachable pattern sets per connected wire component. Usage:
  `nwcheck -m <wire>`, with n as the first token on stdin.

Result on 2026-11-28 (`VERIFY_LOG.txt`):
- sncheck reports OK for all 9 networks.
- nwcheck reports OK for n = 27, 29, 31, 49 and 51. For 53, 55, 57 and 59 it stops with "UNDECIDED:
  pattern set exceeded limit" (its memory budget). This is not a failure. An earlier run with a
  larger budget decided n=53 as OK.
- The comparator counts and depths match the claimed values for all 9 networks.
- Negative test: we deleted comparator #5, #60 or #100 from the n=27 and n=59 networks. In all 6
  cases sncheck answers `FAIL: not a sorting network`.

## Files

- `networks/`: the 9 networks.
- `partitions/`: wire partitions used by sncheck.
- `checkers/`: `sncheck.c`, `nwcheck.c`, `plan.py`.
- `VERIFY_LOG.txt`: checker output.

## Credits and prior work

Networks found by Loop. The comparison values are from Bert Dobbelaere's median network list and
SorterHunter. The n = 49 to 59 networks are derived from the depth-19 sorting networks recently
added to that list, so credit is due to the authors of those sorting networks.

Prior art checked on 2026-11-28:
- the live list;
- the SorterHunter repository (master as of 2026-11-25) and its open pull requests;
- the bertdobbelaere.github.io repository;
- Zenodo record 23677066 (Ozdemir, 2026-10-27: 49 inputs with 264 comparators at depth 19, and
  51 inputs with 281 at depth 19; both are beaten here);
- other public sorting-network repositories.

## Status

Checked by two independent checkers (all 9 by sncheck, and 5 of the 9 by nwcheck). Not yet
submitted to the list.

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
