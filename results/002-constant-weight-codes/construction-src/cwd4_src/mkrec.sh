#!/bin/sh
# usage: mkrec.sh n w size old tag hexfile "method text"
n=$1; w=$2; sz=$3; old=$4; tag=$5; hex=$6; meth=$7
R=/mnt/project-files/cw-cov-1128/results; F=$R/cwd4_Andw_A${n}_4_${w}.txt; BIG=0; [ $sz -gt 60000 ] && BIG=1
curl -s -m 60 https://aeb.win.tue.nl/codes/Andw.html -o /tmp/andw_chk.html
live=$(python3 /home/user/cwd4/parse.py /tmp/andw_chk.html | awk -v n=$n '$1==n' | tr '|' '\n' | grep -o "w$w:[0-9]*" | cut -d: -f2)
{ echo "# A($n,4,$w) >= $sz (binary constant-weight code, n=$n, d=4, w=$w, $sz words)"; echo "# method: $meth"; echo "# time found: $(date -u +'%Y-%m-%d %H:%M UTC') ($tag)"; echo "# live table value at time of check: $live (aeb.win.tue.nl/codes/Andw.html fetched $(date -u +%H:%M) UTC); previous table value $old"; echo "# format: one codeword per line, 0/1 string, character i = coordinate i";
python3 -c "
import sys
n=$n
for l in open('$hex'):
  x=int(l,16); print(''.join('1' if x>>i&1 else '0' for i in range(n)))"; } > $F
if [ $BIG = 1 ]; then gzip -f $F; F0=$F; F=$F.gz; fi
V=$R/cwd4_Andw_A${n}_4_${w}.txt.verify.txt
/home/user/cwd4/verify/chk_sub $hex $n $w > $V
python3 /home/user/cwd4/verify/chk_nb.py $hex $n $w >> $V
NEED=3
if [ $BIG = 0 ]; then python3 /mnt/project-files/cw-cov-1128/verify/vcw.py $F $n 4 $w >> $V; else echo "vcw.py skipped (O(M^2) infeasible for M=$sz); two independent checkers above" >> $V; NEED=2; fi
cat $V
if [ "$live" -lt "$sz" ] && [ $(grep -c "> OK\|-> OK" $V) -ge $NEED ]; then
  echo "$(date -u +%Y-%m-%dT%H:%MZ) | Andw | A($n,4,$w) | $sz | $live | $tag | results/$(basename $F)" >> $R/RECORDS.txt; echo LOGGED live=$live
else echo "NOT LOGGED live=$live"; fi
