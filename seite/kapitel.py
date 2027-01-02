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
ANSAGE='<h3>Wann sie eine Farbe zu Trumpf macht</h3><p>In so vielen von 100 Fällen wird eine Farbe Trumpf, je nachdem, wie viele Karten sie davon hat. Gezählt ist jede Farbe einzeln. Ein Strich heisst: zu selten für eine verlässliche Zahl. «Nach dem Schieben» ist mit beliebigen Händen gerechnet, nicht nur mit Spielen, in denen wirklich geschoben wurde.</p>'+atab('Vorhand','Als Vorhand')+atab('Partner','Nach dem Schieben')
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
