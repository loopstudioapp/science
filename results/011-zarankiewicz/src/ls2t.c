// Simulated annealing for z(m,n;2,t): m x n matrix with E ones, rows pairwise share <= t-1 columns.
// usage: ls2t m n t E seed maxiters
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
static uint64_t S;
static inline uint64_t rnd(){S^=S<<13;S^=S>>7;S^=S<<17;return S;}
int m,n,t; uint32_t R[64];
static inline int pc(uint32_t x){return __builtin_popcount(x);}
static inline int ex(int o){return o>t-1?o-(t-1):0;}
int rowcost(int i,uint32_t ri){int c=0;for(int k=0;k<m;k++)if(k!=i)c+=ex(pc(ri&R[k]));return c;}
int main(int argc,char**argv){
  m=atoi(argv[1]);n=atoi(argv[2]);t=atoi(argv[3]);int E=atoi(argv[4]);S=atoll(argv[5])*2654435761ULL+12345;
  long maxit=atol(argv[6]);
  // random init
  for(int i=0;i<m;i++)R[i]=0;
  int placed=0; while(placed<E){int i=rnd()%m,j=rnd()%n; if(!(R[i]>>j&1)){R[i]|=1u<<j;placed++;}}
  int cost=0; for(int i=0;i<m;i++)for(int k=i+1;k<m;k++)cost+=ex(pc(R[i]&R[k]));
  double T=0.6; int best=cost;
  for(long it=0;it<maxit && cost>0;it++){
    // move: pick a one (i,j) and a zero (i2,j2); move it
    int i,j,i2,j2;
    do{i=rnd()%m;j=rnd()%n;}while(!(R[i]>>j&1));
    do{i2=rnd()%m;j2=rnd()%n;}while(R[i2]>>j2&1);
    int d;
    if(i==i2){uint32_t nr=(R[i]&~(1u<<j))|(1u<<j2); d=rowcost(i,nr)-rowcost(i,R[i]);
      if(d<=0||exp(-d/T)*4294967296.0>(rnd()&0xffffffff)){R[i]=nr;cost+=d;}}
    else{uint32_t a=R[i],b=R[i2];int c0=rowcost(i,a)+rowcost(i2,b)-ex(pc(a&b));
      uint32_t na=a&~(1u<<j), nb=b|(1u<<j2); R[i]=na;R[i2]=nb;
      int c1=rowcost(i,na)+rowcost(i2,nb)-ex(pc(na&nb)); d=c1-c0;
      if(d<=0||exp(-d/T)*4294967296.0>(rnd()&0xffffffff)){cost+=d;} else {R[i]=a;R[i2]=b;}}
    if(cost<best)best=cost;
    if((it&0xffff)==0){T*=0.999; if(T<0.05)T=0.6;}
  }
  if(cost==0){printf("FOUND %d %d %d %d\n",m,n,t,E);for(int i=0;i<m;i++){for(int j=0;j<n;j++)putchar(R[i]>>j&1?'1':'0');putchar('\n');}return 0;}
  printf("FAIL best=%d\n",best);return 1;
}
