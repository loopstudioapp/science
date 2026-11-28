// D(n): number of D4-symmetric polyominoes with 4n cells centred at a lattice corner.
// Enumerate connected sets T in the octant x>=y>=0 (weight 1 diagonal, 2 off-diagonal),
// rooted at the smallest diagonal cell; unfold T to the full plane (8 images) and test
// plane connectivity by explicit BFS.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 64
typedef long long ll;
static int N; static ll cnt[100];
static unsigned char seen[W*W], inset[W*W];
static int untried[1<<16]; static int setl[64], setn;
#define P 160
static unsigned char pl[P*P]; static int stk[P*P];
static int planeconn(int wt){
  // build plane cells: for each (x,y) in T, images under D4 about corner origin.
  // corner-centred coordinates: cell (x,y) <-> centre (x+.5,y+.5); use doubled coords X=2x+1.
  int cells[400], nc=0;
  memset(pl,0,sizeof pl);
  for(int i=0;i<setn;i++){int x=setl[i]/W,y=setl[i]%W; int X=2*x+1,Y=2*y+1;
    int im[8][2]={{X,Y},{-Y,X},{-X,-Y},{Y,-X},{Y,X},{-X,Y},{-Y,-X},{X,-Y}};
    for(int k=0;k<8;k++){int a=(im[k][0]-1)/2+P/2-0, b=(im[k][1]-1)/2+P/2; // floor for negatives
      a=((im[k][0]+1)>>1)-1+P/2; b=((im[k][1]+1)>>1)-1+P/2;
      int id=a*P+b; if(!pl[id]){pl[id]=1;cells[nc++]=id;}}
  }
  if(nc!=4*wt){fprintf(stderr,"weight mismatch %d %d\n",nc,wt);exit(1);}
  int sp=0,vis=1; stk[sp++]=cells[0]; pl[cells[0]]=2;
  while(sp){int c=stk[--sp]; int nbs[4]={c+1,c-1,c+P,c-P};
    for(int k=0;k<4;k++) if(pl[nbs[k]]==1){pl[nbs[k]]=2;vis++;stk[sp++]=nbs[k];}}
  return vis==nc;
}
static int wt(int c){return (c/W==c%W)?1:2;}
static void rec(int lo,int hi,int w){
  if(w==N){ if(planeconn(w)) cnt[N]++; return; }
  for(int i=lo;i<hi;i++){int v=untried[i]; int nw=w+wt(v); if(nw>N) continue;
    inset[v]=1; setl[setn++]=v;
    int nh=hi,base=hi; for(int j=i+1;j<hi;j++) untried[nh++]=untried[j];
    int x=v/W,y=v%W; int cand[4]={(x+1)*W+y, (x>0&&x-1>=y)?(x-1)*W+y:-1, (y+1<=x)?x*W+y+1:-1, (y>0)?x*W+y-1:-1};
    for(int k=0;k<4;k++){int u=cand[k]; if(u>=0&&!seen[u]){seen[u]=1;untried[nh++]=u;}}
    rec(base,nh,nw);
    for(int j=hi+(hi-i-1);j<nh;j++) seen[untried[j]]=0;
    inset[v]=0; setn--;
  }
}
int main(int argc,char**argv){N=atoi(argv[1]);
  for(int m=0;2*m+1<=N;m++){ memset(seen,0,sizeof seen); for(int k=0;k<=m;k++) seen[k*W+k]=1;
    int r=m*W+m; inset[r]=1; setn=0; setl[setn++]=r;
    int x=m,y=m,hi=0; int cand[4]={(x+1)*W+y,-1,-1,(y>0)?x*W+y-1:-1};
    for(int k=0;k<4;k++){int u=cand[k]; if(u>=0&&!seen[u]){seen[u]=1;untried[hi++]=u;}}
    rec(0,hi,1); inset[r]=0; }
  printf("%d %lld\n",N,cnt[N]); return 0;}
