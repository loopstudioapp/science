// Method 2 for A245898: all permutations (lexicographic next_permutation; for n>=12 only those with p[0]=1, since the root
// of an increasing tree carries the minimum label and is read first), direct O(n^2) 231 test, and realizability by
// explicit backtracking over the number of children (0,1,2) of each node in BFS order.
#include <stdio.h>
#include <stdlib.h>
static int n,p[32];
static int has231(){ for(int j=1;j<n-1;j++){ int best=-1; for(int i=0;i<j;i++) if(p[i]<p[j] && p[i]>best) best=p[i];
    if(best<0) continue; for(int k=j+1;k<n;k++) if(p[k]<best) return 1; } return 0; }
static int bt(int i,int s){ // nodes 0..i-1 processed; positions 0..s-1 assigned
  if(s==n) return 1;           // all positions placed; remaining nodes are leaves
  if(i>=s) return 0;           // queue empty but positions remain
  for(int d=2; d>=0; d-=2){ if(s+d>n) continue; int ok=1; for(int k=0;k<d;k++) if(p[s+k]<=p[i]) ok=0; if(ok && bt(i+1,s+d)) return 1; }
  return 0; }
static int nextperm(){ int i=n-2; while(i>=0 && p[i]>p[i+1]) i--; if(i<0) return 0; int j=n-1; while(p[j]<p[i]) j--;
  int t=p[i];p[i]=p[j];p[j]=t; for(int a=i+1,b=n-1;a<b;a++,b--){t=p[a];p[a]=p[b];p[b]=t;} return 1; }
int main(int argc,char**argv){ n=atoi(argv[1]); int fix1 = n>=12; for(int i=0;i<n;i++) p[i]=i+1; long long c=0,av=0;
  do { if(fix1 && p[0]!=1) break; if(has231()) continue; av++; if(bt(0,1)) c++; } while(nextperm());
  printf("n=%d avoiders%s=%lld realizable=%lld\n",n,fix1?"(p1=1)":"",av,c); }
