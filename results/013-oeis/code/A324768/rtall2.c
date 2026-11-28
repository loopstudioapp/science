// Method 1 for A324768 (mode 6) and A324838 (mode 7): store ALL rooted trees up to n-2 nodes (as sorted child-ID multisets,
// IDs increasing with size), enumerate root child multisets of total size n-1 from stored trees, test root condition.
// Trees whose root has a single child of size n-1 always qualify (for n>2), contributing A000081(n-1) (Euler transform).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef int32_t i32;
static int mode,N; static unsigned char *tsz; static int64_t *chS; static unsigned char *chL; static i32 *chP;
static long ntrees=0,cap=0; static int64_t chUsed=0,chCap=0; static long firstOf[64],endOf[64];
static i32 cur[64]; static int depth,target,storing; static long long cnt;
static int properSub(i32 b,i32 a){ // is tree b a proper subtree of tree a?
  for(int i=0;i<chL[a];i++){ i32 c=chP[chS[a]+i]; if(c==b) return 1; if(tsz[c]>tsz[b] && properSub(b,c)) return 1; } return 0; }
static int submult(i32*a,int la,i32*b,int lb){ int i=0,j=0; while(i<la){ while(j<lb&&b[j]<a[i]) j++; if(j>=lb||b[j]!=a[i]) return 0; i++; j++; } return 1; }
static void emit(){
  if(storing){ if(ntrees>=cap){cap=cap?cap*2:1024; tsz=realloc(tsz,cap); chS=realloc(chS,cap*8); chL=realloc(chL,cap);}
    if(chUsed+depth>chCap){chCap=(chCap+depth)+(chCap>>2)+1024; chP=realloc(chP,chCap*4);}
    tsz[ntrees]=target; chS[ntrees]=chUsed; chL[ntrees]=depth; memcpy(chP+chUsed,cur,depth*4); chUsed+=depth; ntrees++; return; }
  if(mode==6){ cnt++; return; } // pairwise condition already enforced
  for(int i=0;i<depth;i++){ if(i>0&&cur[i]==cur[i-1]) continue; i32 b=cur[i]; if(submult(chP+chS[b],chL[b],cur,depth)) return; }
  cnt++; }
static void dfs(int rem,i32 last,int maxs){
  if(rem==0){ emit(); return; }
  int s0= last<0?1:tsz[last];
  for(int s=s0;s<=rem && s<=maxs;s++){ long st=firstOf[s]; if(last>=0&&s==tsz[last]) st=last;
    for(long c=st;c<endOf[s];c++){
      if(!storing && mode==6){ int ok=1; for(int i=0;i<depth;i++) if(properSub((i32)c,cur[i])||properSub(cur[i],(i32)c)){ok=0;break;} if(!ok) continue; }
      cur[depth++]=(i32)c; dfs(rem-s,(i32)c,maxs); depth--; } } }
int main(int argc,char**argv){ mode=atoi(argv[1]); N=atoi(argv[2]);
  // A000081 via Euler transform
  long long r[64]={0}; r[1]=1; for(int n=1;n<N;n++){ long long s=0; for(int k=1;k<=n;k++){ long long d=0; for(int dd=1;dd<=k;dd++) if(k%dd==0) d+=dd*r[dd]; s+=d*r[n-k+1]; } r[n+1]=s/n; }
  { long tc=0; for(int k=1;k<=N-2;k++) tc+=r[k]; cap=tc+16; tsz=malloc(cap); chS=malloc(cap*8); chL=malloc(cap); }
  target=1; storing=1; depth=0; firstOf[1]=0; emit(); endOf[1]=1;
  for(int n=2;n<=N-2;n++){ target=n; firstOf[n]=ntrees; depth=0; dfs(n-1,-1,n-1); endOf[n]=ntrees;
    if(endOf[n]-firstOf[n]!=r[n]) { fprintf(stderr,"count mismatch at %d\n",n); return 1; } }
  for(int n=3;n<=N;n++){ storing=0; cnt=0; depth=0; target=n; dfs(n-1,-1,n-2); // children of size <= n-2
    long long tot=cnt+r[n-1]; printf("n=%d count=%lld\n",n,tot); fflush(stdout); }
}
