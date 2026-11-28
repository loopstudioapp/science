// lns: plateau (1,1)-swap local search for constant weight codes A(n,d,w).
// usage: lns n w d init_file(or -) timelimit seed outfile [kickprob]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef uint64_t u64;
static int n,w,d,mi;
static u64 C[70][70];
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static inline u64 rnk(u64 m){u64 r=0;int i=1;while(m){int p=__builtin_ctzll(m);r+=C[p][i];i++;m&=m-1;}return r;}
static u64 rs=88172645463325252ULL; static inline u64 xr(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static u64 N; static u64*sets; static uint16_t*conf; static uint8_t*inS;
static uint32_t *L0,*L1,*p0,*p1; static u64 n0=0,n1=0;
static uint32_t *code,*cpos; static long M=0;
#define NONE 0xffffffffu
static inline void lrem(uint32_t*L,uint32_t*p,u64*nl,uint32_t x){uint32_t i=p[x];uint32_t y=L[--(*nl)];L[i]=y;p[y]=i;p[x]=NONE;}
static inline void ladd(uint32_t*L,uint32_t*p,u64*nl,uint32_t x){p[x]=*nl;L[(*nl)++]=x;}
static inline void setconf(uint32_t x,int nc){int oc=conf[x];conf[x]=nc; if(inS[x])return;
  if(oc==0)lrem(L0,p0,&n0,x); else if(oc==1)lrem(L1,p1,&n1,x);
  if(nc==0)ladd(L0,p0,&n0,x); else if(nc==1)ladd(L1,p1,&n1,x);}
// enumerate neighbors (sets with intersection > mi, excluding itself)
static uint32_t *nb; static int nnb;
static void neigh(u64 r){int rp[64],cp[64],nr=0,nc=0;for(int q=0;q<n;q++){if(r>>q&1)rp[nr++]=q;else cp[nc++]=q;}
  nnb=0;
  for(int t=mi+1;t<w;t++){int s1[64],s2[64];for(int q=0;q<t;q++)s1[q]=q;
    while(1){u64 base=0;for(int q=0;q<t;q++)base|=1ULL<<rp[s1[q]];int k2=w-t;for(int q=0;q<k2;q++)s2[q]=q;
      while(1){u64 m=base;for(int q=0;q<k2;q++)m|=1ULL<<cp[s2[q]];nb[nnb++]=rnk(m);
        int q=k2-1;while(q>=0&&s2[q]==nc-k2+q)q--;if(q<0)break;s2[q]++;for(int j=q+1;j<k2;j++)s2[j]=s2[j-1]+1;}
      int q=t-1;while(q>=0&&s1[q]==nr-t+q)q--;if(q<0)break;s1[q]++;for(int j=q+1;j<t;j++)s1[j]=s1[j-1]+1;}}}
static void addw(uint32_t x){ // x must have conf 0 or caller handles
  if(conf[x]==0)lrem(L0,p0,&n0,x); else if(conf[x]==1)lrem(L1,p1,&n1,x);
  inS[x]=1; cpos[x]=M; code[M++]=x;
  neigh(sets[x]); for(int i=0;i<nnb;i++)setconf(nb[i],conf[nb[i]]+1);}
static void remw(uint32_t x){
  inS[x]=0; uint32_t i=cpos[x]; uint32_t y=code[--M]; code[i]=y; cpos[y]=i;
  if(conf[x]==0)ladd(L0,p0,&n0,x); else if(conf[x]==1)ladd(L1,p1,&n1,x);
  neigh(sets[x]); for(int k=0;k<nnb;k++)setconf(nb[k],conf[nb[k]]-1);}
int main(int argc,char**argv){
  if(argc<8){fprintf(stderr,"usage\n");return 1;}
  n=atoi(argv[1]);w=atoi(argv[2]);d=atoi(argv[3]);mi=w-d/2;
  double tl=atof(argv[5]); rs^=(u64)atoll(argv[6])*0x9E3779B97F4A7C15ULL;for(int i=0;i<10;i++)xr();
  double kick=argc>8?atof(argv[8]):0.001; int K=argc>9?atoi(argv[9]):0; int R=argc>10?atoi(argv[10]):8;
  for(int i=0;i<70;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=C[i-1][j-1]+(j<=i-1?C[i-1][j]:0);}
  N=C[n][w]; sets=malloc(N*8);
  {u64 m=(1ULL<<w)-1;for(u64 i=0;i<N;i++){sets[i]=m;u64 t=m|(m-1);m=(t+1)|(((~t&-~t)-1)>>(__builtin_ctzll(m)+1));}}
  conf=calloc(N,2);inS=calloc(N,1);L0=malloc(N*4);L1=malloc(N*4);p0=malloc(N*4);p1=malloc(N*4);
  code=malloc(N*4);cpos=malloc(N*4); nb=malloc(sizeof(uint32_t)*2000000);
  for(u64 i=0;i<N;i++){p1[i]=NONE;ladd(L0,p0,&n0,i);}
  uint32_t*tabu=calloc(N,4);
  if(strcmp(argv[4],"-")){FILE*f=fopen(argv[4],"r");char line[1024];
    while(fgets(line,1024,f)){if(line[0]=='#'||line[0]=='\n')continue;u64 m=0;char*s=line;int k=0;
      while(1){char*e;long v=strtol(s,&e,10);if(e==s)break;m|=1ULL<<v;k++;s=e;}
      if(k!=w){continue;} uint32_t x=rnk(m); if(!inS[x]&&conf[x]==0)addw(x); else fprintf(stderr,"skip init word\n");}
    fclose(f);}
  fprintf(stderr,"init M=%ld\n",M);
  long best=M; uint32_t*bestc=malloc(N*4); memcpy(bestc,code,M*4); long bestM=M;
  double t0=now(),tlast=t0; long it=0;
  while(1){it++;
    if((it&1023)==0){double t=now(); if(t-t0>tl)break; if(t-tlast>30){tlast=t;fprintf(stderr,"t=%.0f it=%ld M=%ld best=%ld n0=%llu n1=%llu\n",t-t0,it,M,best,(unsigned long long)n0,(unsigned long long)n1);}}
    if(n0>0){uint32_t x=L0[xr()%n0];addw(x);}
    else if(K>0){
      // destroy-repair: remove K words near random word y, re-fill by randomized greedy (R tries)
      uint32_t y=code[xr()%M]; u64 ys=sets[y]; uint32_t rem[256]; int nr=0; rem[nr++]=y;
      int att=0; while(nr<K && att<5000){att++; uint32_t z=code[xr()%M]; if(__builtin_popcountll(sets[z]&ys)>=1){int dup=0;for(int i=0;i<nr;i++)if(rem[i]==z)dup=1; if(!dup)rem[nr++]=z;}}
      for(int i=0;i<nr;i++)remw(rem[i]);
      long Mb=M; uint32_t bestadd[512];int nbest=-1;
      for(int r=0;r<R;r++){ uint32_t added[512];int na=0;
        while(n0>0&&na<500){uint32_t x=L0[xr()%n0];addw(x);added[na++]=x;}
        if(na>nbest || (na==nbest && (xr()&1))){nbest=na;memcpy(bestadd,added,na*4);}
        for(int i=na-1;i>=0;i--)remw(added[i]);
        if(nbest>nr)break;
      }
      if(nbest>=nr){for(int i=0;i<nbest;i++)addw(bestadd[i]);}
      else for(int i=0;i<nr;i++)addw(rem[i]);
      (void)Mb;
    }
    else if(n1>0 && (double)(xr()%1000000)/1e6>=kick){
      uint32_t x=0;int tries=0; do{x=L1[xr()%n1];tries++;}while(tabu[x]>it&&tries<20);
      neigh(sets[x]); uint32_t y=NONE; for(int i=0;i<nnb;i++)if(inS[nb[i]]){y=nb[i];break;}
      if(y==NONE){fprintf(stderr,"bug\n");return 2;}
      remw(y); tabu[y]=it+1+ (xr()%(1+M/8)); addw(x);
    } else { if(M>0){uint32_t y=code[xr()%M];remw(y);tabu[y]=it+M;} }
    if(M>best){best=M;memcpy(bestc,code,M*4);bestM=M;fprintf(stderr,"t=%.1f best=%ld\n",now()-t0,best);
      FILE*o=fopen(argv[7],"w");for(long i=0;i<bestM;i++){u64 r=sets[bestc[i]];int first=1;for(int q=0;q<n;q++)if(r>>q&1){fprintf(o,first?"%d":" %d",q);first=0;}fprintf(o,"\n");}fclose(o);}
  }
  printf("RESULT n=%d w=%d d=%d best=%ld\n",n,w,d,best);
  FILE*o=fopen(argv[7],"w");for(long i=0;i<bestM;i++){u64 r=sets[bestc[i]];int first=1;for(int q=0;q<n;q++)if(r>>q&1){fprintf(o,first?"%d":" %d",q);first=0;}fprintf(o,"\n");}fclose(o);
  return 0;
}
