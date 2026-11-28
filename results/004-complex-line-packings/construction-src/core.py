import numpy as np, scipy.sparse as sp
from scipy.optimize import linprog
def load_txt(f,d,n):
    a=np.array([float(s) for s in open(f).read().split()])
    U=(a[:d*n]+1j*a[d*n:]).reshape(n,d).T
    return U/np.linalg.norm(U,axis=0)
def write_txt(f,U):
    U=U/np.linalg.norm(U,axis=0)
    V=U.T  # n x d
    vals=list(V.real.ravel())+list(V.imag.ravel())
    with open(f,'w') as fh: fh.write('\n'.join(repr(float(x)) for x in vals)+'\n')
def coh(U):
    U=U/np.linalg.norm(U,axis=0); n=U.shape[1]
    return np.abs(U.conj().T@U)[np.triu_indices(n,1)].max()

def adam_batch(d,n,B,rng,U0=None,betas=(20,50,100,200,400,800,1600),iters=600,lr=0.01,noise=0.0):
    if U0 is None:
        U=rng.normal(size=(B,d,n))+1j*rng.normal(size=(B,d,n))
    else:
        U=U0[None]+noise*(rng.normal(size=(B,d,n))+1j*rng.normal(size=(B,d,n)))
    U/=np.linalg.norm(U,axis=1,keepdims=True)
    m=np.zeros_like(U); v=np.zeros(U.shape); b1,b2=0.9,0.999; k=0
    eye=np.eye(n,dtype=bool)
    for beta in betas:
        for it in range(iters):
            k+=1
            G=np.conj(np.transpose(U,(0,2,1)))@U
            A=G.real**2+G.imag**2; A[:,eye]=0
            mx=A.max(axis=(1,2),keepdims=True)
            W=np.exp(beta*(A-mx)); W[:,eye]=0
            W/=W.sum(axis=(1,2),keepdims=True)
            g=U@(W*G)
            g=g-U*np.real(np.sum(U.conj()*g,axis=1,keepdims=True))
            gn=g*(1.0/ (np.sqrt(mx)+1e-12))  # scale-free
            m=b1*m+(1-b1)*g; v=b2*v+(1-b2)*(g.real**2+g.imag**2)
            mh=m/(1-b1**k); vh=v/(1-b2**k)
            U=U-lr/(1+0.002*k)*mh/(np.sqrt(vh)+1e-12)
            U/=np.linalg.norm(U,axis=1,keepdims=True)
    G=np.abs(np.conj(np.transpose(U,(0,2,1)))@U); iu=np.triu_indices(n,1)
    c=G[:,iu[0],iu[1]].max(axis=1)
    return U,c

def slp(U,iters=300,r=0.02,tol=1e-13,verbose=False,margin_fac=3.0,tmax=60):
    import time as _t; _t0=_t.time()
    d,n=U.shape; U=U/np.linalg.norm(U,axis=0)
    iu,ju=np.triu_indices(n,1)
    def fvals(U):
        G=U.conj().T@U; return G,(np.abs(G)**2)[iu,ju]
    G,f=fvals(U); cur=f.max()
    N=2*d*n; hist=[]
    for it in range(iters):
        if _t.time()-_t0>tmax: break
        # gradient of f_ij wrt real/imag of u_i and u_j (at normalized point)
        g_all=G[iu,ju]
        gi_=2*(np.conj(g_all)[:,None]*U[:,ju].T - f[:,None]*U[:,iu].T)
        gj_=2*(g_all[:,None]*U[:,iu].T - f[:,None]*U[:,ju].T)
        l1=np.abs(gi_.real).sum(1)+np.abs(gi_.imag).sum(1)+np.abs(gj_.real).sum(1)+np.abs(gj_.imag).sum(1)
        act=np.nonzero(f+margin_fac*r*l1>=cur-1e-6*cur)[0]
        I=iu[act]; J=ju[act]; g=G[I,J]; fa=f[act]
        # Wirtinger d f/d conj(u_i) = G_ij u_j - f u_i ; real grad = 2*[Re,Im]
        gi=2*(np.conj(g)[:,None]*U[:,J].T - fa[:,None]*U[:,I].T)
        gj=2*(g[:,None]*U[:,I].T - fa[:,None]*U[:,J].T)
        m=len(act)
        rows=np.repeat(np.arange(m),4*d)
        def cols(idx,off): return (idx[:,None]*d+np.arange(d)[None,:]+off)
        C=np.concatenate([cols(I,0),cols(I,d*n),cols(J,0),cols(J,d*n)],axis=1).ravel()
        V=np.concatenate([gi.real,gi.imag,gj.real,gj.imag],axis=1).ravel()
        rows=np.concatenate([rows,np.arange(m)]); C=np.concatenate([C,np.full(m,N)]); V=np.concatenate([V,-np.ones(m)])
        A=sp.csr_matrix((V,(rows,C)),shape=(m,N+1))
        b=cur-fa  # f+g.dx<=cur+t  => g.dx - t <= cur - f  (t = change in max)
        c=np.zeros(N+1); c[N]=1
        bounds=[(-r,r)]*N+[(None,None)]
        res=linprog(c,A_ub=A,b_ub=b,bounds=bounds,method='highs')
        if res.status!=0:
            r*=0.5
            if r<1e-13: break
            continue
        dx=res.x[:N]
        Un=U+(dx[:d*n].reshape(n,d).T+1j*dx[d*n:].reshape(n,d).T)
        Un/=np.linalg.norm(Un,axis=0)
        Gn,fn=fvals(Un); new=fn.max()
        pred=-res.x[N]
        if new<cur:
            ratio=(cur-new)/max(pred,1e-300)
            U,G,f=Un,Gn,fn; 
            if verbose: print(it,np.sqrt(new),r,m,ratio,flush=True)
            hist.append(cur-new)
            if len(hist)>=6 and sum(hist[-6:])<tol*cur: cur=new; break
            cur=new
            if ratio>0.5: r=min(r*2,0.1)
        else:
            r*=0.3
            if r<1e-12: break
    return U,np.sqrt(cur)
