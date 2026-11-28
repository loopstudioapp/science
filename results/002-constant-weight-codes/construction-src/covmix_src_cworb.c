// Orbit search for binary constant-weight codes A(n,d,w) under a prescribed permutation group.
// usage: cworb n d w groupfile seconds seed outprefix target
// groupfile: first line G (number of elements), then G lines of n integers (permutation images).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef uint32_t u32;
static uint64_t rs; static inline uint64_t rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int n,d,w,G; static unsigned char *perm; // G*n
static long long binom[40][40];
static long long rankw(u32 x){long long r=0;int k=0;for(int i=0;i<n;i++)if((x>>i)&1){k++;r+=binom[i][k];}return r;}
static u32 apply(int g,u32 x){u32 y=0;unsigned char*p=perm+(size_t)g*n;while(x){int i=__builtin_ctz(x);x&=x-1;y|=1u<<p[i];}return y;}
int main(int argc,char**argv){
  n=atoi(argv[1]);d=atoi(argv[2]);w=atoi(argv[3]);FILE*gf=fopen(argv[4],"r");double secs=atof(argv[5]);rs=atoll(argv[6])*0x9E3779B97F4A7C15ULL+7;
  const char*out=argv[7];int target=atoi(argv[8]);int maxV=argc>9?atoi(argv[9]):80000;
  for(int i=0;i<40;i++){binom[i][0]=1;for(int j=1;j<=i;j++)binom[i][j]=binom[i-1][j-1]+(j<=i-1?binom[i-1][j]:0);}
  for(int i=0;i<40;i++)for(int j=i+1;j<40;j++)binom[i][j]=0;
  if(fscanf(gf,"%d",&G)!=1)return 1;perm=malloc((size_t)G*n);
  for(int g=0;g<G;g++)for(int i=0;i<n;i++){int v;if(fscanf(gf,"%d",&v)!=1)return 1;perm[(size_t)g*n+i]=v;}
  int t=w-d/2; // max allowed intersection
  long long total=binom[n][w];
  unsigned char*vis=calloc((total+7)/8,1);
  // enumerate w-subsets via Gosper
  int cap=1<<20; u32*reps=malloc(sizeof(u32)*cap);int*osz=malloc(sizeof(int)*cap);int V=0;
  u32*elems=malloc(sizeof(u32)*64*1024*1024/4);long long E=0;long long Ecap=64LL*1024*1024/4; long long*ostart=malloc(sizeof(long long)*cap);
  u32*buf=malloc(sizeof(u32)*G);
  u32 x=(1u<<w)-1; u32 lim=1u<<n;
  while(x<lim){
    long long r=rankw(x);
    if(!((vis[r>>3]>>(r&7))&1)){
      int m=0; int ok=1;
      for(int g=0;g<G;g++){u32 y=apply(g,x);long long ry=rankw(y);if(!((vis[ry>>3]>>(ry&7))&1)){vis[ry>>3]|=1<<(ry&7);buf[m++]=y;}}
      for(int i=0;i<m&&ok;i++) if(buf[i]!=x && __builtin_popcount(buf[i]&x)>t) ok=0;
      if(ok){ if(V>=cap||E+m>Ecap){fprintf(stderr,"cap\n");break;} reps[V]=x;osz[V]=m;ostart[V]=E;memcpy(elems+E,buf,sizeof(u32)*m);E+=m;V++;}
    }
    u32 c=x&-x,rr=x+c;x=(((rr^x)>>2)/c)|rr;
  }
  fprintf(stderr,"G=%d valid orbits V=%d elems=%lld\n",G,V,E);
  if(V==0){printf("END V=0\n");return 0;}
  if(V>maxV || (double)V*(double)E>1.5e10){printf("END V=%d E=%lld too big\n",V,E);return 0;}
  long long ub=0;for(int i=0;i<V;i++)ub+=osz[i];
  if(ub<target){printf("END ub=%lld < target\n",ub);return 0;}
  // conflict graph: orbit i conflicts with j if rep_i vs any element of j has intersection > t
  // build via element owner array
  int*own=malloc(sizeof(int)*E);for(int i=0;i<V;i++)for(int k=0;k<osz[i];k++)own[ostart[i]+k]=i;
  long long WD=(V+63)/64; if((double)V*WD*8>1.6e9){printf("END bitset too big V=%d\n",V);return 0;}
  uint64_t*bits=calloc((size_t)V*WD,8); if(!bits){printf("END nomem\n");return 0;}
  for(int i=0;i<V;i++){u32 a=reps[i];uint64_t*row=bits+(size_t)i*WD;
    for(long long e=0;e<E;e++){if(__builtin_popcount(a&elems[e])>t){int j=own[e];if(j!=i)row[j>>6]|=1ULL<<(j&63);}}}
#define ROWITER(v,code) { uint64_t*rw_=bits+(size_t)(v)*WD; for(long long q_=0;q_<WD;q_++){uint64_t m_=rw_[q_]; while(m_){int x=(int)(q_*64+__builtin_ctzll(m_)); m_&=m_-1; code;}}}
  int*S=malloc(sizeof(int)*V);int ns=0;int*spos=malloc(sizeof(int)*V);
  // symmetric by group invariance; MWIS tabu search
  char*in=calloc(V,1);long long*cw=calloc(V,sizeof(long long));long long*tabu=calloc(V,sizeof(long long));
  long long cur=0,best=0;char*bestin=calloc(V,1);
  clock_t t0=clock();long long it=0;
  while(1){it++;
    if((it&255)==0&&(double)(clock()-t0)/CLOCKS_PER_SEC>secs)break;
    // choose best non-tabu vertex not in set by w - cw
    int bv=-1;long long bs=-(1LL<<60);int ties=0;
    for(int v=0;v<V;v++){if(in[v])continue;long long s=osz[v]-cw[v];
      if(tabu[v]>it && !(cur+s>best))continue;
      if(s>bs){bs=s;bv=v;ties=1;}else if(s==bs){ties++;if(rnd()%ties==0)bv=v;}}
    if(bv<0)continue;
    // insert bv, remove neighbours
    uint64_t*rb=bits+(size_t)bv*WD;
    for(int k=0;k<ns;){int u=S[k]; if((rb[u>>6]>>(u&63))&1){in[u]=0;cur-=osz[u];tabu[u]=it+7+rnd()%10;int ou=osz[u];ROWITER(u,cw[x]-=ou); S[k]=S[--ns];} else k++;}
    in[bv]=1;cur+=osz[bv];{int ob=osz[bv];ROWITER(bv,cw[x]+=ob);} S[ns++]=bv;tabu[bv]=it+1+rnd()%3;
    if(cur>best){best=cur;memcpy(bestin,in,V);
      if(best>=target){char fn[512];sprintf(fn,"%s_n%d_d%d_w%d_M%lld.txt",out,n,d,w,best);FILE*f=fopen(fn,"w");
        for(int i=0;i<V;i++)if(bestin[i])for(int k=0;k<osz[i];k++){u32 y=elems[ostart[i]+k];int first=1;for(int b=0;b<n;b++)if((y>>b)&1){fprintf(f,first?"%d":" %d",b);first=0;}fputc('\n',f);}
        fclose(f);printf("HIT n=%d d=%d w=%d M=%lld file=%s\n",n,d,w,best,fn);fflush(stdout);}
    }
  }
  printf("END n=%d d=%d w=%d G=%d V=%d best=%lld\n",n,d,w,G,V,best);
  return 0;
}
