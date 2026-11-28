/* reads graph6 (all graphs on n vertices from geng) on stdin; keeps those with lambda_min(A) >= -2
   (2I+A PSD, exact); writes kept graphs to argv[1] (or nothing if "-"); prints #unlabeled kept and
   labeled count sum n!/|Aut(G)| (Aut via nauty).                                                 */
#define MAXN 16
#include "gtools.h"
#include "psd.h"
int main(int argc,char**argv){
    FILE *out = (argc>1 && strcmp(argv[1],"-")) ? fopen(argv[1],"w") : NULL;
    char *s; graph g[MAXN*MAXM]; int m,n=0; unsigned long long kept=0,tot=0; unsigned __int128 lab=0;
    int lab_[MAXN],ptn[MAXN],orb[MAXN]; static DEFAULTOPTIONS_GRAPH(opt); statsblk st; setword ws[100*MAXM];
    long long fact=1;
    while((s=gtools_getline(stdin))!=NULL){
        stringtograph(s,g,1); if(!n){ n=graphsize(s); for(int i=2;i<=n;i++) fact*=i; }
        m=1; tot++;
        long long M[16][16];
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) M[i][j]= (i==j)?2: (ISELEMENT(GRAPHROW(g,i,m),j)?1:0);
        if(!psd_test(n,M)) continue;
        kept++; if(out) fputs(s,out);
        nauty(g,lab_,ptn,NULL,orb,&opt,&st,ws,100*MAXM,m,n,NULL);
        long long aut = (long long)(st.grpsize1+0.5); if(st.grpsize2) { fprintf(stderr,"big grp\n"); return 1; }
        if(fact%aut){ fprintf(stderr,"bad aut\n"); return 1; }
        lab += fact/aut;
    }
    char b[64]; int k=0; unsigned __int128 x=lab; if(!x) b[k++]='0'; while(x){ b[k++]='0'+x%10; x/=10; }
    printf("n=%d total=%llu kept_unlabeled=%llu labeled=",n,tot,kept); while(k) putchar(b[--k]); putchar('\n');
    if(out) fclose(out); return 0;
}
