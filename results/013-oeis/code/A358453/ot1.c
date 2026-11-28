// Method 1 for A358453: transitive ordered rooted trees. Count sequences (t_1..t_k) of ordered trees, total size n-1,
// where every branch of t_j is among t_1..t_{j-1}. DFS over prefixes; next child = any word over the set S of distinct
// earlier children. Trees get IDs via an exact hash map keyed by their child-ID sequence.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64; typedef int32_t i32;
static int M; static long long cnt[64];
// tree table
static i32 *tsize; static int64_t *tst; static i32 *tlen; static i32 *pool; static long nt=0, tcap=0; static int64_t pu=0, pcap=0;
#define HB 26
static i32 *ht; // hash table of ids, -1 empty
static u64 hseq(i32*w,int l){ u64 h=1469598103934665603ULL^l; for(int i=0;i<l;i++){ h^=(u64)w[i]+0x9e3779b97f4a7c15ULL; h*=1099511628211ULL; h^=h>>29; } return h; }
static i32 getid(i32*w,int l,int sz){ u64 h=hseq(w,l)&((1u<<HB)-1);
  while(ht[h]>=0){ i32 id=ht[h]; if(tlen[id]==l && !memcmp(pool+tst[id],w,l*4)) return id; h=(h+1)&((1u<<HB)-1); }
  if(nt>=tcap){ tcap=tcap?tcap*2:1<<16; tsize=realloc(tsize,tcap*4); tst=realloc(tst,tcap*8); tlen=realloc(tlen,tcap*4); }
  if(pu+l>pcap){ pcap=(pcap+l)*2; pool=realloc(pool,pcap*4); }
  tsize[nt]=sz; tst[nt]=pu; tlen[nt]=l; memcpy(pool+pu,w,l*4); pu+=l; ht[h]=nt; if(nt>(1L<<(HB-1))){fprintf(stderr,"hash full\n");exit(1);} return nt++; }
static i32 S[64]; static int ns;
static void dfs(int tot);
static i32 wbuf[64][64]; static int lvl=0;
static void words(int wl,int rem,int tot,int s){ i32*word=wbuf[lvl]; // build word with remaining size rem; when rem==0 form the child
  if(rem==0){ i32 c=getid(word,wl,s); int isnew=1; for(int i=0;i<ns;i++) if(S[i]==c){isnew=0;break;}
    if(isnew) S[ns++]=c; lvl++; dfs(tot+s); lvl--; if(isnew) ns--; return; }
  for(int i=0;i<ns;i++){ int z=tsize[S[i]]; if(z<=rem){ word[wl]=S[i]; words(wl+1,rem-z,tot,s); } } }
static void dfs(int tot){ cnt[tot]++;
  for(int s=1; tot+s<=M; s++){ words(0,s-1,tot,s); } }
int main(int argc,char**argv){ M=atoi(argv[1])-1; ht=malloc(sizeof(i32)<<HB); memset(ht,-1,sizeof(i32)<<HB);
  ns=0; dfs(0);
  for(int m=0;m<=M;m++) printf("n=%d count=%lld\n",m+1,cnt[m]); fprintf(stderr,"trees in table %ld\n",nt); }
