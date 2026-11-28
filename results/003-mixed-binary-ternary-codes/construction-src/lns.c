// Large-neighbourhood search ("remove and refill") for codes over mixed alphabets.
// usage: lns SPEC d codefile seconds seed Rmin Rmax mwis_ms outprefix [target]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <immintrin.h>
#define MAXN 16
static int n,d,Q[MAXN]; static long long NW, Wt[MAXN];
static uint64_t rs=88172645463325252ULL, rs2=1234567;
static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static inline uint64_t rnd2(void){ rs2^=rs2<<13; rs2^=rs2>>7; rs2^=rs2<<17; return rs2; }
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static inline void decode(long long id,uint8_t*x){for(int c=0;c<n;c++){x[c]=id%Q[c];id/=Q[c];}}
static inline long long encode(const uint8_t*x){long long id=0;for(int c=n-1;c>=0;c--)id=id*Q[c]+x[c];return id;}
static inline int hdist(long long a,long long b){int s=0;for(int c=0;c<n;c++){s+=(a%Q[c])!=(b%Q[c]);a/=Q[c];b/=Q[c];}return s;}
// globals used by mwis2.h
static int NV; static int *wt; static uint64_t *adj; static int WB;
#include "mwis2.h"

static uint16_t *cnt;   // number of codewords within distance <= d-1
static uint8_t *isc;    // codeword flag
static long long *code; static int M, cap;
// ball enumeration
typedef void (*visit_fn)(long long);
static uint8_t bx[MAXN];
static void ball_rec(int c,int left,long long id,visit_fn f){
  if(c==n){f(id);return;}
  ball_rec(c+1,left,id,f);
  if(left>0){ for(int s=0;s<Q[c];s++) if(s!=bx[c]) ball_rec(c+1,left-1,id+(long long)(s-bx[c])*Wt[c],f); }
}
static void ball(long long center,int r,visit_fn f){decode(center,bx);ball_rec(0,r,center,f);}
static void v_inc(long long y){cnt[y]++;}
static void v_dec(long long y){cnt[y]--;}
static long long *cand; static int ncand, candcap; static uint8_t *mark;
static void v_coll(long long y){ if(!mark[y]&&cnt[y]==0&&!isc[y]){mark[y]=1; if(ncand<candcap)cand[ncand++]=y;} }
static void addcw(long long x){isc[x]=1;code[M++]=x;ball(x,d-1,v_inc);}
static void remcw_idx(int i){long long x=code[i];isc[x]=0;ball(x,d-1,v_dec);code[i]=code[--M];}

static void save(const char*pre,const char*seed){
  char fn[512];sprintf(fn,"%s_%d_s%s.txt",pre,M,seed);FILE*f=fopen(fn,"w");uint8_t x[MAXN];
  for(int i=0;i<M;i++){decode(code[i],x);for(int c=0;c<n;c++)fputc('0'+x[c],f);fputc('\n',f);} fclose(f);
  printf("SAVED %s\n",fn);fflush(stdout);
}
int main(int argc,char**argv){
  if(argc<10){fprintf(stderr,"usage: lns SPEC d codefile seconds seed Rmin Rmax mwis_ms outprefix [target]\n");return 1;}
  n=0;char*sp=strdup(argv[1]);for(char*t=strtok(sp,",");t;t=strtok(NULL,",")){int q,r;sscanf(t,"%dx%d",&q,&r);for(int i=0;i<r;i++)Q[n++]=q;}
  d=atoi(argv[2]); double secs=atof(argv[4]); rs^=strtoull(argv[5],0,10)*0x9E3779B97F4A7C15ULL; rs2^=rs*3;
  int Rmin=atoi(argv[6]),Rmax=atoi(argv[7]); double mms=atof(argv[8])/1000.0; const char*pre=argv[9];
  int target=argc>10?atoi(argv[10]):1<<30;
  NW=1;for(int c=0;c<n;c++){Wt[c]=NW;NW*=Q[c];}
  cnt=calloc(NW,2); isc=calloc(NW,1); mark=calloc(NW,1); cap=1<<22; code=malloc(sizeof(long long)*cap);
  candcap=60000; cand=malloc(sizeof(long long)*candcap);
  // read code
  FILE*f=fopen(argv[3],"r"); char line[256]; uint8_t x[MAXN];
  while(fgets(line,sizeof line,f)){ int L=0; for(char*p=line;*p&&L<=n;p++) if(*p>='0'&&*p<='9') x[L++]=*p-'0'; if(L!=n)continue; long long id=encode(x);
    if(cnt[id]){fprintf(stderr,"input word conflicts/duplicate\n");return 2;} addcw(id);} fclose(f);
  int M0=M; printf("loaded M=%d\n",M);
  // greedy fill free words (maximality)
  for(long long y=0;y<NW;y++) if(!cnt[y]) addcw(y);
  printf("after fill M=%d\n",M); fflush(stdout);
  int best=M; if(M>M0) save(pre,argv[5]);
  double t0=now(); long long it=0, acc=0, imp=0;
  long long *removed=malloc(sizeof(long long)*cap);
  while(now()-t0<secs){
    it++;
    int R=Rmin+rnd()%(Rmax-Rmin+1);
    long long c0 = (rnd()%2)? code[rnd()%M] : (long long)(rnd()%NW);
    // remove codewords within distance R of c0
    int k=0; for(int i=0;i<M;){ if(hdist(code[i],c0)<=R){removed[k++]=code[i];remcw_idx(i);} else i++; }
    // collect candidates: free words near removed words
    ncand=0; for(int j=0;j<k;j++) ball(removed[j],d-1,v_coll);
    for(int j=0;j<ncand;j++)mark[cand[j]]=0;
    int over = ncand>=candcap || ncand>30000;
    int got=-1; int *bs=NULL; int bn=0;
    if(!over && ncand>0){
      NV=ncand; WB=(NV+63)/64; adj=calloc((size_t)NV*WB,8); wt=malloc(sizeof(int)*NV);
      for(int a=0;a<NV;a++){wt[a]=1; for(int b=a+1;b<NV;b++) if(hdist(cand[a],cand[b])<d){adj[(size_t)a*WB+(b>>6)]|=1ULL<<(b&63);adj[(size_t)b*WB+(a>>6)]|=1ULL<<(a&63);} }
      bs=malloc(sizeof(int)*NV); got=(int)mwis2(mms,bs,&bn);
    }
    if(got>=k){ for(int j=0;j<bn;j++) addcw(cand[bs[j]]); acc++; if(got>k)imp++; }
    else { for(int j=0;j<k;j++) addcw(removed[j]); }
    if(bs){free(bs);free(adj);free(wt);}
    if(M>best){best=M; printf("it %lld R=%d k=%d cand=%d -> M=%d (t=%.0f)\n",it,R,k,ncand,M,now()-t0); fflush(stdout); save(pre,argv[5]); if(M>=target){}}
    if(it%2000==0){printf("it %lld M=%d acc=%lld imp=%lld t=%.0f\n",it,M,acc,imp,now()-t0);fflush(stdout);}
  }
  printf("done M=%d best=%d it=%lld\n",M,best,it);
  return 0;
}
