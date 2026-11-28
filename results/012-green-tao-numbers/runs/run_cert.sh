#!/bin/bash
# run_cert.sh k : certify every jump of runs/transv_k<k>.txt, 3 parallel
k=$1; W=/mnt/project-files/arith-ramsey; L=$W/runs/transv_cert_k$k.log
awk 'BEGIN{p=0}{if($2>p){print $2-1, $1; p=$2}}' $W/runs/transv_k$k.txt > /tmp/claude-0/s/jumps_k$k.txt
echo "$(date -u +%H:%M) START k=$k jumps=$(wc -l < /tmp/claude-0/s/jumps_k$k.txt)" >> $L
cat /tmp/claude-0/s/jumps_k$k.txt | xargs -P 3 -L 1 bash -c 'm=$0; N=$1; r=$(python3 -I /tmp/claude-0/s/certify_transv.py '$k' $N $m 2>&1 | tail -1); echo "m=$m N=$N $r" >> '$L'; cp -r /tmp/claude-0/s/gt/results/transv_k'$k'_m${m}_N$N '$W'/results/ 2>/dev/null'
echo "$(date -u +%H:%M) END k=$k pass=$(grep -c '"pass": true' $L) fail=$(grep -c '"pass": false' $L)" >> $L
