# A278614 / A278616: sums of all entries of the triples on level n of TRIP-Stern sequences
# (Amburg et al., arXiv:1509.05239): a_1=(1,1,1), a_{2m}=a_m F0, a_{2m+1}=a_m F1, F0=sigma A0 tau0, F1=sigma A1 tau1.
# Method 1 (sums_enum): explicit enumeration of all 2^n triples of level n.
# Method 2 (sums_matrix): S(n) = (1,1,1) (F0+F1)^n (1,1,1)^T  (Prop. 22 of the paper).
# Convention for the 3-cycles: fixed by requiring that the 20 known terms of A278616 are reproduced
# (with the other reading of the PDF's matrices, (e,13,132) does not reproduce A278616).
import sys
def mm(A,B): return [[sum(A[i][k]*B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
def vm(v,A): return [sum(v[k]*A[k][j] for k in range(3)) for j in range(3)]
A0=[[0,0,1],[1,0,0],[0,1,1]]; A1=[[1,0,1],[0,1,0],[0,0,1]]
P={'e':[[1,0,0],[0,1,0],[0,0,1]], '12':[[0,1,0],[1,0,0],[0,0,1]], '13':[[0,0,1],[0,1,0],[1,0,0]],
   '23':[[1,0,0],[0,0,1],[0,1,0]], '123':[[0,1,0],[0,0,1],[1,0,0]], '132':[[0,0,1],[1,0,0],[0,1,0]]}
def Fs(s,t0,t1): return mm(mm(P[s],A0),P[t0]), mm(mm(P[s],A1),P[t1])
def sums_matrix(s,t0,t1,N):
    F0,F1=Fs(s,t0,t1); F=[[F0[i][j]+F1[i][j] for j in range(3)] for i in range(3)]
    v=[1,1,1]; out=[]
    for n in range(N): out.append(sum(v)); v=vm(v,F)
    return out
def sums_enum(s,t0,t1,N):
    F0,F1=Fs(s,t0,t1); lev=[[1,1,1]]; out=[]
    for n in range(N):
        out.append(sum(map(sum,lev)))
        if n<N-1: lev=[vm(a,F) for a in lev for F in (F0,F1)]
    return out
known={'A278614':(('e','12','12'),[3,8,22,62,176,502,1434,4100,11726,33542,95952,274494,785266,2246484,6426742,18385646,52597744,150471910,430470890,1231493604]),
       'A278616':(('e','13','132'),[3,8,21,56,148,393,1041,2761,7318,19403,51436,136366,361513,958413,2540831,6735996,17857733,47342548,125509476,332737401])}
if __name__=='__main__':
    N=int(sys.argv[1]) if len(sys.argv)>1 else 40
    L=int(sys.argv[2]) if len(sys.argv)>2 else 22
    for a,(trip,k) in known.items():
        m=sums_matrix(*trip,N); e=sums_enum(*trip,L)
        print(a, trip, 'matrix reproduces known:', m[:len(k)]==k, '| enumeration of levels 0..%d agrees:'%(L-1), e==m[:L])
        print('  enumerated new levels:', e[len(k):])
        print('  new terms (matrix):', m[len(k):])
