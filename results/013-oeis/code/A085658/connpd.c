/* connected PD graphs (2I+A PD) in a graph6 list: print "C n e det labeledcount" histogram lines */
#define MAXN 16
#include "gtools.h"
#include "psd2.h"
#include <math.h>
int main(){
  char *s; graph g[MAXN]; int n=0; long long fact=1; int lab[MAXN],ptn[MAXN],orb[MAXN];
  static DEFAULTOPTIONS_GRAPH(opt); statsblk st; setword ws[200]; static unsigned __int128 H[200][64];
  while((s=gtools_getline(stdin))!=NULL){
    if(!n){ n=graphsize(s); for(int i=2;i<=n;i++) fact*=i; }
    stringtograph(s,g,1); int A[16][16], e=0;
    for(int i=0;i<n;i++) for(int j=0;j<n;j++){ A[i][j]=(i!=j)&&ISELEMENT(GRAPHROW(g,i,1),j); if(i<j) e+=A[i][j]; }
    int vis[16]={0},stk[16],sp=0,seen=1; vis[0]=1; stk[sp++]=0;
    while(sp){int v=stk[--sp]; for(int w=0;w<n;w++) if(A[v][w]&&!vis[w]){vis[w]=1;seen++;stk[sp++]=w;}}
    if(seen!=n) continue;
    /* det */
    i128 M[16][16]; for(int i=0;i<n;i++) for(int j=0;j<n;j++) M[i][j]=(i==j)?2:A[i][j];
    i128 prev=1,piv=1; int alive[16]; for(int i=0;i<n;i++) alive[i]=1; int pd=1;
    for(int t=0;t<n;t++){ int p=-1; for(int i=0;i<n;i++) if(alive[i]&&M[i][i]>0){p=i;break;} if(p<0){pd=0;break;}
      piv=M[p][p]; alive[p]=0; for(int i=0;i<n;i++) if(alive[i]) for(int j=i;j<n;j++) if(alive[j]){ i128 v=(piv*M[i][j]-M[i][p]*M[p][j])/prev; M[i][j]=M[j][i]=v; } prev=piv; }
    if(!pd || psd_class(n,A)!=2) continue;
    nauty(g,lab,ptn,NULL,orb,&opt,&st,ws,200,1,n,NULL);
    long long a=llround(st.grpsize1*pow(10.0,st.grpsize2)); H[e][(int)piv]+=fact/a;
  }
  for(int e=0;e<200;e++) for(int d=0;d<64;d++) if(H[e][d]){ printf("C %d %d %d ",n,e,d); p128(H[e][d]); printf("\n"); }
  return 0;
}
