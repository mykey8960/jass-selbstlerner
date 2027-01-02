import datetime,zoneinfo
UHR=datetime.datetime.now(zoneinfo.ZoneInfo('Europe/Zurich')).strftime('%H:%M')
S1=next(ar('punkte_vergleich.txt','best/g1','fertig/s1'))
# Ansage: wie oft wird die Farbe Trumpf, je nach Laenge, Bauer und Nell (Nebenasse zusammengezaehlt)
AN={}
for l in open('messwerte/ansage_best.txt'):
    m=re.match(r'(Vorhand|Partner) (\d) Karten, (.+?) *, (.*?) +n= *(\d+) +([\d.]+)%',l)
    if m:
        k=(m[1],int(m[2]),m[3].strip());n,s=AN.get(k,(0,0));AN[k]=(n+int(m[5]),s+int(m[5])*float(m[6]))
def az(w,l,k):
    if (w,l,k) not in AN:return '–'
    n,s=AN[w,l,k];return str(round(s/n)) if n>=200 else '–'
def atab(w,t):
    return f'<h4 style="margin:18px 0 4px">{t}</h4><table class="tab"><tr><th>Trümpfe</th><th>Bauer und Nell</th><th>nur Bauer</th><th>nur Nell</th><th>keines</th></tr>'+''.join(f'<tr><td>{l if l<6 else "6 und mehr"}</td>'+''.join(f'<td>{az(w,l,k)}</td>' for k in ('Bauer+Nell','nur Bauer','nur Nell','keines'))+'</tr>' for l in (2,3,4,5,6))+'</table>'
RS=next(ar('regelspieler_punkte.txt','regel:','best/g1'));RR=next(ar('regelspieler_punkte.txt','regel:','rechner'));RZ=next(ar('regelspieler_punkte.txt','regel:','random'))
HEFTSP=f'<h3>Wie gut spielt man nur mit dem Heft?</h3><p>Ich habe einen Spieler gebaut, der nur nach diesem Heft ansagt und spielt. Wo keine Regel passt, nimmt er einfache Vorgaben, etwa: tiefe Karte aus der längsten Farbe.</p><table class="tab"><tr><th>Der Heft-Spieler gegen</th><th>Punkte pro Spiel</th><th>Spiele</th></tr>'+''.join(f'<tr><td>{t}</td><td>{paar(x[0],x[1])}</td><td>{tsd(2*x[2])}</td></tr>' for t,x in (('einen Spieler, der irgendeine erlaubte Karte legt',RZ),('den starken Rechner',RR),('die KI',RS)))+f'</table><p>Dem Heft fehlen also noch {n1(-RS[0]/2)} Punkte pro Spiel auf die KI. Die Ansage ist daran kaum schuld. Die Punkte gehen beim Spielen verloren, verteilt auf viele kleine Entscheide. Am meisten fehlt beim Zugeben in der verlangten Farbe, danach beim Ausspielen.</p>'
# Punkterechnung fuer die Ansage aus laeufe/*.ansage (Zeilen: Vorhand 7, geschoben 7)
AG=[[float(v) for v in l.split()] for l in open('messwerte/ansage_punkte.txt')]
_log=open('messwerte/ansage_punkte.log').read();ANG=re.findall(r'Tabelle ([\d.]+), KI ([\d.]+), gleich (\d+)%',_log) # Vorhand, geschoben
# Kleinste-Quadrate-Werte sind bis auf eine Konstante eindeutig: Grundwert zur Trumpftabelle schlagen
def hz(l,k):return str(round(AG[0][0]+AG[0][1+l*4+k]))
def ob(m,l):return str(round(AG[m][10+l]))
PUNKTETAB='<p>So lässt sich die Ansage am Tisch ausrechnen. Die Tabelle gibt für jede Farbe die Punkte an, die Deine Partei im Schnitt macht. Dazu kommen die Karten in den anderen Farben. Du nimmst, was am meisten ergibt.</p><table class="tab"><tr><th>Trümpfe</th><th>Bauer und Nell</th><th>nur Bauer</th><th>nur Nell</th><th>keines</th></tr>'+''.join(f'<tr><td>{l if l<6 else "6 und mehr"}</td>'+''.join(f'<td>{hz(l,k)}</td>' for k in (3,2,1,0))+'</tr>' for l in (2,3,4,5,6))+f'</table><p>Dazu für jede andere Farbe: Ass {n1(AG[0][30])} Punkte, Ass mit König {n1(AG[0][30]+AG[0][31])}, König ohne Ass, aber nicht allein {n1(AG[0][32])}, keine Karte der Farbe {n1(AG[0][33])}.</p><p><b>Obenabe und Undenufe:</b> Beginne bei {round(AG[4][0])} (Obenabe) oder {round(AG[5][0])} (Undenufe). Dann zählst Du für jede Farbe dazu, wie viele Karten Du von oben lückenlos hast, bei Undenufe von unten:</p><table class="tab"><tr><th>lückenlos</th><th>Obenabe</th><th>Undenufe</th></tr>'+''.join(f'<tr><td>{t}</td><td>{ob(4,l)}</td><td>{ob(5,l)}</td></tr>' for l,t in ((1,'1 (nur Ass oder Sechser)'),(2,'2'),(3,'3'),(4,'4')))+f'</table><p>Dazu kommen für jede Karte in einer solchen Farbe {n1(AG[4][23])} (Obenabe) oder {n1(AG[5][23])} (Undenufe). Hast Du den König ohne Ass oder die 7 ohne Sechser, aber nicht allein, sind es {n1(AG[4][21])} oder {n1(AG[5][21])}.</p><p><b>Schieben:</b> {round(AG[6][0])} Punkte, dazu {n1(AG[6][1])} für jedes Ass.</p><p>Diese Rechnung sagt als Vorhand in {ANG[0][2]} von 100 Händen dasselbe an wie die KI und verliert dabei nur {n1(float(ANG[0][1])-float(ANG[0][0]),1)} Punkte pro Spiel. Nach dem Schieben gelten etwas andere Werte.</p>'
ANSAGE=PUNKTETAB+'<h4 style="margin:24px 0 4px">Wann die KI eine Farbe zu Trumpf macht</h4><p>In so vielen von 100 Fällen wird eine Farbe Trumpf, je nachdem, wie viele Karten sie davon hat. Gezählt ist jede Farbe einzeln. Ein Strich heisst: zu selten für eine verlässliche Zahl. «Nach dem Schieben» ist mit beliebigen Händen gerechnet, nicht nur mit Spielen, in denen wirklich geschoben wurde.</p>'+atab('Vorhand','Als Vorhand')+atab('Partner','Nach dem Schieben')
WASNEU=UNT=''
U={}
for l in open('messwerte/unterschied.txt'):
    m=re.match(r'(.*?) +anders +([\d.]+)% \( *(\d+) von +(\d+)\) +pro Fall +([+-][\d.]+) ± ([\d.]+) +pro Spiel +([+-][\d.]+)',l)
    if m:U[m[1]]=tuple(float(x) for x in m.groups()[1:])
