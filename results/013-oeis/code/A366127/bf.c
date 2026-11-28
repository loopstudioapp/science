// A366127 method 2: brute force. For every partition y of every s (no formula used; s up to 2n suffices since a
// multiset with greatest non-subset-sum n has total < 2n+1 -- we go to s = 2n+2 for margin), compute all submultiset sums
// with a 128-bit bitset and the greatest k in 1..s that is not a sum; tally by that value.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned __int128 u128; typedef long long ll;
int NMAX; ll cnt[200];
static void rec(int rem,int maxp,u128 sums,int s){
  if(rem==0){ for(int k=s;k>=1;k--) if(!((sums>>k)&1)){ if(k<=NMAX) cnt[k]++; break; } return; }
  for(int p=(maxp<rem?maxp:rem);p>=1;p--) rec(rem-p,p,sums|(sums<<p),s);
}
int main(int argc,char**argv){ NMAX=atoi(argv[1]);
  for(int s=1;s<=2*NMAX+2 && s<=126;s++) rec(s,s,(u128)1,s);
  for(int n=1;n<=NMAX;n++) printf("%s%lld",n>1?",":"",cnt[n]); printf("\n"); }
