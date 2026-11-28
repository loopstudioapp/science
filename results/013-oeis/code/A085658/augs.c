/* Level-by-level generation of all unlabeled graphs with lambda_min(A) >= -2 (2I+A PSD).
   The class is hereditary (interlacing), so every graph on k+1 vertices arises from one on k
   vertices by adding a vertex adjacent to a subset S.  For each parent H (from file) we keep its
   exact fraction-free (Bareiss) elimination and test each S exactly in O(k^2) with __int128.
   Children are canonically labelled with nauty and deduplicated in a hash table.
   Output: child list (graph6), #unlabeled, labeled count via sum (k+1)!/|Aut(child)|, and an
   independent labeled count via sum_H k!/|Aut(H)| * c(H), c(H) = #valid subsets S.            */
#define MAXN 16
#include "gtools.h"
#include <stdint.h>
#include <math.h>
typedef __int128 i128;
typedef struct { uint64_t w[4]; } gkey;   /* 16 rows x 16 bits */
static gkey *tab; static double *tabaut; static size_t cap, used;
static uint64_t hsh(const gkey*k){ uint64_t h=1469598103934665603ULL; for(int i=0;i<4;i++){ h^=k->w[i]; h*=1099511628211ULL; h^=h>>29;} return h; }
static int insert(const gkey*k, double aut){ size_t i=hsh(k)&(cap-1);
    while(1){ gkey*t=&tab[i]; if(!(t->w[0]|t->w[1]|t->w[2]|t->w[3])){ *t=*k; tabaut[i]=aut; used++; return 1; }
        if(!memcmp(t,k,sizeof(gkey))) return 0; i=(i+1)&(cap-1);} }
static void u128s(unsigned __int128 x,char*b){ char t[64];int k=0; if(!x)t[k++]='0'; while(x){t[k++]='0'+x%10;x/=10;} int j=0; while(k)b[j++]=t[--k]; b[j]=0; }
int main(int argc,char**argv){
    FILE *in=fopen(argv[1],"r"); FILE *out=fopen(argv[2],"w"); cap=1ULL<<atoi(argv[3]);
    tab=calloc(cap,sizeof(gkey)); tabaut=malloc(cap*sizeof(double));
    char *s; graph g[MAXN], cg[MAXN]; int k=0, n; int lab[MAXN],ptn[MAXN],orb[MAXN];
    static DEFAULTOPTIONS_GRAPH(opt); statsblk st; setword ws[200];
    unsigned __int128 labpar=0; long long kfact=1; unsigned long long parents=0, tests=0, acc=0;
    while((s=gtools_getline(in))!=NULL){
        if(!k){ k=graphsize(s); for(int i=2;i<=k;i++) kfact*=i; } n=k+1; parents++;
        stringtograph(s,g,1);
        /* Bareiss on parent, recording, for each step t, pivot index p[t], pivot value, prev, and
           the column M^{(t-1)}[.][p_t] for all rows. */
        i128 M[16][16]; for(int i=0;i<k;i++) for(int j=0;j<k;j++) M[i][j]=(i==j)?2:(ISELEMENT(GRAPHROW(g,i,1),j)?SGN:0);
        int alive[16]; for(int i=0;i<k;i++) alive[i]=1;
        int piv[16]; i128 pv[16], pr[16], col[16][16]; int r=0; i128 prev=1;
        while(1){ int p=-1; for(int i=0;i<k;i++) if(alive[i]){ if(M[i][i]<0){fprintf(stderr,"parent not PSD\n");return 1;} if(M[i][i]>0&&p<0)p=i; }
            if(p<0) break;
            for(int i=0;i<k;i++) col[r][i]=M[i][p];
            piv[r]=p; pv[r]=M[p][p]; pr[r]=prev; alive[p]=0;
            for(int i=0;i<k;i++) if(alive[i]) for(int j=i;j<k;j++) if(alive[j]){ i128 v=(pv[r]*M[i][j]-M[i][p]*M[p][j])/prev; M[i][j]=M[j][i]=v; }
            prev=pv[r]; r++; }
        for(int i=0;i<k;i++) if(alive[i]) for(int j=0;j<k;j++) if(alive[j] && M[i][j]!=0){fprintf(stderr,"parent not PSD(2)\n");return 1;}
        /* parent aut */
        nauty(g,lab,ptn,NULL,orb,&opt,&st,ws,200,1,k,NULL);
        long long paut=(long long)llround(st.grpsize1*pow(10.0,st.grpsize2)); if(kfact%paut){fprintf(stderr,"aut?\n");return 1;}
        unsigned long long cH=0;
        for(unsigned S=0;S<(1u<<k);S++){
            tests++;
            i128 c[16], d=2; for(int i=0;i<k;i++) c[i]=(i128)(int)((S>>i)&1)*SGN;
            int ok=1;
            unsigned el=0;
            for(int t=0;t<r;t++){ int p=piv[t]; i128 cp=c[p]; el|=1u<<p;
                for(int i=0;i<k;i++) if(!((el>>i)&1)){ c[i]=(pv[t]*c[i]-col[t][i]*cp)/pr[t]; }
                d=(pv[t]*d-cp*cp)/pr[t];
                c[p]=0; }
            /* NB rows already eliminated get garbage-but-unused values; recompute properly below */
            (void)ok;
            /* check: remaining (zero-pivot) rows must have c==0, d>=0 */
            int good = (d>=0);
            if(good) for(int i=0;i<k;i++) if(alive[i] && c[i]!=0){ good=0; break; }
            if(!good) continue;
            cH++; acc++;
            /* build child, canonical form */
            graph h[MAXN]; for(int i=0;i<n;i++) h[i]=0;
            for(int i=0;i<k;i++) h[i]=g[i];
            for(int i=0;i<k;i++) if((S>>i)&1){ ADDELEMENT(&h[i],k); ADDELEMENT(&h[k],i); }
            static DEFAULTOPTIONS_GRAPH(o2); o2.getcanon=TRUE;
            nauty(h,lab,ptn,NULL,orb,&o2,&st,ws,200,1,n,cg);
            gkey key={{0,0,0,0}}; for(int i=0;i<n;i++){ uint64_t row=(cg[i]>>(WORDSIZE-16))&0xFFFF; key.w[i/4]|=row<<(16*(i%4)); }
            key.w[3]|=1ULL<<63; /* nonzero marker */
            if(used*2>cap){fprintf(stderr,"table full\n");return 1;}
            if(insert(&key,st.grpsize1*pow(10.0,st.grpsize2)) ){ char *g6=ntog6(cg,1,n); fputs(g6,out); }
        }
        labpar += (unsigned __int128)(kfact/paut)*cH;
    }
    long long nfact=kfact*n; unsigned __int128 labch=0;
    for(size_t i=0;i<cap;i++) if(tab[i].w[3]){ long long a=(long long)llround(tabaut[i]); if(nfact%a){fprintf(stderr,"aut2?\n");return 1;} labch+=nfact/a; }
    char b1[64],b2[64]; u128s(labch,b1); u128s(labpar,b2);
    printf("n=%d parents=%llu tests=%llu accepted_pairs=%llu unlabeled=%zu labeled_children=%s labeled_parentsum=%s\n",n,parents,tests,acc,used,b1,b2);
    fclose(out); return 0;
}
