// Method 1 (bitmask RGS enumeration) for several set-partition sequences.
// Columns: n Bell A326245(cross&!capt) A326246(cross&capt) A326249(capt&!nest) A326335(nest-graph conn)
//          A326336(capt-graph conn) A361864(median of block-medians integer) A324166(totally crossing)
#include <stdio.h>
#include <stdlib.h>
typedef unsigned int u32; typedef long long ll;
int n,k; u32 B[32];
ll cnt[8];
static inline u32 between(int lo,int hi){ if(hi<=lo+1) return 0; return ((1u<<hi)-1) & ~((2u<<lo)-1); }
static inline int mn(u32 x){return __builtin_ctz(x);} static inline int mx(u32 x){return 31-__builtin_clz(x);}
static inline int crossing(u32 A,u32 C){
  u32 inA=between(mn(A),mx(A)); u32 Ci=C&inA;
  if(!Ci) return 0;
  if(C&~inA) return 1;
  return (A & between(mn(C),mx(C)))!=0;
}
static inline int capt1(u32 A,u32 C){ return __builtin_popcount(C&between(mn(A),mx(A)))>=2; }
static inline int nest1(u32 A,u32 C){ // two elements of C inside one internal gap of A
  u32 Ci=C&between(mn(A),mx(A));
  while(Ci && (Ci&(Ci-1))){ int b1=mn(Ci); u32 r=Ci&(Ci-1); int b2=mn(r); if(!(A&between(b1,b2))) return 1; Ci=r; }
  return 0;
}
static int connected(u32 *adj,int k){ u32 seen=1, fr=1; while(fr){ u32 nf=0; for(u32 t=fr;t;t&=t-1) nf|=adj[mn(t)]; nf&=~seen; seen|=nf; fr=nf;} return seen==((k==32)?0xffffffffu:((1u<<k)-1)); }
static void leaf(){
  int anycr=0, anycap=0, anynest=0, allcr=1;
  u32 adjN[32]={0}, adjC[32]={0};
  for(int i=0;i<k;i++) for(int j=i+1;j<k;j++){
    int cr=crossing(B[i],B[j]); int cp=capt1(B[i],B[j])||capt1(B[j],B[i]); int ne=nest1(B[i],B[j])||nest1(B[j],B[i]);
    anycr|=cr; anycap|=cp; anynest|=ne; if(!cr) allcr=0;
    if(ne){adjN[i]|=1u<<j; adjN[j]|=1u<<i;} if(cp){adjC[i]|=1u<<j; adjC[j]|=1u<<i;}
  }
  cnt[0]++;
  if(anycr&&!anycap) cnt[1]++;
  if(anycr&&anycap) cnt[2]++;
  if(anycap&&!anynest) cnt[3]++;
  if(k==0||connected(adjN,k)) cnt[4]++;
  if(k==0||connected(adjC,k)) cnt[5]++;
  // medians (doubled), values 1-based
  int md[32];
  for(int i=0;i<k;i++){ int el[32],s=0; for(u32 t=B[i];t;t&=t-1) el[s++]=mn(t)+1; md[i]=el[(s-1)/2]+el[s/2]; }
  // sort md
  for(int i=1;i<k;i++){int v=md[i],j=i-1; while(j>=0&&md[j]>v){md[j+1]=md[j];j--;} md[j+1]=v;}
  if(k>0){ int ok; if(k&1) ok=(md[k/2]%2==0); else ok=((md[k/2-1]+md[k/2])%4==0); if(ok) cnt[6]++; }
  if(allcr) cnt[7]++;
}
static void rec(int i){
  if(i==n){ leaf(); return; }
  for(int b=0;b<k;b++){ B[b]|=1u<<i; rec(i+1); B[b]&=~(1u<<i); }
  B[k]=1u<<i; k++; rec(i+1); k--; B[k]=0;
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){ for(int t=0;t<8;t++)cnt[t]=0; k=0; rec(0);
    printf("%d",n); for(int t=0;t<8;t++) printf(" %lld",cnt[t]); printf("\n"); fflush(stdout);} }
