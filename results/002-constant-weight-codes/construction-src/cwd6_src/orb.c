// orb: prescribed-automorphism constant weight code search.
// usage: orb n w d gensfile timelimit seed outfile [polish]
// gensfile: lines of n space-separated ints (0-based permutation images), one generator per line.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef uint64_t u64;
static int n,w,d,maxint; // maxint = w - d/2
static u64 C[70][70];
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static u64 rnk(u64 m){u64 r=0;int i=1;while(m){int p=__builtin_ctzll(m);r+=C[p][i];i++;m&=m-1;}return r;}
static u64 rs=88172645463325252ULL; static inline u64 xr(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int *uf;
static int fnd(int x){while(uf[x]!=x){uf[x]=uf[uf[x]];x=uf[x];}return x;}
int ng; int gens[64][64];
static u64 app(int*g,u64 m){u64 r=0;while(m){int p=__builtin_ctzll(m);r|=1ULL<<g[p];m&=m-1;}return r;}
u64 *sets; // all subsets by rank
int main(int argc,char**argv){
  if(argc<8){fprintf(stderr,"usage\n");return 1;}
  n=atoi(argv[1]);w=atoi(argv[2]);d=atoi(argv[3]);maxint=w-d/2;
  double tl=atof(argv[5]); rs^=(u64)atoll(argv[6])*0x9E3779B97F4A7C15ULL; for(int i=0;i<10;i++)xr();
  int polish=argc>8?atoi(argv[8]):1;
  for(int i=0;i<70;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=C[i-1][j-1]+(j<=i-1?C[i-1][j]:0);}
  FILE*f=fopen(argv[4],"r");ng=0;
  while(1){int ok=1;for(int i=0;i<n;i++)if(fscanf(f,"%d",&gens[ng][i])!=1){ok=0;break;} if(!ok)break; ng++;}
  fclose(f);
  u64 N=C[n][w];
  sets=malloc(N*8);
  {u64 m=(1ULL<<w)-1;for(u64 i=0;i<N;i++){sets[i]=m;u64 t=m|(m-1);m=(t+1)|(((~t&-~t)-1)>>(__builtin_ctzll(m)+1));}}
  uf=malloc(N*4);for(u64 i=0;i<N;i++)uf[i]=i;
  for(u64 i=0;i<N;i++)for(int g=0;g<ng;g++){u64 j=rnk(app(gens[g],sets[i]));int a=fnd(i),b=fnd(j);if(a!=b){if(a<b)uf[b]=a;else uf[a]=b;}}
  int *oid=malloc(N*4); int no=0;
  for(u64 i=0;i<N;i++){int r=fnd(i); if((u64)r==i)oid[i]=no++; else oid[i]=oid[r];}
  int *osz=calloc(no,4),*ost=malloc((no+1)*4),*mem=malloc(N*4),*orep=malloc(no*4);
  for(u64 i=0;i<N;i++)osz[oid[i]]++;
  ost[0]=0;for(int o=0;o<no;o++)ost[o+1]=ost[o]+osz[o];
  {int*pos=malloc(no*4);memcpy(pos,ost,no*4);for(u64 i=0;i<N;i++)mem[pos[oid[i]]++]=i;free(pos);}
  for(int o=0;o<no;o++)orep[o]=mem[ost[o]];
  // validity
  char*valid=calloc(no,1);int nv=0;
  for(int o=0;o<no;o++){u64 r=sets[orep[o]];int ok=1;for(int k=ost[o]+1;k<ost[o+1];k++)if(__builtin_popcountll(r&sets[mem[k]])>maxint){ok=0;break;}valid[o]=ok;nv+=ok;}
  int*vid=malloc(no*4),*vo=malloc(nv*4);{int k=0;for(int o=0;o<no;o++){vid[o]=valid[o]?k:-1;if(valid[o])vo[k++]=o;}}
  fprintf(stderr,"N=%llu orbits=%d valid=%d\n",(unsigned long long)N,no,nv);
  // conflicts: enumerate sets with intersection >maxint with rep
  int cap=1<<20; int*eu=malloc(cap*4),*ev=malloc(cap*4); long ne=0;
  int*mark=malloc(nv*4);for(int i=0;i<nv;i++)mark[i]=-1;
  int **adj=malloc(nv*sizeof(int*)); int*deg=calloc(nv,4);
  int *tmp=malloc(nv*4);
  for(int a=0;a<nv;a++){
    u64 r=sets[orep[vo[a]]]; int rp[64],cp[64],nr=0,nc=0; for(int i=0;i<n;i++){if(r>>i&1)rp[nr++]=i;else cp[nc++]=i;}
    int cnt=0; mark[a]=a;
    for(int t=maxint+1;t<w;t++){ // choose t from rep, w-t from complement
      int s1[64],s2[64]; for(int i=0;i<t;i++)s1[i]=i;
      while(1){u64 base=0;for(int i=0;i<t;i++)base|=1ULL<<rp[s1[i]];
        int k2=w-t; for(int i=0;i<k2;i++)s2[i]=i;
        while(1){u64 m=base;for(int i=0;i<k2;i++)m|=1ULL<<cp[s2[i]];
          int o=oid[rnk(m)]; int b=vid[o]; if(b>=0&&mark[b]!=a){mark[b]=a;tmp[cnt++]=b;}
          int i=k2-1;while(i>=0&&s2[i]==nc-k2+i)i--; if(i<0)break; s2[i]++;for(int j=i+1;j<k2;j++)s2[j]=s2[j-1]+1;}
        int i=t-1;while(i>=0&&s1[i]==nr-t+i)i--; if(i<0)break; s1[i]++;for(int j=i+1;j<t;j++)s1[j]=s1[j-1]+1;}
    }
    adj[a]=malloc(cnt*4+4);memcpy(adj[a],tmp,cnt*4);deg[a]=cnt;ne+=cnt;
  }
  // symmetrize: conflict is symmetric in theory; trust it.
  fprintf(stderr,"edges(dir)=%ld avgdeg=%.1f t=%.1f\n",ne,(double)ne/nv,0.0);
  int*wt=malloc(nv*4);for(int a=0;a<nv;a++)wt[a]=osz[vo[a]];
  // MWIS tabu local search
  int *c=calloc(nv,4); char*in=calloc(nv,1); int*tabu=calloc(nv,4);
  long cur=0,best=0; char*bestin=calloc(nv,1);
  if(argc>9){FILE*fi=fopen(argv[9],"r");char line[1024];int added=0;
    while(fgets(line,1024,fi)){u64 m=0;char*s=line;int k=0;while(1){char*e;long v=strtol(s,&e,10);if(e==s)break;m|=1ULL<<v;k++;s=e;}
      if(k!=w)continue; int b=vid[oid[rnk(m)]]; if(b<0||in[b]||c[b])continue;
      in[b]=1;cur+=wt[b];for(int j=0;j<deg[b];j++)c[adj[b][j]]+=wt[b];added++;}
    fclose(fi); best=cur;memcpy(bestin,in,nv); fprintf(stderr,"init orbits=%d weight=%ld\n",added,cur);}
  double t0=now(); long it=0;
  int*cand=malloc(nv*4);
  while(1){
    it++;
    if((it&255)==0&&now()-t0>tl)break;
    // pick best gain non-tabu vertex not in S
    long bg=-(1L<<60);int nb=0;
    for(int v=0;v<nv;v++){ if(in[v])continue; long g=wt[v]-c[v]; if(tabu[v]>it && !(cur+g>best))continue;
      if(g>bg){bg=g;nb=0;cand[nb++]=v;}else if(g==bg)cand[nb++]=v;}
    if(nb==0){continue;}
    int v=cand[xr()%nb];
    // add v, remove neighbors in S
    for(int k=0;k<deg[v];k++){int u=adj[v][k]; if(in[u]){in[u]=0;cur-=wt[u];tabu[u]=it+7+xr()%10; for(int j=0;j<deg[u];j++)c[adj[u][j]]-=wt[u];}}
    in[v]=1;cur+=wt[v];for(int j=0;j<deg[v];j++)c[adj[v][j]]+=wt[v];
    tabu[v]=it+1+xr()%3;
    if(cur>best){best=cur;memcpy(bestin,in,nv);fprintf(stderr,"it=%ld best=%ld t=%.1f\n",it,best,now()-t0);}
  }
  // expand best
  u64*code=malloc(sizeof(u64)*(best+1000000)); long M=0;
  for(int a=0;a<nv;a++)if(bestin[a]){int o=vo[a];for(int k=ost[o];k<ost[o+1];k++)code[M++]=sets[mem[k]];}
  // polish: greedily add arbitrary sets compatible (random order passes)
  long M0=M;
  if(polish){
    // blocked count via scanning: for each set check against code using mark of "conflict" by enumeration
    char*blk=calloc(N,1);
    for(long i=0;i<M;i++){u64 r=code[i];int rp[64],cp[64],nr=0,nc=0;for(int q=0;q<n;q++){if(r>>q&1)rp[nr++]=q;else cp[nc++]=q;}
      for(int t=maxint+1;t<=w;t++){int s1[64],s2[64];for(int q=0;q<t;q++)s1[q]=q;
        while(1){u64 base=0;for(int q=0;q<t;q++)base|=1ULL<<rp[s1[q]];int k2=w-t;for(int q=0;q<k2;q++)s2[q]=q;
          while(1){u64 m=base;for(int q=0;q<k2;q++)m|=1ULL<<cp[s2[q]];blk[rnk(m)]=1;
            int q=k2-1;while(q>=0&&s2[q]==nc-k2+q)q--;if(q<0)break;s2[q]++;for(int j=q+1;j<k2;j++)s2[j]=s2[j-1]+1;}
          int q=t-1;while(q>=0&&s1[q]==nr-t+q)q--;if(q<0)break;s1[q]++;for(int j=q+1;j<t;j++)s1[j]=s1[j-1]+1;}}}
    u64 st=xr()%N;
    for(u64 ii=0;ii<N;ii++){u64 i=(ii+st)%N; if(blk[i])continue; // add
      u64 r=sets[i];code[M++]=r;int rp[64],cp[64],nr=0,nc=0;for(int q=0;q<n;q++){if(r>>q&1)rp[nr++]=q;else cp[nc++]=q;}
      for(int t=maxint+1;t<=w;t++){int s1[64],s2[64];for(int q=0;q<t;q++)s1[q]=q;
        while(1){u64 base=0;for(int q=0;q<t;q++)base|=1ULL<<rp[s1[q]];int k2=w-t;for(int q=0;q<k2;q++)s2[q]=q;
          while(1){u64 m=base;for(int q=0;q<k2;q++)m|=1ULL<<cp[s2[q]];blk[rnk(m)]=1;
            int q=k2-1;while(q>=0&&s2[q]==nc-k2+q)q--;if(q<0)break;s2[q]++;for(int j=q+1;j<k2;j++)s2[j]=s2[j-1]+1;}
          int q=t-1;while(q>=0&&s1[q]==nr-t+q)q--;if(q<0)break;s1[q]++;for(int j=q+1;j<t;j++)s1[j]=s1[j-1]+1;}}}
  }
  printf("RESULT n=%d w=%d d=%d orbits_best=%ld polished=%ld nv=%d\n",n,w,d,M0,M,nv);
  FILE*o=fopen(argv[7],"w");
  for(long i=0;i<M;i++){u64 r=code[i];int first=1;for(int q=0;q<n;q++)if(r>>q&1){fprintf(o,first?"%d":" %d",q);first=0;}fprintf(o,"\n");}
  fclose(o);
  return 0;
}
