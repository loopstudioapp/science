/* Signed graphs with 2I + A_sigma positive definite (A114601 labeled count; A086215 weighted count
   sum 3^(#zero pairs) 2^(#nonzero pairs)).  Level-by-level: parents from binary file (k vertices),
   every new-vertex vector c in {-1,0,1}^k tested exactly in O(k^2) (fraction-free elimination record of
   the parent, __int128), children canonically labelled with nauty via a 2-layer coloured graph and
   deduplicated.  usage: saug in.bin out.bin log2cap     (in.bin "-" = start from 1 vertex)        */
#define MAXN 32
#include "nauty.h"
#include <stdint.h>
#include <math.h>
typedef __int128 i128;
typedef struct { uint16_t p[16], q[16]; } sg;   /* p[i] positive nbrs, q[i] negative nbrs */
typedef struct { uint32_t r[24]; } key_t2;
static key_t2 *tab; static double *taut; static size_t cap, used;
static uint64_t hsh(const key_t2*k){ uint64_t h=1469598103934665603ULL; for(int i=0;i<24;i++){ h^=k->r[i]; h*=1099511628211ULL; h^=h>>31;} return h; }
static int empty(const key_t2*k){ for(int i=0;i<24;i++) if(k->r[i]) return 0; return 1; }
static int insert(const key_t2*k,double a){ size_t i=hsh(k)&(cap-1);
  while(1){ if(empty(&tab[i])){ tab[i]=*k; taut[i]=a; used++; return 1;} if(!memcmp(&tab[i],k,sizeof(*k))) return 0; i=(i+1)&(cap-1);} }
