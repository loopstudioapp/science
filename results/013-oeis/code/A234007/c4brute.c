// Brute-force check: enumerate connected sets of n cells in the C4 quotient (quadrant, wrap edges),
// rooted at smallest diagonal cell, and test plane connectivity of the 4 rotated copies by BFS.
// mode 0: corner centre (domain x>=0,y>=0, R(x,y)=(-1-y,x)); mode 1: cell centre, no centre cell (domain x>=1,y>=0, R(x,y)=(-y,x)).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 40
#define P 128
static int N,mode; static long long cnt;
static unsigned char seen[W*W]; static int untried[1<<14], setl[64], setn;
static unsigned char pl[P*P]; static int stk[P*P];
static int nbq(int c,int d){int x=c/W,y=c%W;
  if(mode==0){ if(d==0) return (x+1)*W+y; if(d==1) return x*W+y+1;
    if(d==2) return x>0?(x-1)*W+y: y*W+0; return y>0? x*W+y-1 : 0*W+x; }
  else { if(d==0) return (x+1)*W+y; if(d==1) return x*W+y+1;
    if(d==2) return x>1?(x-1)*W+y: (y>=1? y*W+0 : -1); return y>0? x*W+y-1 : 1*W+x; } }
static int conn(){ memset(pl,0,sizeof pl); int cells[300],nc=0;
  for(int i=0;i<setn;i++){int x=setl[i]/W,y=setl[i]%W;
    for(int k=0;k<4;k++){ int a=x+P/2,b=y+P/2; int id=a*P+b; if(!pl[id]){pl[id]=1;cells[nc++]=id;}
      int nx,ny; if(mode==0){nx=-1-y;ny=x;} else {nx=-y;ny=x;} x=nx;y=ny; } }
  if(nc!=4*setn){fprintf(stderr,"bad\n");exit(1);}
  int sp=0,vis=1; stk[sp++]=cells[0]; pl[cells[0]]=2;
  while(sp){int c=stk[--sp]; int nbs[4]={c+1,c-1,c+P,c-P}; for(int k=0;k<4;k++) if(pl[nbs[k]]==1){pl[nbs[k]]=2;vis++;stk[sp++]=nbs[k];}}
  return vis==nc; }
static void rec(int lo,int hi){
  if(setn==N){ if(conn()) cnt++; return; }
  for(int i=lo;i<hi;i++){int v=untried[i]; setl[setn++]=v;
    int nh=hi,base=hi; for(int j=i+1;j<hi;j++) untried[nh++]=untried[j];
    for(int d=0;d<4;d++){int u=nbq(v,d); if(u>=0&&!seen[u]){seen[u]=1;untried[nh++]=u;}}
    rec(base,nh); for(int j=hi+(hi-i-1);j<nh;j++) seen[untried[j]]=0; setn--; } }
int main(int argc,char**argv){N=atoi(argv[1]);mode=atoi(argv[2]);
  for(int m=mode;m<N;m++){ memset(seen,0,sizeof seen); for(int k=mode;k<=m;k++) seen[k*W+k]=1; if(mode) for(int y=0;y<W;y++) seen[y]=1;
    int r=m*W+m; setn=0; setl[setn++]=r; int hi=0;
    for(int d=0;d<4;d++){int u=nbq(r,d); if(u>=0&&!seen[u]){seen[u]=1;untried[hi++]=u;}}
    rec(0,hi);}
  printf("%d %lld\n",N,cnt); }
