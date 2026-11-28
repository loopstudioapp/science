// A324166: totally crossing set partitions of {1..n}. Block-by-block search with pruning.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned int u32; typedef long long ll;
int n; ll cnt; u32 blk[64]; int nb;
static inline int cross(u32 A,u32 B){ // number of label changes in cyclic order of A|B >= 4
  u32 U=A|B; int ch=0, first=-1, prev=-1;
  while(U){ int i=__builtin_ctz(U); U&=U-1; int l=(A>>i)&1; if(first<0) first=l; else if(l!=prev) ch++; prev=l; }
  if(prev!=first) ch++;
  return ch>=4;
}
static void rec(u32 R){
  if(R==0){ cnt++; return; }
  // prune: each existing block must be crossable by something inside R
  for(int j=0;j<nb;j++) if(!cross(blk[j],R)) return;
  int m=__builtin_ctz(R); u32 rest=R&~(1u<<m);
  // choose block B = {m} U S, S subset of rest, |S|>=1, remaining rest\S size !=1
  for(u32 S=rest; S; S=(S-1)&rest){
    u32 B=S|(1u<<m); u32 R2=rest&~S;
    if(R2 && (R2&(R2-1))==0) continue;
    int ok=1; for(int j=0;j<nb;j++) if(!cross(blk[j],B)){ok=0;break;}
    if(!ok) continue;
    blk[nb++]=B; rec(R2); nb--;
  }
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){ cnt=0; nb=0; if(n==0) cnt=1; else if(n==1) cnt=1; else rec((n==32)?0xffffffffu:((1u<<n)-1)); printf("%d %lld\n",n,cnt); fflush(stdout);} }
