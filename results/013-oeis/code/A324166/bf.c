// Method 2 for A324166: enumerate ALL set partitions of {0..n-1} via restricted growth strings,
// then test the definition literally: every pair of distinct blocks has x<z<y<t (x,y in one block, z,t in other).
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
int n, a[32], sz[32]; ll cnt;
static int crosses(int p,int q){ // literal pattern search for p..q..p..q or q..p..q..p as a subsequence
  // greedy subsequence match of pattern p,q,p,q then q,p,q,p
  for(int s=0;s<2;s++){ int pat[4]; pat[0]=s?q:p; pat[1]=s?p:q; pat[2]=pat[0]; pat[3]=pat[1];
    int k=0; for(int i=0;i<n&&k<4;i++) if(a[i]==pat[k]) k++; if(k==4) return 1; }
  return 0;
}
static void rec(int i,int m){ // m = number of blocks used so far
  if(i==n){ for(int b=0;b<m;b++) if(sz[b]<2 && m>1) return;
    for(int p=0;p<m;p++) for(int q=p+1;q<m;q++) if(!crosses(p,q)) return;
    cnt++; return; }
  for(int b=0;b<=m;b++){ a[i]=b; sz[b]++; rec(i+1, b==m?m+1:m); sz[b]--; }
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){ cnt=0; for(int i=0;i<32;i++)sz[i]=0; if(n==0) cnt=1; else rec(0,0); printf("%d %lld\n",n,cnt); fflush(stdout);} }
