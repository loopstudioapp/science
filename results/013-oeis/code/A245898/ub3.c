// Method 3 for A245898/A245901: left-to-right DFS over 231-avoiding permutations starting with 1 (the root of an increasing
// tree has the smallest label and is read first), using the incremental threshold T = max{p_i : some later p_j > p_i}
// (appending v creates a 231 iff v < T). Realizability by explicit backtracking over child counts in BFS order.
// argv[2]=1 : unary-binary (0,1,2 children);  argv[2]=2 : full binary (0 or 2 children).
#include <stdio.h>
#include <stdlib.h>
static int n, step, p[32], used[33]; static long long cnt=0, av=0;
static int bt(int i,int s){ if(s==n) return 1; if(i>=s) return 0;
  for(int d=2; d>=0; d-=step){ if(s+d>n) continue; int ok=1; for(int k=0;k<d;k++) if(p[s+k]<=p[i]) ok=0; if(ok && bt(i+1,s+d)) return 1; }
  return 0; }
static void dfs(int k,int T){
  if(k==n){ av++; if(bt(0,1)) cnt++; return; }
  for(int v=2; v<=n; v++) if(!used[v] && v>T){
    int m=T; for(int i=0;i<k;i++) if(p[i]<v && p[i]>m) m=p[i];
    used[v]=1; p[k]=v; dfs(k+1,m); used[v]=0; } }
int main(int argc,char**argv){ n=atoi(argv[1]); step=atoi(argv[2]); p[0]=1; used[1]=1; if(n==1){printf("n=1 1\n");return 0;}
  dfs(1,1); // after p0=1: any later larger value makes 1 eligible, so T>=1 always (values >1 only)
  printf("n=%d step=%d avoiders(p1=1)=%lld realizable=%lld\n",n,step,av,cnt); }
