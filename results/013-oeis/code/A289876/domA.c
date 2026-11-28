// A289876: dominating sets of the n-triangular honeycomb queen graph.
// Method A: D dominating <=> every vertex has an occupied line (row/col/diag containing a D vertex).
// Sum over exact column-occupancy C and diagonal-occupancy Dg, inclusion-exclusion over C'⊆C, Dg'⊆Dg:
// total = sum sign * prod_i (2^{|A_i|} - 1 + b_i), A_i = cells of row i with col in C', diag in Dg',
// b_i = [every cell of row i has col in C or diag in Dg]. Arithmetic mod 2^128 (exact since total < 2^N).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128;
int n; uint32_t revm[1<<13][14]; // revm[Dg][i] = mask of j<=i with i-j in Dg
int main(int argc,char**argv){
  n=atoi(argv[1]); int M=1<<n;
  for(int D=0;D<M;D++) for(int i=0;i<n;i++){ uint32_t m=0; for(int j=0;j<=i;j++) if(D>>(i-j)&1) m|=1u<<j; revm[D][i]=m; }
  u128 total=0;
  for(int C=0;C<M;C++){
    int Cp=C; while(1){
      int sc = __builtin_popcount(C^Cp)&1;
      for(int D=0;D<M;D++){
        uint32_t bmask=0; // rows i with b_i=1
        for(int i=0;i<n;i++){ uint32_t full=(2u<<i)-1; if(((~C)&(~revm[D][i])&full)==0) bmask|=1u<<i; }
        int Dp=D; while(1){
          int s = sc ^ (__builtin_popcount(D^Dp)&1);
          u128 prod=1;
          for(int i=0;i<n;i++){ int a=__builtin_popcount(Cp&revm[Dp][i]); prod*= (((u128)1)<<a) - 1 + ((bmask>>i)&1); if(!prod) break; }
          if(s) total-=prod; else total+=prod;
          if(Dp==0) break; Dp=(Dp-1)&D;
        }
      }
      if(Cp==0) break; Cp=(Cp-1)&C;
    }
  }
  char buf[64]; int k=0; u128 x=total; if(!x) buf[k++]='0'; while(x){buf[k++]='0'+(int)(x%10); x/=10;}
  printf("n=%d dominating sets = ",n); while(k) putchar(buf[--k]); putchar('\n');
}
