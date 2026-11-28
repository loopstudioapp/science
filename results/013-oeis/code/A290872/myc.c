// A290872: number of dominating sets of Mycielski graph mu(G), from G (n<=26 vertices).
// mode 0: brute force over all subsets of mu(G) (only for small), mode 1: table method, mode 2: direct IE recursion.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned u32; typedef long long ll; typedef unsigned long long ull;
static int n; static u32 Nb[32]; static u32 FULLV;
static u32 nbr(u32 S){ u32 r=0; while(S){int v=__builtin_ctz(S); S&=S-1; r|=Nb[v];} return r; }
// build Mycielski: G on n vertices -> mu(G) on 2n+1 vertices, adjacency as 64-bit
static int mycN; static ull MN[64];
static void buildmu(){ mycN=2*n+1; memset(MN,0,sizeof MN);
  for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(Nb[i]>>j&1){ MN[i]|=1ULL<<j; MN[i]|=1ULL<<(n+j); MN[n+j]|=1ULL<<i; }
  for(int i=0;i<n;i++){ MN[n+i]|=1ULL<<(2*n); MN[2*n]|=1ULL<<(n+i); } }
static ll brute(){ ll c=0; ull F=(mycN==64)?~0ULL:((1ULL<<mycN)-1);
  for(ull S=0;S<=F;S++){ ull D=S; ull s=S; while(s){int v=__builtin_ctzll(s); s&=s-1; D|=MN[v];} if(D==F) c++; } return c; }
// method 1
static ll *g;
static ll IErec(u32 rem, u32 P, u32 NT, int sign){ // sum over T subset of processed..., returns sum (-1)^|T| 2^{|P\N(T)|}
  // enumerate subsets of rem
  if(!rem) return sign * (1LL<<__builtin_popcount(P & ~NT));
  int v=__builtin_ctz(rem); rem&=rem-1;
  return IErec(rem,P,NT,sign) + IErec(rem,P,NT|Nb[v],-sign); }
static ll method1(){
  size_t F=(size_t)1<<n; g=malloc(F*sizeof(ll));
  for(size_t T=0;T<F;T++){ int s=__builtin_popcount(T)&1; ll t=1LL<<(n-__builtin_popcount(nbr(T))); g[T]= s?-t:t; }
  for(int b=0;b<n;b++) for(size_t T=0;T<F;T++) if(T>>b&1) g[T]+=g[T^((size_t)1<<b)];
  ll tot=0; long maxr=0;
  for(size_t A=0;A<F;A++){ u32 P=nbr(A), Q=P|A, R=FULLV&~Q;
    tot+=g[R];
    u32 R2=0; u32 r=R; while(r){int v=__builtin_ctz(r); r&=r-1; if((Nb[v]&~P)==0) R2|=1u<<v;}
    if(__builtin_popcount(R2)>maxr) maxr=__builtin_popcount(R2);
    tot+=IErec(R2,P,0,1);
    if(P==FULLV) tot-=1; }
  fprintf(stderr,"max|R''|=%ld\n",maxr);
  free(g); return tot; }
// method 2: direct IE over subsets T of R for both cases, no table.
static u32 gC, gR; static ll acc1, acc2;
static void rec2(u32 rem, u32 NT, int sign){
  // case w in S: #{B: B cap N(T) = 0} = 2^{n-|N(T)|}
  // case w notin S: #{B: B ⊇ C, B cap N(T)=0} = [C cap N(T)=0] 2^{n-|C|-|N(T)|}
  acc1 += sign*(1LL<<(n-__builtin_popcount(NT)));
  if(!(gC&NT)) acc2 += sign*(1LL<<(n-__builtin_popcount(gC)-__builtin_popcount(NT)));
  while(rem){ int v=__builtin_ctz(rem); rem&=rem-1; rec2(rem, NT|Nb[v], -sign); } }
static ll method2(){
  size_t F=(size_t)1<<n; ll tot=0;
  for(size_t A=0;A<F;A++){ u32 P=nbr(A); gR=FULLV&~(P|A); gC=FULLV&~P; acc1=acc2=0;
    rec2(gR,0,1); tot+=acc1+acc2; if(gC==0 && gR==0) tot-=1; /* B=empty not allowed when w notin S */ }
  return tot; }
int main(int argc,char**argv){
  // argv[1]: mode; argv[2]: k (build M_k from K2 by iterating) or "r<seed>,<nv>,<p%>" random graph
  int mode=atoi(argv[1]);
  if(argv[2][0]=='r'){ int seed,nv,p; sscanf(argv[2]+1,"%d,%d,%d",&seed,&nv,&p); srand(seed); n=nv; memset(Nb,0,sizeof Nb);
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(rand()%100<p){Nb[i]|=1u<<j;Nb[j]|=1u<<i;} }
  else { int k=atoi(argv[2]); // G = M_{k-1}; result counts dominating sets of M_k
    n=2; Nb[0]=2; Nb[1]=1; // M2=K2
    for(int t=3;t<k;t++){ buildmu(); n=mycN; for(int i=0;i<n;i++) Nb[i]=(u32)MN[i]; } }
  FULLV=(n==32)?~0u:((1u<<n)-1); buildmu();
  ll r = mode==0? brute() : mode==1? method1() : method2();
  printf("mode %d G n=%d mu(G) n=%d dominating sets=%lld\n",mode,n,mycN,r); }
