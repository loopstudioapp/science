// Tabu / min-conflicts search for codes over mixed alphabets with min Hamming distance d.
// usage: ts "q1,q2,...|or q^n spec" d M seconds seed [outfile]
// alphabet spec: e.g. "3x14" (14 ternary coords) or "2x4,3x10" (mixed)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#define MAXM 4096
#define MAXN 64
static int n, d, M, Q[MAXN];
static uint8_t W[MAXM][MAXN];
static int D[MAXM][MAXM];
static long long cost;
static int tabu[MAXM][MAXN];
static uint64_t rs;
static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static inline int pen(int x){ return x<d ? (d-x)*(d-x) : 0; }
static int conf[MAXM], nconf, inconf[MAXM]; // number of conflicts per word
static int cc[MAXM];
static void recompute(void){
  cost=0; for(int i=0;i<M;i++)cc[i]=0;
  for(int i=0;i<M;i++)for(int j=i+1;j<M;j++){int x=0;for(int c=0;c<n;c++)x+=W[i][c]!=W[j][c];D[i][j]=D[j][i]=x; if(x<d){cost+=pen(x);cc[i]++;cc[j]++;}}
}
int main(int argc,char**argv){
  if(argc<6){fprintf(stderr,"usage\n");return 1;}
  n=0; char*sp=strdup(argv[1]); for(char*t=strtok(sp,",");t;t=strtok(NULL,",")){int q,r;if(sscanf(t,"%dx%d",&q,&r)!=2){fprintf(stderr,"bad spec\n");return 1;} for(int i=0;i<r;i++)Q[n++]=q;}
  d=atoi(argv[2]); M=atoi(argv[3]); double secs=atof(argv[4]); rs=strtoull(argv[5],0,10)*2654435761ULL+88172645463325252ULL;
  const char*out=argc>6?argv[6]:NULL;
  for(int i=0;i<M;i++)for(int c=0;c<n;c++)W[i][c]=rnd()%Q[c];
  recompute();
  long long best=cost, it=0; clock_t t0=clock();
  static long long dl[MAXN][8];
  while(cost>0){
    it++;
    if((it&1023)==0){ double el=(double)(clock()-t0)/CLOCKS_PER_SEC; if(el>secs)break; }
    // pick random conflicted word
    int i; int tries=0; do{ i=rnd()%M; tries++; }while(cc[i]==0 && tries<1000);
    if(cc[i]==0) { for(i=0;i<M;i++) if(cc[i]) break; }
    // evaluate all moves
    for(int c=0;c<n;c++)for(int s=0;s<Q[c];s++)dl[c][s]=0;
    for(int j=0;j<M;j++){ if(j==i)continue; int x=D[i][j]; if(x>d)continue; int p0=pen(x);
      int pm=pen(x-1)-p0, pp=pen(x+1)-p0; // decrease or increase by 1
      for(int c=0;c<n;c++){ int a=W[i][c], b=W[j][c];
        if(a==b){ // changing to any s!=b increases distance
          for(int s=0;s<Q[c];s++) if(s!=a) dl[c][s]+=pp;
        } else { // changing to b decreases
          dl[c][b]+=pm;
        }
      }
    }
    long long bd=1LL<<60; int bc=-1,bs=-1, nb=0;
    for(int c=0;c<n;c++)for(int s=0;s<Q[c];s++){ if(s==W[i][c])continue; long long v=dl[c][s];
      int ist = tabu[i][c] > it; if(ist && cost+v>=best) continue;
      if(v<bd){bd=v;bc=c;bs=s;nb=1;} else if(v==bd){ nb++; if(rnd()%nb==0){bc=c;bs=s;} } }
    if(bc<0 || (rnd()%100)<2){ bc=rnd()%n; do bs=rnd()%Q[bc]; while(bs==W[i][bc]); }
    // apply
    int a=W[i][bc];
    for(int j=0;j<M;j++){ if(j==i)continue; int x=D[i][j]; int nx=x+((W[j][bc]!=bs)-(W[j][bc]!=a)); if(nx!=x){ cost+=pen(nx)-pen(x); if(x<d&&nx>=d){cc[i]--;cc[j]--;} if(x>=d&&nx<d){cc[i]++;cc[j]++;} D[i][j]=D[j][i]=nx; } }
    W[i][bc]=bs; tabu[i][bc]=it+5+rnd()%10;
    if(cost<best)best=cost;
  }
  double el=(double)(clock()-t0)/CLOCKS_PER_SEC;
  if(cost==0){
    // verify
    recompute(); if(cost!=0){printf("VERIFY FAIL\n");return 2;}
    printf("FOUND M=%d d=%d n=%d it=%lld t=%.1f\n",M,d,n,it,el);
    FILE*f=out?fopen(out,"w"):stdout;
    for(int i2=0;i2<M;i2++){for(int c=0;c<n;c++)fputc('0'+W[i2][c],f);fputc('\n',f);} if(out)fclose(f);
    return 0;
  }
  printf("FAIL M=%d best=%lld it=%lld t=%.1f\n",M,best,it,el); return 1;
}
