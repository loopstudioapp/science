/* Signed graphs with 2I + A_sigma positive definite, generated up to vertex permutation AND switching
   (A -> DAD, D = diag(+-1)).  Canonical form: nauty on the signed double cover with each fibre {v+,v-}
   tied to a colour-2 vertex w_v; its automorphism group = stabiliser of H in S_n x {+-1}^n, so the
   number of labeled signed graphs in the orbit is n! 2^n / |Aut|.
   usage: swaug in.bin out.bin log2cap [check]   (in "-" = 1 vertex). With "check", method 2 is also run:
   sum over parent classes of orbit size * (number of ALL c in {-1,0,1}^k giving PD), with an independent
   full exact elimination (psd2.h) for every c; weighted version for A086215.                         */
#define MAXN 64
#include "nauty.h"
#include <stdint.h>
#include <math.h>
#include "psd2.h"
typedef struct { uint16_t p[16], q[16]; } sg;
typedef struct { uint64_t r[36]; } key_t3;
static key_t3 *tab; static size_t cap, used;
static uint64_t hsh(const key_t3*k){ uint64_t h=1469598103934665603ULL; for(int i=0;i<36;i++){ h^=k->r[i]; h*=1099511628211ULL; h^=h>>31;} return h; }
static int empty(const key_t3*k){ for(int i=0;i<36;i++) if(k->r[i]) return 0; return 1; }
static int insert(const key_t3*k){ size_t i=hsh(k)&(cap-1);
  while(1){ if(empty(&tab[i])){ tab[i]=*k; used++; return 1;} if(!memcmp(&tab[i],k,sizeof(*k))) return 0; i=(i+1)&(cap-1);} }
static void canon(const sg*s,int n,key_t3*key,double*aut,sg*cs){
    graph g[MAXN], cg[MAXN]; int lab[MAXN],ptn[MAXN],orb[MAXN]; static DEFAULTOPTIONS_GRAPH(o); statsblk st; setword ws[600];
    o.getcanon=TRUE; o.defaultptn=FALSE; int N=3*n;
    for(int i=0;i<N;i++) g[i]=0;
#define E(a,b) { ADDELEMENT(&g[a],b); ADDELEMENT(&g[b],a); }
    for(int i=0;i<n;i++){ E(i,2*n+i); E(n+i,2*n+i);
        for(int j=i+1;j<n;j++){ if((s->p[i]>>j)&1){ E(i,j); E(n+i,n+j); } if((s->q[i]>>j)&1){ E(i,n+j); E(n+i,j); } } }
    for(int i=0;i<N;i++){ lab[i]=i; ptn[i]=1; } ptn[2*n-1]=0; ptn[N-1]=0;
    nauty(g,lab,ptn,NULL,orb,&o,&st,ws,600,1,N,cg);
    *aut=st.grpsize1*pow(10.0,st.grpsize2);
    memset(key,0,sizeof(*key)); for(int i=0;i<N;i++) key->r[i]=cg[i]|1ULL;  /* bit 63-N.. unused: marker in bit 0 (N<=36<64) */
    int plus[16],minus[16];
    for(int t=0;t<n;t++){ int a=-1,b=-1; for(int v=0;v<2*n;v++) if(ISELEMENT(&cg[2*n+t],v)){ if(a<0)a=v; else b=v; } plus[t]=a; minus[t]=b; }
    memset(cs,0,sizeof(*cs));
    for(int s1=0;s1<n;s1++) for(int t=0;t<n;t++) if(s1!=t){
        if(ISELEMENT(&cg[plus[s1]],plus[t])) cs->p[s1]|=1u<<t; else if(ISELEMENT(&cg[plus[s1]],minus[t])) cs->q[s1]|=1u<<t; }
}
static unsigned __int128 wt(const sg*s,int n){ int z=0,t=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ if(((s->p[i]|s->q[i])>>j)&1) t++; else z++; }
    unsigned __int128 w=1; for(int i=0;i<z;i++) w*=3; return w<<t; }
