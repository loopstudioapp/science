/* A288817 method 2 (independent algorithm): subset-convolution exponential.
   g(S) = 1 if S nonempty sum-free.  Partitions of [m] into sum-free blocks = exp(g)([m]) in the
   ring of set functions with disjoint-union product.  Computed by ranked zeta transform mod p:
   ghat_k(x) = #{sum-free S subset x, |S|=k}; F_x(t) = exp(sum_k ghat_k(x) t^k) (power series, mod p);
   a(m) = sum_{x subset [m]} (-1)^(m-|x|) [t^m] F_x(t).   Usage: sfexp N p   (prints a(m) mod p, m=1..N) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint32_t u32; typedef uint64_t u64;
int main(int argc,char**argv){
  int N=atoi(argv[1]); u64 p=strtoull(argv[2],0,10); size_t M=(size_t)1<<N;
  int K=(N+1)/2; /* a sum-free subset of [N] has at most ceil(N/2) elements */
  u32 **g = malloc(sizeof(u32*)*(K+1));
  for(int k=0;k<=K;k++) g[k]=calloc(M,sizeof(u32));
  /* sum-free test done independently: brute check all pairs */
  for(size_t S=1;S<M;S++){
    int ok=1;
    for(int a=0;a<N && ok;a++) if(S>>a&1) for(int b=a;b<N;b++) if(S>>b&1){ int c=a+b+1; /* (a+1)+(b+1)=c+1 */
        if(c<N && (S>>c&1)){ok=0;break;} }
    if(ok){ int pc=__builtin_popcountll(S); if(pc>K){fprintf(stderr,"size bound violated\n");return 1;} g[pc][S]=1; }
  }
  /* zeta transform each rank */
  for(int k=1;k<=K;k++){ u32 *G=g[k];
    for(int i=0;i<N;i++){ size_t bit=(size_t)1<<i;
      for(size_t x=0;x<M;x++) if(x&bit){ u64 v=(u64)G[x]+G[x^bit]; if(v>=p) v-=p; G[x]=(u32)v; } } }
  u64 *inv=malloc(sizeof(u64)*(N+2)); inv[1]=1; for(int k=2;k<=N;k++) inv[k]=(p - (p/k)*inv[p%k]%p)%p;
  u64 *ans=calloc(N+1,sizeof(u64)); u64 h[70], f[70];
  for(size_t x=0;x<M;x++){
    int pc=__builtin_popcountll(x);
    for(int k=1;k<=N;k++) h[k]= (k<=K)? (u64)k*g[k][x]%p : 0;   /* k*h_k */
    f[0]=1;
    for(int k=1;k<=N;k++){ u64 s=0; for(int j=1;j<=k;j++) s=(s + h[j]*f[k-j])%p; f[k]=s*inv[k]%p; }
    int top = x? 64-__builtin_clzll(x) : 0;   /* x subset [m] iff m >= top */
    for(int m=(top>1?top:1); m<=N; m++){ u64 v=f[m]; if((m-pc)&1) ans[m]=(ans[m]+p-v)%p; else ans[m]=(ans[m]+v)%p; }
  }
  for(int m=1;m<=N;m++) printf("a(%d) mod %llu = %llu\n",m,(unsigned long long)p,(unsigned long long)ans[m]);
}
