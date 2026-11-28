// Independent method B for A289874 / A289865 (n-triangular honeycomb queen graph).
// Uses the subset-convolution exponential formula: 1 + a = exp(c) over set partitions of line sets,
// computed by ranked zeta transform, pointwise power-series logarithm, ranked Mobius inversion,
// mod two primes ~2^31 with CRT. a(L) here is computed by a direct per-L inclusion-exclusion over the
// vertices (count of subsets of W(L) hitting every line of L) done via a separate Mobius on 2^|W|.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "graphs.h"
typedef uint64_t u64; typedef uint32_t u32;
static u32 P;
static u64 pw(u64 a,u64 e){u64 r=1;a%=P;while(e){if(e&1)r=r*a%P;a=a*a%P;e>>=1;}return r;}
int main(int argc,char**argv){ u32 mv[256]; int K; int N=build(argc,argv,mv,&K); int R=K+1;
 size_t S=(size_t)1<<K;
 u32 *F=malloc(S*R*sizeof(u32)); u32 *a=malloc(S*sizeof(u32)); char *cov=malloc(S);
 for(size_t L=0;L<S;L++){ int ok=1; for(int v=0;v<N;v++) if(!(L&mv[v])){ok=0;break;} cov[L]=ok; }
 u32 primes[3]={2147483647u,2147483629u,2147483587u}; u64 res1[3],res2[3];
 for(int pi=0;pi<3;pi++){ P=primes[pi];
  u64 p2[128]; p2[0]=1; for(int i=1;i<128;i++) p2[i]=p2[i-1]*2%P;
  for(size_t L=0;L<S;L++){int w=0; for(int v=0;v<N;v++) if((L&mv[v])==mv[v]) w++; a[L]=(u32)p2[w];}
  for(int b=0;b<K;b++) for(size_t L=0;L<S;L++) if(L>>b&1){ u32 x=a[L], y=a[L^((size_t)1<<b)]; a[L]= x>=y? x-y : x+P-y; }
  // a[L] = # S with line set exactly L (a[0]=1 for empty set). Ranked layer: F[L][|L|] = a[L] for L != 0
  memset(F,0,S*R*sizeof(u32));
  for(size_t L=1;L<S;L++) F[L*R+__builtin_popcount(L)]=a[L];
  for(int b=0;b<K;b++){ size_t bb=(size_t)1<<b; for(size_t L=0;L<S;L++) if(L&bb){ u32*x=F+L*R,*y=F+(L^bb)*R; for(int r=0;r<R;r++){u32 s=x[r]+y[r]; x[r]= s>=P? s-P : s;} } }
  u64 inv[64]; for(int i=1;i<64;i++) inv[i]=pw(i,P-2);
  // pointwise log(1+F): q_k = p_k - (1/k) sum_{j=1}^{k-1} j q_j p_{k-j}
  u64 q[64];
  for(size_t X=0;X<S;X++){ u32*p=F+X*R; int top=__builtin_popcount(X); // F_r(X)=0 for r>|X|; log needs all r up to K
    for(int k=1;k<R;k++){ u64 s=0; for(int j=1;j<k;j++){ if(k-j>top) continue; s=(s+ (u64)j*q[j]%P*p[k-j])%P; } u64 pk= k<=top? p[k]:0; q[k]=(pk+P - s*inv[k]%P)%P; }
    p[0]=0; for(int k=1;k<R;k++) p[k]=(u32)q[k]; }
  for(int b=0;b<K;b++){ size_t bb=(size_t)1<<b; for(size_t L=0;L<S;L++) if(L&bb){ u32*x=F+L*R,*y=F+(L^bb)*R; for(int r=0;r<R;r++){ x[r]= x[r]>=y[r]? x[r]-y[r] : x[r]+P-y[r];} } }
  u64 t1=0,t2=0; for(size_t L=1;L<S;L++){ u64 c=F[L*R+__builtin_popcount(L)]; t1=(t1+c)%P; if(cov[L]) t2=(t2+c)%P; }
  res1[pi]=t1; res2[pi]=t2; fprintf(stderr,"prime %u: %llu %llu\n",P,(unsigned long long)t1,(unsigned long long)t2);
 }
 // CRT with 3 primes (Garner)
 typedef unsigned __int128 u128;
 for(int w=0;w<2;w++){ u64 *r= w? res2:res1; u64 m0=primes[0],m1=primes[1],m2=primes[2];
   P=m1; u64 x1=(r[1]+m1-r[0]%m1)%m1*pw(m0%m1,m1-2)%m1;
   P=m2; u64 t=(r[0]%m2 + m0%m2*x1%m2)%m2; u64 x2=(r[2]+m2-t)%m2*pw(m0*m1%m2,m2-2)%m2;
   u128 x=(u128)r[0]+(u128)m0*x1+(u128)m0*m1*x2;
   char b[64];int k=0; if(!x)b[k++]='0'; while(x){b[k++]='0'+(int)(x%10);x/=10;}
   printf("%s %s %s %s=",argv[1],argv[2],argc>3?argv[3]:"", w?"connected_dominating":"connected_induced"); while(k)putchar(b[--k]); putchar('\n'); }
}
