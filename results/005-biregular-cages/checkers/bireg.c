// Independent checker: reads edge list ("n m" then m pairs), checks simple, degree set == {r,m} (both present), girth == g.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 int r=atoi(argv[2]),M=atoi(argv[3]),g=atoi(argv[4]);
 FILE*f=fopen(argv[1],"r"); int n,m; if(fscanf(f,"%d %d",&n,&m)!=2){puts("BAD");return 1;}
 int *eu=malloc(8*m),*ev=eu+m,*deg=calloc(n,4);
 for(int i=0;i<m;i++){ if(fscanf(f,"%d %d",&eu[i],&ev[i])!=2){puts("BADEDGE");return 1;} if(eu[i]==ev[i]||eu[i]<0||ev[i]<0||eu[i]>=n||ev[i]>=n){puts("LOOP/RANGE");return 1;} deg[eu[i]]++;deg[ev[i]]++;}
 int extra; if(fscanf(f,"%d",&extra)==1){puts("TRAILING DATA");return 1;}
 int *st=calloc(n+1,4); for(int i=0;i<n;i++) st[i+1]=st[i]+deg[i];
 int *pos=malloc(4*n); memcpy(pos,st,4*n); int *adj=malloc(8*m);
 for(int i=0;i<m;i++){adj[pos[eu[i]]++]=ev[i]; adj[pos[ev[i]]++]=eu[i];}
 int cr=0,cm=0;
 for(int v=0;v<n;v++){ if(deg[v]==r)cr++; else if(deg[v]==M)cm++; else {printf("FAIL degree %d at %d\n",deg[v],v);return 1;}
   for(int a=st[v];a<st[v+1];a++)for(int b=a+1;b<st[v+1];b++) if(adj[a]==adj[b]){puts("FAIL multiedge");return 1;} }
 if(!cr||!cm){puts("FAIL both degrees not present");return 1;}
 int *d=malloc(4*n),*par=malloc(4*n),*q=malloc(4*n); for(int i=0;i<n;i++)d[i]=-1;
 int girth=1<<30; int lim=g/2+1;
 for(int s=0;s<n;s++){ int h=0,t=0; q[t++]=s; d[s]=0; par[s]=-1;
   while(h<t){ int u=q[h++]; if(d[u]>lim) break;
     for(int a=st[u];a<st[u+1];a++){int w=adj[a]; if(d[w]<0){d[w]=d[u]+1;par[w]=u;q[t++]=w;} else if(par[u]!=w){int c=d[u]+d[w]+1; if(c<girth)girth=c;}}}
   for(int i=0;i<t;i++) d[q[i]]=-1; }
 printf("%s n=%d m=%d deg{%d:%d,%d:%d} girth=%d target=%d %s\n",argv[1],n,m,r,cr,M,cm,girth,g,girth==g?"PASS":"FAIL");
 return girth!=g; }
