#!/bin/bash
# verify2.sh k resultsfile : for each n, method-2 SAT at a(n) and UNSAT at a(n)+1
k=$1; f=$2
grep "^k=$k " $f | while read line; do
  n=$(echo "$line" | sed 's/.* n=\([0-9]*\) .*/\1/'); a=$(echo "$line" | sed 's/.* a=\([0-9]*\) .*/\1/')
  timeout 2400 nice -n 10 python3 sf_sat2.py $k $n $a
  timeout 2400 nice -n 10 python3 sf_sat2.py $k $n $((a+1))
done
