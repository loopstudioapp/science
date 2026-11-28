#!/bin/bash
# verify2n.sh k resultsfile n1 n2 : method-2 SAT at a(n), UNSAT at a(n)+1 for n1<=n<=n2
k=$1; f=$2; n1=$3; n2=$4
grep "^k=$k " $f | while read line; do
  n=$(echo "$line" | sed 's/.* n=\([0-9]*\) .*/\1/'); a=$(echo "$line" | sed 's/.* a=\([0-9]*\) .*/\1/')
  [ $n -lt $n1 -o $n -gt $n2 ] && continue
  timeout 2400 nice -n 10 python3 sf_sat2.py $k $n $a
  timeout 2400 nice -n 10 python3 sf_sat2.py $k $n $((a+1))
done
