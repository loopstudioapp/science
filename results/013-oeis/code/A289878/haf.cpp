// Independent method: maximal matchings = sum over independent sets U (unmatched vertices) of pm(G-U);
// pm(H) = hafnian of adjacency matrix, computed mod primes p<2^31 with the Bjorklund-Gupt-Quesada
// power-trace formula: haf(A)=sum_{Z subset [m]} (-1)^{m-|Z|} [lambda^m] exp(sum_j tr((AX)_Z^j) lambda^j/(2j)).
// Usage: haf n mode  (mode 0: maximal matchings; mode 1: perfect matchings only, U = empty set)
#include <bits/stdc++.h>
using namespace std;
typedef uint64_t u64;
static u64 P;
u64 pw(u64 a,u64 e){u64 r=1;a%=P;while(e){if(e&1)r=r*a%P;a=a*a%P;e>>=1;}return r;}
u64 inv(u64 a){return pw(a,P-2);}
// characteristic polynomial coefficients via Hessenberg reduction mod P; returns c[0..k], det(xI - C) = sum c_i x^i
vector<u64> charpoly(vector<vector<u64>> a){
  int k=a.size();
  for(int j=0;j<k-2;j++){
    int piv=-1; for(int i=j+1;i<k;i++) if(a[i][j]){piv=i;break;}
    if(piv<0) continue;
    if(piv!=j+1){ swap(a[piv],a[j+1]); for(int i=0;i<k;i++) swap(a[i][piv],a[i][j+1]); }
    u64 iv=inv(a[j+1][j]);
    for(int i=j+2;i<k;i++){
      if(!a[i][j]) continue;
      u64 f=a[i][j]*iv%P;
      for(int c=0;c<k;c++) a[i][c]=(a[i][c]+P-f*a[j+1][c]%P)%P;   // row_i -= f row_{j+1}
      for(int r=0;r<k;r++) a[r][j+1]=(a[r][j+1]+f*a[r][i])%P;     // col_{j+1} += f col_i
    }
  }
  // Hessenberg char poly recurrence
  vector<vector<u64>> p(k+1); p[0]={1};
  for(int m=1;m<=k;m++){
    p[m].assign(m+1,0);
    // p_m = (x - a[m-1][m-1]) p_{m-1} - sum_{i=1}^{m-1} a[m-1-i][m-1] * prod_{t=m-i}^{m-1} a[t][t-1] * p_{m-1-i}
    for(int i=0;i<m;i++){ p[m][i+1]=(p[m][i+1]+p[m-1][i])%P; p[m][i]=(p[m][i]+P-a[m-1][m-1]*p[m-1][i]%P)%P; }
    u64 prod=1;
    for(int i=1;i<m;i++){
      prod=prod*a[m-i][m-i-1]%P;
      u64 coef=prod*a[m-1-i][m-1]%P;
      if(!coef) continue;
      for(int t=0;t<=m-1-i;t++) p[m][t]=(p[m][t]+P-coef*p[m-1-i][t]%P)%P;
    }
  }
  return p[k];
}
u64 hafnian(const vector<vector<int>>& A){ // A symmetric 0/1, size 2m
  int n=A.size(); if(n==0) return 1; if(n&1) return 0; int m=n/2;
  vector<u64> invs(2*m+2); for(int i=1;i<=2*m+1;i++) invs[i]=inv(i);
  u64 total=0;
  for(u64 Z=0; Z<(1ULL<<m); Z++){
    vector<int> idx; for(int i=0;i<m;i++) if(Z>>i&1) idx.push_back(i);
    int s=idx.size(); if(s==0){ continue; } // f(empty)=0 for m>=1
    // B = (A X) restricted to indices idx and idx+m. (AX)[r][c] = A[r][c xor-half] where X swaps i <-> i+m
    vector<int> sel; for(int i:idx) sel.push_back(i); for(int i:idx) sel.push_back(i+m);
    int k=2*s; vector<vector<u64>> B(k,vector<u64>(k));
    for(int r=0;r<k;r++) for(int c=0;c<k;c++){ int cc=sel[c]; int sw = cc<m? cc+m : cc-m; B[r][c]=A[sel[r]][sw]; }
    vector<u64> cp=charpoly(B); // monic degree k: cp[k]=1; e_i = (-1)^i cp[k-i]
    vector<u64> e(k+1); for(int i=0;i<=k;i++){ u64 v=cp[k-i]; e[i]= (i&1)? (P-v)%P : v; }
    // Newton: p_j = (-1)^{j-1} j e_j + sum_{i=1}^{j-1} (-1)^{i-1} e_i p_{j-i}
    vector<u64> pt(m+1,0);
    for(int j=1;j<=m;j++){
      u64 v = (j<=k)? (u64)j%P*e[j]%P : 0; if(!(j&1)) v=(P-v)%P;
      for(int i=1;i<j && i<=k;i++){ u64 t=e[i]*pt[j-i]%P; if(i&1) v=(v+t)%P; else v=(v+P-t)%P; }
      pt[j]=v;
    }
    // g(lambda)=sum_j pt_j/(2j) lambda^j ; exp via f' = g' f : f_k = (1/k) sum_{j=1}^k j g_j f_{k-j}
    vector<u64> g(m+1,0),f(m+1,0); for(int j=1;j<=m;j++) g[j]=pt[j]*invs[2*j]%P;
    f[0]=1; for(int kk=1;kk<=m;kk++){ u64 v=0; for(int j=1;j<=kk;j++) v=(v+(u64)j*g[j]%P*f[kk-j])%P; f[kk]=v*invs[kk]%P; }
    u64 val=f[m]; if((m-s)&1) total=(total+P-val)%P; else total=(total+val)%P;
  }
  return total;
}
int main(int argc,char**argv){
  int n=atoi(argv[1]), mode=atoi(argv[2]);
  vector<array<int,2>> V; for(int i=0;i<n;i++) for(int j=0;j<=i;j++) V.push_back({i,j});
  int N=V.size();
  vector<vector<int>> adj(N,vector<int>(N,0));
  for(int a=0;a<N;a++) for(int b=0;b<N;b++) if(a!=b){
    auto [i1,j1]=V[a]; auto [i2,j2]=V[b];
    if(i1==i2||j1==j2||i1-j1==i2-j2) adj[a][b]=1; }
  // enumerate independent sets
  vector<vector<int>> indep; vector<int> cur;
  function<void(int)> rec=[&](int start){ indep.push_back(cur); for(int v=start;v<N;v++){ bool ok=true; for(int u:cur) if(adj[u][v]) {ok=false;break;} if(ok){cur.push_back(v); rec(v+1); cur.pop_back();} } };
  if(mode==0) rec(0); else indep.push_back({});
  fprintf(stderr,"N=%d independent sets used=%zu\n",N,indep.size());
  u64 primes[3]={2147483647ULL,2147483629ULL,2147483587ULL};
  vector<u64> res;
  for(int pi=0;pi<3;pi++){ P=primes[pi]; u64 tot=0;
    for(auto&U:indep){ if((N-U.size())&1) continue; vector<char> rm(N,0); for(int u:U) rm[u]=1;
      vector<int> keep; for(int v=0;v<N;v++) if(!rm[v]) keep.push_back(v);
      vector<vector<int>> A(keep.size(),vector<int>(keep.size()));
      for(size_t a=0;a<keep.size();a++) for(size_t b=0;b<keep.size();b++) A[a][b]=adj[keep[a]][keep[b]];
      tot=(tot+hafnian(A))%P; }
    res.push_back(tot); printf("mod %llu: %llu\n",(unsigned long long)P,(unsigned long long)tot); fflush(stdout); }
  // CRT on first two primes, verify with third
  unsigned __int128 p1=primes[0],p2=primes[1]; P=p2; u64 t=(res[1]+p2-res[0]%p2)%p2*inv(p1%p2)%p2;
  unsigned __int128 x=res[0]+p1*t; u64 chk=(u64)(x%primes[2]);
  string s; unsigned __int128 y=x; if(!y) s="0"; while(y){s+=char('0'+(int)(y%10)); y/=10;} reverse(s.begin(),s.end());
  printf("n=%d mode=%d CRT value=%s third-prime check %s\n",n,mode,s.c_str(), chk==res[2]?"OK":"MISMATCH");
}
