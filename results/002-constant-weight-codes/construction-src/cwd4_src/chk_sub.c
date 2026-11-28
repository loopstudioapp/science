// Checker 1 (C): binary constant-weight code, d=4 check via uniqueness of all (w-1)-subsets (sort-based).
// usage: chk_sub file n w   (file: one hex word per line, '#' comments; optional trailing fields ignored)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
int cmp(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
int main(int c,char**v){int n=atoi(v[2]),w=atoi(v[3]);FILE*f=fopen(v[1],"r");char line[512];
 size_t cap=1<<20,M=0;u64*W=malloc(8*cap);
 while(fgets(line,512,f)){if(line[0]=='#'||line[0]=='\n')continue;u64 x=strtoull(line,0,16);if(M==cap){cap*=2;W=realloc(W,8*cap);}W[M++]=x;}
 for(size_t i=0;i<M;i++){ if(__builtin_popcountll(W[i])!=w){printf("FAIL weight\n");return 1;} if(n<64 && (W[i]>>n)){printf("FAIL length\n");return 1;} }
 qsort(W,M,8,cmp); for(size_t i=1;i<M;i++) if(W[i]==W[i-1]){printf("FAIL duplicate word\n");return 1;}
 u64*S=malloc(8*M*w); size_t k=0; for(size_t i=0;i<M;i++){u64 x=W[i],m=x;while(m){u64 b=m&-m;S[k++]=x^b;m^=b;}}
 qsort(S,k,8,cmp); for(size_t i=1;i<k;i++) if(S[i]==S[i-1]){printf("FAIL: two words share a (w-1)-subset (distance 2)\n");return 1;}
 printf("chk_sub: n=%d w=%d size=%zu all distances>=4 -> OK\n",n,w,M);return 0;}
