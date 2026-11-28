// Method 2 (independent implementation) for the same set-partition sequences.
// Generation: block-by-block (block of smallest unused element = it plus any subset of the rest).
// Tests: literal subsequence patterns on the label word restricted to two blocks; union-find connectivity;
// medians computed as doubles (exact for halves).
#include <stdio.h>
#include <stdlib.h>
typedef long long ll; typedef unsigned u32;
int n, nb, lab[32]; ll cnt[8];
static int has_pat(int p,int q,const int *pat,int len){ // subsequence match of pattern over labels (0->p,1->q)
  int k=0; for(int i=0;i<n&&k<len;i++){ int want = pat[k]?q:p; if(lab[i]==want) k++; } return k==len; }
static int nest_pair(int p,int q){ // restricted word has p, then >=2 q's, then p, contiguous in restricted word
  int state=0, qs=0; // state 1: seen p, counting q's since last p
  for(int i=0;i<n;i++){ if(lab[i]==p){ if(state==1 && qs>=2) return 1; state=1; qs=0; } else if(lab[i]==q){ if(state==1) qs++; } }
  return 0;
}
static int fdN(int *P,int x){ while(P[x]!=x) x=P[x]=P[P[x]]; return x; }
static void evaluate(){
  static const int ABAB[4]={0,1,0,1}, BABA[4]={1,0,1,0}, ABBA[4]={0,1,1,0}, BAAB[4]={1,0,0,1};
  int anycr=0, anycap=0, anynest=0, allcr=1; int pN[32],pC[32];
  int compN=nb, compC=nb;
  for(int i=0;i<nb;i++){pN[i]=i;pC[i]=i;}
  for(int p=0;p<nb;p++) for(int q=p+1;q<nb;q++){
    int cr = has_pat(p,q,ABAB,4)||has_pat(p,q,BABA,4);
    int cp = has_pat(p,q,ABBA,4)||has_pat(p,q,BAAB,4);
    int ne = nest_pair(p,q)||nest_pair(q,p);
    anycr|=cr; anycap|=cp; anynest|=ne; if(!cr) allcr=0;
    if(ne){ int a=fdN(pN,p),b=fdN(pN,q); if(a!=b){ pN[a]=b; compN--; } }
    if(cp){ int a=fdN(pC,p),b=fdN(pC,q); if(a!=b){ pC[a]=b; compC--; } }
  }
  cnt[0]++;
  if(anycr&&!anycap) cnt[1]++;
  if(anycr&&anycap) cnt[2]++;
  if(anycap&&!anynest) cnt[3]++;
  if(compN<=1) cnt[4]++;
  if(compC<=1) cnt[5]++;
  if(nb>0){ double med[32];
    for(int b=0;b<nb;b++){ int el[32],s=0; for(int i=0;i<n;i++) if(lab[i]==b) el[s++]=i+1;
      med[b] = (s%2)? el[s/2] : (el[s/2-1]+el[s/2])/2.0; }
    for(int i=0;i<nb;i++) for(int j=i+1;j<nb;j++) if(med[j]<med[i]){double t=med[i];med[i]=med[j];med[j]=t;}
    double M = (nb%2)? med[nb/2] : (med[nb/2-1]+med[nb/2])/2.0;
    if(M==(double)(ll)M) cnt[6]++; }
  if(allcr) cnt[7]++;
}
static void gen(u32 R){
  if(!R){ evaluate(); return; }
  int m=__builtin_ctz(R); u32 rest=R&~(1u<<m);
  for(u32 S=rest;;S=(S-1)&rest){
    u32 blk=S|(1u<<m);
    for(u32 t=blk;t;t&=t-1) lab[__builtin_ctz(t)]=nb;
    nb++; gen(rest&~S); nb--;
    if(!S) break;
  }
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){ for(int t=0;t<8;t++)cnt[t]=0; nb=0; gen(n?((1u<<n)-1):0);
    printf("%d",n); for(int t=0;t<8;t++) printf(" %lld",cnt[t]); printf("\n"); fflush(stdout);} }
