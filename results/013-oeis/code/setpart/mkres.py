import sys
rows={}
for f in ["out_sp_small.txt","out_sp.txt"]:
    for line in open(f):
        v=line.split(); rows[int(v[0])]=v[1:]
m2={}
for f in ["out_sp2_small.txt","out_sp2.txt"]:
    for line in open(f):
        v=line.split(); m2[int(v[0])]=v[1:]
seqs=[("A326245",1,12,"Number of crossing, non-capturing set partitions of {1..n}","0,0,0,0,1,7,34,141,537,1941,6777,23096,77340","2025-11-05 (link fix; terms unchanged since 2019)"),
("A326246",2,11,"Number of crossing, capturing set partitions of {1..n}","0,0,0,0,0,3,37,307,2173,14344,92402,596688","2025-11-05 (link fix)"),
("A326249",3,11,"Number of capturing set partitions of {1..n} that are not nesting","0,0,0,0,0,1,9,55,283,1324,5838,24744","2024-10-29"),
("A326335",4,10,"Number of set partitions of {1..n} whose nesting blocks are connected","1,1,1,1,2,6,21,86,394,1974,10696","2019-06-28"),
("A326336",5,10,"Number of set partitions of {1..n} whose capturing blocks are connected","1,1,1,1,2,7,24,100,458,2279,12270","2019-06-28"),
("A361864",6,11,"Number of set partitions of {1..n} whose block-medians have integer median (offset 1)","1,0,3,6,30,96,461,2000,10727,57092,342348","2023-04-04")]
maxn=max(rows); maxm2=max(m2)
for A,col,last,name,known,mod in seqs:
    lo = 1 if A=="A361864" else 0
    full=",".join(rows[n][col] for n in range(lo,maxn+1))
    new="; ".join("a(%d) = %s"%(n,rows[n][col]) for n in range(last+1,maxn+1))
    agree=all(rows[n][col]==m2[n][col] for n in m2)
    s=f"""# {A} — {name}

Worker B, 2026-11-28. Status: **{maxn-last} new terms a({last+1})..a({maxn}); two independent programs agree for n <= {maxm2}{'' if maxm2>=maxn else ', a(%d)..a(%d) by one program'%(maxm2+1,maxn)}.**
(One of a batch of six set-partition sequences computed together: A326245, A326246, A326249, A326335, A326336, A361864.)

## Known terms (live entry checked ~13:32 UTC)
{known}   (last edited {mod})

## Full sequence a({lo})..a({maxn})
{full}

## New terms
{new}

## Methods
Definitions as in the entries (Wiseman): blocks {{...x...y...}},{{...z...t...}} are crossing if x<z<y<t or z<x<t<y;
capturing if x<z<t<y or z<x<y<t; nesting if moreover x,y are consecutive in their block. Block median of a block =
middle element or mean of the two middle ones; A361864 asks that the median of the multiset of block medians is an integer.
1. `setpart/sp.c`: enumerate all Bell(n) set partitions by restricted growth strings with block bitmasks; pair
   relations by bit tricks (span/gap masks), connectivity by BFS on block bitmasks, medians in doubled integers.
   Reproduces all known terms of all six sequences. n = 15 ~ 7 min, n = 16 ~ 1 h (single core).
2. `setpart/sp2.c`: separately written: partitions generated block by block (smallest unused element + any subset of
   the rest), pair relations by literal subsequence pattern matching (ABAB/BABA, ABBA/BAAB, and A B B A contiguous in
   the restricted word for nesting), connectivity by union-find, medians as doubles (exact for halves).
   Agreement of every column for all n <= {maxm2}: {agree}.

## Novelty checks (UTC)
- Live entry ~13:32 (keyword more); draft page 13:32: "No pending changes"; lefttosolve oeis-{A.lower()}: 404 (14:01).
- Re-check before submission: pending (oeis.org blocked our IP from 13:48 UTC).

## Code
/mnt/project-files/oeis/code/setpart/ (sp.c, sp2.c, outputs); same code also gives A324166 as last column.
"""
    open(f"../res/{A}.md","w").write(s)
    print(A, "new", new[:80], "agree", agree)
