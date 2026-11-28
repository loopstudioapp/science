// Method 2 for A358453: brute force over all ordered rooted trees with n nodes (all Dyck words of length 2(n-1)
// encode the root's ordered forest); check the definition directly by substring comparison.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, L; static char w[128]; static long long cnt=0, total=0;
static int bs[64], be[64]; // top-level blocks [bs,be)
static void check(){ total++;
  int k=0, d=0; for(int i=0;i<L;i++){ if(w[i]=='('){ if(d==0) bs[k]=i; d++; } else { d--; if(d==0){ be[k]=i+1; k++; } } }
  for(int j=0;j<k;j++){ // sub-blocks of block j: inside (bs+1, be-1)
    int s=bs[j]+1, e=be[j]-1, dd=0, st=s;
    for(int i=s;i<e;i++){ if(w[i]=='('){ if(dd==0) st=i; dd++; } else { dd--; if(dd==0){ int len=i+1-st, found=0;
          for(int q=0;q<j;q++) if(be[q]-bs[q]==len && !memcmp(w+bs[q],w+st,len)){found=1;break;}
          if(!found) return; } } } }
  cnt++; }
static void gen(int pos,int open,int depth){ if(pos==L){ check(); return; }
  if(open<n-1){ w[pos]='('; gen(pos+1,open+1,depth+1); }
  if(depth>0){ w[pos]=')'; gen(pos+1,open,depth-1); } }
int main(int argc,char**argv){ n=atoi(argv[1]); L=2*(n-1); gen(0,0,0); printf("n=%d count=%lld (all ordered trees %lld)\n",n,cnt,total); }
