// Construction X, two-step block-constant augmentation with an [s,2] auxiliary code.
// base QT C0 [m*ell,k0,>=T]; block-constant j1,j2; aux columns a_1..a_s in F^2.
// C = {(c + t1 j1 + t2 j2 | (t1,t2)A)} is [m*ell+s, k0+2, >=T] iff for every direction t: E(t.J) + wt(tA) >= T.
// usage: aug2v q k0 ell lam m T s seconds seed fcoeffs
#include "md.h"
#include <time.h>
static GF F;static uint64_t rs;static inline uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static double now(){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec+ts.tv_nsec*1e-9;}
static int q,k,ell,lam,m;
static void polmulmod(const int*a,const int*b,int*c){int t[600]={0};for(int i=0;i<ell;i++)if(a[i])for(int j=0;j<ell;j++)if(b[j])t[i+j]=F.add[t[i+j]][F.mul[a[i]][b[j]]];
  for(int i=2*ell-2;i>=ell;i--)if(t[i]){t[i-ell]=F.add[t[i-ell]][F.mul[t[i]][lam]];t[i]=0;}for(int i=0;i<ell;i++)c[i]=t[i];}
#define MAXD 6000000
static uint8_t *prof;
static long long encb(const int*b){long long x=0;for(int i=m-1;i>=0;i--)x=x*q+b[i];return x;}
int main(int argc,char**argv){q=atoi(argv[1]);k=atoi(argv[2]);ell=atoi(argv[3]);lam=atoi(argv[4]);m=atoi(argv[5]);int T=atoi(argv[6]);int s=atoi(argv[7]);double lim=atof(argv[8]);rs=atoll(argv[9])*0x9E3779B97F4A7C15ULL+29;
  gf_init(&F,q);int f[300]={0};int df=ell-k;char*sp=argv[10];for(int i=0;i<=df;i++){f[i]=atoi(sp);while(*sp&&*sp!=',')sp++;if(*sp)sp++;}
  prof=malloc((size_t)MAXD*m*q);
  static Code C;C.k=k;C.n=m*ell;int n=C.n;double t0=now();long long tries=0,bases=0;int found=0;int bestslack=-999;
  long long tot=1;for(int i=0;i<k;i++)tot*=q; long long tj=1;for(int i=0;i<m;i++)tj*=q;
  int*E=malloc(sizeof(int)*tj);
  while(now()-t0<lim&&!found){tries++;
    for(int j=0;j<m;j++){int h[300]={0},g[300];for(int i=0;i<k;i++)h[i]=rnd()%q;if(j==0){memset(h,0,sizeof(h));h[0]=1;}polmulmod(h,f,g);
      int a[300];for(int i=0;i<ell;i++)a[i]=g[i];
      for(int r=0;r<k;r++){for(int i=0;i<ell;i++)C.g[r][j*ell+i]=a[i];int b0=a[ell-1];for(int i=ell-1;i>0;i--)a[i]=a[i-1];a[0]=F.mul[b0][lam];}}
    {uint8_t M[MAXK][MAXN];memcpy(M,C.g,sizeof(M));int ord[MAXN],piv[MAXK];for(int i=0;i<n;i++)ord[i]=i;if(rref_order(&F,M,k,n,ord,n,piv)<k)continue;}
    int dd=min_distance(&F,&C,T,NULL,0);
    if(dd<T)continue;
    bases++;
    long long nd=0;int overflow=0;uint8_t v[MAXN];
    for(long long x=0;x<tot;x++){long long y=x;memset(v,0,n);
      for(int i=0;i<k;i++){int u=y%q;y/=q;if(u){const uint8_t*mr=F.mul[u];for(int jj=0;jj<n;jj++)v[jj]=F.add[v[jj]][mr[C.g[i][jj]]];}}
      uint8_t cnt[16][16];memset(cnt,0,sizeof(cnt));int maxs=0;
      for(int b=0;b<m;b++){for(int i=0;i<ell;i++)cnt[b][v[b*ell+i]]++;int mx=0;for(int a=0;a<q;a++)if(cnt[b][a]>mx)mx=cnt[b][a];maxs+=mx;}
      if(n-maxs>=T)continue;
      if(nd>=MAXD){overflow=1;break;}
      uint8_t*P=prof+(size_t)nd*m*q;for(int b=0;b<m;b++)for(int a=0;a<q;a++)P[b*q+a]=cnt[b][a];nd++;}
    if(overflow){fprintf(stderr,"overflow\n");continue;}
    // E[b] = min(T, min_c wt(c+b)) for all block-constant b
    for(long long x=0;x<tj;x++){int b[16];long long y=x;for(int i=0;i<m;i++){b[i]=y%q;y/=q;}
      int nb[16];for(int i=0;i<m;i++)nb[i]=F.neg[b[i]];int emin=T;
      for(long long p=0;p<nd;p++){const uint8_t*P=prof+(size_t)p*m*q;int w=n;for(int i=0;i<m;i++)w-=P[i*q+nb[i]];if(w<emin){emin=w;if(emin<T-s)break;}}
      E[x]=emin;}
    // pairs of projective points b1<b2
    for(long long x1=1;x1<tj&&!found;x1++){int b1[16];long long y=x1;for(int i=0;i<m;i++){b1[i]=y%q;y/=q;}int f1=0;while(!b1[f1])f1++;if(b1[f1]!=1)continue;
      if(E[x1]<T-s)continue;
      for(long long x2=x1+1;x2<tj&&!found;x2++){int b2[16];long long y2=x2;for(int i=0;i<m;i++){b2[i]=y2%q;y2/=q;}int f2=0;while(!b2[f2])f2++;if(b2[f2]!=1)continue;
        if(E[x2]<T-s)continue;
        // directions: (1,0),(0,1),(1,a)
        int w[20],nt=0,ok=1,sumcap=0;int dirs[20][2];
        for(int t=0;t<=q&&ok;t++){int t1,t2;if(t==0){t1=1;t2=0;}else if(t==1){t1=0;t2=1;}else{t1=1;t2=t-1;}
          int bc[16];for(int i=0;i<m;i++)bc[i]=F.add[F.mul[t1][b1[i]]][F.mul[t2][b2[i]]];
          int allz=1;for(int i=0;i<m;i++)if(bc[i])allz=0; if(allz){ok=0;break;}
          int e=E[encb(bc)];int need=T-e;if(need<0)need=0;if(need>s){ok=0;break;}
          w[nt]=need;dirs[nt][0]=t1;dirs[nt][1]=t2;nt++;sumcap+=s-need;}
        if(!ok)continue;
        int slack=sumcap-s;if(slack>bestslack)bestslack=slack;
        if(sumcap<s)continue;
        // assign columns: each column orthogonal to one direction (t1,t2) -> column (t2,-t1)
        int cap[20];for(int t=0;t<nt;t++)cap[t]=s-w[t];int cols[16][2];int nc=0;
        while(nc<s){int bt=0;for(int t=1;t<nt;t++)if(cap[t]>cap[bt])bt=t;cap[bt]--;cols[nc][0]=dirs[bt][1];cols[nc][1]=F.neg[dirs[bt][0]];nc++;}
        static Code C2;C2.k=k+2;C2.n=n+s;memset(C2.g,0,sizeof(C2.g));
        for(int r=0;r<k;r++)for(int i=0;i<n;i++)C2.g[r][i]=C.g[r][i];
        for(int i=0;i<m;i++)for(int t=0;t<ell;t++){C2.g[k][i*ell+t]=b1[i];C2.g[k+1][i*ell+t]=b2[i];}
        for(int c=0;c<s;c++){C2.g[k][n+c]=cols[c][0];C2.g[k+1][n+c]=cols[c][1];}
        int d2=min_distance(&F,&C2,0,NULL,0);
        printf("FOUND q=%d n=%d k=%d d=%d base=[%d,%d,%d] ell=%d lam=%d m=%d s=%d aug2\n",q,n+s,k+2,d2,n,k,dd,ell,lam,m,s);
        printf("G %d %d\n",k+2,n+s);for(int r=0;r<k+2;r++){for(int i=0;i<n+s;i++)printf("%d ",C2.g[r][i]);printf("\n");}fflush(stdout);
        if(d2>=T)found=1;}}
  }
  fprintf(stderr,"aug2v q=%d k0=%d ell=%d lam=%d m=%d n=%d T=%d s=%d tries=%lld bases=%lld bestslack=%d found=%d time=%.1f\n",q,k,ell,lam,m,n,T,s,tries,bases,bestslack,found,now()-t0);return 0;}
