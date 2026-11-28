#!/bin/sh
# saverec.sh srcfile n d w size old method
R=/mnt/project-files/cw-cov-1128/results; f=$R/cwloc_Andw_$2_$3_$4_$5.txt
{ echo "# A($2,$3,$4) >= $5, binary constant weight code n=$2 d=$3 w=$4, $5 words"; echo "# method: $7"; echo "# found $(date -u +%FT%H:%MZ) by cwloc"; echo "# live table value at check (aeb.win.tue.nl/codes/Andw.html fetched 2026-11-28 14:24 UTC, identical to 13:19 snapshot): $6"; echo "# format: support sets, 0-based coordinates"; grep -v '^#' $1; } > $f
{ python3 /mnt/project-files/cw-cov-1128/verify/vcw.py $f $2 $3 $4; python3 /home/user/cwloc/bin/mycheck.py $f $2 $3 $4; } > $f.verify.txt
cat $f.verify.txt
echo "$(date -u +%FT%H:%MZ) | Andw | A($2,$3,$4) | $5 | $6 | cwloc | results/cwloc_Andw_$2_$3_$4_$5.txt" >> $R/RECORDS.txt
