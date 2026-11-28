// A382214 method 2: for EVERY composition (multiplicity vector c_1..c_k of a normal multiset of size n),
// search directly for a set of distinct nonempty sets with union multiset = the multiset.
// Blocks are grouped by their minimum element i (smallest element with c_i>0); the c_i blocks with min i
// are chosen as distinct subsets {i} U S, S subset of {j>i : c_j>0}, in strictly decreasing order of S.
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
int k, c[40];
static int solve();
static int pick(int i,int left,unsigned prevS){ // choose 'left' more blocks with min i, S < prevS
  if(left==0) return solve();
  unsigned sup=0; for(int j=i+1;j<k;j++) if(c[j]>0) sup|=1u<<j;
  // iterate subsets S of sup with S < prevS, in decreasing order
  for(unsigned S=sup;;S=(S-1)&sup){
    if(S<prevS){
      for(unsigned T=S;T;T&=T-1) c[__builtin_ctz(T)]--;
      int r=pick(i,left-1,S);
      for(unsigned T=S;T;T&=T-1) c[__builtin_ctz(T)]++;
      if(r) return 1;
    }
    if(S==0) break;
  }
  return 0;
}
static int solve(){
  int i=0; while(i<k && c[i]==0) i++;
  if(i==k) return 1;
  int need=c[i]; c[i]=0;
  // quick prune: at most 2^(#support>i) distinct blocks
  int s=0; for(int j=i+1;j<k;j++) if(c[j]>0) s++;
  int r=0;
  if(s>=31 || need <= (1<<s)) r=pick(i,need,0xffffffffu);
  c[i]=need; return r;
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(int n=lo;n<=hi;n++){ ll cnt=0;
    if(n==0){printf("0 1\n");continue;}
    for(unsigned long comp=0; comp < (1ul<<(n-1)); comp++){ // bits = cut positions
      k=0; int run=1; for(int b=0;b<n-1;b++){ if(comp>>b&1){ c[k++]=run; run=1;} else run++; } c[k++]=run;
      if(solve()) cnt++;
    }
    printf("%d %lld\n",n,cnt); fflush(stdout);} }
