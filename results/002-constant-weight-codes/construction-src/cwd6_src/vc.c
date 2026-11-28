// independent C checker: vc file n d w ; words as 0-based support lists; uses 128-bit masks, checks weight, range, distinctness, pairwise Hamming distance
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128;
int main(int c,char**v){FILE*f=fopen(v[1],"r");int n=atoi(v[2]),d=atoi(v[3]),w=atoi(v[4]);
 static char line[4096]; u128*W=malloc(sizeof(u128)*5000000);long M=0;int bad=0;
 while(fgets(line,sizeof line,f)){ if(line[0]=='#')continue; char*s=line; u128 m=0;int k=0,any=0;
  while(*s){ while(*s==' '||*s=='\t')s++; if(*s<'0'||*s>'9')break; int x=0; while(*s>='0'&&*s<='9'){x=x*10+(*s-'0');s++;} any=1;
   if(x<0||x>=n){bad=1;} if((m>>x)&1)bad=1; m|=((u128)1)<<x; k++; }
  if(!any)continue; if(k!=w)bad=1; W[M++]=m;}
 int mind=1000;
 for(long i=0;i<M;i++)for(long j=i+1;j<M;j++){u128 x=W[i]^W[j]; int h=__builtin_popcountll((unsigned long long)x)+__builtin_popcountll((unsigned long long)(x>>64)); if(h<mind)mind=h;}
 printf("vc: file=%s words=%ld n=%d w=%d bad_format=%d min_hamming_distance=%d (0 means duplicate) required=%d -> %s\n",v[1],M,n,w,bad,mind,d,(!bad&&mind>=d)?"PASS":"FAIL");
 return 0;}
