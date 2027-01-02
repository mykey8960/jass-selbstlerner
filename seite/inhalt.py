# Inhalte der Seite. Zahlen kommen wo moeglich direkt aus messwerte/, damit nichts abgeschrieben werden muss.
import re
def n1(v,s=1):return f'{v:.{s}f}'.replace('.',',').replace('-','−')
def paar(d,se):return f'<b>{n1(78.5+d/2)} zu {n1(78.5-d/2)}</b><small>± {n1(se/2,2 if se<.2 else 1)}</small>'
def ar(f,a,b=None):
    for l in open('messwerte/'+f):
        m=re.match(r'([+-][\d.]+) ± ([\d.]+) +\(N=(\d+).*A=(\S+) +B=(\S+)',l)
        if m and a in m[4] and (b is None or b in m[5]):yield float(m[1]),float(m[2]),int(m[3])
def mittel(xs):
    xs=list(xs);N=sum(x[2] for x in xs);return sum(x[0]*x[2] for x in xs)/N,sum((x[1]*x[2])**2 for x in xs)**.5/N,N
def tsd(n):return f'{n:,}'.replace(',',"'")
# Regeln: zwei Messungen mit verschiedenen Karten, zusammengelegt
def regelmessung(*fs):
    Q={};sp=0
    for f in fs:
        sp+=int(open(f).readline().split()[0])
        for l in open(f):
            m=re.match(r'(.*?) +n= *(\d+) +([+-][\d.]+) ± ([\d.]+) .*besser +(\d+)% schlechter +(\d+)% +KI macht es +(\d+)%(?: von +(\d+))?',l)
            if m:Q.setdefault(m[1],[]).append([float(x) for x in m.groups()[1:7]]+[float(m[8] or m[2])])
    R={}
    for k,v in Q.items():
        n=sum(x[0] for x in v);w=lambda i:sum(x[0]*x[i] for x in v)/n
        R[k]=(int(n),w(1),sum((x[0]*x[2])**2 for x in v)**.5/n,w(3),w(4),sum(x[6]*x[5] for x in v)/max(1,sum(x[6] for x in v)),sum(x[6] for x in v))
    return R,sp
R,SP=regelmessung('messwerte/regeln_best1.txt','messwerte/regeln_best2.txt','messwerte/regeln_best3.txt')
exec(open('seite/heft.py').read())
exec(open('seite/kapitel.py').read())
exec(open('seite/rest.py').read())
