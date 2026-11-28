// Graph families where two vertices are adjacent iff they share a "line"; each vertex -> bitmask of its lines.
// tri n      : n-triangular honeycomb queen graph: vertex (i,j), 0<=j<=i<n; lines row i, col j, diag i-j.
// bishop n c : n x n bishop graph restricted to squares with (r+c)%2==c (c=0 "black" (contains corner), c=1 "white").
#include <string.h>
static int build(int argc,char**argv,uint32_t*mv,int*Kout){
  int N=0;
  if(!strcmp(argv[1],"tri")){ int n=atoi(argv[2]); for(int i=0;i<n;i++)for(int j=0;j<=i;j++) mv[N++]=(1u<<i)|(1u<<(n+j))|(1u<<(2*n+i-j)); *Kout=3*n; return N; }
  if(!strcmp(argv[1],"bishop")){ int n=atoi(argv[2]), col=atoi(argv[3]);
    int idA[64],idB[64]; int K=0; for(int s=0;s<64;s++){idA[s]=idB[s]=-1;}
    for(int r=0;r<n;r++)for(int c=0;c<n;c++) if(((r+c)&1)==col){ int s=r+c, d=r-c+n-1;
      if(idA[s]<0) idA[s]=K++; if(idB[d]<0) idB[d]=K++; }
    for(int r=0;r<n;r++)for(int c=0;c<n;c++) if(((r+c)&1)==col){ mv[N++]=(1u<<idA[r+c])|(1u<<idB[r-c+n-1]); }
    *Kout=K; return N; }
  return -1;
}
