# Method 2: enumerate all connected simple graphs with exactly n edges (nauty geng),
# collect distinct sorted degree sequences. Independent of Erdos-Gallai / connectivity theorem.
import subprocess, sys
def degs(g6):
    s=g6.strip(); n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63
        for b in range(5,-1,-1): bits.append((v>>b)&1)
    d=[0]*n; k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: d[i]+=1; d[j]+=1
            k+=1
    return tuple(sorted(d,reverse=True))
for e in range(1,int(sys.argv[1])+1):
    S=set()
    for v in range(2,e+2):
        if v*(v-1)//2 < e: continue
        p=subprocess.run(["nauty-geng","-cq",str(v),"%d:%d"%(e,e)],capture_output=True,text=True)
        for line in p.stdout.split():
            S.add(degs(line))
    print(e,len(S),flush=True)
