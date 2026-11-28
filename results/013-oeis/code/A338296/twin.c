// Read graph6 bicoloured graphs from genbg (first n1 vertices = class 1). Count those whose class-1 vertices have pairwise
// distinct neighbourhoods (side 1) and, separately, class-2 distinct (side 2).
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main(int argc,char**argv){ int n1=atoi(argv[1]); char line[1000]; long tot=0,ok1=0,ok2=0;
  while(fgets(line,sizeof line,stdin)){ int n=line[0]-63; unsigned long long nb[64]={0}; int k=0;
    for(int j=1;j<n;j++) for(int i=0;i<j;i++){ int b=(line[1+k/6]-63)>>(5-k%6)&1; k++; if(b){nb[i]|=1ULL<<j; nb[j]|=1ULL<<i;} }
    tot++; int t1=1,t2=1;
    for(int a=0;a<n;a++) for(int b=a+1;b<n;b++) if(nb[a]==nb[b]){ if(a<n1&&b<n1) t1=0; if(a>=n1&&b>=n1) t2=0; }
    ok1+=t1; ok2+=t2; }
  printf("total=%ld twinfree_class1=%ld twinfree_class2=%ld\n",tot,ok1,ok2); }
