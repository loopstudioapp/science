// A289874 (connected induced subgraphs) and A289865 (connected dominating sets) of the
// n-triangular honeycomb queen graph. Vertex (i,j) lies on row i, column j, diagonal i-j (3n lines).
// Two vertices adjacent <=> share a line. S connected <=> its components (which have pairwise disjoint
// line sets) number one. a(L) = #S with line set exactly L (Mobius of 2^|W(L)|, W(L)=vertices with all
// lines in L). c(L) = #connected S with line set L: a(L) = sum_{L1 ∋ min L} c(L1) a(L\L1).
// S dominating <=> every vertex has a line in L(S).  Arithmetic mod 2^64 (exact, values < 2^N <= 2^64).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64;
int main(int argc,char**argv){int n=atoi(argv[1]);int K=3*n; uint32_t mv[100];int N=0; uint32_t FULL=(1u<<K)-1;
 for(int i=0;i<n;i++)for(int j=0;j<=i;j++){mv[N++]=(1u<<i)|(1u<<(n+j))|(1u<<(2*n+i-j));}
 u64 *a=malloc(sizeof(u64)<<K), *c=calloc((size_t)1<<K,sizeof(u64));
 for(uint32_t L=0;L<=FULL;L++){int w=0; for(int v=0;v<N;v++) if((L&mv[v])==mv[v]) w++; a[L]=(w>=64)?0:(1ULL<<w); if(L==FULL)break;}
 for(int b=0;b<K;b++) for(uint32_t L=0;L<=FULL;L++){ if(L>>b&1) a[L]-=a[L^(1u<<b)]; if(L==FULL)break;}
 // c initialised to a, then push
 for(uint32_t L=1;L<=FULL;L++){ c[L]=a[L]; if(L==FULL)break;}
 u64 conn=0, conndom=0;
 for(uint32_t L1=1;L1<=FULL;L1++){
   if(c[L1]){
     u64 cv=c[L1];
     conn+=cv;
     int cover=1; for(int v=0;v<N;v++) if(!(L1&mv[v])){cover=0;break;}
     if(cover) conndom+=cv;
     int mn=__builtin_ctz(L1); uint32_t comp=FULL&~L1&~((2u<<mn)-1);
     for(uint32_t L2=comp; L2; L2=(L2-1)&comp) if(a[L2]) c[L1|L2]-=cv*a[L2];
   }
   if(L1==FULL)break;
 }
 printf("n=%d connected_induced=%llu connected_dominating=%llu\n",n,(unsigned long long)conn,(unsigned long long)conndom);
}
