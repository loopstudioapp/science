// Count k-point no-three-collinear subsets of square (type s) or triangular (type t) grid of size n,
// raw count by bitset backtracking; fixed-set counts of each symmetry by orbit enumeration;
// orbit count via Burnside.
// usage: no3 s|t n k [raw|noraw]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64;
#define MAXW 16
static int N, W, K, n;
#ifndef FW
#define FW W
#endif
static char type;
static int px[20000], py[20000];
static u64 *lm; // line masks [N*N*W]
static int idx[160][160];
static int coll(int a,int b,int c){ long long v=(long long)(px[b]-px[a])*(py[c]-py[a])-(long long)(py[b]-py[a])*(px[c]-px[a]); return v==0; }
static u64 gt[20000][MAXW]; // mask of indices > i
static unsigned long long cnt_leaf;
static __uint128_t total;
static void rec(int depth, int last, int *ch, u64 *F){
  // F: forbidden mask (points on lines through pairs of chosen)
  if(depth==K-1){
    u64 c=0; for(int w=0;w<FW;w++) c+=__builtin_popcountll(~F[w]&gt[last][w]);
    total+=c; return;
  }
  u64 A[MAXW]; for(int w=0;w<FW;w++) A[w]=~F[w]&gt[last][w];
  for(int w=0;w<FW;w++){ u64 m=A[w]; while(m){ int b=__builtin_ctzll(m); m&=m-1; int p=w*64+b; if(p>=N) break;
      u64 G[MAXW]; memcpy(G,F,sizeof(u64)*FW);
      for(int d=0;d<depth;d++){ u64 *L=lm+((size_t)ch[d]*N+p)*W; for(int ww=0;ww<FW;ww++) G[ww]|=L[ww]; }
      ch[depth]=p; rec(depth+1,p,ch,G);
  }}
}
// symmetry maps
static int gmap[8][20000], G;
static void mkmaps(){
  if(type=='s'){ G=8;
    for(int i=0;i<N;i++){int x=px[i],y=py[i],m=n-1;
      int X[8]={x,y,m-x,m-y,m-x,x,y,m-y}, Y[8]={y,m-x,m-y,x,y,m-y,x,m-x};
      for(int g=0;g<8;g++) gmap[g][i]=idx[X[g]][Y[g]]; }
  } else { G=6;
    for(int i=0;i<N;i++){int a=px[i],b=py[i],c=n-1-a-b; int P[6][2]={{a,b},{b,c},{c,a},{b,a},{a,c},{c,b}};
      for(int g=0;g<6;g++) gmap[g][i]=idx[P[g][0]][P[g][1]]; }
  }
}
static int orb[20000][8], osz[20000], no;
static int chosen[64], nch; static long long fixcnt;
static void frec(int o){
  if(nch==K){fixcnt++;return;}
  for(int j=o;j<no;j++){ if(nch+osz[j]>K) continue;
    int ok=1, base=nch;
    for(int t=0;t<osz[j]&&ok;t++){ int p=orb[j][t];
      for(int a=0;a<base+t&&ok;a++) for(int b=a+1;b<base+t;b++){ int q=(a<base?chosen[a]:orb[j][a-base]), r=(b<base?chosen[b]:orb[j][b-base]); if(coll(q,r,p)){ok=0;break;} } }
    if(!ok) continue;
    for(int t=0;t<osz[j];t++) chosen[nch++]=orb[j][t];
    frec(j+1); nch-=osz[j];
  }
}
static long long fixed(int g){
  static int seen[20000]; memset(seen,0,sizeof(seen)); no=0;
  for(int i=0;i<N;i++) if(!seen[i]){ int s=0,p=i; do{ orb[no][s++]=p; seen[p]=1; p=gmap[g][p]; }while(p!=i); osz[no++]=s; }
  nch=0; fixcnt=0; frec(0); return fixcnt;
}
static void pr128(__uint128_t v){ char b[64]; int l=0; if(!v){printf("0");return;} while(v){b[l++]='0'+(int)(v%10);v/=10;} while(l) putchar(b[--l]); }
int main(int argc,char**argv){
  type=argv[1][0]; n=atoi(argv[2]); K=atoi(argv[3]); int doraw = !(argc>4 && !strcmp(argv[4],"noraw"));
  N=0; for(int x=0;x<n;x++) for(int y=0;y<n;y++){ if(type=='t' && x+y>n-1) continue; idx[x][y]=N; px[N]=x; py[N]=y; N++; }
  W=(N+63)/64;
  mkmaps();
  long long F[8]; long long symsum=0; for(int g=1;g<G;g++){ F[g]=fixed(g); symsum+=F[g]; }
  printf("%c n=%d k=%d fixed:",type,n,K); for(int g=1;g<G;g++) printf(" %lld",F[g]); printf("\n"); fflush(stdout);
  if(!doraw) return 0;
  if(W>MAXW){fprintf(stderr,"too big\n");return 1;}
#ifdef FIXW
  if(W!=FIXW){fprintf(stderr,"wrong W %d\n",W);return 1;}
#endif
  lm=calloc((size_t)N*N*W,sizeof(u64));
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(i!=j) for(int p=0;p<N;p++) if(coll(i,j,p)) lm[((size_t)i*N+j)*W+p/64]|=1ULL<<(p%64);
  for(int i=0;i<N;i++){ for(int p=i+1;p<N;p++) gt[i][p/64]|=1ULL<<(p%64); }
  total=0; int ch[64]; u64 F0[MAXW]={0};
  if(K==1) total=N; else for(int p=0;p<N;p++){ ch[0]=p; rec(1,p,ch,F0); }
  __uint128_t tot=total+symsum;
  printf("%c n=%d k=%d raw=",type,n,K); pr128(total); printf(" orbits="); pr128(tot/G); printf(" rem=%d\n",(int)(tot%G));
  return 0;
}
