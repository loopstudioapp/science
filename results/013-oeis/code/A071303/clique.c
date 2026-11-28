/* Independent brute-force check: count orthonormal n-frames.
   mode "mod": vertices = v in (Z/m)^n with v.v == 1 (mod m), edges u.v == 0 (mod m).
               #n-cliques (as sets) * n! = |O_n(Z/m)|   (rows of an orthogonal matrix).
   mode "red": vertices = v in F2^n with wt(v) == 1 (mod 4), edges: |u & v| even.
               #n-cliques * n! = N_n = |{0/1 M: M M^T = I mod 2, row weights == 1 mod 4}|.
   usage: clique mod m n   |  clique red n                                        */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int V, W, n;
static uint64_t *adj; /* adj[i*W..] : neighbors j>i */
static u128 cnt[64];
static void rec(int depth, uint64_t *cand){
    /* depth = number of vertices chosen so far; cand = common later-neighbors */
    if(depth==n-1){ uint64_t c=0; for(int w=0;w<W;w++) c+=__builtin_popcountll(cand[w]); cnt[n]+=c; return; }
    uint64_t *nc = malloc(W*8);
    for(int w=0;w<W;w++){ uint64_t b=cand[w]; while(b){ int t=__builtin_ctzll(b); b&=b-1; int i=w*64+t;
        uint64_t any=0; for(int x=0;x<W;x++){ nc[x]=cand[x]&adj[(size_t)i*W+x]; any|=nc[x]; }
        if(any || depth+1==n) rec(depth+1,nc); } }
    free(nc);
}
static void pr(u128 x){ char s[64]; int k=0; if(!x){puts("0");return;} while(x){ s[k++]='0'+(int)(x%10); x/=10;} while(k) putchar(s[--k]); putchar('\n'); }
int main(int argc,char**argv){
    int red = !strcmp(argv[1],"red"); int m = red?2:atoi(argv[2]); n = atoi(argv[red?2:3]);
    long tot=1; for(int i=0;i<n;i++) tot*=m;
    int *vec = malloc(sizeof(int)*n*tot); V=0;
    for(long c=0;c<tot;c++){ int v[32]; long t=c; int s=0; for(int i=0;i<n;i++){ v[i]=t%m; t/=m; s+=v[i]*v[i]; }
        if(red){ if(s%4!=1) continue; } else { if(s%m!=1) continue; }
        memcpy(vec+(size_t)V*n,v,sizeof(int)*n); V++; }
    W=(V+63)/64; adj=calloc((size_t)V*W,8);
    for(int i=0;i<V;i++) for(int j=i+1;j<V;j++){ int s=0; for(int k=0;k<n;k++) s+=vec[i*n+k]*vec[j*n+k];
        int ok = red ? (s%2==0) : (s%m==0); if(ok) adj[(size_t)i*W+j/64]|=1ULL<<(j%64); }
    fprintf(stderr,"V=%d\n",V);
    if(n==1){ printf("cliques "); pr((u128)V); return 0; }
    uint64_t *all=calloc(W,8); for(int i=0;i<V;i++) all[i/64]|=1ULL<<(i%64);
    /* top level */
    rec(0,all);
    u128 f=1; for(int i=2;i<=n;i++) f*=i;
    printf("cliques "); pr(cnt[n]); printf("times_n! "); pr(cnt[n]*f);
    return 0;
}