u=lambda k,i:U[k][i]
RA,_=regelmessung('messwerte/regeln_alt72.txt');RN,_=regelmessung('messwerte/regeln_neu84.txt');ALT=lambda k:round(RA[k][5]);NEU=lambda k:round(RN[k][5])
k1_='Ass anspielen (Nebenfarbe) | Ansager, keine Truempfe mehr draussen';k2_='Trumpf anspielen | Gegner (erstes Mal)'
WASNEU=f'<h3>Was sie in dieser Zeit anders macht</h3><p>Hat sie eine Wahl, legt sie in {round(u("B alle Karten",0))} von 100 Fällen eine andere Karte als 12 Mio Spiele früher. In den geprüften Lagen ist keine neue Regel dazugekommen, es sind Feinheiten. Der Gewinn verteilt sich auf viele kleine Stellen.</p><ul><li>Sind keine Trümpfe mehr draussen, spielt der Ansager häufiger das Ass an: {NEU(k1_)} statt {ALT(k1_)} von 100 Fällen.</li><li>Hat noch niemand Trumpf gezogen, spielt sie als Gegner etwas seltener Trumpf an: {NEU(k2_)} statt {ALT(k2_)} von 100 Fällen.</li><li>Am häufigsten entscheidet sie anders, wenn sie als Gegner im ersten Stich eine Karte wegwirft: in {round(u("D Gegner, Abwerfen, Stich 1",0))} von 100 Fällen. Punkte bringt das keine messbaren.</li><li>Die Ansage ist fast gleich geblieben: Nur bei {n1(u("A Ansage Vorhand",0))} von 100 Händen sagt die Vorhand etwas anderes.</li></ul>'
NAECHST='<p>Um 22 Uhr ist heute Schluss, dann steht der ganze Bericht hier.</p><ul><li><b>Seit 09:33 Uhr:</b> Die KI lernt auf einem neuen Weg. Sie spielt gegen sich selbst und rechnet an schwierigen Stellen 100 mögliche Kartenverteilungen durch. Was dabei besser abschneidet, merkt sie sich für das nächste Mal.</li><li><b>Gegen Mittag:</b> erster Vergleich des neuen Lernwegs mit dem bisherigen.</li><li><b>Am Nachmittag:</b> das Regelheft mit Kartenbildern und mehr Kapiteln. Dazu ein Spieler, der nur nach dem Heft spielt. So sieht man, was im Heft noch fehlt.</li><li><b>Gegen 18:30 Uhr:</b> Die beste KI wird nicht mehr verändert. Es folgen die Schlussmessung mit neuen Karten und der Vergleich mit Deinem Jass-Trainer.</li></ul>'
US=float(re.search(r'B alle Karten +anders +([\d.]+)%',open('messwerte/unterschied_s1.txt').read())[1])
