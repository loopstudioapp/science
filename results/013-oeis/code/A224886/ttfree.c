// filter: count/print tournaments (gentourng ascii) with no transitive subtournament of order K
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int n,K; static unsigned out[32];
static int hasTT(unsigned cand,int k){ // is there TT_k inside cand?
  if(k==0) return 1; if(__builtin_popcount(cand)<k) return 0;
  unsigned c=cand; while(c){int v=__builtin_ctz(c); c&=c-1; if(hasTT(out[v]&cand,k-1)) return 1;} return 0; }
int main(int argc,char**argv){ K=atoi(argv[1]); int pr=argc>2; char line[600]; long cnt=0,tot=0;
  while(fgets(line,sizeof line,stdin)){ int L=strlen(line); while(L&&line[L-1]<' ') line[--L]=0;
    n=0; while(n*(n-1)/2<L) n++; memset(out,0,sizeof out); int k=0;
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ if(line[k++]=='1') out[i]|=1u<<j; else out[j]|=1u<<i; }
    tot++; if(!hasTT((1u<<n)-1,K)){cnt++; if(pr) puts(line);} }
  fprintf(stderr,"n=%d total=%ld TT%d-free=%ld\n",n,tot,K,cnt); }
