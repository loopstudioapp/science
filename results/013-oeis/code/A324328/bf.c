// A324328 brute force: count edge sets E of the complete graph on {1..n} whose crossing graph is connected
// (edges {x,y},{z,t} cross iff x<z<y<t or z<x<t<y); empty set counts.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64; typedef long long ll;
int n,m; int ex[64],ey[64]; u64 cr[64];
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){
    m=0; for(int x=0;x<n;x++) for(int y=x+1;y<n;y++){ex[m]=x;ey[m]=y;m++;}
    for(int i=0;i<m;i++){ cr[i]=0; for(int j=0;j<m;j++){ int x=ex[i],y=ey[i],z=ex[j],t=ey[j];
        if((x<z&&z<y&&y<t)||(z<x&&x<t&&t<y)) cr[i]|=1ull<<j; } }
    ll cnt=0;
    for(u64 E=0; E < (1ull<<m); E++){
      if(!E){cnt++;continue;}
      u64 seen=E&(-E), fr=seen;
      while(fr){ u64 nf=0; for(u64 t=fr;t;t&=t-1) nf|=cr[__builtin_ctzll(t)]; nf&=E&~seen; seen|=nf; fr=nf; }
      if(seen==E) cnt++;
    }
    printf("%d %lld\n",n,cnt); fflush(stdout);
  } }
