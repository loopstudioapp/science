/* exact classification of 2I+A: 0 = not PSD, 1 = PSD singular, 2 = positive definite.
   Fraction-free symmetric elimination with diagonal pivoting, __int128 arithmetic. */
typedef __int128 i128;
static inline int psd_class(int n, const int A[16][16]){
    i128 M[16][16]; for(int i=0;i<n;i++) for(int j=0;j<n;j++) M[i][j]=(i==j)?2:A[i][j];
    int alive[16]; for(int i=0;i<n;i++) alive[i]=1; i128 prev=1;
    for(int step=0;step<n;step++){
        int p=-1;
        for(int i=0;i<n;i++) if(alive[i]){ if(M[i][i]<0) return 0; if(M[i][i]>0 && p<0) p=i; }
        if(p<0){ for(int i=0;i<n;i++) if(alive[i]) for(int j=0;j<n;j++) if(alive[j] && M[i][j]!=0) return 0; return 1; }
        alive[p]=0; i128 piv=M[p][p];
        for(int i=0;i<n;i++) if(alive[i]) for(int j=i;j<n;j++) if(alive[j]){
            i128 v=(piv*M[i][j]-M[i][p]*M[p][j])/prev; M[i][j]=v; M[j][i]=v; }
        prev=piv;
    }
    return 2;
}
static void p128(unsigned __int128 x){ char t[64];int k=0; if(!x)t[k++]='0'; while(x){t[k++]='0'+(int)(x%10);x/=10;} while(k) putchar(t[--k]); }
