// Method A (generic): connected induced subgraphs and connected dominating sets of a "line graph" family
// (vertices adjacent iff they share a line). a(L)=#S with line set exactly L (Mobius of 2^|W(L)|);
// c(L)=#connected S with line set L via a(L)=sum_{L1∋min L} c(L1)a(L\L1); S dominating <=> L covers all vertices.
// Exact arithmetic mod 2^128.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "graphs.h"
typedef unsigned __int128 u128;
static void pr(u128 x){char b[64];int k=0;if(!x)b[k++]='0';while(x){b[k++]='0'+(int)(x%10);x/=10;}while(k)putchar(b[--k]);}
int main(int argc,char**argv){ uint32_t mv[256]; int K; int N=build(argc,argv,mv,&K);
 uint32_t FULL=(K==32)?0xffffffffu:((1u<<K)-1); size_t S=(size_t)1<<K;
 u128 *a=malloc(sizeof(u128)*S), *c=malloc(sizeof(u128)*S);
 for(size_t L=0;L<S;L++){int w=0; for(int v=0;v<N;v++) if((L&mv[v])==mv[v]) w++; a[L]=((u128)1)<<w;}
 for(int b=0;b<K;b++) for(size_t L=0;L<S;L++) if(L>>b&1) a[L]-=a[L^((size_t)1<<b)];
 for(size_t L=0;L<S;L++) c[L]=a[L];
 u128 conn=0, conndom=0;
 for(size_t L1=1;L1<S;L1++){
   if(c[L1]){ u128 cv=c[L1]; conn+=cv;
     int cover=1; for(int v=0;v<N;v++) if(!(L1&mv[v])){cover=0;break;} if(cover) conndom+=cv;
     int mn=__builtin_ctz((uint32_t)L1); uint32_t comp=FULL&~(uint32_t)L1&~((2u<<mn)-1);
     for(uint32_t L2=comp; L2; L2=(L2-1)&comp) if(a[L2]) c[L1|L2]-=cv*a[L2];
   }
 }
 printf("%s %s %s N=%d K=%d connected_induced=",argv[1],argv[2],argc>3?argv[3]:"",N,K); pr(conn); printf(" connected_dominating="); pr(conndom); printf("\n");
}
