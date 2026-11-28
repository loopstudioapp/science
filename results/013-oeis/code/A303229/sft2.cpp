// Method 1 for minimal TOTAL dominating sets of the n x n white/black bishop graph.
// D = set of cells = edges (a,b) between anti-diagonals (A-lines) and diagonals (B-lines). deg(x) = #D cells on line x.
// Total domination: cell (a,b) not in D needs deg a + deg b >= 1; cell in D needs deg a + deg b >= 3.
// Minimality: each d=(a,b) needs a private neighbour w != d with N(w) ∩ D = {d}; via line a this is
//  P_A: (deg a = 1 and some cell (a,b') has deg b' = 0) or (deg a = 2, other D-cell (a,b') has deg b' = 1); P_B symmetric.
// Transfer matrix over A-lines; each B-line guesses its final degree g in {0,1,2,>=3} on activation; state per B-line
// (4-bit code) holds g, current degree and the deferred P_B requirements; checked at retirement.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
// codes: 0: g0 (empty)
// g1: 1 c0b0, 2 c0b1, 3 c1 ok, 4 c1 need-beta b0, 5 c1 need-beta b1
// g2: 6 c0, 7 c1 e0r0, 8 c1 e0r1, 9 c1 e1r0, 10 c1 e1r1, 11 c2
// g3+: 12 c0, 13 c1, 14 c2, 15 c3+
static int G(int c){ if(c==0) return 0; if(c<=5) return 1; if(c<=11) return 2; return 3; }
int main(int argc,char**argv){
  int n=atoi(argv[1]), col=atoi(argv[2]);
  map<int,int> Aid,Bid; vector<pair<int,int>> cells;
  for(int r=0;r<n;r++)for(int c=0;c<n;c++) if(((r+c)&1)==col) cells.push_back({r+c, r-c});
  for(auto&p:cells){Aid[p.first];Bid[p.second];}
  int nA=0; for(auto&x:Aid) x.second=nA++; int nB=0; for(auto&x:Bid) x.second=nB++;
  vector<vector<int>> Acells(nA); vector<int> firstA(nB,1e9), lastA(nB,-1);
  for(auto&p:cells){int a=Aid[p.first],b=Bid[p.second]; Acells[a].push_back(b); firstA[b]=min(firstA[b],a); lastA[b]=max(lastA[b],a);}
  auto get=[&](u64 s,int b){return (int)((s>>(4*b))&15);};
  auto put=[&](u64 s,int b,int v){return (s&~(15ULL<<(4*b)))|((u64)v<<(4*b));};
  unordered_map<u64,u64> cur,nxt; cur[0]=1; size_t mx=0;
  for(int a=0;a<nA;a++){
    for(int b:Acells[a]) if(firstA[b]==a){ nxt.clear(); for(auto&kv:cur){ for(int g0: {0,1,6,12}) nxt[put(kv.first,b,g0)]+=kv.second; } swap(cur,nxt); }
    nxt.clear();
    const vector<int>& cb=Acells[a]; int m=cb.size();
    for(auto&kv:cur){
      u64 s=kv.first, w=kv.second; int code[32], g[32]; bool hasZero=false;
      for(int k=0;k<m;k++){ code[k]=get(s,cb[k]); g[k]=G(code[k]); if(g[k]==0) hasZero=true; }
      vector<u64> outs;
      // empty A-line: every crossing B-line needs g>=1; sets beta
      { bool ok=true; u64 t=s; for(int k=0;k<m;k++){ if(g[k]==0){ok=false;break;} if(code[k]==1) t=put(t,cb[k],2); else if(code[k]==4) t=put(t,cb[k],5); }
        if(ok) outs.push_back(t); }
      // generic transition of one cell k in T, given kdeg and P_A; returns new code or -1
      auto trans=[&](int k,int kdeg,bool PA)->int{
          int c=code[k], gg=g[k];
          if(gg==0) return -1;
          if(kdeg-1+gg-1<1) return -1;          // cell in D needs another D neighbour
          bool e=(kdeg==1);
          if(gg==1){ if(c==1) return PA?3:4; if(c==2) return PA?3:5; return -1; }
          if(gg==2){
            if(c==6) return e? (PA?9:10) : (PA?7:8);
            if(c>=7&&c<=10){ bool e1=(c==9||c==10), r1=(c==8||c==10); bool r2=!PA;
              if(r1 && !e) return -1; if(r2 && !e1) return -1; return 11; }
            return -1; }
          if(!PA) return -1; return c==15?15:c+1; };
      // kdeg = 1
      for(int k=0;k<m;k++){ int nc=trans(k,1,hasZero); if(nc>=0) outs.push_back(put(s,cb[k],nc)); }
      // kdeg = 2
      for(int k1=0;k1<m;k1++) for(int k2=k1+1;k2<m;k2++){
        int n1=trans(k1,2,g[k2]==1); if(n1<0) continue; int n2=trans(k2,2,g[k1]==1); if(n2<0) continue;
        outs.push_back(put(put(s,cb[k1],n1),cb[k2],n2)); }
      // kdeg >= 3: P_A false for every edge; per-cell transition independent of kdeg (any kdeg>=3)
      { int vk[32],vn[32],nv=0; for(int k=0;k<m;k++){ int nc=trans(k,3,false); if(nc>=0){vk[nv]=k;vn[nv]=nc;nv++;} }
        for(int T=1;T<(1<<nv);T++){ if(__builtin_popcount(T)<3) continue; u64 t=s; for(int q=0;q<nv;q++) if(T>>q&1) t=put(t,cb[vk[q]],vn[q]); outs.push_back(t); } }
      for(u64 t:outs){ bool ok=true;
        for(int k=0;k<m&&ok;k++){ int b=cb[k]; if(lastA[b]==a){ int c=get(t,b);
            bool fin = (c==0)||(c==3)||(c==5)||(c==11)||(c==15);
            if(!fin) ok=false; else t=put(t,b,0);} }
        if(ok) nxt[t]+=w; }
    }
    swap(cur,nxt); mx=max(mx,cur.size());
  }
  u64 tot=0; for(auto&kv:cur) tot+=kv.second;
  printf("sft n=%d color=%d minimal_total_dominating=%llu maxstates=%zu\n",n,col,tot,mx);
}
