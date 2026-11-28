// A382216 method 1: for every composition (multiplicities c_1..c_k of a normal multiset of size n),
// search for a partition into sets with pairwise distinct sums (=> distinct sets).
// Blocks grouped by min element i; chosen as {i} U S with S in strictly decreasing order; sums tracked.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll;
int k, c[40]; unsigned char used[2000];
static int solve();
static int pick(int i,int left,unsigned prevS){
  if(left==0) return solve();
  unsigned sup=0; for(int j=i+1;j<k;j++) if(c[j]>0) sup|=1u<<j;
  for(unsigned S=sup;;S=(S-1)&sup){
    if(S<prevS){
      int sum=i+1; for(unsigned T=S;T;T&=T-1) sum+=__builtin_ctz(T)+1;
      if(!used[sum]){
        used[sum]=1; for(unsigned T=S;T;T&=T-1) c[__builtin_ctz(T)]--;
        int r=pick(i,left-1,S);
        for(unsigned T=S;T;T&=T-1) c[__builtin_ctz(T)]++; used[sum]=0;
        if(r) return 1;
      }
    }
    if(S==0) break;
  }
  return 0;
}
static int solve(){
  int i=0; while(i<k && c[i]==0) i++;
  if(i==k) return 1;
  int need=c[i]; c[i]=0;
  int s=0; for(int j=i+1;j<k;j++) if(c[j]>0) s++;
  int r=0; if(s>=31 || need <= (1<<s)) r=pick(i,need,0xffffffffu);
  c[i]=need; return r;
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(int n=lo;n<=hi;n++){ ll cnt=0;
    if(n==0){printf("0 1\n");continue;}
    for(unsigned long comp=0; comp < (1ul<<(n-1)); comp++){
      k=0; int run=1; for(int b=0;b<n-1;b++){ if(comp>>b&1){ c[k++]=run; run=1;} else run++; } c[k++]=run;
      memset(used,0,sizeof used);
      if(solve()) cnt++;
    }
    printf("%d %lld\n",n,cnt); fflush(stdout);} }
