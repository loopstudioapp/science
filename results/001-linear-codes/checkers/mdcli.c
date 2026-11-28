// usage: mdcli q < matrix   (first line: k n, then k rows of n digits/ints). prints min distance
#include "md.h"
int main(int argc,char**argv){int q=atoi(argv[1]);int target=argc>2?atoi(argv[2]):0;GF F;gf_init(&F,q);static Code C;
 if(scanf("%d %d",&C.k,&C.n)!=2)return 1;for(int i=0;i<C.k;i++)for(int j=0;j<C.n;j++){int x;scanf("%d",&x);C.g[i][j]=x;}
 uint8_t w[MAXN];int d=min_distance(&F,&C,target,w,1);printf("d=%d\n",d);return 0;}
