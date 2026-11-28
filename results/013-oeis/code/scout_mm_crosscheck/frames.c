/* Method 2: brute-force count of G_n = { M in GL_n(F_2) : rows pairwise orthogonal, row weights = 1 mod 4 }
   (= image of O_n(Z/4) -> GL_n(F_2)).  Uses only the S_n-symmetry on the first row
   (count = sum over w of C(n,w) * #frames with first row 1^w 0^(n-w)).
   With -chi (n<=8) also computes chi(M) = (tr(M1 M1^T)-n)/4 mod 2 for an explicit Z/4 lift M1 of every M,
   and checks M1 M1^T = I mod 4.  Usage: frames n [chi] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
int n, dochi; u64 cnt, chi1; int L[1<<16], nL; int rows[32];
static void chi_check(void){
  int M0[16][16], S[16][16], U[16][16], Z[16][16], M1[16][16];
  for(int i=0;i<n;i++) for(int j=0;j<n;j++) M0[i][j]=(rows[i]>>j)&1;
  for(int i=0;i<n;i++) for(int j=0;j<n;j++){int s=0; for(int k=0;k<n;k++) s+=M0[i][k]*M0[j][k]; S[i][j]=(s-(i==j))/2;}
  for(int i=0;i<n;i++) for(int j=0;j<n;j++) U[i][j]=(j>i)?(S[i][j]&1):0;
  for(int i=0;i<n;i++) for(int j=0;j<n;j++){int s=0; for(int k=0;k<n;k++) s+=U[i][k]*M0[k][j]; Z[i][j]=s&1;}
  for(int i=0;i<n;i++) for(int j=0;j<n;j++) M1[i][j]=(M0[i][j]+2*Z[i][j])&3;
  int tr=0;
  for(int i=0;i<n;i++) for(int j=0;j<n;j++){int s=0; for(int k=0;k<n;k++) s+=M1[i][k]*M1[j][k];
     if(((s-(i==j))&3)!=0){fprintf(stderr,"lift failed\n");exit(1);} if(i==j) tr+=s;}
  int t=((tr-n)%8+8)%8; if(t!=0 && t!=4){fprintf(stderr,"bad trace\n");exit(1);}
  if(t==4) chi1++;
}
static void rec(int k, int *cand, int nc){
  if(k==n){cnt++; if(dochi) chi_check(); return;}
  int *nx = malloc(sizeof(int)*(nc+1));
  for(int a=0;a<nc;a++){
    int v=cand[a]; rows[k]=v; int m=0;
    for(int b=0;b<nc;b++){int w=cand[b]; if(w!=v && !(__builtin_popcount(w&v)&1)) nx[m++]=w;}
    if(k+1==n || m>0) rec(k+1,nx,m);
  }
  free(nx);
}
int main(int argc,char**argv){
  n=atoi(argv[1]); dochi=argc>2;
  for(int v=0;v<(1<<n);v++) if(__builtin_popcount(v)%4==1) L[nL++]=v;
  u64 total=0, totchi=0;
  for(int w=1;w<=n;w+=4){
    int first=(1<<w)-1; rows[0]=first; cnt=0; chi1=0;
    int *c=malloc(sizeof(int)*nL), m=0;
    for(int b=0;b<nL;b++){int x=L[b]; if(x!=first && !(__builtin_popcount(x&first)&1)) c[m++]=x;}
    if(n==1) cnt=1, chi1=0; else rec(1,c,m);
    /* binomial */
    u64 bin=1; for(int i=0;i<w;i++) bin=bin*(n-i)/(i+1);
    printf("n=%d first-row weight %d: frames=%llu (x C(n,w)=%llu)%s", n,w,cnt,bin, dochi?"":"\n");
    if(dochi) printf(" chi=1 count=%llu\n",chi1);
    total+=bin*cnt; totchi+=bin*chi1; free(c);
  }
  printf("n=%d |G_n|=%llu  chi-nontrivial=%llu\n",n,total,totchi);
}
