// A384391 method 1: subsets S of {1..n} containing n such that some element of S is a sum of distinct
// elements of T = {1..n} \ S. DFS over x = 1..n-1 (x in S or in T), keeping the bitset of subset sums of T
// (only sums <= n matter). As soon as an element of S is a T-sum, every completion qualifies (sums only grow).
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64; typedef long long ll;
int n; u64 MASK;
static ll rec(int x, u64 sums, u64 S){ // sums: bit s set if s is a sum of a (possibly empty) subset of T
  if(sums & S) return 1ll<<(n-x);   // elements x..n-1 free (x is 1-based next element; n itself is in S)
  if(x==n) return 0;
  // x in S
  ll r = rec(x+1, sums, S|(1ull<<x));
  // x in T
  r += rec(x+1, (sums | (sums<<x)) & MASK, S);
  return r;
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){ if(n==0){printf("0 0\n");continue;}
    MASK = (n>=63)?~0ull:((2ull<<n)-1);
    ll c = rec(1, 1ull /*empty sum*/, 1ull<<n);
    printf("%d %lld\n",n,c); fflush(stdout);} }