int main(int argc,char**argv){
    cap=1ULL<<atoi(argv[3]); tab=calloc(cap,sizeof(key_t3)); int check=(argc>4);
    FILE*out=fopen(argv[2],"wb"); int k; sg par; FILE*in=NULL;
    unsigned __int128 m2lab=0; static unsigned __int128 H2[200][200], H1[200][200]; unsigned long long np=0, tests=0;
    if(!strcmp(argv[1],"-")) k=1; else { in=fopen(argv[1],"rb"); if(fread(&k,sizeof(int),1,in)!=1) return 1; }
    int n=k+1; long long kf=1; for(int i=2;i<=k;i++) kf*=i; long long nf=kf*n;
    int pw3[17]; pw3[0]=1; for(int i=1;i<17;i++) pw3[i]=pw3[i-1]*3;
    fwrite(&n,sizeof(int),1,out);
    while(1){
        if(in){ if(fread(&par,sizeof(sg),1,in)!=1) break; } else { if(np) break; memset(&par,0,sizeof par); }
        np++;
        typedef __int128 I; I M[16][16]; for(int i=0;i<k;i++) for(int j=0;j<k;j++) M[i][j]= i==j?2: (((par.p[i]>>j)&1)?1:(((par.q[i]>>j)&1)?-1:0));
        int piv[16]; I pv[16],pr[16],col[16][16],prev=1; int alive[16]; for(int i=0;i<k;i++) alive[i]=1;
        for(int t=0;t<k;t++){ int p=-1; for(int i=0;i<k;i++) if(alive[i]&&M[i][i]>0){p=i;break;}
            if(p<0){fprintf(stderr,"parent not PD\n");return 1;}
            for(int i=0;i<k;i++) col[t][i]=M[i][p]; piv[t]=p; pv[t]=M[p][p]; pr[t]=prev; alive[p]=0;
            for(int i=0;i<k;i++) if(alive[i]) for(int j=i;j<k;j++) if(alive[j]){ I v=(pv[t]*M[i][j]-M[i][p]*M[p][j])/prev; M[i][j]=M[j][i]=v; }
            prev=pv[t]; }
        /* generation: c modulo sign (first nonzero entry +1) */
        for(int code=0;code<pw3[k];code++){
            int c0[16]; int cc=code, first=0; for(int i=0;i<k;i++){ c0[i]=cc%3-1; cc/=3; }
            for(int i=0;i<k;i++) if(c0[i]){ first=c0[i]; break; }
            if(first<0) continue;
            tests++;
            I c[16], d=2; for(int i=0;i<k;i++) c[i]=c0[i]; unsigned el=0;
            for(int t=0;t<k;t++){ int p=piv[t]; I cp=c[p]; el|=1u<<p;
                for(int i=0;i<k;i++) if(!((el>>i)&1)) c[i]=(pv[t]*c[i]-col[t][i]*cp)/pr[t];
                d=(pv[t]*d-cp*cp)/pr[t]; }
            if(d<=0) continue;
            sg ch=par; for(int i=0;i<k;i++){ if(c0[i]>0){ ch.p[i]|=1u<<k; ch.p[k]|=1u<<i; } else if(c0[i]<0){ ch.q[i]|=1u<<k; ch.q[k]|=1u<<i; } }
            key_t3 key; double a; sg cs; canon(&ch,n,&key,&a,&cs);
            if(used*2>cap){fprintf(stderr,"full\n");return 1;}
            if(insert(&key)) fwrite(&cs,sizeof(sg),1,out);
        }
        if(check){
            key_t3 kk; double pa; sg tmp; canon(&par,k,&kk,&pa,&tmp);
            long double orbit = (long double)kf * powl(2.0L,k) / pa; unsigned long long orb=(unsigned long long)llroundl(orbit);
            if(fabsl(orbit-orb)>1e-6){ fprintf(stderr,"orbit?\n"); return 1; }
            int A[16][16]; for(int i=0;i<n;i++) for(int j=0;j<n;j++) A[i][j]=0;
            for(int i=0;i<k;i++) for(int j=0;j<k;j++) A[i][j]=((par.p[i]>>j)&1)?1:(((par.q[i]>>j)&1)?-1:0);
            unsigned __int128 cnt=0; int zH=0,tH=0; for(int i=0;i<k;i++) for(int j=i+1;j<k;j++){ if(((par.p[i]|par.q[i])>>j)&1) tH++; else zH++; }
            unsigned long long bynz[17]={0};
            for(int code=0;code<pw3[k];code++){ int cc=code,nz=0; for(int i=0;i<k;i++){ int v=cc%3-1; cc/=3; A[i][k]=A[k][i]=v; if(v) nz++; }
                if(psd_class(n,A)!=2) continue; cnt++; bynz[nz]++; }
            m2lab+=(unsigned __int128)orb*cnt; for(int z=0;z<=k;z++) if(bynz[z]) H2[zH+k-z][tH+z]+=(unsigned __int128)orb*bynz[z];
        }
    }
    fclose(out);
    FILE*f=fopen(argv[2],"rb"); int nn; if(fread(&nn,sizeof(int),1,f)!=1) return 1; sg cs; unsigned __int128 lab=0,wl=0; unsigned long long cls=0;
    long double pw2=powl(2.0L,n);
    while(fread(&cs,sizeof(sg),1,f)==1){ key_t3 key; double a; sg t; canon(&cs,n,&key,&a,&t); cls++;
        long double orbit=(long double)nf*pw2/a; unsigned __int128 o=(unsigned __int128)llroundl(orbit);
        if(fabsl(orbit-(long double)o)>1e-3){fprintf(stderr,"orbit2? %Lf\n",orbit);return 1;}
        lab+=o; { int z=0,t=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ if(((cs.p[i]|cs.q[i])>>j)&1) t++; else z++; } H1[z][t]+=o; } }
    printf("n=%d parentclasses=%llu tests=%llu classes=%llu  A114601(n)=",n,np,tests,cls); p128(lab); 
    if(check){ printf("  | method2 from level %d: A114601=",k); p128(m2lab); }
    printf("\n"); for(int z=0;z<200;z++) for(int t=0;t<200;t++){ if(H1[z][t]){ printf("H1 %d %d ",z,t); p128(H1[z][t]); printf("\n"); } if(H2[z][t]){ printf("H2 %d %d ",z,t); p128(H2[z][t]); printf("\n"); } } return 0;
}
