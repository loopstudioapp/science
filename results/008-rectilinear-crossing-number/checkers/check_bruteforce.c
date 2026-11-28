// Independent brute-force count of convex 4-subsets (= rectilinear crossings of K_n), exact __int128.
#include <stdio.h>
#include <stdlib.h>
typedef __int128 i128; typedef long long ll;
static ll X[4000],Y[4000];
static int orient(int a,int b,int c){ i128 v=(i128)(X[b]-X[a])*(Y[c]-Y[a])-(i128)(Y[b]-Y[a])*(X[c]-X[a]); return v>0?1:(v<0?-1:0);}
int main(int argc,char**argv){ FILE*f=fopen(argv[1],"r"); int n; if(fscanf(f,"%d",&n)!=1) return 1;
 for(int i=0;i<n;i++) if(fscanf(f,"%lld %lld",&X[i],&Y[i])!=2){printf("bad file\n");return 1;}
 // general position + distinct
 static signed char O[200][200][200];
 if(n>200){printf("n too big\n");return 1;}
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)for(int c=0;c<n;c++){ if(a==b||b==c||a==c){O[a][b][c]=0;continue;} O[a][b][c]=orient(a,b,c); if(!O[a][b][c]){printf("COLLINEAR %d %d %d\n",a,b,c);return 1;}}
 ll conv=0,tot=0;
 for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int c=b+1;c<n;c++){ int s=O[a][b][c];
   for(int d=c+1;d<n;d++){ tot++;
     // d inside abc?
     int in_d = (O[a][b][d]==s && O[b][c][d]==s && O[c][a][d]==s);
     int s2=O[a][b][d]; int in_c=(O[a][b][c]==s2 && O[b][d][c]==s2 && O[d][a][c]==s2);
     int s3=O[a][c][d]; int in_b=(O[a][c][b]==s3 && O[c][d][b]==s3 && O[d][a][b]==s3);
     int s4=O[b][c][d]; int in_a=(O[b][c][a]==s4 && O[c][d][a]==s4 && O[d][b][a]==s4);
     if(!(in_a||in_b||in_c||in_d)) conv++; }}
 printf("%s n=%d subsets=%lld convex4=%lld\n",argv[1],n,tot,conv); return 0;}
