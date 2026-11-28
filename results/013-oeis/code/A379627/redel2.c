// Method 2 for A379627: Redelmeier enumeration of all fixed polyominoes with N cells (and fewer),
// accumulating, for each g in D4, the number and total bounding-box area of fixed polyominoes P
// with g(P) = P (up to translation).  Symmetry is tested at the leaves with an O(1) centroid filter
// followed by an explicit cell-by-cell check.  Burnside then gives sum of bbox areas over free polyominoes.
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
#define W 64
static int N;
// g index: 0 id,1 r90,2 r180,3 r270,4 v (x->-x),5 h (y->-y),6 d (x<->y),7 ad
static ll cnt[64][8], area[64][8];
static unsigned char seen[W*W], inset[W*W];
static int untried[1<<16];
static int cx[64],cy[64];
static int symtest(int n,int x0,int x1,int y0,int y1,int g){
  // S = cells cx/cy[0..n-1]; map about bbox: centre doubled = (x0+x1, y0+y1)
  int sx=x0+x1, sy=y0+y1, w=x1-x0, h=y1-y0;
  for(int i=0;i<n;i++){int x=cx[i],y=cy[i],X,Y;
    switch(g){
      case 1: X=x0+(y1-y); Y=y0+(x-x0); break;      // rotate 90 within square bbox
      case 2: X=sx-x; Y=sy-y; break;
      case 3: X=x0+(y-y0); Y=y0+(x1-x); break;
      case 4: X=sx-x; Y=y; break;
      case 5: X=x; Y=sy-y; break;
      case 6: X=x0+(y-y0); Y=y0+(x-x0); break;
      case 7: X=x0+(y1-y); Y=y0+(x1-x); break;
      default: X=x;Y=y; }
    (void)w;(void)h;
    if(!inset[Y*W+X]) return 0; }
  return 1;
}
static void leaf(int n,int x0,int x1,int y0,int y1,ll sxs,ll sys_){
  ll A=(ll)(x1-x0+1)*(y1-y0+1);
  cnt[n][0]++; area[n][0]+=A;
  int okx = (2*sxs == (ll)n*(x0+x1)), oky = (2*sys_ == (ll)n*(y0+y1));
  int sq = (x1-x0)==(y1-y0);
  if(okx && oky){ if(symtest(n,x0,x1,y0,y1,2)){cnt[n][2]++;area[n][2]+=A;}
    if(sq && symtest(n,x0,x1,y0,y1,1)){cnt[n][1]++;area[n][1]+=A;cnt[n][3]++;area[n][3]+=A;} }
  if(okx && symtest(n,x0,x1,y0,y1,4)){cnt[n][4]++;area[n][4]+=A;}
  if(oky && symtest(n,x0,x1,y0,y1,5)){cnt[n][5]++;area[n][5]+=A;}
  if(sq){ ll dx=sxs-(ll)n*x0, dy=sys_-(ll)n*y0;
    if(dx==dy && symtest(n,x0,x1,y0,y1,6)){cnt[n][6]++;area[n][6]+=A;}
    ll ex=(ll)n*x1-sxs; // for antidiagonal: (x-x0) <-> (y1-y): sum(x-x0) = sum(y1-y)
    if(sxs-(ll)n*x0 == (ll)n*y1-sys_ && symtest(n,x0,x1,y0,y1,7)){cnt[n][7]++;area[n][7]+=A;} (void)ex; }
}
static void rec(int lo,int hi,int size,int x0,int x1,int y0,int y1,ll sxs,ll sys_){
  leaf(size,x0,x1,y0,y1,sxs,sys_);
  if(size==N) return;
  for(int i=lo;i<hi;i++){int c=untried[i]; int x=c%W,y=c/W;
    int nh=hi,base=hi; for(int j=i+1;j<hi;j++) untried[nh++]=untried[j];
    int nb[4]={c+1,c-1,c+W,c-W};
    if(size+1<N) for(int k=0;k<4;k++){int d=nb[k]; int dy=d/W, dx=d%W; if(dy<0) continue; if(dy==0 && dx<W/2) continue; if(!seen[d]){seen[d]=1; untried[nh++]=d;}}
    inset[c]=1; cx[size]=x; cy[size]=y;
    rec(base,nh,size+1, x<x0?x:x0, x>x1?x:x1, y<y0?y:y0, y>y1?y:y1, sxs+x, sys_+y);
    inset[c]=0;
    for(int j=hi+(hi-i-1);j<nh;j++) seen[untried[j]]=0;
  }
}
int main(int argc,char**argv){N=atoi(argv[1]); if(N>=W/2-1) return 1;
  int r=W/2; seen[r]=1; inset[r]=1; cx[0]=r; cy[0]=0; untried[0]=r+1; seen[r+1]=1; untried[1]=r+W; seen[r+W]=1;
  rec(0,2,1,r,r,0,0,r,0);
  for(int n=1;n<=N;n++){
    ll sA=0,sC=0; for(int g=0;g<8;g++){sA+=area[n][g]; sC+=cnt[n][g];}
    printf("%d free=%lld totalarea=%lld",n, sC/8, sA/8);
    if(sA%8||sC%8) printf(" NONDIVISIBLE");
    printf(" |"); for(int g=0;g<8;g++) printf(" %lld/%lld",cnt[n][g],area[n][g]); printf("\n"); }
}
