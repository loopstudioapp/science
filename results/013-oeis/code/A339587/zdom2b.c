// Method 2 (independent): edge-list input, tree-DP for gamma and gamma_t,
// game values via open-addressing hash memo with negamax-style "value for remaining moves" and both turns.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define INF 1000
typedef uint64_t u64;
static int n, adj[32][32], deg[32];
static u64 closedN[32], openN[32], ALL;
#define HBITS 4
#define HSZ (1u<<HBITS)
static u64 hkey[HSZ]; static int hval[HSZ]; static u64 epoch=1;
// key encodes epoch<<34 | turn<<33 | set (set fits in 32 bits)
static int hget_old(u64 k,int*v){ u64 h=(k*0x9E3779B97F4A7C15ULL)>>(64-HBITS); while(hkey[h]){ if(hkey[h]==k){*v=hval[h];return 1;} h=(h+1)&(HSZ-1);} return 0;}
static int hcount=0;
static void hput_old(u64 k,int v){ u64 h=(k*0x9E3779B97F4A7C15ULL)>>(64-HBITS); while(hkey[h] && hkey[h]!=k) h=(h+1)&(HSZ-1); if(!hkey[h]) hcount++; hkey[h]=k; hval[h]=v; }
static unsigned *stA; static signed char *vlA; static unsigned ep32=0;
static int hget(u64 k,int*v){ u64 idx=(((k>>33)&1)<<21)|(k&0x1FFFFFULL); if(stA[idx]==ep32){*v=vlA[idx];return 1;} return 0;}
static void hput(u64 k,int v){ u64 idx=(((k>>33)&1)<<21)|(k&0x1FFFFFULL); stA[idx]=ep32; vlA[idx]=v; }
static int game; // 'D','T','Z'
static int play(u64 dom,int staller){
  if(dom==ALL) return 0;
  u64 k=(epoch<<34)|((u64)staller<<33)|dom; int v;
  if(hget(k,&v)) return v;
  int res = staller? -INF : INF;
  for(int x=0;x<n;x++){
    u64 test = (game=='D')? closedN[x] : openN[x];
    if((test & ~dom)==0) continue;
    u64 nd = dom | ((game=='T')? openN[x] : closedN[x]);
    int r=1+play(nd,!staller);
    if(staller){ if(r>res) res=r; } else { if(r<res) res=r; }
  }
  hput(k,res); return res;
}
// tree DP
static int par[32], order[32];
static void root0(){ int q[32],h=0,t=0; q[t++]=0; par[0]=-1; int seen[32]={0}; seen[0]=1;
  while(h<t){int v=q[h++]; for(int i=0;i<deg[v];i++){int w=adj[v][i]; if(!seen[w]){seen[w]=1;par[w]=v;q[t++]=w;}}}
  for(int i=0;i<n;i++) order[i]=q[i]; }
static int min2(int a,int b){return a<b?a:b;}
static int gammaDP(){ // a=v in S, b=v not in S dominated by a child, c=v not in S not dominated (parent must be in S)
  int a[32],b[32],c[32];
  for(int i=n-1;i>=0;i--){ int v=order[i]; int A=1,B=0,C=0, bestdiff=INF; int haschild=0;
    for(int j=0;j<deg[v];j++){int w=adj[v][j]; if(w==par[v]) continue; haschild=1;
      A+=min2(a[w],min2(b[w],c[w]));
      C+=b[w]; // child not in S must be dominated by its own child
      int m=min2(a[w],b[w]); B+=m; int d=a[w]-m; if(d<bestdiff) bestdiff=d; }
    if(!haschild){ B=INF; } else B+=bestdiff;
    if(C>INF) C=INF; if(B>INF) B=INF;
    a[v]=A;b[v]=B;c[v]=C; }
  return min2(a[0],b[0]); }
static int gammatDP(){ // states: s1 v in S with S-child; s0 v in S without S-child (needs parent in S);
  // n1 v not in S with S-child; n0 v not in S without S-child (needs parent in S)
  int s1[32],s0[32],n1[32],n0[32];
  for(int i=n-1;i>=0;i--){ int v=order[i];
    // children of v: if v in S, child w states allowed: s1,s0(parent v in S satisfies), n1, n0
    // if v not in S: allowed s1,n1 (s0,n0 need parent in S)
    int sumIn=1, bestIn=INF, sumOut=0, bestOut=INF; int haschild=0;
    for(int j=0;j<deg[v];j++){int w=adj[v][j]; if(w==par[v]) continue; haschild=1;
      int allIn=min2(min2(s1[w],s0[w]),min2(n1[w],n0[w])); int inS=min2(s1[w],s0[w]);
      sumIn+=allIn; if(inS-allIn<bestIn) bestIn=inS-allIn;
      int allOut=min2(s1[w],n1[w]); sumOut+=allOut; if(s1[w]-allOut<bestOut) bestOut=s1[w]-allOut; }
    if(sumIn>INF) sumIn=INF; if(sumOut>INF) sumOut=INF;
    s0[v]=sumIn; s1[v]= haschild? min2(INF,sumIn+bestIn):INF;
    n0[v]=sumOut; n1[v]= haschild? min2(INF,sumOut+bestOut):INF;
    // n0 means: v not in S, no S-child: must have all children not in S... recompute strictly
    { int s=0; for(int j=0;j<deg[v];j++){int w=adj[v][j]; if(w==par[v]) continue; s+=n1[w]; } n0[v]=min2(INF,s); }
    { int s=1; for(int j=0;j<deg[v];j++){int w=adj[v][j]; if(w==par[v]) continue; s+=min2(n1[w],n0[w]); } s0[v]=min2(INF,s); }
  }
  return min2(s1[0],n1[0]); }
int main(){
  stA=calloc((size_t)1<<23,4); vlA=malloc((size_t)1<<23);
  long cnt=0, k1=0,k2=0,k3=0,k4=0,k5=0; int nn=0;
  while(scanf("%d",&n)==1){ nn=n;
    memset(deg,0,sizeof deg);
    for(int i=0;i<n-1;i++){int u,v; scanf("%d %d",&u,&v); adj[u][deg[u]++]=v; adj[v][deg[v]++]=u;}
    ALL=(1ULL<<n)-1;
    for(int v=0;v<n;v++){ openN[v]=0; for(int j=0;j<deg[v];j++) openN[v]|=1ULL<<adj[v][j]; closedN[v]=openN[v]|(1ULL<<v); }
    root0(); int g=gammaDP(), gt=gammatDP();
    
    game='D'; epoch++; ep32++; int gg=play(0,0);
    game='T'; epoch++; ep32++; int gtg=play(0,0);
    game='Z'; epoch++; ep32++; int gz=play(0,0);
    cnt++; if(gz==gg)k1++; if(gz==gtg)k2++; if(gz==g)k3++; if(gz>gt)k4++; if(gz<gt)k5++;
  }
  printf("n=%d trees=%ld Zg=g:%ld Zg=tg:%ld Zg=gamma:%ld Zg>gt:%ld Zg<gt:%ld\n",nn,cnt,k1,k2,k3,k4,k5);
}
