/* stats for a list of graphs on n vertices (graph6): re-checks PSD exactly, and sums over the list
   n!/|Aut| for: PSD (A085658), PSD*2^e (A038379), PD (A085657), PD*2^e (A085656); also unlabeled
   counts (all / connected) of PSD and PD graphs.                                                  */
#define MAXN 16
#include "gtools.h"
#include "psd2.h"
#include <math.h>
int main(int argc,char**argv){
    char *s; graph g[MAXN]; int n=0; long long fact=1; int lab[MAXN],ptn[MAXN],orb[MAXN];
    static DEFAULTOPTIONS_GRAPH(opt); statsblk st; setword ws[200];
    unsigned __int128 L[4]={0,0,0,0}; unsigned long long U[4]={0,0,0,0}, bad=0;
    while((s=gtools_getline(stdin))!=NULL){
        if(!n){ n=graphsize(s); for(int i=2;i<=n;i++) fact*=i; }
        stringtograph(s,g,1); int A[16][16]; int e=0;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++){ A[i][j]=((i!=j)&&ISELEMENT(GRAPHROW(g,i,1),j))*SGN; if(i<j) e+=(A[i][j]!=0); }
        int c=psd_class(n,A); if(!c){ bad++; continue; }
        nauty(g,lab,ptn,NULL,orb,&opt,&st,ws,200,1,n,NULL);
        long long a=(long long)llround(st.grpsize1*pow(10.0,st.grpsize2)); if(fact%a){fprintf(stderr,"aut?\n");return 1;}
        unsigned __int128 l=fact/a;
        int conn=(st.numorbits>0); /* placeholder */ (void)conn;
        /* connectivity via BFS */
        int seen=1, stack[16], sp=0, vis[16]={0}; vis[0]=1; stack[sp++]=0;
        while(sp){ int v=stack[--sp]; for(int w=0;w<n;w++) if(A[v][w]&&!vis[w]){vis[w]=1;seen++;stack[sp++]=w;} }
        int isc=(seen==n);
        L[0]+=l; L[1]+=l<<e; U[0]++; if(isc) U[1]++;
        if(c==2){ L[2]+=l; L[3]+=l<<e; U[2]++; if(isc) U[3]++; }
    }
    printf("n=%d notPSD_in_list=%llu\n",n,bad);
    printf("A085658 PSD labeled   = "); p128(L[0]); printf("\nA038379 PSD sum 2^e   = "); p128(L[1]);
    printf("\nA085657 PD labeled    = "); p128(L[2]); printf("\nA085656 PD sum 2^e    = "); p128(L[3]);
    printf("\nunlabeled PSD=%llu PSDconnected=%llu PD=%llu PDconnected=%llu\n",U[0],U[1],U[2],U[3]);
    return 0;
}