static void canon(const sg*s,int n,key_t2*key,double*aut,sg*cs){
    graph g[MAXN], cg[MAXN]; int lab[MAXN],ptn[MAXN],orb[MAXN]; static DEFAULTOPTIONS_GRAPH(o); statsblk st; setword ws[400];
    o.getcanon=TRUE; o.defaultptn=FALSE; int N=2*n;
    for(int i=0;i<N;i++) g[i]=0;
    for(int i=0;i<n;i++){ ADDELEMENT(&g[i],n+i); ADDELEMENT(&g[n+i],i);
        for(int j=0;j<n;j++){ if((s->p[i]>>j)&1) ADDELEMENT(&g[i],j); if((s->q[i]>>j)&1) ADDELEMENT(&g[n+i],n+j); } }
    for(int i=0;i<N;i++){ lab[i]=i; ptn[i]=1; } ptn[n-1]=0; ptn[N-1]=0;
    nauty(g,lab,ptn,NULL,orb,&o,&st,ws,400,1,N,cg);
    *aut=st.grpsize1*pow(10.0,st.grpsize2);
    memset(key,0,sizeof(*key)); for(int i=0;i<N;i++) key->r[i]=(uint32_t)(cg[i]>>(WORDSIZE-32)) | 0x1u; /* low bit marker unused (N<=24) */
    /* decode canonical signed graph: layer A = 0..n-1, partner(a) = its neighbour in n..2n-1 */
    int part[16]; for(int a=0;a<n;a++){ part[a]=-1; for(int b=n;b<N;b++) if(ISELEMENT(&cg[a],b)) part[a]=b; }
    memset(cs,0,sizeof(*cs));
    for(int a=0;a<n;a++) for(int b=0;b<n;b++) if(a!=b){ if(ISELEMENT(&cg[a],b)) cs->p[a]|=1u<<b; if(ISELEMENT(&cg[part[a]],part[b])) cs->q[a]|=1u<<b; }
}
static void p128(unsigned __int128 x){ char t[64];int k=0; if(!x)t[k++]='0'; while(x){t[k++]='0'+(int)(x%10);x/=10;} while(k) putchar(t[--k]); }
int main(int argc,char**argv){
    cap=1ULL<<atoi(argv[3]); tab=calloc(cap,sizeof(key_t2)); taut=malloc(cap*sizeof(double));
    FILE*out=fopen(argv[2],"wb"); int k; sg par; FILE*in=NULL;
    unsigned __int128 labpar=0, wpar=0; unsigned long long np=0, tests=0, acc=0;
    if(!strcmp(argv[1],"-")){ k=1; } else { in=fopen(argv[1],"rb"); if(fread(&k,sizeof(int),1,in)!=1) return 1; }
    int n=k+1; long long kf=1; for(int i=2;i<=k;i++) kf*=i; long long nf=kf*n;
    int pw3[17]; pw3[0]=1; for(int i=1;i<17;i++) pw3[i]=pw3[i-1]*3;
    fwrite(&n,sizeof(int),1,out);
    while(1){
        if(in){ if(fread(&par,sizeof(sg),1,in)!=1) break; } else { if(np) break; memset(&par,0,sizeof par); }
        np++;
        /* parent elimination record (parent is PD, so k positive pivots) */
        i128 M[16][16]; for(int i=0;i<k;i++) for(int j=0;j<k;j++) M[i][j]= i==j?2: (((par.p[i]>>j)&1)?1:(((par.q[i]>>j)&1)?-1:0));
        int piv[16]; i128 pv[16],pr[16],col[16][16],prev=1; int alive[16]; for(int i=0;i<k;i++) alive[i]=1;
        for(int t=0;t<k;t++){ int p=-1; for(int i=0;i<k;i++) if(alive[i]&&M[i][i]>0){p=i;break;}
            if(p<0){fprintf(stderr,"parent not PD\n");return 1;}
            for(int i=0;i<k;i++) col[t][i]=M[i][p]; piv[t]=p; pv[t]=M[p][p]; pr[t]=prev; alive[p]=0;
            for(int i=0;i<k;i++) if(alive[i]) for(int j=i;j<k;j++) if(alive[j]){ i128 v=(pv[t]*M[i][j]-M[i][p]*M[p][j])/prev; M[i][j]=M[j][i]=v; }
            prev=pv[t]; }
        key_t2 kk; double paut; sg tmp; canon(&par,k,&kk,&paut,&tmp);
        long long pa=llround(paut); if(kf%pa){fprintf(stderr,"aut?\n");return 1;}
        int z=0,t2=0; for(int i=0;i<k;i++) for(int j=i+1;j<k;j++){ if(((par.p[i]|par.q[i])>>j)&1) t2++; else z++; }
        unsigned long long cnt=0; unsigned __int128 w=0;
        for(int code=0;code<pw3[k];code++){
            tests++; int c0[16]; int cc=code, nz=0; for(int i=0;i<k;i++){ c0[i]=cc%3-1; cc/=3; if(c0[i]) nz++; }
            i128 c[16], d=2; for(int i=0;i<k;i++) c[i]=c0[i]; unsigned el=0;
            for(int t=0;t<k;t++){ int p=piv[t]; i128 cp=c[p]; el|=1u<<p;
                for(int i=0;i<k;i++) if(!((el>>i)&1)) c[i]=(pv[t]*c[i]-col[t][i]*cp)/pr[t];
                d=(pv[t]*d-cp*cp)/pr[t]; }
            if(d<=0) continue;
            cnt++; acc++;
            unsigned __int128 ww=1; for(int i=0;i<k-nz;i++) ww*=3; ww<<=nz; w+=ww;
            sg ch=par; for(int i=0;i<k;i++){ if(c0[i]>0){ ch.p[i]|=1u<<k; ch.p[k]|=1u<<i; } else if(c0[i]<0){ ch.q[i]|=1u<<k; ch.q[k]|=1u<<i; } }
            key_t2 key; double a; sg cs; canon(&ch,n,&key,&a,&cs);
            if(used*2>cap){fprintf(stderr,"full\n");return 1;}
            if(insert(&key,a)) fwrite(&cs,sizeof(sg),1,out);
        }
        unsigned __int128 pw=1; for(int i=0;i<z;i++) pw*=3; pw<<=t2;
        labpar+=(unsigned __int128)(kf/pa)*cnt; wpar+=(unsigned __int128)(kf/pa)*pw*w;
    }
    fclose(out);
    /* children sums: re-read out file for weights */
    FILE*f=fopen(argv[2],"rb"); int nn; if(fread(&nn,sizeof(int),1,f)!=1) return 1; sg cs; unsigned __int128 labch=0,wch=0;
    while(fread(&cs,sizeof(sg),1,f)==1){ key_t2 key; double a; sg t; canon(&cs,n,&key,&a,&t); long long A=llround(a); if(nf%A){fprintf(stderr,"aut2?\n");return 1;}
        int z=0,t2=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ if(((cs.p[i]|cs.q[i])>>j)&1) t2++; else z++; }
        unsigned __int128 pw=1; for(int i=0;i<z;i++) pw*=3; pw<<=t2; labch+=nf/A; wch+=(unsigned __int128)(nf/A)*pw; }
    printf("n=%d parents=%llu tests=%llu acc=%llu unlabeled=%zu A114601: children=",n,np,tests,acc,used); p128(labch); printf(" parentsum="); p128(labpar);
    printf(" A086215: children="); p128(wch); printf(" parentsum="); p128(wpar); printf("\n");
    return 0;
}
