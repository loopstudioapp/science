// Second, independently written enumerator for recursive pairwise classes of rooted trees.
// Every tree T is built uniquely as T = T' + c, where c is T's largest branch (in ID order) and T' is T minus that branch.
// Subtree relations are computed by recursive search (no stored descendant sets).
// mode 1 A324765, 2 A324840, 3 A316471, 4 A316475, 5 A324764
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef int32_t i32;
static int mode,N;
static unsigned char *sz; static int64_t *cs; static unsigned char *cl; static i32 *cp; static unsigned char *rootok;
static long nt=0,cap=0; static int64_t pu=0,pcap=0; static long first[64],last_[64];
static int isChild(i32 b,i32 a){ for(int i=0;i<cl[a];i++) if(cp[cs[a]+i]==b) return 1; return 0; }
static int isProperSub(i32 b,i32 a){ if(sz[b]>=sz[a]) return 0; for(int i=0;i<cl[a];i++){ i32 c=cp[cs[a]+i]; if(c==b||isProperSub(b,c)) return 1; } return 0; }
static int subm(i32 a,i32 b){ // children multiset of a contained in that of b (lists sorted ascending)
  int i=0,j=0,la=cl[a],lb=cl[b]; i32*A=cp+cs[a],*B=cp+cs[b];
  while(i<la){ while(j<lb&&B[j]<A[i]) j++; if(j>=lb||B[j]!=A[i]) return 0; i++; j++; } return 1; }
static int shareChild(i32 a,i32 b){ for(int i=0;i<cl[a];i++) if(isChild(cp[cs[a]+i],b)) return 1; return 0; }
// pair test between new branch c and an existing child a of T' ; returns 0 if T invalid (for class), sets *ro=0 for root condition (mode 5)
static int pairok(i32 a,i32 c,int*ro){
  switch(mode){
    case 1: return !isChild(c,a) && !isChild(a,c);
    case 2: return !isProperSub(c,a) && !isProperSub(a,c);
    case 3: return a!=c && !shareChild(a,c);
    case 4: return a==c || (!subm(a,c) && !subm(c,a));
    case 5: if(a==c) return 0; if(isChild(c,a)||isChild(a,c)) *ro=0; return 1; }
  return 0; }
static i32 tmp[64];
static void add(int size,i32 base,i32 c,int ro){ // new tree: children of base + c
  int l=(base<0)?0:cl[base];
  if(nt>=cap){ cap=cap?cap+cap/2+1024:1<<20; sz=realloc(sz,cap); cs=realloc(cs,cap*8); cl=realloc(cl,cap); rootok=realloc(rootok,cap); }
  if(pu+l+1>pcap){ pcap=pcap+pcap/2+(1<<20); cp=realloc(cp,pcap*4); }
  sz[nt]=size; cs[nt]=pu; cl[nt]=l+1; if(l) memcpy(cp+pu,cp+cs[base],l*4); cp[pu+l]=c; pu+=l+1; rootok[nt]=ro; nt++; }
int main(int argc,char**argv){ mode=atoi(argv[1]); N=atoi(argv[2]);
  // leaf
  cap=1<<20; sz=malloc(cap); cs=malloc(cap*8); cl=malloc(cap); rootok=malloc(cap); pcap=1<<20; cp=malloc(pcap*4);
  sz[0]=1; cs[0]=0; cl[0]=0; rootok[0]=1; nt=1; first[1]=0; last_[1]=1; printf("n=1 count=1\n");
  for(int n=2;n<=N;n++){ long count=0, countRoot=0; int store=(n<N); first[n]=nt;
    for(int s=1;s<=n-1;s++) for(long c=first[s]; c<last_[s]; c++){ // new largest branch c of size s
      for(long t=first[n-s]; t<last_[n-s]; t++){ // T' of size n-s
        int l=cl[t]; if(l && cp[cs[t]+l-1] > c) continue; // c must be >= every branch of T'
        if((mode==3||mode==5) && l && cp[cs[t]+l-1]==c) continue;
        int ok=1, ro=rootok[t];
        for(int i=0;i<l;i++) if(!pairok(cp[cs[t]+i],(i32)c,&ro)){ok=0;break;}
        if(!ok) continue;
        count++; countRoot+=ro;
        if(store) add(n,(i32)t,(i32)c,ro); } }
    last_[n]=nt;
    if(mode==5) printf("n=%d count=%ld (identity trees %ld)\n",n,countRoot,count); else printf("n=%d count=%ld\n",n,count); fflush(stdout); }
}
