// Second, separately written implementation of fixed-set counts for the symmetry group
// (square: D4, 7 nontrivial elements; triangle: D3, 5 nontrivial elements).
// Algorithm: list cycles of g as point lists; enumerate multisets of cycle-sizes summing to k
// via an explicit stack of cycle indices (strictly increasing); test the union with a full
// O(k^3) check at the end (no incremental pruning except size), using
// collinearity test "gcd-normalised direction equality".
// usage: fixed2 s|t n k
#include <stdio.h>
#include <stdlib.h>
static int gcdi(int a,int b){ if(a<0)a=-a; if(b<0)b=-b; while(b){int t=a%b;a=b;b=t;} return a; }
static int X[40000],Y[40000];
static int colin(int a,int b,int c){ // direction a->b vs a->c normalised
  int dx1=X[b]-X[a],dy1=Y[b]-Y[a],dx2=X[c]-X[a],dy2=Y[c]-Y[a];
  int g1=gcdi(dx1,dy1),g2=gcdi(dx2,dy2); dx1/=g1;dy1/=g1;dx2/=g2;dy2/=g2;
  return (dx1==dx2&&dy1==dy2)||(dx1==-dx2&&dy1==-dy2);
}
int main(int argc,char**argv){
  char t=argv[1][0]; int n=atoi(argv[2]), k=atoi(argv[3]);
  static int id[200][200]; int N=0;
  for(int a=0;a<n;a++) for(int b=0;b<n;b++){ if(t=='t'&&a+b>=n) continue; id[a][b]=N; X[N]=a; Y[N]=b; N++; }
  // triangular: embed in a real-looking basis is unnecessary (affine), but use (2a+b, b) to be different
  if(t=='t') for(int i=0;i<N;i++){ int a=X[i],b=Y[i]; X[i]=2*a+b; Y[i]=b; }
  int ng = t=='s'?7:5;
  printf("%c n=%d k=%d fixed2:",t,n,k);
  static int img[40000], cyc[40000], cs[40000], cst[40000]; static int mark[40000];
  for(int g=0;g<ng;g++){
    for(int a=0;a<n;a++) for(int b=0;b<n;b++){ if(t=='t'&&a+b>=n) continue; int m=n-1,c=m-a-b,u,v;
      if(t=='s'){ switch(g){case 0:u=m-b;v=a;break; case 1:u=m-a;v=m-b;break; case 2:u=b;v=m-a;break; case 3:u=a;v=m-b;break; case 4:u=m-a;v=b;break; case 5:u=m-b;v=m-a;break; default:u=b;v=a;} }
      else { switch(g){case 0:u=c;v=a;break; case 1:u=b;v=c;break; case 2:u=b;v=a;break; case 3:u=c;v=b;break; default:u=a;v=c;} }
      img[id[a][b]]=id[u][v]; }
    int nc=0,pos=0; for(int i=0;i<N;i++) mark[i]=0;
    for(int i=0;i<N;i++) if(!mark[i]){ cst[nc]=pos; int p=i,s=0; while(!mark[p]){mark[p]=1;cyc[pos++]=p;s++;p=img[p];} cs[nc++]=s; }
    long long cnt=0; int st[64], sp=0, tot=0; int pts[64];
    // iterative DFS over strictly increasing cycle indices
    st[0]=-1; sp=0;
    while(1){
      int j=st[sp]+1;
      // advance to next cycle that fits
      while(j<nc && tot+cs[j]>k) j++;
      if(j>=nc){ // pop
        if(sp==0) break;
        sp--; tot-=cs[st[sp]]; continue; }
      st[sp]=j; tot+=cs[j];
      if(tot==k){ // full check
        int m=0; for(int q=0;q<=sp;q++) for(int r=0;r<cs[st[q]];r++) pts[m++]=cyc[cst[st[q]]+r];
        int ok=1; for(int a=0;a<m&&ok;a++) for(int b=a+1;b<m&&ok;b++) for(int c=b+1;c<m;c++) if(colin(pts[a],pts[b],pts[c])){ok=0;break;}
        cnt+=ok; tot-=cs[j]; continue; }
      // partial: prune if the partial union already has collinear triple (only new cycle vs rest)
      { int m=0; for(int q=0;q<=sp;q++) for(int r=0;r<cs[st[q]];r++) pts[m++]=cyc[cst[st[q]]+r];
        int ok=1, m0=m-cs[j]; for(int a=0;a<m&&ok;a++) for(int b=a+1;b<m&&ok;b++) for(int c=(b+1>m0?b+1:m0);c<m;c++) if(colin(pts[a],pts[b],pts[c])){ok=0;break;}
        if(!ok){ tot-=cs[j]; continue; } }
      sp++; st[sp]=j; // children start after j
    }
    printf(" %lld",cnt);
  }
  printf("\n"); return 0;
}
