// A384391 method 2: plain brute force. For every subset S of {1..n} with n in S, compute all subset sums of the
// complement with a boolean array DP, and test whether some element of S is such a (nonempty) sum.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(int n=lo;n<=hi;n++){ long long cnt=0;
    if(n==0){ printf("0 0\n"); continue; }
    for(unsigned long sub=0; sub < (1ul<<(n-1)); sub++){ // bit i-1 set => i in S, for i=1..n-1
      char reach[64*65/2+2]; int tot=0; memset(reach,0,sizeof reach); reach[0]=1;
      for(int i=1;i<n;i++) if(!(sub>>(i-1)&1)){ for(int s=tot;s>=0;s--) if(reach[s]) reach[s+i]=1; tot+=i; }
      int ok=0;
      for(int i=1;i<=n && !ok;i++){ int inS = (i==n) || (sub>>(i-1)&1); if(inS && i<=tot && reach[i]) ok=1; }
      if(ok) cnt++;
    }
    printf("%d %lld\n",n,cnt); fflush(stdout);} }
