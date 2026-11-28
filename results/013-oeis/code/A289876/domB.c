// A289876 independent method B: #dominating sets = sum_{S subset V} (-1)^{|S|} 2^{N-|N[S]|}
// (inclusion-exclusion over the set S of undominated vertices). N[S] = union of the 3 lines through each s.
// Group S by exact column set C and diagonal set Dg it touches (IE over C'⊆C, Dg'⊆Dg); rows independently:
// row factor = 2^{u_i} - [A_i nonempty], u_i = #cells of row i with col not in C and diag not in Dg.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128;
int main(int argc,char**argv){
  int n=atoi(argv[1]); int M=1<<n;
  // cellcol[i][j]=j, celldiag[i][j]=i-j ; precompute per row & diag set: mask of j with diag in set
  static uint32_t R[1<<13][14];
  for(int D=0;D<M;D++) for(int i=0;i<n;i++){ uint32_t m=0; for(int j=0;j<=i;j++) if((D>>(i-j))&1) m|=1u<<j; R[D][i]=m; }
  u128 total=0;
  for(int D=0;D<M;D++){
    for(int C=0;C<M;C++){
      int u[14];
      for(int i=0;i<n;i++){ uint32_t full=(2u<<i)-1; u[i]=__builtin_popcount(full & ~(uint32_t)C & ~R[D][i]); }
      // sum over D' subset D, C' subset C
      int Dp=D; while(1){
        int Cp=C; while(1){
          u128 prod=1;
          for(int i=0;i<n;i++){ uint32_t A=(uint32_t)Cp & R[Dp][i]; prod *= (((u128)1)<<u[i]) - (A?1:0); if(!prod) break; }
          if((__builtin_popcount(D^Dp)+__builtin_popcount(C^Cp))&1) total-=prod; else total+=prod;
          if(Cp==0) break; Cp=(Cp-1)&C;
        }
        if(Dp==0) break; Dp=(Dp-1)&D;
      }
    }
  }
  char buf[64]; int k=0; u128 x=total; if(!x) buf[k++]='0'; while(x){buf[k++]='0'+(int)(x%10); x/=10;}
  printf("n=%d dominating sets = ",n); while(k) putchar(buf[--k]); putchar('\n');
}
