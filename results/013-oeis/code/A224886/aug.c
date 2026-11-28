// read digraph6 tournaments on n vertices; write all one-vertex extensions with no TT_K, digraph6.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int n,K; static unsigned out[32];
static int hasTT(unsigned cand,int k){ if(k==0) return 1; if(__builtin_popcount(cand)<k) return 0;
  unsigned c=cand; while(c){int v=__builtin_ctz(c); c&=c-1; if(hasTT(out[v]&cand,k-1)) return 1;} return 0; }
static void readd6(char*s){ s++; n=s[0]-63; s++; memset(out,0,sizeof out); int k=0;
  for(int i=0;i<n;i++) for(int j=0;j<n;j++){ int b=(s[k/6]-63)>>(5-k%6)&1; k++; if(b) out[i]|=1u<<j; } }
static void writed6(int m){ char buf[256]; int p=0; buf[p++]='&'; buf[p++]=63+m; int k=0, acc=0;
  for(int i=0;i<m;i++) for(int j=0;j<m;j++){ acc=(acc<<1)|((out[i]>>j)&1); k++; if(k==6){buf[p++]=63+acc;acc=0;k=0;} }
  if(k){ acc<<=(6-k); buf[p++]=63+acc; } buf[p]=0; puts(buf); }
int main(int argc,char**argv){ K=atoi(argv[1]); char line[600];
  while(fgets(line,sizeof line,stdin)){ int L=strlen(line); while(L&&line[L-1]<' ') line[--L]=0;
    if(line[0]!='&') continue; readd6(line); unsigned save[32]; memcpy(save,out,sizeof out);
    for(unsigned S=0; S < (1u<<n); S++){ // S = out-neighbours of new vertex n
      memcpy(out,save,sizeof out); out[n]=S; for(int i=0;i<n;i++) if(!((S>>i)&1)) out[i]|=1u<<n;
      // only need to test TT_K containing new vertex: TT_{K-1} in out(S) is with new vertex as source, etc.
      if(hasTT((1u<<(n+1))-1,K)) continue; writed6(n+1); } }
}
