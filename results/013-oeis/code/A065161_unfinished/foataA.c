/* Method A: orbits of Foata's fundamental transformation on S_n (cycles written with max first,
   ordered by increasing max, parentheses erased).  Lexicographic (Lehmer-code) ranking, visited bitmap.
   Prints: number of orbits, max orbit length, number of fixed points, histogram of orbit lengths. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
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
int main(int argc,char**argv){
  n=atoi(argv[1]); fact[0]=1; for(int i=1;i<=20;i++) fact[i]=fact[i-1]*i;
  u64 N=fact[n]; uint8_t *vis=calloc(N/8+1,1); if(!vis){fprintf(stderr,"oom\n");return 1;}
  u64 *hist=calloc(1<<24,sizeof(u64)); u64 big=0; /* lengths >= 2^24 listed individually */
  u64 orbits=0,maxl=0,fixed=0; int p[20],t[20];
  for(u64 s=0;s<N;s++){ if(vis[s>>3]>>(s&7)&1) continue;
    orbits++; unrankp(s,p); u64 len=0, r=s;
    do{ vis[r>>3]|=1<<(r&7); len++; foata(p,t); memcpy(p,t,sizeof(int)*n); r=rankh(p); }while(r!=s);
    if(len>maxl) maxl=len; if(len==1) fixed++;
    if(len<(1u<<24)) hist[len]++; else { printf("BIG %llu\n",(unsigned long long)len); big++; }
  }
  printf("n=%d orbits=%llu maxlen=%llu fixed=%llu\n",n,(unsigned long long)orbits,(unsigned long long)maxl,(unsigned long long)fixed);
  for(u64 l=1;l<(1u<<24);l++) if(hist[l]) printf("H %llu %llu\n",(unsigned long long)l,(unsigned long long)hist[l]);
}
