// Transfer-matrix count of maximal / maximum matchings in the n-triangular honeycomb queen graph.
// Vertices (i,j), 0<=j<=i<n; lines: row i, column j, diagonal i-j.
// Each matching edge lies on exactly one line; earlier endpoint "opens" on that line, later "closes".
// Unmatched vertices must be pairwise non-adjacent (maximality) -> at most one unmatched per line.
// mode 0: maximal matchings; mode 1: maximum (= floor(N/2) edges, verified separately).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
struct H{size_t operator()(const u128&x)const{uint64_t a=(uint64_t)x,b=(uint64_t)(x>>64);return a*0x9E3779B97F4A7C15ULL^(b+0x632BE59BD9B4E019ULL+(a<<6)+(a>>2));}};
string str(u128 x){if(!x)return "0";string s;while(x){s+=char('0'+(int)(x%10));x/=10;}reverse(s.begin(),s.end());return s;}
int main(int argc,char**argv){
  int n=atoi(argv[1]); int mode=argc>2?atoi(argv[2]):0;
  int N=n*(n+1)/2;
  // line slots: 0=row, 1..n = column j (slot 1+j), n+1..2n = diagonal d (slot n+1+d). 5 bits per slot: o (4 bits) + u(1 bit)
  // plus global unmatched counter in slot 2n+1 (mode1)
  auto get=[&](u128 s,int k)->int{return (int)((s>>(5*k))&31);};
  auto set=[&](u128 s,int k,int v)->u128{u128 m=((u128)31)<<(5*k);return (s&~m)|(((u128)v)<<(5*k));};
  unordered_map<u128,u128,H> cur,nxt; cur[0]=1;
  size_t maxst=0;
  for(int i=0;i<n;i++)for(int j=0;j<=i;j++){
    int d=i-j;
    int slot[3]={0,1+j,n+1+d};
    int rem[3]={i-j, n-1-i, n-1-i}; // remaining later vertices on row, column, diagonal
    nxt.clear(); nxt.reserve(cur.size()*2);
    for(auto&kv:cur){
      u128 s=kv.first,c=kv.second;
      int o[3],u[3];
      for(int t=0;t<3;t++){int v=get(s,slot[t]);o[t]=v>>1;u[t]=v&1;}
      auto finish=[&](u128 ns,u128 mult){
        // retire lines that end here: if rem==0 the line must have o==0; clear the slot
        for(int t=0;t<3;t++) if(rem[t]==0){int v=get(ns,slot[t]); if(v>>1) return; ns=set(ns,slot[t],0);}
        nxt[ns]+=c*mult;
      };
      // unmatched
      if(!u[0]&&!u[1]&&!u[2]){
        u128 ns=s; bool ok=true;
        if(mode==1){int g=get(s,2*n+1); if(g+1>(N&1)) ok=false; else ns=set(ns,2*n+1,g+1);}
        if(ok){for(int t=0;t<3;t++) ns=set(ns,slot[t],(o[t]<<1)|1); finish(ns,1);}
      }
      for(int t=0;t<3;t++){
        if(o[t]>0){ finish(set(s,slot[t],((o[t]-1)<<1)|u[t]),(u128)o[t]); }
        if(rem[t]>0 && o[t]<rem[t] && o[t]<15){ finish(set(s,slot[t],((o[t]+1)<<1)|u[t]),1); }
      }
    }
    swap(cur,nxt); maxst=max(maxst,cur.size());
  }
  u128 tot=0; for(auto&kv:cur) tot+=kv.second;
  printf("n=%d mode=%d count=%s maxstates=%zu\n",n,mode,str(tot).c_str(),maxst);
}
