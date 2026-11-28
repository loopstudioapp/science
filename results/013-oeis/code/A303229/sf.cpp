// Method 1 for minimal dominating sets of the n x n white/black bishop graph (cells adjacent iff on a common diagonal).
// Lines: A = anti-diagonals, B = diagonals; a cell = (a,b). Characterization: D is a minimal dominating set iff
//  (1) no cell has both lines empty; (2) every d in D has a private neighbour, which forces the bipartite graph D on
//  (A-lines, B-lines) to be a star forest where: single edges are free; an A-centred star with >=2 leaves needs every
//  leaf b to cross an empty A-line ("beta(b)"); a B-centred star with >=2 leaves needs every leaf a to cross an empty
//  B-line ("alpha(a)").  Transfer matrix over A-lines; per active B-line a 3-bit code:
//  0 untouched/beta0, 1 untouched/beta1, 2 leaf-of-A-star/beta0, 3 leaf/beta1, 4 S1 with alpha, 5 S1 no alpha, 6 B-centre, 7 empty.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int main(int argc,char**argv){
  int n=atoi(argv[1]), col=atoi(argv[2]);
  map<int,int> Aid,Bid; vector<pair<int,int>> cells;
  for(int r=0;r<n;r++)for(int c=0;c<n;c++) if(((r+c)&1)==col) cells.push_back({r+c, r-c});
  for(auto&p:cells){Aid[p.first];Bid[p.second];}
  int nA=0; for(auto&x:Aid) x.second=nA++; int nB=0; for(auto&x:Bid) x.second=nB++;
  vector<vector<int>> Acells(nA); vector<int> firstA(nB,1e9), lastA(nB,-1);
  for(auto&p:cells){int a=Aid[p.first],b=Bid[p.second]; Acells[a].push_back(b); firstA[b]=min(firstA[b],a); lastA[b]=max(lastA[b],a);}
  // state: 3 bits per B-line (all B-lines, nB<=21 -> 63 bits)
  auto get=[&](u64 s,int b){return (int)((s>>(3*b))&7);};
  auto put=[&](u64 s,int b,int v){return (s&~(7ULL<<(3*b)))|((u64)v<<(3*b));};
  unordered_map<u64,u64> cur,nxt; cur[0]=1; size_t mx=0;
  for(int a=0;a<nA;a++){
    // activation: B-lines first crossed by a choose empty (7) or not (0)
    vector<int> act; for(int b:Acells[a]) if(firstA[b]==a) act.push_back(b);
    for(int b:act){ nxt.clear(); for(auto&kv:cur){ nxt[kv.first]+=kv.second; nxt[put(kv.first,b,7)]+=kv.second; } swap(cur,nxt); }
    nxt.clear();
    const vector<int>& cb=Acells[a]; int m=cb.size();
    for(auto&kv:cur){
      u64 s=kv.first, w=kv.second;
      int code[32]; bool alpha=false; for(int k=0;k<m;k++){code[k]=get(s,cb[k]); if(code[k]==7) alpha=true;}
      vector<u64> outs;
      // (i) a empty
      if(!alpha){ u64 t=s; for(int k=0;k<m;k++){ if(code[k]==0) t=put(t,cb[k],1); else if(code[k]==2) t=put(t,cb[k],3);} outs.push_back(t); }
      // (ii) exactly one cell
      for(int k=0;k<m;k++){ int c=code[k]; int nc=-1;
        if(c==0||c==1) nc= alpha?4:5; else if(c==4) nc= alpha?6:-1; else if(c==6) nc= alpha?6:-1;
        if(nc>=0) outs.push_back(put(s,cb[k],nc)); }
      // (iii) >=2 cells, all untouched -> leaves
      vector<int> un; for(int k=0;k<m;k++) if(code[k]==0||code[k]==1) un.push_back(k);
      int u=un.size();
      for(int mask=1;mask<(1<<u);mask++){ if(__builtin_popcount(mask)<2) continue; u64 t=s;
        for(int q=0;q<u;q++) if(mask>>q&1){ int k=un[q]; t=put(t,cb[k], code[k]==0?2:3); }
        outs.push_back(t); }
      for(u64 t:outs){
        // retire B-lines whose last A-line is a
        bool ok=true; for(int k=0;k<m&&ok;k++){ int b=cb[k]; if(lastA[b]==a){ int c=get(t,b); if(c==0||c==1||c==2) ok=false; else t=put(t,b,0);} }
        if(ok) nxt[t]+=w; }
    }
    swap(cur,nxt); mx=max(mx,cur.size());
  }
  u64 tot=0; for(auto&kv:cur) tot+=kv.second;
  printf("sf n=%d color=%d minimal_dominating=%llu maxstates=%zu\n",n,col,tot,mx);
}
