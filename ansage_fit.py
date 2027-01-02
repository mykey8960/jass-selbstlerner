# ansage_fit.py EIN AUS : Punkte je Ansage aus einfachen Merkmalen schaetzen (kleinste Quadrate). Merkmale wie HeftP::mk in player.h. Zweite Haelfte zum Pruefen.
import sys,numpy as np
def mk(h,m):
    v=[0]*48;v[0]=1;pc=lambda x:bin(x).count('1')
    if m<4:
        t=h>>(9*m)&511;n=pc(t);v[1+min(n,6)*4+(2 if t>>5&1 else 0)+(t>>3&1)]=1
        for s in range(4):
            if s!=m:
                y=h>>(9*s)&511;v[30]+=y>>8&1;v[31]+=(y>>7&3)==3;v[32]+=(y>>7&1) and not (y>>8&1) and pc(y)>=2;v[33]+=y==0
    elif m<6:
        for s in range(4):
            y=h>>(9*s)&511;a=0
            while a<9 and ((y>>(8-a)&1) if m==4 else (y>>a&1)):a+=1
            v[10+min(a,5)]+=1;v[20]+=y>>2&1;zw=(y>>7&1) if m==4 else (y>>1&1);v[21]+=(not a) and bool(zw) and pc(y)>=2;v[22]+=(not a) and not zw
            if a:v[23]+=pc(y)
    else:
        for s in range(4):
            y=h>>(9*s)&511;v[1]+=y>>8&1;v[2]+=y&1;v[3]+=y>>5&1;v[4]+=y>>3&1
    return v
D=[l.split() for l in open(sys.argv[1]) if len(l.split()) in (9,10)];out=open(sys.argv[2],'w')
for ps in (0,1):
    d=[x for x in D if x[0]==str(ps) and len(x)==(9 if ps else 10)][:60000];n=len(d)*3//4;M=6 if ps else 7;H=[int(x[1],16) for x in d];Y=np.array([[float(v) for v in x[3:3+M]] for x in d]);ki=np.array([int(x[2]) for x in d])
    C=[];P=np.zeros((len(d),M));X={}
    for m in range(M):X[m]=np.array([mk(h,m) for h in H],float);AUS=([20,22,10] if m in(4,5) else [2,3,4] if m==6 else []);X[m][:,AUS]=0
    A=np.concatenate([X[m][:n] for m in range(4)]);b=np.concatenate([Y[:n,m] for m in range(4)]);I=1e-2*np.eye(48)
    cf=np.linalg.solve(A.T@A+I,A.T@b)
    for m in range(M):
        c=cf if m<4 else np.linalg.solve(X[m][:n].T@X[m][:n]+I,X[m][:n].T@Y[:n,m]);C.append(c);P[:,m]=X[m]@c
    w=P.argmax(1);i=np.arange(n,len(d));g=Y[i,w[i]].mean();k=Y[i,ki[i]].mean()
    print('nach dem Schieben' if ps else 'Vorhand',f'{len(i)} Haende: Tabelle {g:.2f}, KI {k:.2f}, gleich {100*(w[i]==ki[i]).mean():.0f}%, Fehler des Unterschieds {(Y[i,w[i]]-Y[i,ki[i]]).std()/len(i)**.5:.2f}')
    print(' Farbe:',{f'{a}':[round(cf[0]+cf[1+a*4+k]) for k in range(4)] for a in range(2,7)},'Nebenass %.1f, mit Koenig dazu %.1f, Koenig zu zweit %.1f, leere Farbe %.1f'%tuple(cf[30:34]))
    for m in (4,5)+((6,) if not ps else ()):print(' ',m,np.round(C[m],1)[[0,1,2,3,4,10,11,12,13,14,15,20,21,22,23]])
    for m in range(7):out.write(' '.join(f'{v:.4f}' for v in (C[m] if m<M else [0]*48))+'\n')
