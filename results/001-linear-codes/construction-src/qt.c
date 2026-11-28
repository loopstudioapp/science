// Random search over one-generator quasi-twisted codes.
// usage: qt q k ell lambda m T seconds seed fcoeffs(c0,c1,...,c_{ell-k}, monic) [ext e T_e ...]
// generator rows: x^i * f * h_j mod (x^ell - lambda), j=1..m, i=0..k-1 ; h_j random deg<k.
// prints codes with d>=T; also tries extension by e columns achieving T_e.
#include "md.h"
#include <time.h>
static GF F;static uint64_t rs;static inline uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static double now(){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec+ts.tv_nsec*1e-9;}
static int q,k,ell,lam,m;
static void polmulmod(const int*a,const int*b,int*c){int t[600]={0};for(int i=0;i<ell;i++)if(a[i])for(int j=0;j<ell;j++)if(b[j])t[i+j]=F.add[t[i+j]][F.mul[a[i]][b[j]]];
  for(int i=2*ell-2;i>=ell;i--)if(t[i]){t[i-ell]=F.add[t[i-ell]][F.mul[t[i]][lam]];t[i]=0;}for(int i=0;i<ell;i++)c[i]=t[i];}
// enumerate all codewords (projective messages) with weight < W ; store messages
static int nlow;static uint8_t lowmsg[200000][16];
static void lowwords(const Code*C,int W){nlow=0;long long tot=1;for(int i=0;i<C->k;i++)tot*=q;
  uint8_t v[MAXN];for(long long x=1;x<tot;x++){uint8_t u[16];long long y=x;int first=-1;for(int i=C->k-1;i>=0;i--){u[i]=y%q;y/=q;}
    for(int i=0;i<C->k;i++)if(u[i]){first=i;break;}if(u[first]!=1)continue;
    memset(v,0,C->n);for(int i=0;i<C->k;i++)if(u[i]){const uint8_t*mr=F.mul[u[i]];for(int j=0;j<C->n;j++)v[j]=F.add[v[j]][mr[C->g[i][j]]];}
    int w=wt(v,C->n);if(w<W){if(nlow<200000)memcpy(lowmsg[nlow],u,16);nlow++;}}}
