// Method 1: game domination invariants on trees read as graph6 from stdin.
// For each tree computes gamma, gamma_t, gamma_g, gamma_tg, gamma_Zg (D-games) by memoized minimax.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t u32;
static int n; static u32 Nc[32], No[32], FULL;
static u32 *stamp; static unsigned char *val; static u32 cur=0;
static int mode; // 0 dom, 1 total, 2 Z
// state: covered set C (closed-dom for mode 0,2; open-dom for mode 1), turn t (0=Dominator)
static int solve(u32 C, int t){
  if(C==FULL) return 0;
  u32 key=(C<<1)|t;
  if(stamp[key]==cur) return val[key];
  int best = t==0 ? 1000 : -1;
  u32 seen[32]; int ns=0;
  for(int v=0;v<n;v++){
    u32 legal = (mode==0)? (Nc[v]&~C) : (No[v]&~C);
    if(!legal) continue;
    u32 C2 = C | ((mode==1)? No[v] : Nc[v]);
    int dup=0; for(int i=0;i<ns;i++) if(seen[i]==C2){dup=1;break;}
    if(dup) continue; seen[ns++]=C2;
    int r = 1+solve(C2,1-t);
    if(t==0){ if(r<best) best=r; } else { if(r>best) best=r; }
  }
  stamp[key]=cur; val[key]=best; return best;
}
static int mindom(int total){ // min |S| with union N[S] (or N(S)) = V
  for(int k=1;k<=n;k++){
    // enumerate k-subsets via recursion
    int idx[32]; for(int i=0;i<k;i++) idx[i]=i;
    while(1){
      u32 U=0; for(int i=0;i<k;i++) U|= total?No[idx[i]]:Nc[idx[i]];
      if(U==FULL) return k;
      int i=k-1; while(i>=0 && idx[i]==n-k+i) i--; if(i<0) break;
      idx[i]++; for(int j=i+1;j<k;j++) idx[j]=idx[j-1]+1;
    }
  }
  return -1;
}
int main(int argc,char**argv){
  char line[256]; int maxn=atoi(argv[1]);
  stamp=calloc((size_t)1<<(maxn+1),4); val=malloc((size_t)1<<(maxn+1));
  long cnt=0,c1=0,c2=0,c3=0,c4=0,c5=0;
  while(fgets(line,sizeof line,stdin)){
    char*p=line; n=p[0]-63; p++;
    for(int i=0;i<n;i++){No[i]=0;}
    int k=0;
    for(int j=1;j<n;j++) for(int i=0;i<j;i++){
      int byte=k/6, bit=5-k%6; k++;
      if(((p[byte]-63)>>bit)&1){ No[i]|=1u<<j; No[j]|=1u<<i; }
    }
    FULL = (n==32)?0xffffffffu:((1u<<n)-1);
    for(int i=0;i<n;i++) Nc[i]=No[i]|(1u<<i);
    int g=mindom(0), gt=mindom(1);
    int gg,gtg,gzg;
    mode=0; cur++; gg=solve(0,0);
    mode=1; cur++; gtg=solve(0,0);
    mode=2; cur++; gzg=solve(0,0);
    cnt++;
    if(gzg==gg) c1++; if(gzg==gtg) c2++; if(gzg==g) c3++; if(gzg>gt) c4++; if(gzg<gt) c5++;
    if(argc>2) printf("%s g=%d gt=%d gg=%d gtg=%d gzg=%d\n",strtok(line,"\n"),g,gt,gg,gtg,gzg);
  }
  printf("n=%d trees=%ld Zg=g:%ld Zg=tg:%ld Zg=gamma:%ld Zg>gt:%ld Zg<gt:%ld\n",n,cnt,c1,c2,c3,c4,c5);
}
