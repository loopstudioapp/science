// Count connected graphical partitions of 2n:
// partitions d1>=...>=dk>=1 of 2n that satisfy Erdos-Gallai and sum >= 2(k-1)
// (a graphic sequence with positive terms has a connected realization iff sum>=2(k-1)).
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
int d[400]; int N2; ll cnt;
static int eg(int k){ // Erdos-Gallai full check, d[0..k-1] nonincreasing
  ll L=0;
  for(int r=1;r<=k;r++){ L+=d[r-1]; ll R=(ll)r*(r-1); for(int i=r;i<k;i++) R+= d[i]<r?d[i]:r; if(L>R) return 0; }
  return 1;
}
static void rec(int pos,int rem,int maxp){
  if(rem==0){ int k=pos; if(N2 < 2*(k-1)) return; if(d[0]>k-1) return; if(eg(k)) cnt++; return; }
  // remaining parts count bound: total parts k <= N2/2+1
  if(pos >= N2/2+1) return;
  for(int p=(maxp<rem?maxp:rem);p>=1;p--){ d[pos]=p; rec(pos+1,rem-p,p); }
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(int n=lo;n<=hi;n++){ N2=2*n; cnt=0; if(n==0){printf("0 1\n");continue;} rec(0,N2,N2); printf("%d %lld\n",n,cnt); fflush(stdout);} }
