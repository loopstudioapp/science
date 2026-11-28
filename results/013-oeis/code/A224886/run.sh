# Method 1: nauty-based canonical augmentation (TT_5-free is hereditary)
gcc -O2 -o aug aug.c
echo '&@?' > lvl1.d6
for m in $(seq 1 13); do ./aug 5 < lvl$m.d6 | nauty-labelg -q | sort -u > lvl$((m+1)).d6; echo "$((m+1)) $(wc -l < lvl$((m+1)).d6)"; done
# Cross-check of orders <= 10 with an independent generator: nauty-gentourng + filter
gcc -O2 -o ttfree ttfree.c
for n in 2 3 4 5 6 7 8 9 10; do nauty-gentourng -q $n | ./ttfree 5; done
# Method 2: pure Python augmentation + networkx isomorphism (no nauty)
python3 tt5_py.py 5 15
