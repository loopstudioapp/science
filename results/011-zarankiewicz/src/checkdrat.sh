#!/bin/bash
cd /home/user/work/zarankiewicz/runs
for d in "$@"; do
  r=$(nice -n 10 ../ext/drat-trim/drat-trim $d.cnf $d.drat -t 20000 2>&1 | tail -3 | tr '\n' ' ')
  echo "$d: $r"
done
