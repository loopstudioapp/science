// A332872 brute force: enumerate all ordered set partitions of {1..n} (set partition via RGS, then every
// ordering of its blocks), count those with max(B_i) < min(B_j) whenever j >= i+2 (literal definition).
#include <stdio.h>
#include <stdlib.h>
typedef long long ll; typedef unsigned u32;
int n,k; u32 B[32]; ll cnt; int perm[32], used[32];
static void order(int pos){
  if(pos==k){ for(int i=0;i<k;i++) for(int j=i+2;j<k;j++){ u32 a=B[perm[i]], b=B[perm[j]];
        if((31-__builtin_clz(a)) > __builtin_ctz(b)) return; }
    cnt++; return; }
  for(int t=0;t<k;t++) if(!used[t]){ used[t]=1; perm[pos]=t; order(pos+1); used[t]=0; }
}
static void rec(int i){
  if(i==n){ order(0); return; }
  for(int b=0;b<k;b++){ B[b]|=1u<<i; rec(i+1); B[b]&=~(1u<<i); }
  B[k]=1u<<i; k++; rec(i+1); k--; B[k]=0;
}
int main(int argc,char**argv){ int hi=atoi(argv[1]);
  for(n=0;n<=hi;n++){ cnt=0;k=0; rec(0); printf("%d %lld\n",n,cnt); fflush(stdout);} }
