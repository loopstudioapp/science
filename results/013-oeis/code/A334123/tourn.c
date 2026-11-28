// Method 1 for A334123: read gentourng ascii (upper triangle row by row, '1' => i->j),
// count Hamiltonian paths by subset DP, keep the maximizers, compute |Aut| by own backtracking,
// labeled count = sum n!/|Aut|. Optional full check: sum over all classes of n!/|Aut| == 2^C(n,2).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long ull;
static int n; static unsigned out[16], in_[16];
static unsigned dp[1<<12][12];
static ull hampaths(){
  int F=1<<n;
  for(int v=0;v<n;v++) dp[1<<v][v]=1;
  for(int m=1;m<F;m++){ if(!(m&(m-1))) continue;
    for(int v=0;v<n;v++) if(m>>v&1){ int pm=m&~(1<<v); unsigned pr=in_[v]&pm; unsigned s=0;
      while(pr){int u=__builtin_ctz(pr); pr&=pr-1; s+=dp[pm][u];} dp[m][v]=s; } }
  ull t=0; for(int v=0;v<n;v++) t+=dp[F-1][v]; return t; }
// automorphisms: backtrack mapping vertices in order, preserving arcs and out-degrees
static int sc[16], perm[16], used[16]; static long autc;
static void bt(int i){
  if(i==n){autc++;return;}
  for(int j=0;j<n;j++) if(!used[j] && sc[j]==sc[i]){
    int ok=1; for(int k=0;k<i;k++){ int a=(out[k]>>i)&1, b=(out[perm[k]]>>j)&1; if(a!=b){ok=0;break;} }
    if(!ok) continue; used[j]=1; perm[i]=j; bt(i+1); used[j]=0; } }
static long autsize(){ for(int i=0;i<n;i++){sc[i]=__builtin_popcount(out[i]); used[i]=0;} autc=0; bt(0); return autc; }
int main(int argc,char**argv){
  int full = argc>1 && atoi(argv[1]);
  char line[256]; ull best=0; long nbest=0; double lab=0; double alllab=0; long cls=0;
  ull fact=1; char bestlines[64][128]; long auts[64];
  while(fgets(line,sizeof line,stdin)){
    int L=strlen(line); while(L&&(line[L-1]=='\n'||line[L-1]=='\r')) line[--L]=0;
    if(!cls){ n=0; while(n*(n-1)/2<L) n++; fact=1; for(int i=2;i<=n;i++) fact*=i; }
    memset(out,0,sizeof out); memset(in_,0,sizeof in_);
    int k=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ if(line[k++]=='1'){out[i]|=1u<<j; in_[j]|=1u<<i;} else {out[j]|=1u<<i; in_[i]|=1u<<j;} }
    cls++;
    ull h=hampaths();
    if(full) alllab += (double)(fact/autsize());
    if(h>best){best=h;nbest=0;}
    if(h==best){ if(nbest<64){strcpy(bestlines[nbest],line); auts[nbest]=autsize();} nbest++; }
  }
  ull labc=0; for(int i=0;i<nbest&&i<64;i++){ labc+=fact/auts[i]; printf("max %s aut=%ld\n",bestlines[i],auts[i]); }
  printf("n=%d classes=%ld maxhp=%llu nmax_unlabeled=%ld labeled=%llu",n,cls,best,nbest,labc);
  if(full) printf(" sum_labeled_all=%.0f 2^C(n,2)=%.0f",alllab,(double)(1ULL<<(n*(n-1)/2)));
  printf("\n");
}
