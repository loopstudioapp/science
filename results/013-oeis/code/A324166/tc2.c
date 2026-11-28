// A324166 method 2 (separate implementation): blocks chosen in order of their maximum element (descending
// complement of tc.c's min-element order), crossing tested by the "B meets span(A) and is not inside a single
// gap" rule written with explicit loops over element lists, no lookahead pruning except |block|>=2.
#include <stdio.h>
#include <stdlib.h>
typedef long long ll; typedef unsigned u32;
int n, nb; u32 blk[32]; ll cnt;
static int crossL(u32 A,u32 B){ // explicit: exists a1<b1<a2<b2 or b1<a1<b2<a2
  int el[32],lb[32],m=0; for(int i=0;i<n;i++){ if(A>>i&1){el[m]=i;lb[m++]=0;} else if(B>>i&1){el[m]=i;lb[m++]=1;} }
  // longest alternating subsequence length >= 4  <=> number of runs >= 4
  int runs=1; for(int i=1;i<m;i++) if(lb[i]!=lb[i-1]) runs++;
  return runs>=4;
}
static void gen(u32 R){
  if(!R){ cnt++; return; }
  int M=31-__builtin_clz(R); u32 rest=R&~(1u<<M);
  for(u32 S=rest;S;S=(S-1)&rest){
    u32 B=S|(1u<<M); u32 R2=rest&~S;
    int ok=1; for(int j=0;j<nb;j++) if(!crossL(blk[j],B)){ok=0;break;}
    if(!ok) continue;
    blk[nb++]=B; gen(R2); nb--;
  }
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){ cnt=0; nb=0; if(n<=1) cnt=1; else { gen((1u<<n)-1); }
    printf("%d %lld\n",n,cnt); fflush(stdout);} }
