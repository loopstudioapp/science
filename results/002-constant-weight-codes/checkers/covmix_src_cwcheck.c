// Checker 2 (C, bitmask): constant-weight code, support sets one per line. usage: cwcheck n d w file
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int c,char**v){int n=atoi(v[1]),d=atoi(v[2]),w=atoi(v[3]);FILE*f=fopen(v[4],"r");
 static unsigned long long W[200000];int M=0;char line[4096];
 while(fgets(line,sizeof line,f)){if(line[0]=='#')continue;char*p=line;unsigned long long x=0;int k=0,val,off;
  while(sscanf(p,"%d%n",&val,&off)==1){if(val<0||val>=n){printf("FAIL range\n");return 1;}x|=1ULL<<val;k++;p+=off;}
  if(k==0)continue; if(__builtin_popcountll(x)!=w||k!=w){printf("FAIL weight line %d\n",M);return 1;} W[M++]=x;}
 int mind=1<<30;for(int i=0;i<M;i++)for(int j=i+1;j<M;j++){int dd=__builtin_popcountll(W[i]^W[j]);if(dd<mind)mind=dd;}
 printf("C-check n=%d d=%d w=%d M=%d mindist=%d -> %s\n",n,d,w,M,mind,(mind>=d)?"PASS":"FAIL");return 0;}
