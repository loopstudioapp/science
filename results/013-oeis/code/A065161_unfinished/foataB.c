/* Method B (separate implementation): orbits of Foata's fundamental transformation on S_n.
   Ranking: Myrvold-Ruskey linear-time rank/unrank (a different bijection S_n <-> [0,n!) than method A).
   Foata: scan values from largest to smallest; an unvisited value is the maximum of its cycle; blocks are
   collected in decreasing order of maxima, then written out in reverse order (increasing maxima).
   Visited set: byte-addressed bitmap.  Output: orbits, max length, fixed points, length histogram. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long ull;
static int n;
static void mr_unrank(ull r, int *pi){ for(int i=0;i<n;i++) pi[i]=i;
  for(int k=n;k>0;k--){ int j=(int)(r%k); r/=k; int t=pi[k-1]; pi[k-1]=pi[j]; pi[j]=t; } }
static ull mr_rank(const int *pi0){ int pi[24], inv[24]; ull s[24];
  for(int i=0;i<n;i++){ pi[i]=pi0[i]; inv[pi0[i]]=i; }
  for(int k=n;k>1;k--){ int v=pi[k-1]; s[k]=v; int a=inv[k-1]; pi[k-1]=k-1; pi[a]=v; inv[v]=a; inv[k-1]=k-1; }
  ull r=0; for(int k=2;k<=n;k++) r = s[k] + (ull)k*r; return r; }
static void foata2(const int *p, int *out){
  int vis[24]={0}, blk[24][24], len[24], nb=0;
  for(int v=n-1; v>=0; v--){ if(vis[v]) continue; int L=0, j=v; do{ vis[j]=1; blk[nb][L++]=j; j=p[j]; }while(j!=v); len[nb++]=L; }
  int k=0; for(int b=nb-1;b>=0;b--) for(int i=0;i<len[b];i++) out[k++]=blk[b][i]; }
int main(int argc,char**argv){
  n=atoi(argv[1]); ull N=1; for(int i=2;i<=n;i++) N*=i;
  unsigned char *seen=calloc((N>>3)+1,1); ull *hist=calloc((size_t)1<<25,sizeof(ull));
  ull orbits=0, maxl=0, fixed=0; int a[24], b[24];
  /* self-test of rank/unrank */
  for(ull r=0;r<N && r<100000;r++){ mr_unrank(r,a); if(mr_rank(a)!=r){ fprintf(stderr,"rank error\n"); return 1; } }
  for(ull s0=0;s0<N;s0++){
    if(seen[s0>>3] & (1u<<(s0&7))) continue;
    orbits++; mr_unrank(s0,a); ull L=0, r=s0;
    for(;;){ seen[r>>3] |= (unsigned char)(1u<<(r&7)); L++; foata2(a,b); for(int i=0;i<n;i++) a[i]=b[i]; r=mr_rank(a); if(r==s0) break;
      if(seen[r>>3] & (1u<<(r&7))){ fprintf(stderr,"not a permutation?\n"); return 1; } }
    if(L>maxl) maxl=L; if(L==1) fixed++; if(L < ((ull)1<<25)) hist[L]++; else printf("BIG %llu\n",L);
  }
  printf("n=%d orbits=%llu maxlen=%llu fixed=%llu\n",n,orbits,maxl,fixed);
  for(ull l=1;l<((ull)1<<25);l++) if(hist[l]) printf("H %llu %llu\n",l,hist[l]);
}
