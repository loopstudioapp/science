// A324328 method 2: enumerate connected vertex subsets of the crossing graph (vertices = pairs of {1..n})
// with the ESU algorithm (Wernicke 2006): each connected set is generated exactly once from its minimum vertex.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64; typedef long long ll;
int n,m; u64 adj[64]; ll cnt;
static void extend(u64 S, u64 NS, u64 ext, int v){ // NS = S | N(S)
  cnt++;
  while(ext){
    int w=63-__builtin_clzll(ext); ext&=~(1ull<<w);
    u64 gt = (v==63)?0:(~0ull<<(v+1));
    u64 add = adj[w] & ~NS & gt;          // exclusive neighbours of w, > v
    extend(S|(1ull<<w), NS|adj[w]|(1ull<<w), ext|add, v);
  }
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){
    int ex[64],ey[64]; m=0; for(int x=0;x<n;x++) for(int y=x+1;y<n;y++){ex[m]=x;ey[m]=y;m++;}
    srand(12345); int pm[64]; for(int i=0;i<m;i++) pm[i]=i; for(int i=m-1;i>0;i--){int j=rand()%(i+1); int t=pm[i];pm[i]=pm[j];pm[j]=t;} { int tx[64],ty[64]; for(int i=0;i<m;i++){tx[pm[i]]=ex[i];ty[pm[i]]=ey[i];} for(int i=0;i<m;i++){ex[i]=tx[i];ey[i]=ty[i];} }
    for(int i=0;i<m;i++){ adj[i]=0; for(int j=0;j<m;j++){ int x=ex[i],y=ey[i],z=ex[j],t=ey[j];
        if((x<z&&z<y&&y<t)||(z<x&&x<t&&t<y)) adj[i]|=1ull<<j; } }
    cnt=1; // empty edge set
    for(int v=0;v<m;v++){ u64 gt=(v==63)?0:(~0ull<<(v+1)); extend(1ull<<v, adj[v]|(1ull<<v), adj[v]&gt, v); }
    printf("%d %lld\n",n,cnt); fflush(stdout);
  } }
