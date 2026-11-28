// Generic backtracking count of minimal dominating sets (mode 0) / minimal total dominating sets (mode 1)
// in a graph where vertices are adjacent iff they share a line (each vertex lies on 2 or 3 lines).
// Prunes: (a) every vertex whose closed neighbourhood is fully decided must be (totally) dominated;
// (b) after adding a vertex to D, every d in D must still have a candidate private neighbour w
//     (w in N[d] (mode 0) / N(d) (mode 1) with |N[w] ∩ D| = 1 (resp. |N(w) ∩ D| = 1)); counts only grow, so this is safe.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "../conn/graphs.h"
int N,K,mode; uint32_t mv[256]; int ord[256]; int nl[256][3], nlc[256];
int lastidx[256]; int chk[256][256], nchk[256];
int cnt[64]; int inD[256]; int Dl[256], nD=0;
long long total=0; uint64_t nbr[256][4]; // closed nbhd bitsets (<=256 vertices)
int linecells[64][64], nlinecells[64];
static inline int cntClosed(int w){ int s=0; for(int t=0;t<nlc[w];t++) s+=cnt[nl[w][t]]; return s - (nlc[w]-1)*inD[w]; }
static inline int cntOpen(int w){ int s=0; for(int t=0;t<nlc[w];t++) s+=cnt[nl[w][t]]; return s - nlc[w]*inD[w]; }
int privOK(int d){ // exists w in N[d] (or N(d)) with count==1
  for(int t=0;t<nlc[d];t++){ int L=nl[d][t]; for(int k=0;k<nlinecells[L];k++){ int w=linecells[L][k];
      if(mode==0){ if(cntClosed(w)==1) return 1; } else { if(w!=d && cntOpen(w)==1) return 1; } } }
  return 0;
}
int domOK(int v){ if(mode==0) return cntClosed(v)>0; return cntOpen(v)>0; }
void rec(int i){
  if(i==N){ total++; return; }
  int v=ord[i];
  for(int choice=0;choice<2;choice++){
    if(choice){ inD[v]=1; for(int t=0;t<nlc[v];t++) cnt[nl[v][t]]++; Dl[nD++]=v; }
    int ok=1;
    for(int k=0;k<nchk[i]&&ok;k++) if(!domOK(chk[i][k])) ok=0;
    if(ok && choice) for(int k=0;k<nD&&ok;k++) if(!privOK(Dl[k])) ok=0;
    if(ok) rec(i+1);
    if(choice){ inD[v]=0; for(int t=0;t<nlc[v];t++) cnt[nl[v][t]]--; nD--; }
  }
}
int main(int argc,char**argv){
  mode=atoi(argv[1]); N=build(argc-1,argv+1,mv,&K);
  for(int v=0;v<N;v++){ nlc[v]=0; for(int L=0;L<K;L++) if(mv[v]>>L&1) nl[v][nlc[v]++]=L; }
  for(int L=0;L<K;L++){ nlinecells[L]=0; for(int v=0;v<N;v++) if(mv[v]>>L&1) linecells[L][nlinecells[L]++]=v; }
  // order: sort by lowest line then second line (diagonal-by-diagonal)
  for(int v=0;v<N;v++) ord[v]=v;
  for(int a=0;a<N;a++) for(int b=a+1;b<N;b++){ int x=ord[a],y=ord[b]; uint64_t kx=((uint64_t)nl[x][0]<<16)|nl[x][1], ky=((uint64_t)nl[y][0]<<16)|nl[y][1]; if(ky<kx){ord[a]=y;ord[b]=x;} }
  int pos[256]; for(int i=0;i<N;i++) pos[ord[i]]=i;
  for(int i=0;i<N;i++) nchk[i]=0;
  for(int v=0;v<N;v++){ int m=pos[v]; for(int w=0;w<N;w++) if(mv[v]&mv[w]) if(pos[w]>m) m=pos[w]; chk[m][nchk[m]++]=v; }
  rec(0);
  printf("mode=%d %s %s %s N=%d count=%lld\n",mode,argv[2],argv[3],argc>4?argv[4]:"",N,total);
}
