#!/usr/bin/env python3
"""Independent re-check of every saved Green-Tao witness against the definition
(Kullmann, arXiv:1004.0653, Sec. 5).

grt(2^m; k_1,...,k_r): colour the first n primes with r "real" colours of AP targets
k_1..k_r plus m "wildcard" colours of target 2. A wildcard class may hold at most one
prime, so up to m primes are deleted; every remaining prime gets a real colour i and
no colour-i class may contain a k_i-term arithmetic progression of primes.

Checked files (paths relative to this family's folder):
  results/primes_m<m>_<k1>[_<k2>...]_N<N>/witness_N<N-1>.txt  {"set": [...], "colour": [...]}
      colour -1 = wildcard (deleted), 0..r-1 = real colour. Witness for grt >= N.
  results/lower_primes_m<m>_<k1>_<k2>_n<n>/witness.json      same format, witness for grt >= n+1.
  results/transv_k<k>_m<m>_N<N>/witness_N<N-1>.txt            {"n","k","deleted"}: the
      transversal case grt_{m+1}(2^m, k): deleting the listed <= m primes from the first
      N-1 primes leaves no k-term AP.
Also reports which per-value DRAT logs (drat_check.txt) end with "s VERIFIED".
Uses only the Python standard library; does not import anything from src/.
"""
import glob, json, os, re, sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def first_primes(n):
    """First n primes by trial division (independent of src/gen.py)."""
    out, c = [], 2
    while len(out) < n:
        if all(c % p for p in out if p * p <= c):
            out.append(c)
        c += 1
    return out


def has_kap(cls, k):
    """True iff the set cls (of primes) contains a k-term AP (k >= 2)."""
    s = sorted(cls)
    ss = set(s)
    if k <= 1:
        return len(s) > 0
    for i, a in enumerate(s):
        for b in s[i + 1:]:
            d = b - a
            if a + (k - 1) * d > s[-1]:
                break
            if all(a + j * d in ss for j in range(2, k)):
                return True
    return False


def check_colouring(path, m, ks, n):
    w = json.load(open(path))
    S, col = w["set"], w["colour"]
    errs = []
    if len(S) != n:
        errs.append(f"set has {len(S)} elements, expected {n}")
    if S != first_primes(len(S)):
        errs.append("set is not the first primes")
    if len(col) != len(S):
        errs.append("colour length mismatch")
    r = len(ks)
    bad = [c for c in col if not (c == -1 or 0 <= c < r)]
    if bad:
        errs.append(f"invalid colours {sorted(set(bad))}")
    nw = sum(1 for c in col if c == -1)
    if nw > m:
        errs.append(f"{nw} wildcards > m={m}")
    for c, k in enumerate(ks):
        cls = [S[i] for i in range(len(S)) if col[i] == c]
        if has_kap(cls, k):
            errs.append(f"colour {c} contains a {k}-AP")
    return errs, f"n={len(S)} wildcards={nw}/{m}"


def check_transversal(path, m, k, n):
    w = json.load(open(path))
    errs = []
    if w.get("n") != n or w.get("k") != k:
        errs.append(f"header n={w.get('n')} k={w.get('k')} != n={n} k={k}")
    P = first_primes(n)
    D = set(w["deleted"])
    if not D <= set(P):
        errs.append("deleted set not inside first n primes")
    if len(D) > m:
        errs.append(f"{len(D)} deleted > m={m}")
    if has_kap(set(P) - D, k):
        errs.append(f"remaining primes contain a {k}-AP")
    return errs, f"n={n} deleted={len(D)}/{m}"


def main():
    os.chdir(HERE)
    fails = 0
    total = 0
    rows = []
    for d in sorted(glob.glob("results/*/")):
        tag = os.path.basename(d.rstrip("/"))
        mo = re.fullmatch(r"primes_m(\d+)_([\d_]+)_N(\d+)", tag)
        ml = re.fullmatch(r"lower_primes_m(\d+)_([\d_]+)_n(\d+)", tag)
        mt = re.fullmatch(r"transv_k(\d+)_m(\d+)_N(\d+)", tag)
        if mo:
            m, ks, N = int(mo[1]), list(map(int, mo[2].split("_"))), int(mo[3])
            f = f"{d}witness_N{N-1}.txt"
            errs, info = check_colouring(f, m, ks, N - 1)
            claim = f"grt(2^{m};{','.join(map(str, ks))}) >= {N}"
        elif ml:
            m, ks, n = int(ml[1]), list(map(int, ml[2].split("_"))), int(ml[3])
            f = f"{d}witness.json"
            errs, info = check_colouring(f, m, ks, n)
            claim = f"grt(2^{m};{','.join(map(str, ks))}) >= {n+1}"
        elif mt:
            k, m, N = int(mt[1]), int(mt[2]), int(mt[3])
            f = f"{d}witness_N{N-1}.txt"
            errs, info = check_transversal(f, m, k, N - 1)
            claim = f"transversal k={k} m={m}: grt >= {N}"
        else:
            continue
        total += 1
        dl = f"{d}drat_check.txt"
        if os.path.exists(dl):
            drat = "DRAT s VERIFIED" if "s VERIFIED" in open(dl).read() else "DRAT log present, NOT verified"
        else:
            drat = "no DRAT log"
        st = "OK  " if not errs else "FAIL"
        if errs:
            fails += 1
        print(f"{st} {claim:40s} {info:24s} {drat}" + ("" if not errs else "  " + "; ".join(errs)))
    for f in sorted(glob.glob("results/transv_k*_certcomp/summary.json")):
        s = json.load(open(f))
        nj = len(s["jumps"])
        okj = sum(1 for j in s["jumps"] if j.get("pass") and j.get("lower_ok") and j.get("drat_all"))
        print(f"INFO {f}: k={s['k']} {okj}/{nj} jumps recorded pass (component DRAT log summary, "
              f"not re-checked here), all_pass={s.get('all_pass')}")
    # Transversal tables for k=3,4 (rows "n t p_1 ... p_t"): each listed set must hit every
    # k-AP among the first n primes. This certifies tau_k(n) <= t, i.e. the LOWER bound
    # grt_{t+1}(2^t, k) > n for the MaxSAT-only values; optimality of t is NOT checked.
    for k in (3, 4):
        f = f"runs/transv_k{k}.txt"
        if not os.path.exists(f):
            continue
        rows_ok = rows_n = 0
        for line in open(f):
            a = list(map(int, line.split()))
            if not a:
                continue
            n, t, D = a[0], a[1], set(a[2:])
            P = first_primes(n)
            rows_n += 1
            if len(D) == t and D <= set(P) and not has_kap(set(P) - D, k):
                rows_ok += 1
            else:
                fails += 1
                print(f"FAIL {f} row n={n}: listed set is not a k-AP transversal of size {t}")
        total += rows_n
        print(f"{'OK  ' if rows_ok == rows_n else 'FAIL'} {f}: {rows_ok}/{rows_n} transversals valid "
              f"(upper bounds on tau_{k}(n); lower bounds only for grt)")
    print(f"{total} witnesses checked, {fails} failures")
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
