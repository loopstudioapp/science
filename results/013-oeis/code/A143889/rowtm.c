// Method 3: plain row-by-row transfer matrix on the full n x n board (different algorithm).
// type 0: all rows; type 1: rows must be palindromes (horizontal-reflection symmetry).
// Counts modulo 2^64 (unsigned wraparound), prints cumulative counts for c<=0..kmax.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64;
int main(int argc,char**argv){
  int n=atoi(argv[1]),kmax=atoi(argv[2]),type=atoi(argv[3]); int KP=kmax+1;
  if(n==0){for(int c=0;c<KP;c++)printf("1\n");return 0;}
  u64 full=(n==64)?~0ULL:((1ULL<<n)-1);
  int nr=0; u64 *rows=malloc(sizeof(u64)*((size_t)1<<n)); int *intra=malloc(sizeof(int)*((size_t)1<<n));
  for(u64 m=0;m<=full;m++){
    if(type==1){ u64 r=0; for(int i=0;i<n;i++) if(m>>i&1) r|=1ULL<<(n-1-i); if(r!=m) continue; }
    int a=__builtin_popcountll(m&(m>>1)); if(a>kmax) continue;
    rows[nr]=m; intra[nr]=a; nr++;
  }
  u64 *cur=calloc((size_t)nr*KP,8),*nxt=calloc((size_t)nr*KP,8);
  for(int i=0;i<nr;i++) cur[(size_t)i*KP+intra[i]]=1;
  for(int r=1;r<n;r++){
    for(size_t i=0;i<(size_t)nr*KP;i++) nxt[i]=0;
    for(int i=0;i<nr;i++){
      u64 m=rows[i]; u64 *src=cur+(size_t)i*KP; int any=0; for(int c=0;c<KP;c++) if(src[c]) any=1; if(!any) continue;
      for(int j=0;j<nr;j++){
        u64 q=rows[j];
        int a=intra[j]+__builtin_popcountll(m&q)+__builtin_popcountll(m&(q<<1)&full)+__builtin_popcountll(m&(q>>1));
        if(a>kmax) continue;
        u64 *dst=nxt+(size_t)j*KP;
        for(int c=0;c+a<KP;c++) dst[c+a]+=src[c];
      }
    }
    u64 *t=cur;cur=nxt;nxt=t;
  }
  u64 tot[64]={0};
  for(int i=0;i<nr;i++) for(int c=0;c<KP;c++) tot[c]+=cur[(size_t)i*KP+c];
  u64 acc=0; for(int c=0;c<KP;c++){acc+=tot[c]; printf("%llu\n",(unsigned long long)acc);}
  return 0;
}
