// brute: count subsets S of a x b grid, invariant under rot180, connected, touching all 4 sides
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){int a=atoi(argv[1]),b=atoi(argv[2]); int n=a*b; int h=((a+1)/2)*b; long long cnt=0;
 static int S[100],st[100],vis[100];
 for(long long m=1;m<(1LL<<h);m++){
  for(int i=0;i<n;i++){int x0=i%a,y0=i/a; int xx= x0<(a+1)/2? x0 : a-1-x0; int j=y0*((a+1)/2)+xx; S[i]=(m>>j)&1;}
  int top=0,bot=0,l=0,r=0,tot=0,first=-1;
  for(int i=0;i<n;i++) if(S[i]){tot++; int x=i%a,y=i/a; if(y==0)top=1; if(y==b-1)bot=1; if(x==0)l=1; if(x==a-1)r=1; if(first<0)first=i;}
  if(!(top&&bot&&l&&r)) continue;
  for(int i=0;i<n;i++) vis[i]=0;
  int sp=0,v=1; st[sp++]=first; vis[first]=1;
  while(sp){int c=st[--sp]; int x=c%a,y=c/a; int nb[4]={x>0?c-1:-1,x<a-1?c+1:-1,y>0?c-a:-1,y<b-1?c+a:-1};
   for(int k=0;k<4;k++){int d=nb[k]; if(d>=0&&S[d]&&!vis[d]){vis[d]=1;v++;st[sp++]=d;}}}
  if(v==tot) cnt++; }
 printf("%lld\n",cnt);}
