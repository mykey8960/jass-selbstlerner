# regelvergleich.py : die 30 Regeln bei unabhaengigen Schuelern und mit anderen Mitspielern -> messwerte/regelvergleich.json
import re,os,json
s=open('seite/inhalt.py').read();d={};exec(s[:s.index("R,SP=regel")],d);rm=d['regelmessung'];h=open('seite/heft.py').read();d['R'],d['SP']=rm('messwerte/regeln_best1.txt','messwerte/regeln_best2.txt','messwerte/regeln_best3.txt');exec(h[:h.index('L=[]')],d)
def T(*f):
  d['R'],_=rm(*f);o=[]
  for x in d['H']:
    try:n,m,se,*r,k=d['zus'](x[2]);o.append((m if x[1] else -m,se,k if x[1] else 100-k,n))
    except AssertionError:o.append((0,99,0,0))
  return o
Q={'KI':T('messwerte/regeln_best1.txt','messwerte/regeln_best2.txt','messwerte/regeln_best3.txt'),**{u:T(f'messwerte/regeln_fein_{u}.txt') for u in('u2','u3','u4')},'mit_u2':T('messwerte/regeln_mit_u2_1.txt','messwerte/regeln_mit_u2_2.txt')}
if os.path.exists('messwerte/regeln_mit_rechner.txt'):Q['mit_rechner']=T('messwerte/regeln_mit_rechner.txt')
json.dump(Q,open('messwerte/regelvergleich.json','w'))
for i,x in enumerate(d['H']):print(str(i+1).rjust(2),x[3][:50].ljust(50),' | '.join(f'{q[i][0]:5.1f}±{q[i][1]:.1f}/{q[i][2]:3.0f}%' for q in Q.values()))
