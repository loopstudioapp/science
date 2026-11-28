// ILS for max weight independent set on bitset graph (ARW-style with (1,2)/(w,1) swaps and undo log).
// requires globals: NV, wt, adj, WB, rnd2(), now()
static int *m_in,*m_tight,*m_xs; static long long m_w;
static int *m_log,m_nlog,m_logcap;
static inline void m_add(int v){m_in[v]=1;m_w+=wt[v];uint64_t*r=adj+(size_t)v*WB;for(int k=0;k<WB;k++){uint64_t m=r[k];while(m){int u=k*64+__builtin_ctzll(m);m&=m-1;m_tight[u]++;m_xs[u]^=v;}} if(m_nlog<m_logcap)m_log[m_nlog++]=v+1;}
static inline void m_rem(int v){m_in[v]=0;m_w-=wt[v];uint64_t*r=adj+(size_t)v*WB;for(int k=0;k<WB;k++){uint64_t m=r[k];while(m){int u=k*64+__builtin_ctzll(m);m&=m-1;m_tight[u]--;m_xs[u]^=v;}} if(m_nlog<m_logcap)m_log[m_nlog++]=-(v+1);}
static inline int m_hasE(int a,int b){return (adj[(size_t)a*WB+(b>>6)]>>(b&63))&1;}
// local search: add free vertices, single (w,1) swaps, (1,2) swaps. returns when locally optimal
static int *m_cand; static int *m_free;
static void m_ls(void){
  int improved=1;
  while(improved){
    improved=0;
    // free vertices
    for(int v=0;v<NV;v++) if(!m_in[v]&&m_tight[v]==0){m_add(v);improved=1;}
    // swaps around each solution vertex x
    for(int x=0;x<NV;x++){ if(!m_in[x])continue;
      int nc=0; uint64_t*r=adj+(size_t)x*WB;
      for(int k=0;k<WB;k++){uint64_t m=r[k];while(m){int u=k*64+__builtin_ctzll(m);m&=m-1; if(!m_in[u]&&m_tight[u]==1) m_cand[nc++]=u;}}
      if(nc==0)continue;
      // single swap with heavier vertex
      int bu=-1; for(int i=0;i<nc;i++) if(wt[m_cand[i]]>wt[x] && (bu<0||wt[m_cand[i]]>wt[bu])) bu=m_cand[i];
      // two-swap
      int b1=-1,b2=-1; long long bw=wt[x];
      if(bu>=0) bw=wt[bu];
      int lim=nc>200?200:nc; int st=nc>200?rnd2()%nc:0;
      for(int i=0;i<lim;i++){int u=m_cand[(st+i)%nc]; for(int j=i+1;j<lim;j++){int v=m_cand[(st+j)%nc]; if(wt[u]+wt[v]>bw && !m_hasE(u,v)){bw=wt[u]+wt[v];b1=u;b2=v;}}}
      if(b1>=0){ m_rem(x); m_add(b1); m_add(b2);
        // add further free among cands
        for(int i=0;i<nc;i++){int u=m_cand[i]; if(!m_in[u]&&m_tight[u]==0)m_add(u);} improved=1; }
      else if(bu>=0){ m_rem(x); m_add(bu); for(int i=0;i<nc;i++){int u=m_cand[i]; if(!m_in[u]&&m_tight[u]==0)m_add(u);} improved=1; }
    }
  }
}
static long long mwis2(double secs,int*bestset,int*bestn){
  m_in=calloc(NV,sizeof(int));m_tight=calloc(NV,sizeof(int));m_xs=calloc(NV,sizeof(int));m_w=0;
  m_cand=malloc(sizeof(int)*NV); m_logcap=4*NV+1000; m_log=malloc(sizeof(int)*m_logcap); m_nlog=0;
  int*age=calloc(NV,sizeof(int));
  int*ord=malloc(sizeof(int)*NV);for(int i=0;i<NV;i++)ord[i]=i;for(int i=NV-1;i>0;i--){int j=rnd2()%(i+1);int t=ord[i];ord[i]=ord[j];ord[j]=t;}
  for(int i=0;i<NV;i++){int v=ord[i];if(!m_in[v]&&m_tight[v]==0)m_add(v);}
  m_nlog=0; m_ls();
  long long best=m_w; *bestn=0; for(int v=0;v<NV;v++)if(m_in[v])bestset[(*bestn)++]=v;
  double t0=now(); long long it=0;
  while(1){
    it++; if((it&63)==0&&now()-t0>secs)break;
    long long w0=m_w; m_nlog=0;
    // perturb: force-insert 1 (sometimes 2-3) non-solution vertices, preferring low tightness & old
    int k= (rnd2()%8==0)? 2 : 1;
    for(int t=0;t<k;t++){
      int v=-1,bs=1<<30; for(int s=0;s<4;s++){int u=rnd2()%NV; if(m_in[u])continue; int sc=m_tight[u]*4 - (int)((it-age[u])>NV?4:0); if(sc<bs){bs=sc;v=u;}}
      if(v<0)continue;
      uint64_t*r=adj+(size_t)v*WB;
      for(int kk=0;kk<WB;kk++){uint64_t m=r[kk];while(m){int u=kk*64+__builtin_ctzll(m);m&=m-1;if(m_in[u]){m_rem(u);age[u]=it;}}}
      m_add(v); age[v]=it;
    }
    m_ls();
    if(m_w>best){best=m_w;*bestn=0;for(int v=0;v<NV;v++)if(m_in[v])bestset[(*bestn)++]=v;}
    else if(m_w<w0){ // accept worse with small prob, else undo
      if((rnd2()%( (unsigned)(1+ (w0-m_w)) *8))!=0 && m_nlog<m_logcap){
        for(int i=m_nlog-1;i>=0;i--){int e=m_log[i]; int sv=m_logcap; m_logcap=0; if(e>0) m_rem(e-1); else m_add(-e-1); m_logcap=sv;}
      }
    }
  }
  free(m_in);free(m_tight);free(m_xs);free(m_cand);free(m_log);free(age);free(ord);
  return best;
}
