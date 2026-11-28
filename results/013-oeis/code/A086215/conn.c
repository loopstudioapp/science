/* For a switching-class list (swaug output), print for CONNECTED classes the labeled count
   (orbit n!2^n/|Aut|) by number of edges and by det(2I+A) : lines "C k e det count". */
#define MAXN 64
#include "nauty.h"
#include <stdint.h>
#include <math.h>
#include "psd2.h"
typedef struct { uint16_t p[16], q[16]; } sg;
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"rb"); int n; if(fread(&n,sizeof(int),1,f)!=1) return 1; sg s;
  long double nf=1; for(int i=2;i<=n;i++) nf*=i; nf*=powl(2.0L,n);
  static unsigned __int128 H[200][64]; 
  while(fread(&s,sizeof(sg),1,f)==1){
    int vis[16]={0},st[16],sp=0,seen=1; vis[0]=1; st[sp++]=0;
    while(sp){int v=st[--sp]; uint16_t nb=s.p[v]|s.q[v]; for(int w=0;w<n;w++) if(((nb>>w)&1)&&!vis[w]){vis[w]=1;seen++;st[sp++]=w;}}
    if(seen!=n) continue;
    int e=0; for(int i=0;i<n;i++) e+=__builtin_popcount(s.p[i]|s.q[i]); e/=2;
    /* det via fraction-free elimination: last pivot = det */
    __int128 M[16][16]; for(int i=0;i<n;i++) for(int j=0;j<n;j++) M[i][j]= i==j?2: (((s.p[i]>>j)&1)?1:(((s.q[i]>>j)&1)?-1:0));
    __int128 prev=1; int alive[16]; for(int i=0;i<n;i++) alive[i]=1; __int128 piv=1;
    for(int t=0;t<n;t++){ int p=-1; for(int i=0;i<n;i++) if(alive[i]&&M[i][i]>0){p=i;break;} if(p<0){fprintf(stderr,"notPD\n");return 1;}
      piv=M[p][p]; alive[p]=0; for(int i=0;i<n;i++) if(alive[i]) for(int j=i;j<n;j++) if(alive[j]){ __int128 v=(piv*M[i][j]-M[i][p]*M[p][j])/prev; M[i][j]=M[j][i]=v; } prev=piv; }
    int det=(int)piv;
    /* orbit */
    graph g[MAXN]; int lab[MAXN],ptn[MAXN],orb[MAXN]; static DEFAULTOPTIONS_GRAPH(o); statsblk sb; setword ws[600]; o.defaultptn=FALSE; int N=3*n;
    for(int i=0;i<N;i++) g[i]=0;
#define E(a,b) { ADDELEMENT(&g[a],b); ADDELEMENT(&g[b],a); }
    for(int i=0;i<n;i++){ E(i,2*n+i); E(n+i,2*n+i); for(int j=i+1;j<n;j++){ if((s.p[i]>>j)&1){E(i,j);E(n+i,n+j);} if((s.q[i]>>j)&1){E(i,n+j);E(n+i,j);} } }
    for(int i=0;i<N;i++){lab[i]=i;ptn[i]=1;} ptn[2*n-1]=0; ptn[N-1]=0;
    nauty(g,lab,ptn,NULL,orb,&o,&sb,ws,600,1,N,NULL);
    long double a=sb.grpsize1*powl(10.0L,sb.grpsize2); unsigned long long ob=(unsigned long long)llroundl(nf/a);
    if(det<0||det>=64){fprintf(stderr,"det %d\n",det);return 1;}
    H[e][det]+=ob;
  }
  for(int e=0;e<200;e++) for(int d=0;d<64;d++) if(H[e][d]){ printf("C %d %d %d ",n,e,d); p128(H[e][d]); printf("\n"); }
  return 0;
}
