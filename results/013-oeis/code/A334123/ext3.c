// Method 2 for A334123 (n vertices): read all (n-1)-vertex tournaments (gentourng ascii, completeness verified by
// labeled-sum check), keep T' with hp(T') >= thr (valid since hp(T) <= sum_v hp(T-v)), and evaluate every one-vertex
// extension T = T' + x via the insertion decomposition
//   hp(T) = sum_{M subset V'} F(M) * G(V'\M),  F(M)=#HP of T'[M] ending in In(x) (F(empty)=1),
//                                              G(M)=#HP of T'[M] starting in Out(x) (G(empty)=1).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long ull;
static int N; static unsigned outm[12], inm[12];
static ull f[1<<11][11], b[1<<11][11];
int main(int argc,char**argv){ ull thr=atoll(argv[1]), target=atoll(argv[2]); char line[256];
  ull best=0; long base=0, passed=0, hits=0;
  while(fgets(line,sizeof line,stdin)){ int L=strlen(line); while(L&&line[L-1]<' ') line[--L]=0;
    N=0; while(N*(N-1)/2<L) N++; memset(outm,0,sizeof outm); memset(inm,0,sizeof inm); int k=0;
    for(int i=0;i<N;i++) for(int j=i+1;j<N;j++){ if(line[k++]=='1'){outm[i]|=1u<<j; inm[j]|=1u<<i;} else {outm[j]|=1u<<i; inm[i]|=1u<<j;} }
    unsigned FM=(1u<<N)-1; base++;
    memset(f,0,sizeof(ull)*(FM+1)*11); memset(b,0,sizeof(ull)*(FM+1)*11);
    for(int v=0;v<N;v++){ f[1u<<v][v]=1; b[1u<<v][v]=1; }
    for(unsigned m=1;m<=FM;m++){ if(!(m&(m-1))) continue;
      for(int v=0;v<N;v++) if(m>>v&1){ unsigned pm=m&~(1u<<v); ull s=0,t=0;
        for(int u=0;u<N;u++) if(pm>>u&1){ if(inm[v]>>u&1) s+=f[pm][u]; if(outm[v]>>u&1) t+=b[pm][u]; }
        f[m][v]=s; b[m][v]=t; } }
    ull h0=0; for(int v=0;v<N;v++) h0+=f[FM][v];
    if(h0<thr) continue; passed++;
    for(unsigned S=0;S<=FM;S++){ // S = Out(x)
      ull tot=0;
      for(unsigned M=0;M<=FM;M++){ unsigned C=FM&~M; ull F=0,G=0;
        if(!M) F=1; else { unsigned r=M&~S; while(r){int u=__builtin_ctz(r); r&=r-1; F+=f[M][u];} }
        if(!F) continue;
        if(!C) G=1; else { unsigned r=C&S; while(r){int y=__builtin_ctz(r); r&=r-1; G+=b[C][y];} }
        tot+=F*G; }
      if(tot>best) best=tot;
      if(tot>=target){ hits++; int n=N+1; unsigned o[12]; memcpy(o,outm,sizeof o); o[N]=S; for(int i=0;i<N;i++) if(!(S>>i&1)) o[i]|=1u<<N;
        char bb[64]; int p=0; bb[p++]='&'; bb[p++]=63+n; int c=0,acc=0;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++){ acc=(acc<<1)|((o[i]>>j)&1); if(++c==6){bb[p++]=63+acc;acc=0;c=0;} }
        if(c){acc<<=6-c; bb[p++]=63+acc;} bb[p]=0; printf("%s %llu\n",bb,tot); } } }
  fprintf(stderr,"base=%ld passed_thr=%ld max_ext_hp=%llu hits=%ld\n",base,passed,best,hits); }
