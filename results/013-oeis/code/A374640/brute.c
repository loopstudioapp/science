/* Brute force: enumerate all compositions of n, compute leaders of maximal anti-runs,
   count those with all leaders identical / pairwise distinct. */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long ull;
static int n; static ull ident, dist;
static void rec(int rem, int last, int first, int allsame, unsigned long long used, int distinct){
  if(rem==0){ ident+=allsame; dist+=distinct; return; }
  for(int p=1;p<=rem;p++){
    int as=allsame, d=distinct; unsigned long long u=used;
    if(last==0){ /* first part: leader */ rec(rem-p,p,p,1,1ULL<<p,1); continue; }
    if(p==last){ /* new anti-run, leader p */ if(p!=first) as=0; if(u>>p&1) d=0; u|=1ULL<<p; }
    rec(rem-p,p,first,as,u,d);
  }
}
int main(int argc,char**argv){ for(n=atoi(argv[1]);n<=atoi(argv[2]);n++){ ident=dist=0; rec(n,0,0,1,0,1);
  printf("n=%d identical=%llu distinct=%llu\n",n,ident,dist); fflush(stdout);} }
