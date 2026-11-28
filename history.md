# History

Corrections and withdrawals will be recorded here. Earlier versions stay available through the GitHub releases and their Zenodo DOIs.

## November 28, 2026: version 1.1

**Documentation and verification**

- Added a `README.md` to every result folder, covering the claims table, previous values and sources, methods, verification commands, credits and citation.
- Added a `VERIFY_LOG.txt` to every result folder. All checkers were re-run on the published files, and every claim passed.
- New standalone checkers: 004 (all-pairs coherence, 40 digits), 007 (direct edge-list check), 010 (no (g+1)-cycles), 011 (Zarankiewicz witnesses), 012 (Green–Tao colourings and transversals), 013 (spot checks), and 016 (block partitions for `sncheck`).
- 005: added the 130 construction recipes that name each seed graph's source.
- 007: removed a superseded 84-vertex (4,6,2) record from `verify_records.py`. The claim is the 69-vertex graph.
- 012: the MaxSAT-only k=4 transversal terms are m = 22..50, not 22..54.
- `verify/run_all.sh` fixes for 002, 014, 015, 016 and 017.
- Zenodo DOI badge and citation (concept DOI 10.5281/zenodo.24630884; v1.0 is 10.5281/zenodo.24630885).
- Removed an internal scouting note from 013.

## November 28, 2026: version 1.0

**First release**

This release has 17 result families from searches run on 27–28 November 2026. Previous best values were re-checked that day against the live tables and the pending submissions. See the [README](README.md) for the summary and the list of unconfirmed items.

**Left out on purpose**

- Results we found had already been claimed by others: R(K₂,₈,K₂,₅), the bipartite degree-diameter records, 24 complex line packings, and several OEIS extensions.
- The K₁₆ n6-decomposition non-existence, because only one search was run.
- Partial results on Erdős problems.
