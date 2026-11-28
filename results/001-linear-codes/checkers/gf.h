// Small finite fields GF(q), q in {2,3,4,5,7,8,9}. Elements are 0..q-1 (polynomial basis, base p digits).
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct { int q,p,e; uint8_t add[16][16], mul[16][16], neg[16], inv[16]; } GF;
static int gf_poly_mul(int a,int b,int p,int e,int modpoly){ // modpoly: coefficients of x^e (monic) lower terms, base-p digits
  int A[8]={0},B[8]={0},C[16]={0};
  for(int i=0;i<e;i++){A[i]=a%p;a/=p;B[i]=b%p;b/=p;}
  for(int i=0;i<e;i++)for(int j=0;j<e;j++)C[i+j]=(C[i+j]+A[i]*B[j])%p;
  int M[8]={0};int m=modpoly;for(int i=0;i<e;i++){M[i]=m%p;m/=p;}
  for(int d=2*e-2;d>=e;d--){int c=C[d];if(!c)continue;C[d]=0;for(int i=0;i<e;i++)C[d-e+i]=((C[d-e+i]-c*M[i])%p+p)%p;}
  int r=0;for(int i=e-1;i>=0;i--)r=r*p+C[i];return r;}
static void gf_init(GF*F,int q){
  F->q=q;int p,e,mp=0;
  switch(q){case 2:p=2;e=1;break;case 3:p=3;e=1;break;case 5:p=5;e=1;break;case 7:p=7;e=1;break;
    case 4:p=2;e=2;mp=1+2;break;      // x^2 = x+1  -> x^2+x+1
    case 8:p=2;e=3;mp=1+2;break;      // x^3 = x+1  -> x^3+x+1
    case 9:p=3;e=2;mp=1;break;        // x^2 + 1
    default: fprintf(stderr,"bad q\n");exit(1);}
  F->p=p;F->e=e;
  for(int a=0;a<q;a++)for(int b=0;b<q;b++){
    int r=0,pw=1,x=a,y=b;for(int i=0;i<e;i++){r+=((x%p+y%p)%p)*pw;x/=p;y/=p;pw*=p;}F->add[a][b]=r;
    F->mul[a][b]= (e==1)? (a*b)%p : gf_poly_mul(a,b,p,e,mp);}
  for(int a=0;a<q;a++){for(int b=0;b<q;b++){if(F->add[a][b]==0)F->neg[a]=b;if(F->mul[a][b]==1)F->inv[a]=b;}}
  // sanity: field
  for(int a=1;a<q;a++){int ok=0;for(int b=1;b<q;b++)if(F->mul[a][b]==1)ok=1;if(!ok){fprintf(stderr,"not a field q=%d\n",q);exit(1);}}
}
