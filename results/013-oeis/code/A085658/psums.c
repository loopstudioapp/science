/* Method 2 (labeled counts on k+1 vertices from the unlabeled list on k vertices, no canonical
   forms of children): sum_H k!/|Aut H| * sum_{S subset V(H), H+S in class} w(H+S), using a full
   exact elimination for each of the 2^k subsets S.                                               */
#define MAXN 16
#include "gtools.h"
#include "psd2.h"
#include <math.h>
int main(int argc,char**argv){
    char *s; graph g[MAXN]; int k=0; long long fact=1; int lab[MAXN],ptn[MAXN],orb[MAXN];
    static DEFAULTOPTIONS_GRAPH(opt); statsblk st; setword ws[200];
    unsigned __int128 L[4]={0,0,0,0}; unsigned long long par=0;
    while((s=gtools_getline(stdin))!=NULL){
        if(!k){ k=graphsize(s); for(int i=2;i<=k;i++) fact*=i; }
        stringtograph(s,g,1); par++; int A[16][16]; int e=0; int n=k+1;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) A[i][j]=0;
        for(int i=0;i<k;i++) for(int j=0;j<k;j++){ A[i][j]=((i!=j)&&ISELEMENT(GRAPHROW(g,i,1),j))*SGN; if(i<j) e+=(A[i][j]!=0); }
        nauty(g,lab,ptn,NULL,orb,&opt,&st,ws,200,1,k,NULL);
        long long a=(long long)llround(st.grpsize1*pow(10.0,st.grpsize2)); if(fact%a){fprintf(stderr,"aut?\n");return 1;}
        unsigned __int128 l=fact/a, c[4]={0,0,0,0};
        for(unsigned S=0;S<(1u<<k);S++){
            for(int i=0;i<k;i++){ A[i][k]=A[k][i]=((S>>i)&1)*SGN; }
            int cl=psd_class(n,A); if(!cl) continue; int ee=e+__builtin_popcount(S);
            c[0]+=1; c[1]+=(unsigned __int128)1<<ee; if(cl==2){ c[2]+=1; c[3]+=(unsigned __int128)1<<ee; }
        }
        for(int t=0;t<4;t++) L[t]+=l*c[t];
    }
    printf("n=%d (from %llu parents on %d vertices)\n",k+1,par,k);
    printf("A085658 PSD labeled   = "); p128(L[0]); printf("\nA038379 PSD sum 2^e   = "); p128(L[1]);
    printf("\nA085657 PD labeled    = "); p128(L[2]); printf("\nA085656 PD sum 2^e    = "); p128(L[3]); printf("\n");
    return 0;
}
