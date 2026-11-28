// Method 1 for A245898: generate 231-avoiding permutations recursively (pi = alpha n beta with alpha < beta),
// test realizability as BFS word of an increasing unary-binary plane tree by DP over (node index, #assigned positions).
#include <stdio.h>
#ifndef STEP
#define STEP 1
#endif
#include <stdlib.h>
#include <string.h>
static int n, p[32]; static long long cnt=0, tot=0;
static int realizable(){
  if(p[0]!=1) return 0;
  // reach[i][s]: after processing nodes 0..i-1, s positions assigned (s>=i required unless finished)
  static unsigned char R[33][33]; memset(R,0,sizeof R); R[0][1]=1;
  for(int i=0;i<n;i++) for(int s=i+1;s<=n;s++) if(R[i][s]){ // node i present (s>i means node i already assigned)
    for(int d=0; d<=2 && s+d<=n; d+=STEP){ int ok=1; for(int k=0;k<d;k++) if(p[s+k]<p[i]) {ok=0;break;} if(ok) R[i+1][s+d]=1; } }
  return R[n][n]; }
// generate 231-avoiders of values lo..hi into positions
static int vals[32];
static void gen(int pos, int lo, int hi, void(*cb)(void));
// build recursively: avoiders of set {lo..hi}: choose position of max m=hi: alpha = avoider of {lo..lo+k-1}, beta = avoider of {lo+k..hi-1}
// implemented via explicit stack of segments
static int segs[64][3]; static int nseg;
static void fill(int si){
  if(si==nseg){ tot++; if(realizable()) cnt++; return; }
  int pos=segs[si][0], lo=segs[si][1], hi=segs[si][2];
  if(lo>hi){ fill(si+1); return; }
  int len=hi-lo+1;
  for(int k=0;k<len;k++){ // alpha has k elements: values lo..lo+k-1 at positions pos..pos+k-1; then hi; then beta values lo+k..hi-1
    p[pos+k]=hi;
    int save=nseg;
    // replace current segment by two segments: alpha and beta
    segs[nseg][0]=pos; segs[nseg][1]=lo; segs[nseg][2]=lo+k-1; nseg++;
    segs[nseg][0]=pos+k+1; segs[nseg][1]=lo+k; segs[nseg][2]=hi-1; nseg++;
    fill_next: ;
    // process remaining: segments si+1..save-1 then the new ones
    { int tmp[64][3]; int m=0; for(int t=si+1;t<save;t++){ memcpy(tmp[m++],segs[t],sizeof segs[t]); }
      memcpy(tmp[m++],segs[save],sizeof segs[save]); memcpy(tmp[m++],segs[save+1],sizeof segs[save+1]);
      int bak[64][3]; int bn=nseg; memcpy(bak,segs,sizeof segs);
      for(int t=0;t<m;t++) memcpy(segs[t],tmp[t],sizeof tmp[t]); nseg=m; fill(0);
      memcpy(segs,bak,sizeof segs); nseg=bn; }
    nseg=save; } }
int main(int argc,char**argv){ n=atoi(argv[1]); nseg=1; segs[0][0]=0; segs[0][1]=1; segs[0][2]=n; fill(0);
  printf("n=%d avoiders=%lld realizable=%lld\n",n,tot,cnt); }