int main(int argc,char**argv){q=atoi(argv[1]);k=atoi(argv[2]);ell=atoi(argv[3]);lam=atoi(argv[4]);m=atoi(argv[5]);int T=atoi(argv[6]);double lim=atof(argv[7]);rs=atoll(argv[8])*0x9E3779B97F4A7C15ULL+7;
  gf_init(&F,q);int f[300]={0};int df=ell-k;char*s=argv[9];for(int i=0;i<=df;i++){f[i]=atoi(s);while(*s&&*s!=',')s++;if(*s)s++;}
  int ne=0,E[8],TE[8];for(int a=10;a+1<argc;a+=2){E[ne]=atoi(argv[a]);TE[ne]=atoi(argv[a+1]);ne++;}
  static Code C;C.k=k;C.n=m*ell;double t0=now();long long tries=0;int hist[300]={0};int found=0;
  while(now()-t0<lim){tries++;
    for(int j=0;j<m;j++){int h[300]={0},g[300];for(int i=0;i<k;i++)h[i]=rnd()%q;if(j==0)h[0]=1;polmulmod(h,f,g); // note f padded
      int a[300];for(int i=0;i<ell;i++)a[i]=g[i];
      for(int r=0;r<k;r++){for(int i=0;i<ell;i++)C.g[r][j*ell+i]=a[i];int b0=a[ell-1];for(int i=ell-1;i>0;i--)a[i]=a[i-1];a[0]=F.mul[b0][lam];}}
    // rank check
    {uint8_t M[MAXK][MAXN];memcpy(M,C.g,sizeof(M));int ord[MAXN],piv[MAXK];for(int i=0;i<C.n;i++)ord[i]=i;if(rref_order(&F,M,k,C.n,ord,C.n,piv)<k)continue;}
    int tmin=T;for(int e=0;e<ne;e++)if(TE[e]-E[e]<tmin)tmin=TE[e]-E[e];
    int dd=min_distance(&F,&C,tmin,NULL,0);
    if(dd<300)hist[dd]++;
    if(dd>=T){found++;printf("FOUND q=%d n=%d k=%d d>=%d ell=%d lam=%d m=%d\n",q,C.n,k,dd,ell,lam,m);
      printf("G %d %d\n",k,C.n);for(int r=0;r<k;r++){for(int i=0;i<C.n;i++)printf("%d ",C.g[r][i]);printf("\n");}fflush(stdout);}
    // extension attempts
    for(int e=0;e<ne;e++){int need=TE[e];int D=dd; if(D<need-E[e])continue; if(dd>=need)continue;
      // low weight words relative to need
      lowwords(&C,need);if(nlow>=200000)continue;
      // greedy: choose E[e] columns; each low word u needs (need - wt) nonorth columns. Just random restarts of greedy.
      long long tot=1;for(int i=0;i<k;i++)tot*=q;
      int deficit[200000];// recompute weights
      for(int x=0;x<nlow;x++){uint8_t v[MAXN];memset(v,0,C.n);for(int i=0;i<k;i++)if(lowmsg[x][i]){const uint8_t*mr=F.mul[lowmsg[x][i]];for(int j=0;j<C.n;j++)v[j]=F.add[v[j]][mr[C.g[i][j]]];}deficit[x]=need-wt(v,C.n);}
      int ok=0;uint8_t cols[8][16];
      for(int rep=0;rep<50&&!ok;rep++){int def[200000];memcpy(def,deficit,sizeof(int)*nlow);
        for(int c=0;c<E[e];c++){ // pick best random point among 300 samples
          int best=-1;uint8_t bp[16];
          for(int smp=0;smp<300;smp++){uint8_t p[16];for(int i=0;i<k;i++)p[i]=rnd()%q;int sc=0,zero=1;for(int i=0;i<k;i++)if(p[i])zero=0;if(zero)continue;
            for(int x=0;x<nlow;x++)if(def[x]>0){int s2=0;for(int i=0;i<k;i++)s2=F.add[s2][F.mul[lowmsg[x][i]][p[i]]];if(s2)sc+= (def[x]> E[e]-c-1)?1000:1;}
            if(sc>best){best=sc;memcpy(bp,p,16);}}
          memcpy(cols[c],bp,16);
          for(int x=0;x<nlow;x++)if(def[x]>0){int s2=0;for(int i=0;i<k;i++)s2=F.add[s2][F.mul[lowmsg[x][i]][bp[i]]];if(s2)def[x]--;}}
        ok=1;for(int x=0;x<nlow;x++)if(def[x]>0){ok=0;break;}}
      if(ok){static Code C2;C2=C;C2.n=C.n+E[e];for(int c=0;c<E[e];c++)for(int r=0;r<k;r++)C2.g[r][C.n+c]=cols[c][r];
        int d2=min_distance(&F,&C2,0,NULL,0);
        if(d2>=need){found++;printf("FOUND q=%d n=%d k=%d d=%d ell=%d lam=%d m=%d ext=%d\n",q,C2.n,k,d2,ell,lam,m,E[e]);
          printf("G %d %d\n",k,C2.n);for(int r=0;r<k;r++){for(int i=0;i<C2.n;i++)printf("%d ",C2.g[r][i]);printf("\n");}fflush(stdout);}}
    }
  }
  fprintf(stderr,"q=%d k=%d ell=%d lam=%d m=%d n=%d T=%d tries=%lld found=%d hist:",q,k,ell,lam,m,m*ell,T,tries,found);
  for(int i=0;i<300;i++)if(hist[i])fprintf(stderr," %d:%d",i,hist[i]);fprintf(stderr,"\n");return 0;}
