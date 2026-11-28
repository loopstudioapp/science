#!/bin/sh
# Re-run the independent checkers on every claimed witness in this repository.
# Needs: python3 (numpy, mpmath), a C compiler (cc). Lean builds are separate: see lean/README.md.
# Usage: sh verify/run_all.sh [family-number ...]   e.g.  sh verify/run_all.sh 001 005
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT/results"
TMP=$(mktemp -d); FAIL=0
want() { [ $# -eq 0 ] && return 0; for a in $ARGS; do [ "$a" = "$1" ] && return 0; done; return 1; }
ARGS="$*"; [ -z "$ARGS" ] && ARGS="001 002 003 004 005 006 007 008 009 010 011 012 014 015 016 017"
run() { echo "+ $*"; "$@" || { echo "!! FAILED: $*"; FAIL=$((FAIL+1)); }; }

if want 001; then cd 001-linear-codes
  while IFS="	" read -r q n k d file rest; do case $q in \#*|q) continue;; esac
    out=$(python3 checkers/verify.py $q generators/$file)
    echo "$out" | grep -q "^\[$n,$k,$d\]_$q" && echo "OK [$n,$k,$d]_$q" || { echo "$out" | head -3; echo "!! check [$n,$k,$d]_$q"; FAIL=$((FAIL+1)); }
  done < claims.tsv; cd ..; fi

if want 002; then cd 002-constant-weight-codes
  while IFS='	' read -r n d w size file rest; do case $n in \#*|n) continue;; esac
    if [ "$d" = 4 ]; then set -- python3 checkers/vcw4.py codes/$file $n $w; else set -- python3 checkers/vcw.py codes/$file $n $d $w; fi
    echo "+ $*"; o=$("$@"); s=$?; echo "$o"
    case "$o" in *" size=$size "*OK) ;; *) echo "!! FAILED (exit $s, want size=$size): $*"; FAIL=$((FAIL+1));; esac
  done < claims.tsv; cd ..; fi

if want 003; then cd 003-mixed-binary-ternary-codes
  run python3 checkers/verify_code.py codes/N_5_9_7__78.txt 2x5,3x9 7 78
  run python3 checkers/verify_code.py codes/N_4_10_7__89.txt 2x4,3x10 7 89
  run python3 checkers/verify_code.py codes/N_5_8_7__40.txt 2x5,3x8 7 40
  cd ..; fi

if want 004; then cd 004-complex-line-packings; run python3 checkers/coherence.py claims.tsv; cd ..; fi

if want 005; then cd 005-biregular-cages; cc -O2 -o $TMP/bireg checkers/bireg.c
  while IFS='	' read -r r m g old new file rest; do case $r in r) continue;; esac
    gzip -dc $file > $TMP/g.el; o=$($TMP/bireg $TMP/g.el $r $m $g); case "$o" in *"n=$new "*PASS*) echo "OK $file $o";; *) echo "!! $file $o"; FAIL=$((FAIL+1));; esac
  done < claims.tsv; echo "005 done"; cd ..; fi

if want 006; then cd 006-girth-extremal-graphs
  while IFS='	' read -r g n old src new file; do case $g in girth*) continue;; esac
    o=$(python3 checkers/check_independent.py $file); set -- $o
    [ "$2" = "$n" ] && [ "$3" -ge "$new" ] && [ "$4" -ge "$g" ] && echo "OK $o" || { echo "!! $file $o"; FAIL=$((FAIL+1)); }
  done < claims.tsv; echo "006 done"; cd ..; fi

if want 007; then cd 007-edge-girth-regular-graphs; run python3 checkers/verify_records.py; cd ..; fi

if want 008; then cd 008-rectilinear-crossing-number; cc -O2 -o $TMP/rcn checkers/check_bruteforce.c
  for f in point-sets/*.txt; do run $TMP/rcn $f; done; cd ..; fi

if want 009; then cd 009-mixed-graphs; run python3 checkers/verify_k8_n80.py; run python3 checkers/verify_bip_k8_n64.py; cd ..; fi

if want 010; then cd 010-cages-without-long-cycles
  run python3 checkers/check_nog1.py graphs/k4_g9_nog10_n708.el 4 9
  run python3 checkers/check_nog1.py graphs/k3_g17_nog18_n5282.el 3 17; cd ..; fi

if want 011; then cd 011-zarankiewicz; run python3 checkers/check_witness.py results/*.txt; cd ..; fi

if want 012; then cd 012-green-tao-numbers; run python3 checkers/check_witnesses.py; cd ..; fi

# verify.py / run_verify.sh print a verdict per file and always exit 0, so grep the verdicts.
if want 014; then cd 014-circle-packings-rectangle; o=$(python3 verify.py crcvar_N*.txt); echo "$o"
  [ $(echo "$o" | grep -c ' valid ') -eq 4 ] && ! echo "$o" | grep -q INVALID || { echo "!! 014 check failed"; FAIL=$((FAIL+1)); }; cd ..; fi
if want 015; then o=$(sh 015-harmonic-energy/run_verify.sh); echo "$o"
  [ $(echo "$o" | grep -c -- '->  RECORD') -eq 4 ] || { echo "!! 015 check failed"; FAIL=$((FAIL+1)); }; fi

# sncheck needs a wire partition (partitions/*.part, made by checkers/plan.py; its soundness does not matter,
# sncheck derives the prefix itself). nwcheck (independent code) decides n<=51 within its memory limit.
if want 016; then cd 016-median-networks; cc -O2 -fopenmp -o $TMP/sn checkers/sncheck.c -lm; cc -O2 -o $TMP/nw checkers/nwcheck.c
  for f in networks/*.txt; do b=$(basename $f .txt); n=$(echo $b | cut -d_ -f2)
    run $TMP/sn $f partitions/$b.part $n median 2>/dev/null; done
  for f in networks/median_27_101_14.txt networks/median_29_116_14.txt networks/median_31_127_14.txt networks/median_49_257_19.txt networks/median_51_268_19.txt; do
    n=$(basename $f | cut -d_ -f2); o=$({ echo $n; cat $f; } | $TMP/nw -m $(( (n-1)/2 ))); echo "$o"
    echo "$o" | grep -q '^OK' || { echo "!! nwcheck $f"; FAIL=$((FAIL+1)); }; done; cd ..; fi

# check.py / check2.py print GOOD/BAD and always exit 0, so grep the verdict.
if want 017; then cd 017-ramsey-book-graphs
  for spec in "B4-B10_n27.txt B:4 B:10" "K3_5-K2_3_n16.txt Kst:3,5 Kst:2,3" "K2_6-K1_6_n14.txt Kst:2,6 Kst:1,6" \
              "K2_9-K2_5_n24.txt Kst:2,9 Kst:2,5" "K2_9-K2_6_n26.txt Kst:2,9 Kst:2,6" "K2_9-K2_7_n28.txt Kst:2,9 Kst:2,7"; do
    set -- $spec; for c in check2.py check.py; do o=$(python3 checkers/$c witness/$1 $2 $3); echo "$c $*: $o"
      echo "$o" | grep -q GOOD || { echo "!! $c $*"; FAIL=$((FAIL+1)); }; done; done; cd ..; fi

rm -rf "$TMP"; echo "failures: $FAIL"; [ $FAIL -eq 0 ]
