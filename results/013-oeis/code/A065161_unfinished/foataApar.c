/* Method A: orbits of Foata's fundamental transformation on S_n (cycles written with max first,
   ordered by increasing max, parentheses erased).  Lexicographic (Lehmer-code) ranking, visited bitmap.
   Prints: number of orbits, max orbit length, number of fixed points, histogram of orbit lengths. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
typedef uint64_t u64;
static int n; static u64 fact[21];
static inline u64 rankp(const int *p){ unsigned used=0; u64 r=0;
  for(int i=0;i<n;i++){ unsigned below=((1u<<p[i])-1)&~used; r+= (u64)__builtin_popcount(below)*fact[n-1-i]; used|=1u<<p[i]; } return r; }
static inline void unrankp(u64 r,int *p){ unsigned used=0;
  for(int i=0;i<n;i++){ u64 q=r/fact[n-1-i]; r%=fact[n-1-i]; int c=-1;
    for(int v=0;v<n;v++) if(!(used>>v&1)){ if(q==0){c=v;break;} q--; } p[i]=c; used|=1u<<c; } }
static inline void foata(const int *p,int *t){
  /* pass 1: for each cycle find its maximum; pass 2: emit cycles starting at their maxima, maxima increasing */
  unsigned seen=0, ismax=0; int k=0;
  for(int m=0;m<n;m++){ if(seen>>m&1) continue; int M=m, j=m; do{ seen|=1u<<j; if(j>M) M=j; j=p[j]; }while(j!=m); ismax|=1u<<M; }
  while(ismax){ int m=__builtin_ctz(ismax); ismax&=ismax-1; int j=m; do{ t[k++]=j; j=p[j]; }while(j!=m); }
}
static inline u64 rankh(const int *p){ unsigned used=0; u64 r=0;
  for(int i=0;i<n;i++){ unsigned below=((1u<<p[i])-1)&~used; r=r*(u64)(n-i)+(u64)__builtin_popcount(below); used|=1u<<p[i]; } return r; }

/* ---- 2-thread driver: atomic test-and-set visited bitmap; a traversal from s stops when it reaches an element
   already marked; that element is then necessarily the start of another traversal (its predecessor was marked by us),
   so stopped traversals ("segments" s -> v) chain into cycles, merged at the end. ---- */
static uint8_t *vis; static u64 N; static volatile u64 next_chunk=0; static const u64 CH=1<<20;
typedef struct { u64 s, v, len; } seg_t;
typedef struct { u64 *hist; seg_t *segs; u64 nseg, cap; u64 full; } tres_t;
static int test_and_set(u64 r){ uint8_t bit=1u<<(r&7); uint8_t old=__atomic_fetch_or(&vis[r>>3],bit,__ATOMIC_RELAXED); return old&bit; }
static void *worker(void *arg){ tres_t *T=arg; int p[20],t[20];
  for(;;){ u64 c=__atomic_fetch_add(&next_chunk,CH,__ATOMIC_RELAXED); if(c>=N) break; u64 e=c+CH<N?c+CH:N;
    for(u64 s=c;s<e;s++){ if(vis[s>>3]>>(s&7)&1) continue; if(test_and_set(s)) continue;
      unrankp(s,p); u64 len=1, r;
      for(;;){ foata(p,t); memcpy(p,t,sizeof(int)*n); r=rankh(p); if(r==s) break; if(test_and_set(r)) break; len++; }
      if(r==s){ T->full++; if(len<(1u<<24)) T->hist[len]++; else { if(T->nseg==T->cap){T->cap=T->cap*2+16;T->segs=realloc(T->segs,T->cap*sizeof(seg_t));} T->segs[T->nseg++]=(seg_t){s,s,len}; } }
      else { if(T->nseg==T->cap){T->cap=T->cap*2+16;T->segs=realloc(T->segs,T->cap*sizeof(seg_t));} T->segs[T->nseg++]=(seg_t){s,r,len}; }
    } }
  return 0; }
static int cmpseg(const void*a,const void*b){ u64 x=((seg_t*)a)->s,y=((seg_t*)b)->s; return x<y?-1:x>y; }
int main(int argc,char**argv){
  n=atoi(argv[1]); int NT=argc>2?atoi(argv[2]):2; fact[0]=1; for(int i=1;i<=20;i++) fact[i]=fact[i-1]*i;
  N=fact[n]; vis=calloc(N/8+1,1);
  tres_t T[8]; pthread_t th[8];
  for(int i=0;i<NT;i++){ T[i].hist=calloc(1<<24,sizeof(u64)); T[i].segs=0; T[i].nseg=T[i].cap=0; T[i].full=0; pthread_create(&th[i],0,worker,&T[i]); }
  for(int i=0;i<NT;i++) pthread_join(th[i],0);
  u64 *hist=calloc(1<<24,sizeof(u64)); u64 orbits=0, maxl=0, fixed=0; seg_t *S=0; u64 ns=0;
  for(int i=0;i<NT;i++){ for(u64 l=1;l<(1u<<24);l++) hist[l]+=T[i].hist[l]; S=realloc(S,(ns+T[i].nseg)*sizeof(seg_t)); memcpy(S+ns,T[i].segs,T[i].nseg*sizeof(seg_t)); ns+=T[i].nseg; }
  /* full cycles stored as segments with s==v and len>=2^24 */
  qsort(S,ns,sizeof(seg_t),cmpseg); char *done=calloc(ns+1,1); u64 nbig=0, nmerged=0;
  for(u64 i=0;i<ns;i++){ if(done[i]) continue; u64 L=0, j=i;
    for(;;){ done[j]=1; L+=S[j].len; if(S[j].v==S[i].s && (S[j].s==S[j].v || 1)) { if(S[j].v==S[i].s) break; }
      seg_t key={S[j].v,0,0}; seg_t *f=bsearch(&key,S,ns,sizeof(seg_t),cmpseg); if(!f){fprintf(stderr,"dangling segment\n");return 1;} j=f-S; if(done[j]){fprintf(stderr,"bad chain\n");return 1;} }
    if(L<(1u<<24)) hist[L]++; else { printf("BIG %llu\n",(unsigned long long)L); nbig++; } nmerged++; }
  for(u64 l=1;l<(1u<<24);l++) if(hist[l]){ orbits+=hist[l]; if(l>maxl) maxl=l; }
  orbits+=nbig; for(u64 i=0;i<ns;i++){} fixed=hist[1];
  /* max over BIG lines */
  printf("segments=%llu merged_cycles=%llu\n",(unsigned long long)ns,(unsigned long long)nmerged);
  printf("n=%d orbits=%llu maxlen(<2^24)=%llu fixed=%llu\n",n,(unsigned long long)orbits,(unsigned long long)maxl,(unsigned long long)fixed);
  for(u64 l=1;l<(1u<<24);l++) if(hist[l]) printf("H %llu %llu\n",(unsigned long long)l,(unsigned long long)hist[l]);
  return 0; }
