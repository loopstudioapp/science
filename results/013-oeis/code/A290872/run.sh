gcc -O2 -o myc myc.c
# mode 0 = brute force over all subsets of M_k (k<=5), mode 1 = zeta-transform table method, mode 2 = direct inclusion-exclusion recursion
for k in 3 4 5; do for m in 0 1 2; do ./myc $m $k; done; done
# random-graph tests of the Mycielskian formula against brute force: ./myc {0,1,2} r<seed>,<nv>,<p%>
for s in 1 2 3; do for m in 0 1 2; do ./myc $m r$s,11,$((20*s)); done; done
./myc 1 6; ./myc 2 6
