// full weight enumeration (projective) with partial sums; returns min weight and count of min weight words
static int HCn,HCk; static const GF*HCF; static uint8_t HCst[20][MAXN]; static int HCmin; static long long HCcnt; static int HCcap;
static void hc_rec(uint8_t G[][MAXN],int row,int first){ // HCst[row] is current partial sum over rows<row
  if(row==HCk){ if(first)return; int w=0;for(int j=0;j<HCn;j++)w+=(HCst[row][j]!=0);
    if(w<HCmin){HCmin=w;HCcnt=1;}else if(w==HCmin)HCcnt++; return;}
  // coefficient 0
  memcpy(HCst[row+1],HCst[row],HCn); hc_rec(G,row+1,first);
  if(HCmin<HCcap)return;
  int a0=1,a1=first?1:HCF->q-1;
  for(int a=a0;a<=a1;a++){const uint8_t*mr=HCF->mul[a];for(int j=0;j<HCn;j++)HCst[row+1][j]=HCF->add[HCst[row][j]][mr[G[row][j]]];hc_rec(G,row+1,0);if(HCmin<HCcap)return;}
}
// cap: abort early when min < cap (returns min found so far)
static int full_min(const GF*F,Code*C,int cap,long long*count){HCF=F;HCn=C->n;HCk=C->k;HCmin=C->n+1;HCcnt=0;HCcap=cap;memset(HCst[0],0,C->n);hc_rec(C->g,0,1);*count=HCcnt;return HCmin;}
