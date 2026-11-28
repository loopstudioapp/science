#define REFGAP 1
#define REFREP 3
#define REFSTALL 2000
// Construction X with block-constant augmentation (Cochinescu-style Lemma):
// base QT code C0 [m*ell, k0, d0>=T]; find block-constant j=(b_1^ell|...|b_m^ell) with min wt(C0 + j) >= T - s.
// Result: C = {(c + t j | t^s)} is [m*ell + s, k0+1, >= T].
// usage: augx q k0 ell lam m T s seconds seed fcoeffs
#include "md.h"
#include <time.h>
static GF F;static uint64_t rs;static inline uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static double now(){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec+ts.tv_nsec*1e-9;}
static int q,k,ell,lam,m;
static void polmulmod(const int*a,const int*b,int*c){int t[600]={0};for(int i=0;i<ell;i++)if(a[i])for(int j=0;j<ell;j++)if(b[j])t[i+j]=F.add[t[i+j]][F.mul[a[i]][b[j]]];
  for(int i=2*ell-2;i>=ell;i--)if(t[i]){t[i-ell]=F.add[t[i-ell]][F.mul[t[i]][lam]];t[i]=0;}for(int i=0;i<ell;i++)c[i]=t[i];}
#define MAXD 4000000
static uint8_t *prof; // dangerous profiles: m*q bytes each
int main(int argc,char**argv){q=atoi(argv[1]);k=atoi(argv[2]);ell=atoi(argv[3]);lam=atoi(argv[4]);m=atoi(argv[5]);int T=atoi(argv[6]);int s=atoi(argv[7]);double lim=atof(argv[8]);rs=atoll(argv[9])*0x9E3779B97F4A7C15ULL+11;
  gf_init(&F,q);int f[300]={0};int df=ell-k;char*sp=argv[10];for(int i=0;i<=df;i++){f[i]=atoi(sp);while(*sp&&*sp!=',')sp++;if(*sp)sp++;}
  prof=malloc((size_t)MAXD*m*q);
  static Code C;C.k=k;C.n=m*ell;int n=C.n;double t0=now();long long tries=0,bases=0;int found=0;int bestE=-1;int refBest=-1;long long refines=0;
  long long tot=1;for(int i=0;i<k;i++)tot*=q;
  while(now()-t0<lim&&!found){tries++;
    for(int j=0;j<m;j++){int h[300]={0},g[300];for(int i=0;i<k;i++)h[i]=rnd()%q;if(j==0){memset(h,0,sizeof(h));h[0]=1;}polmulmod(h,f,g);
      int a[300];for(int i=0;i<ell;i++)a[i]=g[i];
      for(int r=0;r<k;r++){for(int i=0;i<ell;i++)C.g[r][j*ell+i]=a[i];int b0=a[ell-1];for(int i=ell-1;i>0;i--)a[i]=a[i-1];a[0]=F.mul[b0][lam];}}
    {uint8_t M[MAXK][MAXN];memcpy(M,C.g,sizeof(M));int ord[MAXN],piv[MAXK];for(int i=0;i<n;i++)ord[i]=i;if(rref_order(&F,M,k,n,ord,n,piv)<k)continue;}
    int dd=min_distance(&F,&C,T,NULL,0);
    if(dd<T)continue;
    bases++;
    // enumerate all codewords incl. 0; build dangerous profiles
    long long nd=0;int overflow=0;uint8_t v[MAXN];
    for(long long x=0;x<tot;x++){long long y=x;memset(v,0,n);
      for(int i=0;i<k;i++){int u=y%q;y/=q;if(u){const uint8_t*mr=F.mul[u];for(int jj=0;jj<n;jj++)v[jj]=F.add[v[jj]][mr[C.g[i][jj]]];}}
      uint8_t cnt[16][16];memset(cnt,0,sizeof(cnt));int maxs=0;
      for(int b=0;b<m;b++){for(int i=0;i<ell;i++)cnt[b][v[b*ell+i]]++;int mx=0;for(int a=0;a<q;a++)if(cnt[b][a]>mx)mx=cnt[b][a];maxs+=mx;}
      if(n-maxs>=T-s)continue; // never violates
      if(nd>=MAXD){overflow=1;break;}
      uint8_t*P=prof+(size_t)nd*m*q;for(int b=0;b<m;b++)for(int a=0;a<q;a++)P[b*q+a]=cnt[b][a];nd++;}
    if(overflow){fprintf(stderr,"overflow\n");continue;}
    // scan projective j
    long long tj=1;for(int i=0;i<m;i++)tj*=q; int baseBest=-1,bestb[16];
    for(long long x=1;x<tj;x++){int b[16];long long y=x;for(int i=0;i<m;i++){b[i]=y%q;y/=q;}
      int first=-1;for(int i=0;i<m;i++)if(b[i]){first=i;break;}if(b[first]!=1)continue;
      int nb[16];for(int i=0;i<m;i++)nb[i]=F.neg[b[i]];
      int emin=n+1;
      for(long long p=0;p<nd;p++){const uint8_t*P=prof+(size_t)p*m*q;int w=n;for(int i=0;i<m;i++)w-=P[i*q+nb[i]];if(w<emin){emin=w;if(emin<T-s)break;}}
      if(emin>bestE)bestE=emin; if(emin>baseBest){baseBest=emin;for(int i=0;i<m;i++)bestb[i]=b[i];}
      if(emin>=T-s){ // build and verify
        static Code C2;C2.k=k+1;C2.n=n+s;memset(C2.g,0,sizeof(C2.g));
        for(int r=0;r<k;r++)for(int i=0;i<n;i++)C2.g[r][i]=C.g[r][i];
        for(int i=0;i<m;i++)for(int t=0;t<ell;t++)C2.g[k][i*ell+t]=b[i];
        for(int t=0;t<s;t++)C2.g[k][n+t]=1;
        int d2=min_distance(&F,&C2,0,NULL,0);
        printf("FOUND q=%d n=%d k=%d d=%d base=[%d,%d,%d] ell=%d lam=%d m=%d s=%d j=",q,n+s,k+1,d2,n,k,dd,ell,lam,m,s);for(int i=0;i<m;i++)printf("%d",b[i]);printf("\n");
        printf("G %d %d\n",k+1,n+s);for(int r=0;r<k+1;r++){for(int i=0;i<n+s;i++)printf("%d ",C2.g[r][i]);printf("\n");}fflush(stdout);
        if(d2>=T){found=1;break;}}
    }

    if(!found && baseBest>=T-s-REFGAP && (size_t)tot*n<=700000000ULL){
      static uint8_t*CW=NULL;static int*dist=NULL;static size_t cap=0;
      if(cap<(size_t)tot*n){free(CW);free(dist);CW=malloc((size_t)tot*n);dist=malloc(sizeof(int)*tot);cap=(size_t)tot*n;}
      for(long long x=0;x<tot;x++){long long y=x;uint8_t*v=CW+(size_t)x*n;memset(v,0,n);
        for(int i=0;i<k;i++){int u=y%q;y/=q;if(u){const uint8_t*mr=F.mul[u];for(int jj=0;jj<n;jj++)v[jj]=F.add[v[jj]][mr[C.g[i][jj]]];}}}
      int J[MAXN];double tb=now();
      for(int rep=0;rep<REFREP&&!found&&now()-t0<lim;rep++){
      for(int i=0;i<m;i++)for(int t=0;t<ell;t++)J[i*ell+t]=bestb[i];
      for(long long x=0;x<tot;x++){const uint8_t*v=CW+(size_t)x*n;int w=0;for(int p=0;p<n;p++)w+=(v[p]!=F.neg[J[p]]);dist[x]=w;}
      int cm=n+1;long long cc=0;for(long long x=0;x<tot;x++){if(dist[x]<cm){cm=dist[x];cc=1;}else if(dist[x]==cm)cc++;}
      int stall=0;
      while(stall<REFSTALL&&!found){
        long long xs=-1;long long start=rnd()%tot;for(long long t=0;t<tot;t++){long long x=(start+t)%tot;if(dist[x]==cm){xs=x;break;}}
        const uint8_t*v=CW+(size_t)xs*n;int agr[MAXN],na=0;for(int p=0;p<n;p++)if(v[p]==F.neg[J[p]])agr[na++]=p;
        int p=agr[rnd()%na];int a=J[p];int bestbb=-1,bm=-1;long long bc=0;
        for(int bb=0;bb<q;bb++){if(bb==a)continue;int nb=F.neg[bb],na_=F.neg[a];int mm=n+1;long long c2=0;
          for(long long x=0;x<tot;x++){int u=CW[(size_t)x*n+p];int nd=dist[x]-(u!=na_)+(u!=nb);if(nd<mm){mm=nd;c2=1;}else if(nd==mm)c2++;}
          if(mm>bm||(mm==bm&&c2<bc)){bm=mm;bc=c2;bestbb=bb;}}
        if(bm>cm||(bm==cm&&(bc<=cc||rnd()%10==0))){ if(bm>cm||bc<cc)stall=0;else stall++;
          int nb=F.neg[bestbb],na_=F.neg[a];for(long long x=0;x<tot;x++){int u=CW[(size_t)x*n+p];dist[x]+= -(u!=na_)+(u!=nb);}J[p]=bestbb;cm=bm;cc=bc;}
        else stall++;
        if(cm>refBest)refBest=cm;
        if(cm>=T-s){ static Code C2;C2.k=k+1;C2.n=n+s;memset(C2.g,0,sizeof(C2.g));
          for(int r=0;r<k;r++)for(int i=0;i<n;i++)C2.g[r][i]=C.g[r][i];for(int i=0;i<n;i++)C2.g[k][i]=J[i];for(int t=0;t<s;t++)C2.g[k][n+t]=1;
          int d2=min_distance(&F,&C2,0,NULL,0);
          printf("FOUND q=%d n=%d k=%d d=%d base=[%d,%d,%d] ell=%d lam=%d m=%d s=%d refined\n",q,n+s,k+1,d2,n,k,dd,ell,lam,m,s);
          printf("G %d %d\n",k+1,n+s);for(int r=0;r<k+1;r++){for(int i=0;i<n+s;i++)printf("%d ",C2.g[r][i]);printf("\n");}fflush(stdout);
          if(d2>=T)found=1;break;}
      }}
      refines++;
    }
  }
  fprintf(stderr,"augx q=%d k0=%d ell=%d lam=%d m=%d n=%d T=%d s=%d tries=%lld bases=%lld bestE=%d need=%d found=%d refines=%lld refBest=%d time=%.1f\n",q,k,ell,lam,m,n,T,s,tries,bases,bestE,T-s,found,refines,refBest,now()-t0);return 0;}
