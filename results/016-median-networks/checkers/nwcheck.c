// nwcheck: independent checker for sorting / selection networks with up to 64 inputs.
// Usage: nwcheck [-m w1[,w2]] [-L limit] < network.txt
//   network.txt: first token n, then comparators as pairs "(i,j)" in any bracketed text, in execution order.
//   default: check full sorting (ascending, wire 0 = smallest).
//   -m w      : check that wire w holds sorted rank (n-1)/2 (odd n median)
//   -m a,b    : check that wires {a,b} hold sorted ranks n/2-1, n/2 as unordered pair (even n median)
// Method: 0-1 principle. Exact reachable pattern sets are tracked per connected component of wires,
// processing comparators in a dependency-respecting order chosen greedily to keep sets small.
// Final pattern set (product of components) is checked exhaustively. Prints size, depth and verdict.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n, m; static int A[4096], B[4096];
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
typedef struct { u64 mask; u64 *p; size_t cnt; } Comp;
static Comp C[64]; static int comp_of[64];
static size_t dedupe(u64*p,size_t c){ if(!c)return 0; qsort(p,c,8,cmpu); size_t k=1; for(size_t i=1;i<c;i++) if(p[i]!=p[k-1]) p[k++]=p[i]; return k;}
static void apply(Comp*c,int i,int j){ // comparator: min to i, max to j (i<j)
  u64 bi=1ULL<<i,bj=1ULL<<j;
  for(size_t t=0;t<c->cnt;t++){u64 x=c->p[t]; if((x&bi)&&!(x&bj)) c->p[t]=(x&~bi)|bj;}
  c->cnt=dedupe(c->p,c->cnt);
}
int main(int argc,char**argv){
  int mw[2]={-1,-1}; int nm=0; double LIMIT=3e8;
  for(int a=1;a<argc;a++){ if(!strcmp(argv[a],"-m")){ nm=sscanf(argv[++a],"%d,%d",&mw[0],&mw[1]); } else if(!strcmp(argv[a],"-L")) LIMIT=atof(argv[++a]); }
  if(scanf("%d",&n)!=1){fprintf(stderr,"no n\n");return 2;}
  int c; m=0; int st=0,v=0,neg=0,cur[2],k=0; // parse integers inside parentheses
  while((c=getchar())!=EOF){
    if(c=='('){st=1;k=0;v=0;continue;}
    if(st){ if(c>='0'&&c<='9'){v=v*10+(c-'0');neg=1;} else if(c==','||c==')'){ if(neg){cur[k++]=v;} v=0;neg=0; if(c==')'){ if(k==2){int i=cur[0],j=cur[1]; if(i>j){int t=i;i=j;j=t;} if(i==j||j>=n){fprintf(stderr,"bad pair\n");return 2;} A[m]=i;B[m]=j;m++;} st=0;} } }
  }
  // depth
  int lvl[64]={0},depth=0; for(int t=0;t<m;t++){int d=(lvl[A[t]]>lvl[B[t]]?lvl[A[t]]:lvl[B[t]])+1; lvl[A[t]]=lvl[B[t]]=d; if(d>depth)depth=d;}
  printf("n=%d size=%d depth=%d\n",n,m,depth);
  for(int w=0;w<n;w++){C[w].mask=1ULL<<w; C[w].p=malloc(16); C[w].p[0]=0; C[w].p[1]=1ULL<<w; C[w].cnt=2; comp_of[w]=w;}
  // greedy topological processing
  int *done=calloc(m,sizeof(int)); int ndone=0; int last[64];
  while(ndone<m){
    // frontier: comparator t not done whose wires have no earlier undone comparator
    for(int w=0;w<n;w++) last[w]=-1;
    int best=-1; double bestsz=1e300;
    int busy[64]={0};
    for(int t=0;t<m;t++){ if(done[t])continue; int i=A[t],j=B[t];
      if(!busy[i]&&!busy[j]){ int ci=comp_of[i],cj=comp_of[j]; double sz= (ci==cj)? 0 : (double)C[ci].cnt*C[cj].cnt; if(sz<bestsz){bestsz=sz;best=t;} }
      busy[i]=busy[j]=1; }
    int t=best,i=A[t],j=B[t],ci=comp_of[i],cj=comp_of[j];
    if(ci!=cj){
      if(bestsz>LIMIT){ break; }
      size_t nc=C[ci].cnt*C[cj].cnt; u64*p=malloc(nc*8); size_t q=0;
      for(size_t a=0;a<C[ci].cnt;a++) for(size_t b=0;b<C[cj].cnt;b++) p[q++]=C[ci].p[a]|C[cj].p[b];
      free(C[ci].p); free(C[cj].p); C[ci].p=p; C[ci].cnt=nc; C[ci].mask|=C[cj].mask; C[cj].cnt=0; C[cj].mask=0;
      for(int w=0;w<n;w++) if(comp_of[w]==cj) comp_of[w]=ci;
    }
    apply(&C[ci],i,j); done[t]=1; ndone++;
  }
  if(ndone<m){ printf("UNDECIDED: pattern set exceeded limit with %d of %d comparators processed\n",ndone,m); return 3; }
  // all comparators processed: outputs = product over components. Check each component independently where possible.
  // Sortedness of the product <=> we need joint check; build joint product only if small, else check via component structure.
  int roots[64],nr=0; double tot=1; for(int w=0;w<n;w++) if(C[w].mask&&C[w].cnt){roots[nr++]=w; tot*=C[w].cnt;}
  printf("components=%d product_patterns=%.0f\n",nr,tot);
  if(tot>LIMIT){ printf("UNDECIDED: final product too large\n"); return 3; }
  size_t T=(size_t)tot; u64*P=malloc(T*8); P[0]=0; size_t cnt=1;
  for(int r=0;r<nr;r++){ Comp*cc=&C[roots[r]]; size_t nc=cnt*cc->cnt; for(size_t a=nc;a-->0;){ P[a]=P[a/cc->cnt]|cc->p[a%cc->cnt]; } cnt=nc; }
  long bad=0;
  for(size_t a=0;a<cnt;a++){ u64 x=P[a]; int w=__builtin_popcountll(x);
    if(nm==0){ u64 want = (w==0)?0: (w==64? ~0ULL : (((1ULL<<w)-1)<<(n-w))); if(x!=want){ if(bad<3) printf("unsorted pattern %llx\n",(unsigned long long)x); bad++; } }
    else if(nm==1){ int r=(n-1)/2; int want = (w>=n-r); if((int)((x>>mw[0])&1)!=want){ bad++; } }
    else { int r=n/2-1; int s1=(w>=n-r), s2=(w>=n-r-1); int got=(int)((x>>mw[0])&1)+(int)((x>>mw[1])&1); if(got!=s1+s2) bad++; }
  }
  printf("%s (%ld bad of %zu patterns)\n", bad? "FAIL":"OK", bad, cnt);
  return bad?1:0;
}
