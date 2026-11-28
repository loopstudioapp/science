/* Direct count of n x n matrices M mod m with M M^T = I (mod m), by row backtracking
   (independent of any lifting lemma). Usage: direct m n */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64;
int m,n,nV; int V[1<<20][8];
u64 rec(int k,int *cand,int nc){
  if(k==n) return 1;
  if(k==n-1) return nc;
  u64 s=0; int *nx=malloc(sizeof(int)*nc);
  for(int a=0;a<nc;a++){int *v=V[cand[a]]; int c=0;
    for(int b=0;b<nc;b++){int *w=V[cand[b]]; int d=0; for(int i=0;i<n;i++) d+=v[i]*w[i]; if(d%m==0) nx[c++]=cand[b];}
    if(c) s+=rec(k+1,nx,c);}
  free(nx); return s;
}
int main(int argc,char**argv){
  m=atoi(argv[1]); n=atoi(argv[2]); int tot=1; for(int i=0;i<n;i++) tot*=m;
  int *c=malloc(sizeof(int)*tot); int nc=0;
  for(int x=0;x<tot;x++){int y=x,nn=0; for(int i=0;i<n;i++){V[nV][i]=y%m; y/=m; nn+=V[nV][i]*V[nV][i];}
    if(nn%m==1%m){c[nc++]=nV; nV++;}}
  printf("m=%d n=%d count=%llu\n",m,n,rec(0,c,nc));
}
