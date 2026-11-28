// Method 2: brute force over ALL rooted trees with n nodes (Beyer-Hedetniemi canonical level sequences),
// each predicate tested directly on the tree. Subtree equality: 64-bit hash, confirmed by comparing canonical level subsequences.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n, L[64], endi[64], nch[64], ch[64][64]; static u64 H[64];
static u64 mix(u64 x){ x+=0x9e3779b97f4a7c15ULL; x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL; x=(x^(x>>27))*0x94d049bb133111ebULL; return x^(x>>31); }
static int eq(int a,int b){ // subtrees rooted at a and b equal?
  if(H[a]!=H[b]) return 0; int la=endi[a]-a, lb=endi[b]-b; if(la!=lb) return 0;
  for(int i=0;i<la;i++) if(L[a+i]-L[a]!=L[b+i]-L[b]) return 0; return 1; }
static int submult(int a,int b){ // children multiset of a subset of children multiset of b
  int used[64]={0}; for(int i=0;i<nch[a];i++){ int f=0; for(int j=0;j<nch[b];j++) if(!used[j] && eq(ch[a][i],ch[b][j])){used[j]=1;f=1;break;} if(!f) return 0; } return 1; }
int main(int argc,char**argv){ n=atoi(argv[1]); long long tot=0, c1=0,c2=0,c3=0,c4=0,c5=0,c6=0,c7=0;
  for(int i=0;i<n;i++) L[i]=i+1; // root level 1
  while(1){
    tot++;
    // structure
    for(int i=n-1;i>=0;i--){ int e=i+1; while(e<n && L[e]>L[i]) e++; endi[i]=e; nch[i]=0;
      for(int j=i+1;j<e;j++) if(L[j]==L[i]+1) ch[i][nch[i]++]=j;
      u64 h=mix(0x1234+nch[i]); for(int k=0;k<nch[i];k++) h=mix(h^H[ch[i][k]]); H[i]=h; }
    int ok1=1,ok2=1,ok3=1,ok4=1,ok5=1,root5=1;
    for(int v=0;v<n && (ok1||ok2||ok3||ok4||ok5);v++){
      for(int a=0;a<nch[v];a++){ int ca=ch[v][a];
        for(int b=0;b<nch[v];b++){ int cb=ch[v][b];
          if(ok1||(v==0&&root5)) for(int g=0;g<nch[ca];g++) if(eq(ch[ca][g],cb)){ ok1=0; if(v==0) root5=0; }
          if(ok2) for(int d=ca+1; d<endi[ca]; d++) if(L[d]>=L[ca]+1 && eq(d,cb)) { ok2=0; break; }
          if(a<b){ int same=eq(ca,cb);
            if(same){ ok3=0; ok5=0; }
            else { if(ok3) for(int x=0;x<nch[ca];x++) for(int y=0;y<nch[cb];y++) if(eq(ch[ca][x],ch[cb][y])) ok3=0;
                   if(ok4 && (submult(ca,cb)||submult(cb,ca))) ok4=0; } }
        } } }
    { int ok6=1, ok7=1; // root-only: A324768 (no node at depth>=2 equals a child), A324838 (ch(b) not submultiset of ch(root))
      for(int a=0;a<nch[0]&&ok6;a++){ int ca=ch[0][a]; for(int d=ca+1; d<endi[ca]&&ok6; d++) for(int b=0;b<nch[0];b++) if(eq(d,ch[0][b])){ok6=0;break;} }
      for(int a=0;a<nch[0];a++) if(submult(ch[0][a],0)){ok7=0;break;}
      c6+=ok6; c7+=ok7; }
    c1+=ok1; c2+=ok2; c3+=ok3; c4+=ok4; c5+=(ok5&&root5);
    // successor (Beyer-Hedetniemi)
    int p=n-1; while(p>0 && L[p]<=2) p--; if(p<=0) break;
    int q=p-1; while(L[q]!=L[p]-1) q--;
    for(int i=p;i<n;i++) L[i]=L[i-(p-q)];
  }
  printf("n=%d all=%lld A324765=%lld A324840=%lld A316471=%lld A316475=%lld A324764=%lld A324768=%lld A324838=%lld\n",n,tot,c1,c2,c3,c4,c5,c6,c7); }
