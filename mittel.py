# mittel.py stand|bewerter AUSGABE EIGEN ANDERE... : Netze gleicher Bauart gewichtsweise mitteln (Kopf und Zaehler von EIGEN)
import sys,struct,os,numpy as np
art=sys.argv[1];KOPF,NETZE=(17,2) if art=='stand' else (0,1)
def lies(fn):
    b=open(fn,'rb').read();p=KOPF;teile=[]
    for _ in range(NETZE):
        F,O,L=struct.unpack_from('3i',b,p);H=struct.unpack_from(f'{L}i',b,p+12);h=12+4*L
        n=F*H[0]+H[0]
        for l in range(1,L+1):o=H[l] if l<L else O;n+=H[l-1]*o+o
        teile.append((b[p:p+h],np.frombuffer(b,np.float16,n,p+h).astype(np.float64)));p+=h+2*n
    assert len(b)-p==(0 if art=='stand' else 8);return b[:KOPF],teile,b[p:]
A=[lies(sys.argv[3])]
for f in sys.argv[4:]:
    try:
        a=lies(f)
        if all(x[0]==y[0] and np.isfinite(x[1]).all() for x,y in zip(a[1],A[0][1])):A.append(a)
        else:print('andere Bauart, ausgelassen:',f)
    except Exception as e:print('unlesbar, ausgelassen:',f,e)
with open(sys.argv[2]+'.tmp','wb') as f:
    f.write(A[0][0])
    for i in range(NETZE):f.write(A[0][1][i][0]);f.write(np.mean([a[1][i][1] for a in A],0).astype(np.float16).tobytes())
    f.write(A[0][2])
os.replace(sys.argv[2]+'.tmp',sys.argv[2]);print('gemittelt aus',len(A))
