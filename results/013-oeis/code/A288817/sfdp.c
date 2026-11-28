/* A288817 method 1: number of set partitions of [n] into sum-free blocks (x+y=z forbidden, x=y allowed).
   cnt(R) = sum over sum-free S subset of R with min(R) in S of cnt(R \ S), cnt(empty)=1.
   Bit i of a mask <-> element i+1.  128-bit counts.  Usage: sfdp N  (prints a(1..N)) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static int N; static u128 *cnt; static u64 *subtot;
static u128 acc; static u64 Rcur;
/* enumerate sum-free S: elements chosen in increasing order; forb = bitmask of sums a+b (a,b in S) */
static void enumS(u64 S, u64 forb, u64 avail){
  /* S is sum-free; add contribution */
  acc += cnt[Rcur & ~S];
  while(avail){
    int b = __builtin_ctzll(avail); avail &= avail-1;
    u64 e = 1ULL<<b;              /* element b+1 */
    if(forb & e) continue;
    /* new sums: (b+1)+(a+1) for a in S -> bit index a+b+1 ; and 2(b+1) -> bit 2b+1 */
    u64 nf = forb | (S << (b+1)) | ((2*b+1<64)?(1ULL<<(2*b+1)):0);
    enumS(S|e, nf, avail);
  }
}
static void print128(u128 x){ char buf[64]; int i=63; buf[i]=0; if(!x){printf("0");return;} while(x){buf[--i]='0'+(int)(x%10); x/=10;} printf("%s",buf+i); }
int main(int argc,char**argv){
  N=atoi(argv[1]);
  u64 full=(N==64)?~0ULL:((1ULL<<N)-1);
  cnt = calloc((size_t)1<<N, sizeof(u128));
  cnt[0]=1;
  /* masks R in increasing numeric order: R\S < R so already computed */
  for(u64 R=1; R<=full; R++){
    int m = __builtin_ctzll(R); u64 e=1ULL<<m;
    Rcur=R; acc=0;
    u64 forb = (2*m+1<64)?(1ULL<<(2*m+1)):0;
    enumS(e, forb, R & ~e & ~((e<<1)-1));
    cnt[R]=acc;
  }
  for(int n=1;n<=N;n++){ printf("a(%d) = ",n); print128(cnt[(1ULL<<n)-1]); printf("\n"); }
}
