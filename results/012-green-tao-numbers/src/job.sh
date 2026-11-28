#!/bin/bash
# job.sh kind m n0 k1 k2 ... : scan n = n0, n0+1, ... until UNSAT (cadical), then certify (kissat witness at N-1 + DRAT at N).
# Logs: /mnt/project-files/arith-ramsey/runs/<tag>.log ; certificate summary copied to results/.
W=/mnt/project-files/arith-ramsey; SRC=$W/src; T=/tmp/claude-0/s/tools
CAD=$T/cadical/build/cadical; KIS=$T/kissat/build/kissat
kind=$1; m=$2; n=$3; shift 3; ks="$*"; tag=$(echo "$kind m$m $ks"|tr ' ' '_')
L=$W/runs/$tag.log; mkdir -p /tmp/claude-0/s/gt/work
echo "$(date -u +%H:%M) START $tag n0=$n host=$(hostname)" >> $L
while true; do
  f=/tmp/claude-0/s/gt/work/$tag.cnf
  python3 $SRC/gen.py $kind $n $m $ks > $f
  s=$(date +%s)
  r=$($KIS -q $f | grep "^s")
  echo "$(date -u +%H:%M) $tag n=$n $r $(( $(date +%s)-s ))s" >> $L
  [[ "$r" == *UNSAT* ]] && break
  [[ -z "$r" ]] && { echo "ERROR no answer" >> $L; exit 1; }
  n=$((n+1))
done
python3 $SRC/certify.py $kind $n $m $ks >> $L 2>&1
cp -r /tmp/claude-0/s/gt/results/${tag}_N$n $W/results/ 2>/dev/null
echo "$(date -u +%H:%M) DONE $tag value=$n" >> $L
