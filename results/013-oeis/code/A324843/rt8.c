// Method 1: enumerate recursive classes of unlabeled rooted trees as multisets (nondecreasing ID lists) of smaller class members.
// mode 1 A324765, 2 A324840, 3 A316471, 4 A316475, 5 A324764 (class = identity trees, count those with root condition)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef int32_t i32;
static int mode, NMAX;
static i32 *tsz, *chS, *chL, *dS, *dL; static i32 *chP, *dP; static long ntrees=0, cap=0, chUsed=0, chCap=0, dUsed=0, dCap=0;
static long firstOf[64], endOf[64];
static int has(i32 *arr, int len, i32 x){ int lo=0,hi=len-1; while(lo<=hi){int m=(lo+hi)/2; if(arr[m]==x) return 1; if(arr[m]<x) lo=m+1; else hi=m-1;} return 0; }
static int intersects(i32*a,int la,i32*b,int lb){ int i=0,j=0; while(i<la&&j<lb){ if(a[i]==b[j]) return 1; if(a[i]<b[j]) i++; else j++; } return 0; }
static int submult(i32*a,int la,i32*b,int lb){ // multiset a subset of multiset b (both sorted)
  int i=0,j=0; while(i<la){ while(j<lb && b[j]<a[i]) j++; if(j>=lb || b[j]!=a[i]) return 0; i++; j++; } return 1; }
// pairwise compatibility of children a and c (both class members); returns 1 if ok. For mode5 returns via *rootok.
static int compat(i32 a,i32 c,int*rootok){
  switch(mode){
  case 1: return !has(chP+chS[a],chL[a],c) && !has(chP+chS[c],chL[c],a);
  case 2: return !has(dP+dS[a],dL[a],c) && !has(dP+dS[c],dL[c],a);
  case 3: return a!=c && !intersects(chP+chS[a],chL[a],chP+chS[c],chL[c]);
  case 4: if(a==c) return 1; return !submult(chP+chS[a],chL[a],chP+chS[c],chL[c]) && !submult(chP+chS[c],chL[c],chP+chS[a],chL[a]);
  case 8: return 1;
  case 5: if(a==c) return 0; if(has(chP+chS[a],chL[a],c)||has(chP+chS[c],chL[c],a)) *rootok=0; return 1; }
  return 0; }
static i32 cur[64]; static int depth; static int target; static int storing; static long cnt, cntRoot;
static i32 tmpD[4096];
static int cmpi(const void*x,const void*y){ i32 a=*(i32*)x,b=*(i32*)y; return a<b?-1:a>b; }
static int submult(i32*a,int la,i32*b,int lb);
static void emit(int rootok){
  if(mode==8){ for(int i=0;i<depth;i++){ i32 b=cur[i]; if(!submult(chP+chS[b],chL[b],cur,depth)) return; } }
  cnt++; if(rootok) cntRoot++;
  if(!storing) return;
  if(ntrees>=cap){ cap=cap?cap*2:1024; tsz=realloc(tsz,cap*4); chS=realloc(chS,cap*4); chL=realloc(chL,cap*4); dS=realloc(dS,cap*4); dL=realloc(dL,cap*4); }
  if(chUsed+depth>chCap){ chCap=(chCap+depth)*2; chP=realloc(chP,chCap*4); }
  long id=ntrees++; tsz[id]=target; chS[id]=chUsed; chL[id]=depth; memcpy(chP+chUsed,cur,depth*4); chUsed+=depth;
  if(mode==2){ int k=0; for(int i=0;i<depth;i++){ tmpD[k++]=cur[i]; for(int j=0;j<dL[cur[i]];j++) tmpD[k++]=dP[dS[cur[i]]+j]; }
    qsort(tmpD,k,4,cmpi); int u=0; for(int i=0;i<k;i++) if(!u||tmpD[i]!=tmpD[u-1]) tmpD[u++]=tmpD[i];
    if(dUsed+u>dCap){ dCap=(dCap+u)*2; dP=realloc(dP,dCap*4); } dS[id]=dUsed; dL[id]=u; memcpy(dP+dUsed,tmpD,u*4); dUsed+=u; }
  else { dS[id]=0; dL[id]=0; } }
static void dfs(int rem, i32 last, int rootok){
  if(rem==0){ emit(rootok); return; }
  int strict = (mode==3||mode==5);
  int s0 = last<0?1:tsz[last];
  for(int s=s0;s<=rem;s++){
    long st = firstOf[s]; if(last>=0 && s==tsz[last]) st = strict? last+1 : last;
    for(long c=st;c<endOf[s];c++){
      int ok=1, ro=rootok;
      for(int i=0;i<depth;i++) if(!compat(cur[i],(i32)c,&ro)){ok=0;break;}
      if(!ok) continue;
      if(mode==4 || mode==1 || mode==2){ /* self-pair: same child twice handled by compat(a,a) when repeated */ }
      cur[depth++]=(i32)c; dfs(rem-s,(i32)c,ro); depth--; } } }
int main(int argc,char**argv){ mode=atoi(argv[1]); NMAX=atoi(argv[2]);
  // size 1: leaf
  target=1; storing=1; depth=0; cnt=cntRoot=0; firstOf[1]=0; emit(1); endOf[1]=ntrees;
  printf("n=1 count=1\n");
  for(int n=2;n<=NMAX;n++){ target=n; storing=(n<NMAX); firstOf[n]=ntrees; cnt=cntRoot=0; depth=0; dfs(n-1,-1,1); endOf[n]=ntrees;
    if(mode==5) printf("n=%d count=%ld (identity trees %ld)\n",n,cntRoot,cnt); else printf("n=%d count=%ld\n",n,cnt); fflush(stdout); }
}
