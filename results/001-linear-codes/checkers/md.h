// Minimum distance of linear codes over GF(q) via Brouwer-Zimmermann with disjoint information sets.
#pragma once
#include "gf.h"
#include <string.h>
#define MAXN 260
#define MAXK 260
typedef struct { int n,k; uint8_t g[MAXK][MAXN]; } Code;

// Row reduce matrix M (k x n) to systematic form on a set of pivot columns chosen greedily from 'order'.
// Returns rank; piv[] receives pivot columns. Operates in place.
static int rref_order(const GF*F,uint8_t M[][MAXN],int k,int n,const int*order,int nord,int*piv){
  int r=0;
  for(int oi=0;oi<nord&&r<k;oi++){int c=order[oi];int pr=-1;
    for(int i=r;i<k;i++)if(M[i][c]){pr=i;break;}
    if(pr<0)continue;
    if(pr!=r){uint8_t t[MAXN];memcpy(t,M[pr],n);memcpy(M[pr],M[r],n);memcpy(M[r],t,n);}
    uint8_t iv=F->inv[M[r][c]];for(int j=0;j<n;j++)M[r][j]=F->mul[M[r][j]][iv];
    for(int i=0;i<k;i++)if(i!=r&&M[i][c]){uint8_t f=F->neg[M[i][c]];for(int j=0;j<n;j++)M[i][j]=F->add[M[i][j]][F->mul[f][M[r][j]]];}
    piv[r++]=c;}
  return r;}

typedef struct { int nmat; int rank[MAXN]; uint8_t (*mat)[MAXK][MAXN]; } ISets;

// enumeration state
typedef struct { const GF*F; int n,k; uint8_t (*G)[MAXN]; int w; int best; int target; long long cnt; uint8_t stack[64][MAXN]; uint8_t bestword[MAXN]; } Enum;

static inline int wt(const uint8_t*v,int n){int s=0;for(int i=0;i<n;i++)s+=(v[i]!=0);return s;}

// enumerate all weight-w combinations of rows (coefficients, first coefficient = 1) ; update best
static void enum_rec(Enum*E,int depth,int start){
  const GF*F=E->F;int n=E->n;
  if(depth==E->w){E->cnt++;int x=wt(E->stack[depth],n);if(x<E->best){E->best=x;memcpy(E->bestword,E->stack[depth],n);}return;}
  for(int i=start;i<=E->k-(E->w-depth);i++){
    int a0=(depth==0)?1:1, a1=(depth==0)?1:F->q-1;
    for(int a=a0;a<=a1;a++){
      uint8_t*src=E->stack[depth],*dst=E->stack[depth+1];const uint8_t*row=E->G[i];
      if(F->q==2){for(int j=0;j<n;j++)dst[j]=src[j]^row[j];}
      else {const uint8_t*mr=F->mul[a];for(int j=0;j<n;j++)dst[j]=F->add[src[j]][mr[row[j]]];}
      enum_rec(E,depth+1,i+1);
      if(E->best<E->target)return; // early abort
    }}}

// Compute min distance. If target>0: returns as soon as d<target is certain (returns found weight, < target) or d>=target is certain (returns >=target lower bound actually achieved: returns min(best, lowerbound)).
// mode target=0: exact distance.
static int min_distance(const GF*F,const Code*C,int target,uint8_t*witness,int verbose){
  int n=C->n,k=C->k;
  static uint8_t mats[MAXN][MAXK][MAXN]; int ranks[MAXN]; int nm=0;
  int used[MAXN]={0}; int order[MAXN];
  uint8_t M[MAXK][MAXN];
  // build information sets: greedy disjoint, then remaining partial
  while(1){int no=0;for(int j=0;j<n;j++)if(!used[j])order[no++]=j; if(no==0)break;
    memcpy(M,C->g,sizeof(M));int piv[MAXK];
    // need to also include all columns to get full rank k representation: first use unused columns, then used
    int ord2[MAXN];int t=0;for(int j=0;j<n;j++)if(!used[j])ord2[t++]=j;for(int j=0;j<n;j++)if(used[j])ord2[t++]=j;
    int r=rref_order(F,M,k,n,ord2,n,piv);
    if(r<k){fprintf(stderr,"generator not full rank (%d<%d)\n",r,k);exit(2);}
    int fresh=0;for(int i=0;i<k;i++)if(!used[piv[i]])fresh++;
    if(fresh==0)break;
    for(int i=0;i<k;i++)used[piv[i]]=1;
    memcpy(mats[nm],M,sizeof(M));ranks[nm]=fresh;nm++;}
  Enum E;E.F=F;E.n=n;E.k=k;E.best=n+1;E.target=target>0?target:0;E.cnt=0;
  memset(E.stack[0],0,n);
  for(int w=1;w<=k;w++){
    for(int m=0;m<nm;m++){E.G=mats[m];E.w=w;enum_rec(&E,0,0);
      if(target>0&&E.best<target){if(witness)memcpy(witness,E.bestword,n);return E.best;}}
    // lower bound after all weight-w vectors on all info sets: codeword not yet seen has weight>w on each info set
    int lb=0;for(int m=0;m<nm;m++){int r=ranks[m];lb+= (w+1 - (k-r)>0)? (w+1-(k-r)) : 0;}
    if(verbose)fprintf(stderr,"w=%d best=%d lb=%d cnt=%lld\n",w,E.best,lb,E.cnt);
    if(lb>=E.best){if(witness)memcpy(witness,E.bestword,n);return E.best;}
    if(target>0&&lb>=target){return lb<E.best?lb:E.best;}
  }
  if(witness)memcpy(witness,E.bestword,n);
  return E.best;}
