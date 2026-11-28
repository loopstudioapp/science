// PartialCol tabu: max K-colorable subgraph of J(n,w) distance-2 graph (i.e. K disjoint (n,4,w) codes covering max words)
// usage: pcol n w K seconds seed [init.col|-] out.col
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef unsigned long long u64;
static u64 rs=88172645463325252ULL;
static inline u64 rnd(){rs^=rs<<7;rs^=rs>>9;return rs;}
int n,w,N,deg,K; long *W; long curv=0; u64*mask; int*adj,*col,*cnt,*bestcol; long *tabu; int *U,*posU; int nU=0;
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b; if(x==y)return 0; u64 d=x^y; int h=63-__builtin_clzll(d); return (y>>h&1)?-1:1;}
int findmask(u64 m){int lo=0,hi=N-1;while(lo<=hi){int mid=(lo+hi)/2;int c=cmpu(&mask[mid],&m);if(!c)return mid;if(c<0)lo=mid+1;else hi=mid-1;}return -1;}
static inline void addU(int u){posU[u]=nU;U[nU++]=u;}
static inline void remU(int u){int p=posU[u];int l=U[--nU];U[p]=l;posU[l]=p;posU[u]=-1;}
static inline void setcol(int u,int c){int o=col[u]; if(o==c)return; int*ad=adj+(size_t)u*deg;
  if(o>=0){for(int t=0;t<deg;t++) cnt[(size_t)ad[t]*K+o]--;} else remU(u);
  if(c>=0){for(int t=0;t<deg;t++) cnt[(size_t)ad[t]*K+c]++;} else addU(u);
  col[u]=c;}
int main(int argc,char**argv){
  n=atoi(argv[1]);w=atoi(argv[2]);K=atoi(argv[3]);double secs=atof(argv[4]);rs^=atoll(argv[5])*0x9E3779B97F4A7C15ULL;for(int i=0;i<10;i++)rnd();
  N=0;for(u64 m=0;m<(1ULL<<n);m++)if(__builtin_popcountll(m)==w)N++; mask=malloc(8*N);N=0;for(u64 m=0;m<(1ULL<<n);m++)if(__builtin_popcountll(m)==w)mask[N++]=m;
  qsort(mask,N,8,cmpu); deg=w*(n-w); adj=malloc(sizeof(int)*(size_t)N*deg);
  for(int i=0;i<N;i++){int k=0;u64 m=mask[i];for(int a=0;a<n;a++)if(m>>a&1)for(int b=0;b<n;b++)if(!(m>>b&1))adj[(size_t)i*deg+k++]=findmask(m^(1ULL<<a)^(1ULL<<b));}
  W=malloc(sizeof(long)*K); { FILE*wf=fopen(getenv("WFILE"),"r"); for(int c=0;c<K;c++) if(fscanf(wf,"%ld",&W[c])!=1){fprintf(stderr,"weights\n");return 1;} fclose(wf);} 
  col=malloc(4*N);bestcol=malloc(4*N);cnt=calloc((size_t)N*K,4);tabu=calloc((size_t)N*K,sizeof(long));U=malloc(4*N);posU=malloc(4*N);
  for(int i=0;i<N;i++){col[i]=-1;addU(i);}
  if(strcmp(argv[6],"-")){FILE*f=fopen(argv[6],"r");for(int i=0;i<N;i++){int c;if(fscanf(f,"%d",&c)!=1)return 1;if(c>=K)c=-1;if(c>=0&&cnt[(size_t)i*K+c])c=-1;if(c>=0)setcol(i,c);}fclose(f);}
  // greedy fill
  for(int r=0;r<2;r++) for(int i=0;i<N;i++) if(col[i]<0){ for(int c=0;c<K;c++) if(!cnt[(size_t)i*K+c]){setcol(i,c);break;} }
  for(int i=0;i<N;i++) if(col[i]>=0) curv+=W[col[i]];
  long best=curv; memcpy(bestcol,col,4*N); fprintf(stderr,"init value %ld covered %d\n",curv,N-nU);
  clock_t t0=clock(); long it=0;
  int *cu=malloc(4*K*1);
  while(1){ if((it&255)==0 && (double)(clock()-t0)/CLOCKS_PER_SEC>secs) break; it++;
    // evaluate all moves (u in U, c): delta = cnt[u][c]-1 ; choose best non-tabu (aspiration if improves best)
    int bu=-1,bc=-1,nt=0; long bd=-(1L<<60);
    for(int k=0;k<nU;k++){int u=U[k]; int*cc=cnt+(size_t)u*K; for(int c=0;c<K;c++){long d=W[c]*(long)(1-cc[c]); if(d<bd) continue; int tb = tabu[(size_t)u*K+c]>it; if(tb && !(curv+d>best)) continue; if(d>bd){bd=d;bu=u;bc=c;nt=1;} else if((rnd()%(++nt))==0){bu=u;bc=c;} }}
    // also sample colored vertices moving to heavier free class
    for(int r=0;r<64;r++){ int u=rnd()%N; int o=col[u]; if(o<0) continue; int*cc=cnt+(size_t)u*K; for(int c=0;c<K;c++) if(cc[c]==0 && W[c]>W[o]){ setcol(u,c); curv+=W[c]-W[o]; o=c; } }
    if(bu<0) continue;
    int *ad=adj+(size_t)bu*deg;
    for(int t=0;t<deg;t++){int v=ad[t]; if(col[v]==bc){ setcol(v,-1); curv-=W[bc]; tabu[(size_t)v*K+bc]=it+ (long)(0.6*nU) + (rnd()%10); }}
    setcol(bu,bc); curv+=W[bc];
    if(curv>best){best=curv; memcpy(bestcol,col,4*N); fprintf(stderr,"[%.1fs] value %ld covered %d\n",(double)(clock()-t0)/CLOCKS_PER_SEC,best,N-nU);}
  }
  FILE*f=fopen(argv[7],"w"); for(int i=0;i<N;i++) fprintf(f,"%d\n",bestcol[i]); fclose(f);
  // validate
  for(int i=0;i<N;i++) if(bestcol[i]>=0) for(int t=0;t<deg;t++) if(bestcol[adj[(size_t)i*deg+t]]==bestcol[i]){fprintf(stderr,"INVALID\n");return 2;}
  long chk=0; for(int i=0;i<N;i++) if(bestcol[i]>=0) chk+=W[bestcol[i]];
  printf("%ld\n",chk); fprintf(stderr,"final value %ld, it %ld\n",chk,it); return 0; }
