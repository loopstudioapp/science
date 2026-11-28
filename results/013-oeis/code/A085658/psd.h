/* exact test: is 2I + A positive semidefinite?  Symmetric fraction-free (Bareiss) elimination
   with diagonal pivoting. After eliminating pivots p_1..p_k the remaining block equals
   d_k * (Schur complement), d_k = product-ratio > 0, so signs are exact. PSD iff we never see a
   negative diagonal, and whenever all remaining diagonals are 0 the remaining block is 0.      */
static inline int psd_test(int n, long long M[16][16]){
    int alive[16]; for(int i=0;i<n;i++) alive[i]=1;
    long long prev=1;
    for(int step=0;step<n;step++){
        int p=-1;
        for(int i=0;i<n;i++) if(alive[i]){ if(M[i][i]<0) return 0; if(M[i][i]>0 && p<0) p=i; }
        if(p<0){ for(int i=0;i<n;i++) if(alive[i]) for(int j=0;j<n;j++) if(alive[j] && M[i][j]!=0) return 0; return 1; }
        alive[p]=0; long long piv=M[p][p];
        for(int i=0;i<n;i++) if(alive[i]) for(int j=i;j<n;j++) if(alive[j]){
            long long v=(piv*M[i][j]-M[i][p]*M[p][j]); /* exact division by prev (Bareiss) */
            v/=prev; M[i][j]=v; M[j][i]=v; }
        prev=piv;
    }
    return 1;
}
