// Method 2 helper: read gentourng ascii (n-1 vertices). For those with hp >= thr, extend by a new vertex
// in all 2^(n-1) ways (push-DP for hp). Print extensions with hp >= target as digraph6, and report max seen.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n; static unsigned outm[12]; static unsigned f[1<<12][12];
static unsigned long long hp(int N){ unsigned F=1u<<N; memset(f,0,sizeof(unsigned)*F*12);
  for(int v=0;v<N;v++) f[1u<<v][v]=1;
  for(unsigned m=1;m<F;m++) for(int v=0;v<N;v++){ unsigned x=f[m][v]; if(!x) continue;
    unsigned nx=outm[v]&~m; while(nx){int u=__builtin_ctz(nx); nx&=nx-1; f[m|1u<<u][u]+=x;} }
  unsigned long long t=0; for(int v=0;v<N;v++) t+=f[F-1][v]; return t; }
int main(int argc,char**argv){ unsigned long long thr=atoll(argv[1]), target=atoll(argv[2]); char line[256];
  unsigned long long best=0; long passed=0, base=0;
  while(fgets(line,sizeof line,stdin)){ int L=strlen(line); while(L&&line[L-1]<' ') line[--L]=0;
    n=0; while(n*(n-1)/2<L) n++; memset(outm,0,sizeof outm); int k=0;
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ if(line[k++]=='1') outm[i]|=1u<<j; else outm[j]|=1u<<i; }
    base++; if(hp(n)<thr) continue; passed++;
    unsigned save[12]; memcpy(save,outm,sizeof save);
    for(unsigned S=0;S<(1u<<n);S++){ memcpy(outm,save,sizeof save); outm[n]=S; for(int i=0;i<n;i++) if(!(S>>i&1)) outm[i]|=1u<<n;
      unsigned long long h=hp(n+1); if(h>best) best=h;
      if(h>=target){ int N=n+1; char b[64]; int p=0; b[p++]='&'; b[p++]=63+N; int c=0,acc=0;
        for(int i=0;i<N;i++) for(int j=0;j<N;j++){ acc=(acc<<1)|((outm[i]>>j)&1); if(++c==6){b[p++]=63+acc;acc=0;c=0;} }
        if(c){acc<<=6-c; b[p++]=63+acc;} b[p]=0; printf("%s %llu\n",b,h); } } }
  fprintf(stderr,"base=%ld passed_thr=%ld max_ext_hp=%llu\n",base,passed,best); }
