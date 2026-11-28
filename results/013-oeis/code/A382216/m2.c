// A382216 method 2 (independent implementation): place element copies one at a time, values from largest
// to smallest; each copy of value v goes into an existing block not yet containing v, or opens a new block.
// Blocks that are currently identical are interchangeable, so only the first of a run of identical blocks
// is tried. Success iff at the end all block sums are pairwise distinct.
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
int k, c[40], nbk; unsigned blk[64]; int bsum[64];
static int distinct_sums(){ static int seen[2000]; static int stamp=0; stamp++;
  for(int b=0;b<nbk;b++){ if(seen[bsum[b]]==stamp) return 0; seen[bsum[b]]=stamp; } return 1; }
static int place(int v,int left){ // place 'left' more copies of value v (0-indexed), v descending
  if(left==0){ if(v==0) return distinct_sums(); return place(v-1,c[v-1]); }
  // option: existing block not containing v; to break symmetry among copies of v, require block index increasing
  // (copies of v are identical): we track via static last index per v
  return 0; // replaced below
}
int lastb[64];
static int place2(int v,int left,int minb){
  if(left==0){ if(v==0) return distinct_sums(); return place2(v-1,c[v-1],0); }
  for(int b=minb;b<nbk;b++){
    if(blk[b]>>v&1) continue;
    // skip if identical to an earlier block that is also eligible (b' in [minb,b) with same content)
    int dup=0; for(int b2=minb;b2<b;b2++) if(blk[b2]==blk[b]){dup=1;break;}
    if(dup) continue;
    blk[b]|=1u<<v; bsum[b]+=v+1;
    int r=place2(v,left-1,b+1);
    blk[b]&=~(1u<<v); bsum[b]-=v+1;
    if(r) return 1;
  }
  // open new block (all new blocks are identical {v}; open them last so index increases)
  blk[nbk]=1u<<v; bsum[nbk]=v+1; nbk++;
  int r=place2(v,left-1,nbk);
  nbk--;
  return r;
}
int main(int argc,char**argv){ int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(int n=lo;n<=hi;n++){ ll cnt=0;
    if(n==0){printf("0 1\n");continue;}
    for(unsigned long comp=0; comp < (1ul<<(n-1)); comp++){
      k=0; int run=1; for(int b=0;b<n-1;b++){ if(comp>>b&1){ c[k++]=run; run=1;} else run++; } c[k++]=run;
      nbk=0; if(place2(k-1,c[k-1],0)) cnt++;
    }
    printf("%d %lld\n",n,cnt); fflush(stdout);} }
