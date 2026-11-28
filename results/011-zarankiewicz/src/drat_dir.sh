#!/bin/bash
# usage: drat_dir.sh DIR ; checks every X.cnf with X.drat in DIR, writes DIR/drat_check.txt
cd "$1"; : > drat_check.txt
for f in *.drat; do b=${f%.drat}; r=$(nice -n 15 /home/user/work/zarankiewicz/ext/drat-trim/drat-trim $b.cnf $b.drat 2>&1 | tr -d '\r' | grep -E "^s " | head -1); echo "$b $r" >> drat_check.txt; done
echo "$1: $(wc -l < drat_check.txt) proofs; $(grep -c 's VERIFIED' drat_check.txt) VERIFIED"
