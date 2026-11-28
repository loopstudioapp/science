/* Second independent checker: reads words (one per line, digits), alphabet spec as list of sizes,
   prints M and min pairwise Hamming distance; checks symbol ranges and duplicates.
   usage: check2 FILE q1q2q3...  (one digit per coordinate, e.g. 22223333333333) */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static char w[200000][32];
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); const char*al=argv[2]; int n=strlen(al), M=0; char buf[256];
  while(fgets(buf,sizeof buf,f)){ int L=strcspn(buf,"\r\n"); if(L==0)continue; if(L!=n){printf("bad length line %d\n",M+1);return 1;}
    for(int i=0;i<n;i++) if(buf[i]<'0'||buf[i]>=al[i]){printf("bad symbol line %d\n",M+1);return 1;}
    memcpy(w[M++],buf,n); }
  int mind=n+1;
  for(int a=0;a<M;a++)for(int b=a+1;b<M;b++){int x=0;for(int i=0;i<n;i++)x+=w[a][i]!=w[b][i]; if(x<mind)mind=x;}
  printf("M=%d n=%d mindist=%d\n",M,n,mind); return 0; }
