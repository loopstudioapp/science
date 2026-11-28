// H(n): C4-symmetric polyominoes with 4n cells centred at an (empty) cell centre.\n// Adapted geometry of method 1: polyominoes with 4n cells.
// Redelmeier enumeration of connected sets in the quotient graph (quadrant x,y>=0)
// with Z4 voltages; a quotient set lifts to a connected polyomino iff it contains a
// cycle of nonzero voltage (tracked incrementally via potentials).
// Rooted at the smallest diagonal cell (m,m) (every lifted-connected set has a diagonal cell).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 128
typedef long long ll;
static int N;
static unsigned char inset[W*W], seen[W*W], pot[W*W];
static int nb[W*W][4], vt[W*W][4];
static ll cnt[64];
static int untried[1<<16];
static unsigned char inlist[W*W];
static unsigned int stamp[W*W*4], curst; static unsigned char dd[W*W*4];
static int dq[1<<22];
static unsigned char npot[W*W]; static unsigned int nstamp[W*W]; // count of distinct potentials reached
// returns 1 if some superset (using allowed cells) within budget R could twist
static int canTwist(int R){
  curst++; int qh=1<<21, qt=1<<21;
  extern int setlist[], setn;
  for(int i=0;i<setn;i++){int v=setlist[i]; int s=v*4+pot[v]; stamp[s]=curst; dd[s]=0; dq[qt++]=s; nstamp[v]=curst; npot[v]=pot[v];}
  while(qh<qt){
    int s=dq[qh++]; int v=s>>2,p=s&3; int d=dd[s];
    for(int k=0;k<4;k++){int w=nb[v][k]; if(w<0) continue;
      int c;
      if(inset[w]) c=0; else if(!seen[w]||inlist[w]) c=1; else continue;
      int nd=d+c; if(nd>R) continue;
      int wp=(p+vt[v][k])&3;
      if(nstamp[w]==curst){ if(npot[w]!=wp) return 1; }
      else {nstamp[w]=curst; npot[w]=wp;}
      int ws=w*4+wp;
      if(stamp[ws]==curst && dd[ws]<=nd) continue;
      stamp[ws]=curst; dd[ws]=nd;
      if(c==0) dq[--qh]=ws; else dq[qt++]=ws;
    }
  }
  return 0;
}
int setlist[64], setn;
static void build(){
  for(int x=0;x<W;x++)for(int y=0;y<W;y++){int c=x*W+y;
    for(int d=0;d<4;d++){nb[c][d]=-1;vt[c][d]=0;}
    if(x<1) continue;
    nb[c][0]=(x+1<W)?(x+1)*W+y:-1;
    nb[c][1]=(y+1<W)?x*W+y+1:-1;
    if(x>1){nb[c][2]=(x-1)*W+y;} else if(y>=1){nb[c][2]=y*W+0; vt[c][2]=1;} else nb[c][2]=-1; // (0,0) is the excluded centre
    if(y>0){nb[c][3]=x*W+y-1;} else {nb[c][3]=1*W+x; vt[c][3]=3;}
  }
}
static int twistcheck(int v){ // v just put in set with pot[v]
  for(int d=0;d<4;d++){int w=nb[v][d]; if(w>=0&&inset[w]&&pot[w]!=((pot[v]+vt[v][d])&3)) return 1;}
  return 0;
}
// untried[lo..hi) is the untried stack region
static int K=1,RR=0; static long long nodeidx;
static void rec(int lo,int hi,int size,int tw){
  if(size==4){ if((nodeidx++)%K!=RR) return; }
  // size = current set size (>=1); count this set
  if(tw) cnt[size]++;
  if(size==N) return;
  if(size==N-1){ // leaf level
    if(tw){cnt[N]+=hi-lo; return;}
    for(int i=lo;i<hi;i++){int v=untried[i]; inset[v]=1; int t=tw||twistcheck(v); inset[v]=0; if(t) cnt[N]++;}
    return;
  }
  for(int i=lo;i<hi;i++){
    int v=untried[i];
    inset[v]=1; int t=tw||twistcheck(v);
    setlist[setn++]=v;
    int nh=hi; // new untried: copy remaining i+1..hi then add new neighbours
    int base=hi;
    for(int j=i+1;j<hi;j++) untried[nh++]=untried[j];
    for(int d=0;d<4;d++){int w=nb[v][d]; if(w>=0&&!seen[w]){seen[w]=1; pot[w]=(pot[v]+vt[v][d])&3; untried[nh++]=w;}}
    int ok=1;
    if(!t && size+1<=N-2){ for(int j=base;j<nh;j++) inlist[untried[j]]=1; ok=canTwist(N-size-1); for(int j=base;j<nh;j++) inlist[untried[j]]=0; }
    if(ok) rec(base,nh,size+1,t);
    setn--;
    for(int j=hi+(hi-i-1);j<nh;j++) seen[untried[j]]=0;
    inset[v]=0;
  }
}
int main(int argc,char**argv){
  N=atoi(argv[1]); if(argc>3){K=atoi(argv[2]);RR=atoi(argv[3]);} build();
  for(int m=1;2*m<=N;m++){
    memset(seen,0,sizeof seen);
    for(int k=1;k<=m;k++) seen[k*W+k]=1; for(int y=0;y<W;y++) seen[0*W+y]=1; // forbid smaller diagonal cells, root marked
    int r=m*W+m; pot[r]=0; inset[r]=1;
    int tw=twistcheck(r); setn=0; setlist[setn++]=r;
    int hi=0; for(int d=0;d<4;d++){int w=nb[r][d]; if(w>=0&&!seen[w]){seen[w]=1;pot[w]=vt[r][d]&3;untried[hi++]=w;}}
    rec(0,hi,1,tw);
    inset[r]=0;
  }
  for(int k=1;k<=N;k++) printf("%d %lld\n",k,cnt[k]);
  return 0;
}
