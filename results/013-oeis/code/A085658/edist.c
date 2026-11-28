/* Rows of A083029: T(n,k) = # labeled graphs on n vertices with lambda_min >= -2 and k edges.
   mode L: input = list of unlabeled class members on n vertices -> sum n!/|Aut| by edge count.
   mode X: input = list on k vertices -> row n=k+1 via all 2^k extensions, each tested by a full
           exact elimination (independent of the generator's incremental test).                 */
#define MAXN 16
#include "gtools.h"
#include "psd2.h"
#include <math.h>
int main(int argc,char**argv){
    int X = argv[1][0]=='X'; char *s; graph g[MAXN]; int k=0; long long fact=1;
    int lab[MAXN],ptn[MAXN],orb[MAXN]; static DEFAULTOPTIONS_GRAPH(opt); statsblk st; setword ws[200];
    unsigned __int128 T[200]; memset(T,0,sizeof T); int n=0;
    while((s=gtools_getline(stdin))!=NULL){
        if(!k){ k=graphsize(s); for(int i=2;i<=k;i++) fact*=i; n = X? k+1 : k; }
        stringtograph(s,g,1); int A[16][16]; int e=0;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) A[i][j]=0;
        for(int i=0;i<k;i++) for(int j=0;j<k;j++){ A[i][j]=(i!=j)&&ISELEMENT(GRAPHROW(g,i,1),j); if(i<j) e+=A[i][j]; }
        nauty(g,lab,ptn,NULL,orb,&opt,&st,ws,200,1,k,NULL);
        long long a=llround(st.grpsize1*pow(10.0,st.grpsize2)); if(fact%a){fprintf(stderr,"aut?\n");return 1;}
        unsigned __int128 l=fact/a;
        if(!X){ if(!psd_class(n,A)){fprintf(stderr,"notPSD\n");return 1;} T[e]+=l; continue; }
        for(unsigned S=0;S<(1u<<k);S++){ for(int i=0;i<k;i++) A[i][k]=A[k][i]=(S>>i)&1;
            if(psd_class(n,A)) T[e+__builtin_popcount(S)]+=l; }
    }
    int E=n*(n-1)/2; printf("n=%d row:",n); for(int e=0;e<=E;e++){ putchar(e?',':' '); p128(T[e]); } putchar('\n');
    return 0;
}
