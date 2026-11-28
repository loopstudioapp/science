// Construction X via a codimension-1 subcode: base QT code C1 [n0,k,d1]; find a point p (functional) such that
// every codeword of weight < T has u.p != 0 and weight >= T-s. Append s copies of column p -> [n0+s, k, >=T].
// usage: subx q k ell lam m T s seconds seed fcoeffs
#include "md.h"
#include <time.h>
static GF F;static uint64_t rs;static inline uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static double now(){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec+ts.tv_nsec*1e-9;}
static int q,k,ell,lam,m;
static void polmulmod(const int*a,const int*b,int*c){int t[600]={0};for(int i=0;i<ell;i++)if(a[i])for(int j=0;j<ell;j++)if(b[j])t[i+j]=F.add[t[i+j]][F.mul[a[i]][b[j]]];
  for(int i=2*ell-2;i>=ell;i--)if(t[i]){t[i-ell]=F.add[t[i-ell]][F.mul[t[i]][lam]];t[i]=0;}for(int i=0;i<ell;i++)c[i]=t[i];}
#define MAXL 200000
static uint8_t L[MAXL][16];
int main(int argc,char**argv){q=atoi(argv[1]);k=atoi(argv[2]);ell=atoi(argv[3]);lam=atoi(argv[4]);m=atoi(argv[5]);int T=atoi(argv[6]);int s=atoi(argv[7]);double lim=atof(argv[8]);rs=atoll(argv[9])*0x9E3779B97F4A7C15ULL+13;
  gf_init(&F,q);int f[300]={0};int df=ell-k;char*sp=argv[10];for(int i=0;i<=df;i++){f[i]=atoi(sp);while(*sp&&*sp!=',')sp++;if(*sp)sp++;}
  static Code C;C.k=k;C.n=m*ell;int n=C.n;double t0=now();long long tries=0,bases=0;int found=0;long long bestcov=-1,bestL=0;
  long long tot=1;for(int i=0;i<k;i++)tot*=q;
  while(now()-t0<lim&&!found){tries++;
    for(int j=0;j<m;j++){int h[300]={0},g[300];for(int i=0;i<k;i++)h[i]=rnd()%q;if(j==0){memset(h,0,sizeof(h));h[0]=1;}polmulmod(h,f,g);
      int a[300];for(int i=0;i<ell;i++)a[i]=g[i];
      for(int r=0;r<k;r++){for(int i=0;i<ell;i++)C.g[r][j*ell+i]=a[i];int b0=a[ell-1];for(int i=ell-1;i>0;i--)a[i]=a[i-1];a[0]=F.mul[b0][lam];}}
    {uint8_t M[MAXK][MAXN];memcpy(M,C.g,sizeof(M));int ord[MAXN],piv[MAXK];for(int i=0;i<n;i++)ord[i]=i;if(rref_order(&F,M,k,n,ord,n,piv)<k)continue;}
    int dd=min_distance(&F,&C,T-s,NULL,0);
    if(dd<T-s)continue;
    bases++;
    // low-weight words (projective messages, first nonzero=1) with weight < T
    int nl=0,ovf=0;uint8_t v[MAXN];
    for(long long x=1;x<tot;x++){uint8_t u[16];long long y=x;for(int i=k-1;i>=0;i--){u[i]=y%q;y/=q;}int fi=0;while(!u[fi])fi++;if(u[fi]!=1)continue;
      memset(v,0,n);for(int i=0;i<k;i++)if(u[i]){const uint8_t*mr=F.mul[u[i]];for(int jj=0;jj<n;jj++)v[jj]=F.add[v[jj]][mr[C.g[i][jj]]];}
      if(wt(v,n)<T){if(nl>=MAXL){ovf=1;break;}memcpy(L[nl++],u,16);}}
    if(ovf)continue;
    // exhaustive over projective points p
    for(long long x=1;x<tot&&!found;x++){uint8_t p[16];long long y=x;for(int i=k-1;i>=0;i--){p[i]=y%q;y/=q;}int fi=0;while(!p[fi])fi++;if(p[fi]!=1)continue;
      int ok=1;long long cov=0;for(int a=0;a<nl;a++){int sdot=0;for(int i=0;i<k;i++)sdot=F.add[sdot][F.mul[L[a][i]][p[i]]];if(!sdot){ok=0;break;}cov++;}
      if(cov>bestcov){bestcov=cov;bestL=nl;}
      if(ok){static Code C2;C2=C;C2.n=n+s;for(int t=0;t<s;t++)for(int r=0;r<k;r++)C2.g[r][n+t]=p[r];
        int d2=min_distance(&F,&C2,0,NULL,0);
        printf("FOUND q=%d n=%d k=%d d=%d base=[%d,%d,%d] ell=%d lam=%d m=%d s=%d nlow=%d\n",q,n+s,k,d2,n,k,dd,ell,lam,m,s,nl);
        printf("G %d %d\n",k,n+s);for(int r=0;r<k;r++){for(int i=0;i<n+s;i++)printf("%d ",C2.g[r][i]);printf("\n");}fflush(stdout);
        if(d2>=T)found=1;}}
  }
  fprintf(stderr,"subx q=%d k=%d ell=%d lam=%d m=%d n=%d T=%d s=%d tries=%lld bases=%lld bestcov=%lld/%lld found=%d time=%.1f\n",q,k,ell,lam,m,n,T,s,tries,bases,bestcov,bestL,found,now()-t0);return 0;}
