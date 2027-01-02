# breiter.py EIN AUS [2,1] (Faktor je Schicht, 1 oder 2) : verdoppelt das Kartennetz in der Breite, ohne dass sich das Spiel aendert:
# jedes Neuron doppelt, sein Ausgang zufaellig auf die Zwillinge verteilt, damit sie sich auseinander entwickeln koennen
import sys,struct,numpy as np
b=open(sys.argv[1],'rb').read();p=17;rng=np.random.default_rng(7);F,O,L=struct.unpack_from('3i',b,p);H=list(struct.unpack_from(f'{L}i',b,p+12));q=p+12+4*L
S=[F]+H+[O];lay=[]
def nimm(n):
    global q
    a=np.frombuffer(b,np.float16,n,q).astype(np.float64);q+=2*n;return a
for l in range(L+1):lay.append([nimm(S[l]*S[l+1]).reshape(S[l],S[l+1]),nimm(S[l+1])])
K=[int(x) for x in sys.argv[3].split(',')] if len(sys.argv)>3 else [2]*L
for l in range(L):
    if K[l]==1:continue
    W,B=lay[l];a=rng.normal(.5,.4,S[l+1]);lay[l]=[np.concatenate([W,W],1),np.concatenate([B,B])]
    V,C=lay[l+1];lay[l+1]=[np.concatenate([V*a[:,None],V*(1-a[:,None])],0),C]
with open(sys.argv[2],'wb') as f:
    f.write(b[:17]+struct.pack('3i',F,O,L)+struct.pack(f'{L}i',*[h*k for h,k in zip(H,K)]))
    for W,B in lay:f.write(W.astype(np.float16).tobytes());f.write(B.astype(np.float16).tobytes())
    f.write(b[q:])
print('Masse',S,'->',[F]+[h*k for h,k in zip(H,K)]+[O])
