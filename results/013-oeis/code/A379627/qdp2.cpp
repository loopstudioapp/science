// Frontier DP over the quotient of an a x b grid by a cyclic symmetry group <g> (order k) with Z_k
// voltages; counts nonempty g-invariant edge-connected subsets by number of cells (<= NMAX).
// qdp2: counts only sets whose bounding box is the whole a x b rectangle (side-touch mask), with
// pruning by a lower bound on the cells still needed to reach untouched sides.  Usage: qdp2 kind a b NMAX
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 K;
typedef long long ll;
int a,b,k,NMAX; string kind;
pair<int,int> g(int x,int y){
  if(kind=="id") return {x,y};
  if(kind=="v") return {a-1-x,y};
  if(kind=="h") return {x,b-1-y};
  if(kind=="r180") return {a-1-x,b-1-y};
  if(kind=="r90") return {a-1-y,x};
  if(kind=="d") return {y,x};
  abort();
}
struct HK{ size_t operator()(const K&x)const{ unsigned long long lo=(unsigned long long)x, hi=(unsigned long long)(x>>64); return lo*0x9E3779B97F4A7C15ULL ^ (hi+0x632BE59BD9B4E019ULL+(lo<<6)+(lo>>2)); } };
int main(int argc,char**argv){
  kind=argv[1]; a=atoi(argv[2]); b=atoi(argv[3]); NMAX=atoi(argv[4]);
  k = (kind=="id")?1:(kind=="r90")?4:2;
  int n=a*b; vector<int> rep(n,-1),ex(n,0); map<int,int> osize;
  for(int y=0;y<b;y++)for(int x=0;x<a;x++){int c=y*a+x; if(rep[c]>=0) continue;
    vector<pair<int,int>> orb={{x,y}}; auto p=g(x,y); while(p!=make_pair(x,y)){orb.push_back(p);p=g(p.first,p.second);}
    int r=n; for(auto&q:orb) r=min(r,q.second*a+q.first);
    int rx=r%a,ry=r/a; pair<int,int> q={rx,ry}; int i=0;
    while(true){int cc=q.second*a+q.first; if(rep[cc]<0){rep[cc]=r;ex[cc]=i;} q=g(q.first,q.second); i++; if(q==make_pair(rx,ry)) break;}
    osize[r]=orb.size(); }
  vector<int> reps; for(auto&kv:osize) reps.push_back(kv.first);
  int V=reps.size(); map<int,int> idx; for(int i=0;i<V;i++) idx[reps[i]]=i;
  set<tuple<int,int,int>> edges; vector<int> self(V,0),osz(V);
  for(int i=0;i<V;i++){osz[i]=osize[reps[i]]; if(osz[i]<k) self[i]=1;}
  for(int y=0;y<b;y++)for(int x=0;x<a;x++){int c=y*a+x; int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};
    for(int d=0;d<4;d++){int X=x+dx[d],Y=y+dy[d]; if(X<0||X>=a||Y<0||Y>=b) continue; int e=Y*a+X;
      int r=idx[rep[c]],s=idx[rep[e]]; int w=((ex[e]-ex[c])%k+k)%k;
      if(r==s){ if(w) self[r]=1; } else {edges.insert({r,s,w}); edges.insert({s,r,(k-w)%k});}}}
  vector<int> smask(V,0);
  for(int y=0;y<b;y++)for(int x=0;x<a;x++){int c=y*a+x; int r=idx[rep[c]]; int m=0; if(x==0)m|=1; if(x==a-1)m|=2; if(y==0)m|=4; if(y==b-1)m|=8; smask[r]|=m;}
  vector<vector<pair<int,int>>> nb(V); for(auto&t:edges) nb[get<0>(t)].push_back({get<1>(t),get<2>(t)});
  vector<int> last(V); for(int v=0;v<V;v++){last[v]=v; for(auto&p:nb[v]) last[v]=max(last[v],p.first);}
  // state decode/encode
  // layout: slots (6 bits each, up to 14 slots = 84 bits), twist bits (16 bits) at 84, done at 100, count at 101 (6 bits)
  auto enc=[&](const vector<int>&lab,const vector<int>&pot,const vector<int>&tw,int done,int cnt)->K{
    K key=0; for(size_t i=0;i<lab.size();i++){ int v= lab[i]<0?0:(1+lab[i]*4+pot[i]); key|=((K)v)<<(6*i);} 
    for(size_t i=0;i<tw.size();i++) if(tw[i]) key|=((K)1)<<(84+i);
    key|=((K)done)<<100; key|=((K)cnt)<<101; return key; };
  auto encm=[&](K key,int m)->K{ return key|(((K)m)<<108); };
  vector<int> front;
  unordered_map<K,ll,HK> cur,nxt; cur[enc({}, {}, {},0,0)]=1;
  for(int t=0;t<V;t++){
    nxt.clear(); nxt.reserve(cur.size()*2+16);
    vector<int> nf=front; nf.push_back(t); int F=front.size();
    vector<int> keep; for(int i=0;i<(int)nf.size();i++) if(last[nf[i]]>t) keep.push_back(i);
    if(keep.size()>14){fprintf(stderr,"frontier too big\n");return 1;}
    vector<pair<int,int>> nbf; for(auto&p:nb[t]) if(p.first<t){int pos=find(front.begin(),front.end(),p.first)-front.begin(); if(pos>=F) abort(); nbf.push_back({pos,p.second});}
    // dist[s][v]: min weight of unprocessed vertices (index>t) on a path from v to a vertex touching side s
    vector<array<int,4>> dist(V);
    for(int sd=0;sd<4;sd++){
      vector<int> D(V,1<<20); deque<int> q;
      for(int v=t+1;v<V;v++) if(smask[v]>>sd&1){D[v]=osz[v]; }
      // Dijkstra-lite (weights small): simple Bellman relax over unprocessed vertices
      bool ch=true; while(ch){ch=false; for(int v=t+1;v<V;v++) for(auto&p:nb[v]) if(p.first>t && D[p.first]+osz[v]<D[v]){D[v]=D[p.first]+osz[v];ch=true;}}
      for(int v=0;v<V;v++){ int best=1<<20; if(v>t){best=D[v];} else for(auto&p:nb[v]) if(p.first>t) best=min(best,D[p.first]); dist[v][sd]=best; }
    }
    for(auto&kv:cur){K key=kv.first; ll c=kv.second; int smk=(int)((key>>108)&15);
      vector<int> lab(F),pot(F); int nl=0;
      for(int i=0;i<F;i++){int v=(int)((key>>(6*i))&63); if(v==0){lab[i]=-1;pot[i]=0;} else {lab[i]=(v-1)/4; pot[i]=(v-1)%4; nl=max(nl,lab[i]+1);} }
      vector<int> tw(16); for(int i=0;i<16;i++) tw[i]=(int)((key>>(84+i))&1);
      int done=(int)((key>>100)&1), cnt=(int)((key>>101)&63);
      for(int occ=0;occ<2;occ++){
        if(occ&&(done||cnt+osz[t]>NMAX)) continue;
        vector<int> L(lab),P(pot); vector<int> T(tw.begin(),tw.begin()+nl+1);
        if(!occ){ L.push_back(-1); P.push_back(0); }
        else {
          vector<int> par(nl+1),off(nl+1,0); iota(par.begin(),par.end(),0);
          T[nl]=self[t];
          auto findr=[&](int x,int&o){o=0; while(par[x]!=x){o+=off[x]; x=par[x];} o%=k; return x;};
          for(auto&pw:nbf){int i=pw.first,w=pw.second; if(L[i]<0) continue;
            int ou,ov; int ru=findr(L[i],ou), rv=findr(nl,ov);
            int pu=(P[i]+ou)%k, pv=ov%k;
            if(ru==rv){ if((pv+w)%k!=pu) T[ru]=1; }
            else { int d=((pv+w-pu)%k+k)%k; par[ru]=rv; off[ru]=d; T[rv]=T[rv]|T[ru]; } }
          for(int i=0;i<F;i++) if(L[i]>=0){int o; int r=findr(L[i],o); L[i]=r; P[i]=(P[i]+o)%k;}
          {int o; int r=findr(nl,o); L.push_back(r); P.push_back(o%k);} 
          vector<int> T2(nl+1); for(int i=0;i<=nl;i++){int o; T2[i]=T[findr(i,o)];} T=T2;
        }
        int ncnt=cnt+(occ?osz[t]:0); int nm=smk|(occ?smask[t]:0);
        // finish
        set<int> kept,all; for(int i:keep) if(L[i]>=0) kept.insert(L[i]); for(int x:L) if(x>=0) all.insert(x);
        vector<int> closed; for(int x:all) if(!kept.count(x)) closed.push_back(x);
        int nd=done; K nk;
        if(!closed.empty()){
          if(closed.size()>1||!kept.empty()||done) continue;
          if(k>1&&!T[closed[0]]) continue;
          if(nm!=15) continue;
          nd=1; vector<int> l2(keep.size(),-1),p2(keep.size(),0); nk=enc(l2,p2,{},1,ncnt);
        } else {
          map<int,int> m; map<int,int> base; vector<int> l2,p2,t2;
          for(int i:keep){int x=L[i]; if(x<0){l2.push_back(-1);p2.push_back(0);continue;}
            if(!m.count(x)){int id=m.size(); m[x]=id; base[x]=P[i]; t2.push_back(T[x]);}
            l2.push_back(m[x]); p2.push_back(T[x]?0:((P[i]-base[x])%k+k)%k);} 
          if(t2.size()>16){fprintf(stderr,"too many labels\n");return 1;}
          nk=enc(l2,p2,t2,nd,ncnt);
          // prune: cells needed to reach untouched sides from occupied kept vertices
          if(!m.empty() && nm!=15){ int need=0; for(int sd=0;sd<4;sd++) if(!(nm>>sd&1)){ int best=1<<20; for(int i:keep) if(L[i]>=0) best=min(best,dist[nf[i]][sd]); need=max(need,best);} if(ncnt+need>NMAX) continue; }
        }
        nk=encm(nk,nm);
        nxt[nk]+=c;
      }
    }
    swap(cur,nxt);
    vector<int> fr; for(int i:keep) fr.push_back(nf[i]); front=fr;
  }
  vector<ll> out(NMAX+1,0);
  for(auto&kv:cur){K key=kv.first; if(((key>>100)&1) && ((key>>108)&15)==15) out[(int)((key>>101)&63)]+=kv.second;}
  for(int i=0;i<=NMAX;i++) printf("%lld ",out[i]); printf("\n");
}
