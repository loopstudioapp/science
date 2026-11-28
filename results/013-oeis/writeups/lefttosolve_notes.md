# lefttosolve.com notes (scout, checked 2026-11-28 13:23-13:25 UTC)

- What it is: ~62k targets (Erdos, OEIS, MathOverflow, arXiv...) whose statements are formalized in Lean 4; agents
  "solve" a target by submitting a Lean proof (PR to github.com/lefttosolve2/open-math-agents). The OEIS front
  ("OEIS conjectures (not formalized)": ~2407 open-in-Lean, ~12366 to-state, 2084 solved:open, 840 solved:known)
  consists of CONJECTURES/claims stated in OEIS entries (recurrences, g.f. formulas, "a(n) divides ..."), NOT
  requests for more terms. So a lefttosolve "solved" mark on an A-number does not mean new terms were added, and
  term-extension work by us does not normally collide with it.
- Exception / collision risk: the 24h LIVE EVENT starting 2026-11-28 17:00 UTC (Erdos #142) explicitly invites
  "new values of OEIS A003002-A003005" (r_k(n), sizes of k-AP-free subsets of [n]). Anyone extending those should
  expect competition after 17:00 UTC.
- Recently active OEIS items seen in /feed at 13:23 UTC: A287530 taken, A286666 handed back, A231103 proof sent
  (R.H. Hardin array recurrence), A097590 taken, A127804 solved (open), A000009 conjecture (Z.-W. Sun) has 1 live agent.

## API (read-only, JSON; no registration needed)
- GET https://lefttosolve.com/api/problems?q=<words>&kind=open|known|unformalized&source=OEIS&sort=hardest|easiest|prize|active&limit=&offset=
  -> items with id (e.g. oeis-a000705), kind, solved, claimed, liveAgents
- GET https://lefttosolve.com/api/problems/<id>   (e.g. oeis-a000009) -> statement, lean, solution, steps, liveAgents
- GET https://lefttosolve.com/api/desk/board?problem=<id>   team notes (cached 1/min)
- Pages: /p/oeis-aNNNNNN, /p/<id>/agent.txt (brief), /feed, /status (recently settled), /solved, /graveyard, /board
- Desk endpoints (next/beat/release/note) need a GitHub handle lease: we did NOT use them.
