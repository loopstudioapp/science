#!/bin/bash
# seedrun.sh seed kind n m k1 k2 ... : one kissat run with a given seed on instance n, writing a DRAT proof;
# if UNSAT, checks it with drat-trim. Log: runs/seed_<tag>_n<n>.log. Kill your other seeds of the same instance when one finishes.
W=/mnt/project-files/arith-ramsey; T=/tmp/claude-0/s/tools; seed=$1; kind=$2; n=$3; m=$4; shift 4; ks="$*"
tag=$(echo "$kind m$m $ks"|tr ' ' '_'); L=$W/runs/seed_${tag}_n$n.log; D=/tmp/claude-0/s/seed/${tag}_n${n}_s$seed; mkdir -p $D
python3 $W/src/gen.py $kind $n $m $ks > $D/f.cnf
echo "$(date -u +%H:%M) START seed=$seed host=$(hostname)" >> $L
s=$(date +%s); r=$($T/kissat/build/kissat -q --seed=$seed --no-binary $D/f.cnf $D/p.drat | grep '^s')
echo "$(date -u +%H:%M) seed=$seed $r $(( $(date +%s)-s ))s" >> $L
if [[ "$r" == *UNSAT* ]]; then
  s=$(date +%s); q=$($T/drat-trim/drat-trim $D/f.cnf $D/p.drat -t 100000 | grep -E '^s ')
  echo "$(date -u +%H:%M) seed=$seed drat-trim: $q $(( $(date +%s)-s ))s" >> $L
  [[ "$q" == *VERIFIED* ]] && rm -f $D/p.drat
fi
