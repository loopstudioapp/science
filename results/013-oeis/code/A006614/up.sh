#!/bin/bash
# up.sh m n t e0 : increase e until UNSAT/timeout
m=$1; n=$2; t=$3; e=$4; TL=${5:-1800}
while true; do
  out=$(timeout $TL nice -n 10 python3 zar.py $m $n $t $e card)
  echo "$out" | head -1
  echo "$out" | grep -q " SAT" || break
  echo "$out" > wit_${m}_${n}_${t}_$e.txt
  e=$((e+1))
done
