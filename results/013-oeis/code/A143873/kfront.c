// Generic orbit-frontier DP: count subsets S of cells of n x n board, invariant under a symmetry group,
// with #(king-adjacent pairs inside S) <= kmax. Exact arithmetic with K 64-bit limbs.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifndef K
#define K 2
#endif
typedef uint64_t u64;
static int n, kmax, type;
static int par[4096];
static int fnd(int x){ while(par[x]!=x){par[x]=par[par[x]];x=par[x];} return x; }
static void uni(int a,int b){a=fnd(a);b=fnd(b); if(a<b) par[b]=a; else if(b<a) par[a]=b;}
// generators
static int img(int g,int r,int c){ // returns cell index of image
  int R,C;
  switch(g){
    case 0: R=r; C=n-1-c; break;       // horizontal reflection (mirror left-right)
    case 1: R=n-1-r; C=c; break;       // vertical reflection
    case 2: R=c; C=r; break;           // main diagonal
    case 3: R=n-1-c; C=n-1-r; break;   // antidiagonal
    case 4: R=n-1-r; C=n-1-c; break;   // 180 rotation
    case 5: R=c; C=n-1-r; break;       // 90 rotation
    default: R=r;C=c;
  }
  return R*n+C;
}
int main(int argc,char**argv){
  n=atoi(argv[1]); kmax=atoi(argv[2]); type=atoi(argv[3]);
  int gens[3],ng=0;
  // types: 0 none,1 H,2 H+V,3 diag,4 diag+antidiag,5 rot180,6 rot90,7 diag+rot90 (D4)
  switch(type){case 0:break;case 1:gens[ng++]=0;break;case 2:gens[ng++]=0;gens[ng++]=1;break;
    case 3:gens[ng++]=2;break;case 4:gens[ng++]=2;gens[ng++]=3;break;case 5:gens[ng++]=4;break;
    case 6:gens[ng++]=5;break;case 7:gens[ng++]=2;gens[ng++]=5;break;}
  int N=n*n;
  if(N==0){for(int c=0;c<=kmax;c++)printf("1\n");return 0;}
  for(int i=0;i<N;i++)par[i]=i;
  for(int r=0;r<n;r++)for(int c=0;c<n;c++)for(int g=0;g<ng;g++)uni(r*n+c,img(gens[g],r,c));
  // orbits ordered by representative (min cell index)
  static int oid[4096]; int no=0; static int repOf[4096];
  int ordmode=getenv("ORD")?atoi(getenv("ORD")):0;
  if(ordmode==0){
    for(int i=0;i<N;i++) if(fnd(i)==i){ repOf[no]=i; oid[i]=no++; }
  } else { // order orbits by (column,row) of their row-major-min representative
    for(int c=0;c<n;c++)for(int r=0;r<n;r++){int i=r*n+c; if(fnd(i)==i){ repOf[no]=i; oid[i]=no++; }}
  }
  for(int i=0;i<N;i++) oid[i]=oid[fnd(i)];
  int *selfw=calloc(no,sizeof(int));
  int *W=calloc((size_t)no*no,sizeof(int));
  for(int r=0;r<n;r++)for(int c=0;c<n;c++){
    int x=r*n+c;
    for(int dr=-1;dr<=1;dr++)for(int dc=-1;dc<=1;dc++){
      if(!dr&&!dc)continue; int R=r+dr,C=c+dc; if(R<0||C<0||R>=n||C>=n)continue;
      int y=R*n+C; if(y<=x)continue;
      int a=oid[x],b=oid[y];
      if(a==b) selfw[a]++; else {W[a*no+b]++;W[b*no+a]++;}
    }
  }
  int *last=malloc(no*sizeof(int));
  for(int a=0;a<no;a++){ last[a]=a; for(int b=0;b<no;b++) if(W[a*no+b]&&b>last[a]) last[a]=b; }
  // simulate frontier to get max slots
  int *slot=malloc(no*sizeof(int)); int S=0;
  {
    int used[64]={0}; int maxs=0;
    for(int t=0;t<no;t++){
      int s=0; while(used[s]) s++; if(s>=62){fprintf(stderr,"too wide\n");return 1;}
      used[s]=1; slot[t]=s; if(s+1>maxs)maxs=s+1;
      for(int u=0;u<=t;u++) if(last[u]==t && used[slot[u]] ) { /* remove */ used[slot[u]]=0; }
    }
    S=maxs;
  }
  int KP=kmax+1;
  size_t nst=(size_t)1<<S;
  size_t tot=nst*KP;
  fprintf(stderr,"n=%d k=%d type=%d orbits=%d slots=%d mem=%.1fMB K=%d\n",n,kmax,type,no,S,tot*K*8.0/1e6,K);
  
  if(getenv("DRY")){printf("%d %d\n",S,no);return 0;}
  if(tot*K*8.0>1.4e9){fprintf(stderr,"too much mem\n");return 4;}
  u64 *A=calloc(tot*K,sizeof(u64)); if(!A){fprintf(stderr,"oom\n");return 1;}
  A[0]=1; // empty mask, count 0
  int *fr=malloc(no*sizeof(int)); int nf=0; // current frontier orbits
  for(int t=0;t<no;t++){
    int s=slot[t];
    int nbS[64],nbW[64],nn=0;
    for(int i=0;i<nf;i++){int u=fr[i]; if(W[u*no+t]){nbS[nn]=slot[u];nbW[nn]=W[u*no+t];nn++;}}
    int sw=selfw[t];
    u64 bit=(u64)1<<s;
    if(sw<=kmax){
      for(u64 m=0;m<nst;m++){
        if(m&bit) continue;
        int add=sw; for(int i=0;i<nn;i++) if(m>>nbS[i]&1) add+=nbW[i];
        if(add>kmax) continue;
        u64 *src=A+(m*KP)*K, *dst=A+((m|bit)*KP+add)*K;
        memcpy(dst,src,(size_t)(KP-add)*K*8);
      }
    }
    fr[nf++]=t;
    // removals
    for(int i=0;i<nf;){
      int u=fr[i];
      if(last[u]<=t){
        u64 b2=(u64)1<<slot[u];
        for(u64 m=0;m<nst;m++){
          if(m&b2) continue;
          u64 *d=A+(m*KP)*K, *sr=A+((m|b2)*KP)*K;
          for(int c=0;c<KP;c++){
            unsigned carry=0;
            for(int l=0;l<K;l++){ u64 x=d[c*K+l], y=sr[c*K+l]; u64 z=x+y; unsigned c1=z<x; u64 z2=z+carry; unsigned c2=z2<z; d[c*K+l]=z2; carry=c1|c2; sr[c*K+l]=0; }
            if(carry){fprintf(stderr,"overflow\n");return 3;}
          }
        }
        fr[i]=fr[--nf];
      } else i++;
    }
  }
  // all removed now; print cumulative totals for c<=0..kmax (one line each)
  u64 tot2[K]; memset(tot2,0,sizeof tot2);
  for(int c=0;c<KP;c++){ unsigned carry=0; for(int l=0;l<K;l++){u64 x=tot2[l],y=A[c*K+l];u64 z=x+y;unsigned c1=z<x;u64 z2=z+carry;unsigned c2=z2<z;tot2[l]=z2;carry=c1|c2;} if(carry){fprintf(stderr,"overflow\n");return 3;}
    for(int l=K-1;l>=0;l--) printf("%016llx",(unsigned long long)tot2[l]);
    printf("\n"); }
  return 0;
}
