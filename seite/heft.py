# Regelheft: Kapitel, Regeln, Zahlen aus messwerte/regeln_best*.txt (Muster = regulaerer Ausdruck auf die Lagen in src/lagen.h), Beispiele aus messwerte/beispiele.txt
import json,os
NF='Eine Nebenfarbe ist ausgespielt. ';BK='Bock heisst: die stärkste Karte, die in dieser Farbe noch im Spiel ist.'
# (Kapitel, tun?, Muster, Satz, Bedingung, Ausnahme, unsicher?)
H=[
('Trumpf ziehen',1,r'Trumpf anspielen \| Ansager erstes Mal mit ([345]|6\+) Truempfen','Als Ansager mit drei oder mehr Trümpfen zuerst Trumpf ziehen.','Du hast Trumpf gemacht und spielst aus. Noch niemand hat Trumpf gezogen, und die anderen haben noch Trümpfe.','Mit einem einzigen Trumpf nicht ziehen. Mit zwei ist es knapp, eher nicht.',0),
('Trumpf ziehen',1,r'F Womit ziehen \| nur Bauer:.*','Hast Du den Bauer ohne das Nell, mit dem Bauer beginnen.','Du hast Trumpf gemacht und ziehst zum ersten Mal Trumpf, in einem der ersten drei Stiche.','',0),
('Trumpf ziehen',1,r'Trumpf anspielen \| Partner des Ansagers \(erstes Mal\)','Hat der Partner Trumpf gemacht, auch Du zuerst Trumpf spielen.','Du spielst aus und hast Trumpf. Noch niemand hat Trumpf gezogen.','Mit genau zwei Trümpfen ist es knapp: Da zieht die KI in {p:F Partner zieht zuerst | mit 2 Truempfen} von 100 Fällen.',0),
('Trumpf ziehen',0,r'F Trumpf weiterziehen \| (Ansager|Partner), nur der Partner kann noch Trumpf haben','Nie weiter Trumpf ziehen, wenn nur noch der Partner Trumpf haben kann.','Deine Partei hat Trumpf gemacht. Beide Gegner konnten Trumpf nicht mehr bekennen, und der Bauer ist gespielt oder bei Dir.','',0),
('Trumpf ziehen',1,r'F Trumpf weiterziehen \| Ansager, 3 eigene, 2 draussen.*','Hast Du nach dem ersten Mal noch drei Trümpfe und sind zwei draussen, weiterziehen.','Du hast Trumpf gemacht, und ein Gegner kann noch Trumpf haben.','Sind noch drei draussen, ist es knapp.',0),
('Trumpf ziehen',0,r'F Trumpf weiterziehen \| Ansager, 1 eigene,.*','Den letzten eigenen Trumpf nicht anspielen.','Du hast Trumpf gemacht, und ein Gegner kann noch Trumpf haben.','',0),
('Trumpf ziehen',0,r'F Trumpf weiterziehen \| Partner mit 1 eigenen','Auch als Partner des Ansagers den letzten eigenen Trumpf nicht anspielen.','Dein Partner hat Trumpf gemacht. Trumpf wurde schon mindestens einmal gezogen, und ein Gegner kann noch Trumpf haben.','Mit zwei eigenen Trümpfen ist es gleich gut. Mit drei oder mehr zieht die KI in {p:F Trumpf weiterziehen | Partner mit 3+ eigenen} von 100 Fällen weiter.',0),
('Trumpf ziehen',0,r'Trumpf anspielen \| Gegner.*','Als Gegner keinen Trumpf anspielen.','Die andere Partei hat Trumpf gemacht, Du spielst aus und hast Trumpf.','',0),
('Nebenfarben anspielen',0,r'F Nebenbock anspielen \| (Ansager|Partner|Gegner), ein Gegner kann stechen, Stich 1 bis 3','In den ersten drei Stichen keinen Bock einer Nebenfarbe anspielen, wenn ein Gegner noch Trumpf haben kann.','Trumpfspiel, Du spielst aus. '+BK,'',0),
('Nebenfarben anspielen',1,r'F Nebenbock anspielen \| (Ansager|Partner|Gegner), (k?ein Gegner kann stechen, Stich 7 bis 9|kein Gegner kann stechen, Stich 4 bis 6)','Gegen Ende den Bock einer Nebenfarbe anspielen.','Trumpfspiel, Du spielst aus. Es sind die letzten drei Stiche, oder ab dem vierten Stich, wenn kein Gegner mehr Trumpf haben kann.','',0),
('Nebenfarben anspielen',0,r'F Einzelne Nebenkarte anspielen \| (Ansager|Gegner|Partner), hat Trumpf','Keine einzelne Nebenkarte anspielen.','Trumpfspiel, Du spielst aus und hast noch Trumpf. In einer Nebenfarbe hast Du genau eine Karte, die nicht Bock ist. Verglichen ist mit anderen Nebenkarten, die auch nicht Bock sind.','',0),
('Nebenfarben anspielen',1,r'F Weggeworfene Farbe des Partners meiden, ohne sichere.*','Die Farbe, die der Partner zuerst weggeworfen hat, nicht anspielen.','Gilt in allen Spielarten. Du spielst aus. Dein Partner konnte einmal eine Nebenfarbe nicht bekennen und hat eine andere Nebenkarte abgeworfen. Verglichen sind nur Karten, die noch geschlagen werden können.','Bei Obenabe und Undenufe bringt es viel, im Trumpfspiel wenig. Hast Du in dieser Farbe den Bock, bringt die Regel fast nichts, diese Fälle sind nicht mitgezählt.',0),
('Nebenfarben anspielen',1,r'Farbe des Partners zurueckspielen \| Trumpfspiel','Die Farbe des Partners zurückspielen.','Trumpfspiel. Dein Partner hat vorher eine Nebenfarbe angespielt, und Du hast davon noch eine Karte. Verglichen ist mit anderen Nebenfarben.','',0),
('Stechen, schmieren, zugeben',0,r'Partner mit Trumpf ueberstechen.*','Den Partner nicht mit Trumpf überstechen.',NF+'Du kannst nicht bekennen, und der Stich gehört im Moment dem Partner.','',0),
('Stechen, schmieren, zugeben',1,r'Mit Trumpf stechen, Gegner gewinnt \| 10\+.*','Liegen 10 oder mehr Punkte, stechen.',NF+'Du kannst nicht bekennen, und der Gegner hat den Stich.','',0),
('Stechen, schmieren, zugeben',0,r'Mit Trumpf stechen, Gegner gewinnt \| 0-3.*','Liegen nur 0 bis 3 Punkte, nicht stechen.',NF+'Du kannst nicht bekennen, und der Gegner hat den Stich.','',0),
('Stechen, schmieren, zugeben',1,r'F Schmieren, Partner hat den Stich (sicher \| Trumpf, (Dritter|Letzter)|nicht sicher \| Trumpf, Letzter)','Schmieren, wenn der Stich dem Partner sicher ist.',NF+'Du kannst nicht bekennen und hast einen Zehner, der nicht Bock ist. Sicher heisst: Du bist Letzter, oder der Partner hat den Stich mit Trumpf oder mit dem Bock.','',0),
('Stechen, schmieren, zugeben',0,r'F Schmieren, Partner hat den Stich nicht sicher \| Trumpf, Dritter','Nicht schmieren, wenn der Gegner den Partner noch überbieten kann.',NF+'Du bist Dritter und kannst nicht bekennen. In der Farbe ist noch eine höhere Karte im Spiel.','',0),
('Stechen, schmieren, zugeben',1,r'F Partner zieht Trumpf: teuren Trumpf geben \| Partner, Dritter','Zieht der Ansager Trumpf, ihm als Partner den teuren Trumpf geben.','Dein Partner hat Trumpf gemacht, spielt Trumpf und hat den Stich. Du kannst zwischen Ass oder Zehner und einem billigen Trumpf wählen.','',0),
('Stechen, schmieren, zugeben',1,r'F Mit einer mittleren Karte uebernehmen, die nicht Bock ist \| Trumpf, (Dritter|Letzter)','Als Dritter oder Letzter übernehmen, auch ohne Bock.',NF+'Der Gegner hat den Stich, und Du kannst ihn mit einer Karte derselben Farbe nehmen, die nicht Bock ist.','Als Zweiter tut die KI das nur in etwa der Hälfte der Fälle. Bei Obenabe und Undenufe bringt es als Dritter oder Letzter noch mehr.',0),
('Wegwerfen',0,r'Ass wegwerfen, Gegner gewinnt \| Trumpf','Kein Ass wegwerfen, wenn der Gegner den Stich hat.','Trumpfspiel. '+NF+'Du kannst nicht bekennen. Verglichen ist mit anderen Nebenkarten, nicht mit dem Stechen.','',0),
('Wegwerfen',1,r'F Keinen Zehner \(.*Gegner hat den Stich \| Trumpf','Auch keinen Zehner wegwerfen, wenn der Gegner den Stich hat.','Gleiche Lage wie beim Ass: Trumpfspiel, Du kannst nicht bekennen.','',0),
('Wegwerfen',1,r'F Wegwerfen aus einer Farbe ohne eigenen Bock.*Trumpf, (Partner|Gegner) hat den Stich','Lieber aus einer Farbe wegwerfen, in der Du keinen Bock hast.','Trumpfspiel. '+NF+'Du kannst nicht bekennen. In einer anderen Nebenfarbe hast Du den Bock und weitere Karten.','',0),
('Obenabe und Undenufe',1,r'F (Obenabe|Undenufe): Bock anspielen \| (Ansager|Partner|Gegner), Stich (4 bis 6|7 bis 9)','Ab dem vierten Stich die Böcke anspielen.','Du spielst aus. Bei Undenufe ist der Bock die tiefste Karte, die in der Farbe noch im Spiel ist.','',0),
('Obenabe und Undenufe',0,r'F (Obenabe|Undenufe): Bock anspielen \| Partner, Stich 1 bis 3','Als Partner des Ansagers in den ersten drei Stichen mit dem Bock noch warten.','Dein Partner hat Obenabe oder Undenufe angesagt, und Du spielst aus.','',0),
('Obenabe und Undenufe',1,r'F (Obenabe|Undenufe): ohne Bock die laengste Farbe anspielen \| Partner','Hast Du als Partner keinen Bock, die längste Farbe anspielen.','Dein Partner hat Obenabe oder Undenufe angesagt, und Du spielst aus.','',0),
('Obenabe und Undenufe',0,r'Ass wegwerfen, Gegner gewinnt \| (Undenufe|Obenabe)','Bei Undenufe keinen Sechser, bei Obenabe kein Ass wegwerfen.','Du kannst nicht bekennen, und der Stich gehört dem Gegner.','',0),
('Obenabe und Undenufe',0,r'F Bock der verlangten Farbe zugeben \| (Undenufe|Obenabe), Letzter, Partner hat den Stich','Als Letzter den Bock behalten, wenn der Partner den Stich schon hat.','Du kannst bekennen und könntest auch eine andere Karte derselben Farbe geben.','',0),
('Obenabe und Undenufe',1,r'F Zu zweit: weder .* \| (Undenufe|Obenabe), Gegner hat den Stich','Eine 7 (Undenufe) oder einen König (Obenabe) zu zweit nicht blosslegen.','Der Gegner hat den Stich, Du kannst nicht bekennen. Zu zweit heisst: Du hast in der Farbe genau diese und noch eine Karte. Wirf die andere nicht weg, nimm eine andere Farbe.','',0),
('Die letzten drei Stiche',1,r'F Ende \| Stich [78], Bock zuerst statt spaeter \| ohne Trumpf','Bei Obenabe und Undenufe im siebten und achten Stich zuerst den Bock.','Du spielst aus und hast einen Bock und eine andere Karte.','',0)]
def zus(muster):
    ks=[k for k in R if re.fullmatch(muster,k)];assert ks,muster
    n=sum(R[k][0] for k in ks);w=lambda i:sum(R[k][0]*R[k][i] for k in ks)/n
    return n,w(1),sum((R[k][0]*R[k][2])**2 for k in ks)**.5/n,w(3),w(4),sum(R[k][6]*R[k][5] for k in ks)/max(1,sum(R[k][6] for k in ks))
L=[]
for kap,tun,mu,satz,bed,aus,uns in H:
    n,m,se,b,s,k=zus(mu)
    if not tun:m=-m;b,s=s,b;k=100-k
    aus=re.sub(r'\{p:(.*?)\}',lambda x:str(round(R[x[1]][5])),aus)
    L.append(dict(w=m*n/SP/2,f=n/SP/2,m=m,se=se,b=round(b),g=100-round(b)-round(s),s=round(s),k=k,satz=satz,bed=bed,aus=aus,uns=uns,kap=kap))
BSP=[json.loads(l) for l in open('messwerte/beispiele.txt')] if os.path.exists('messwerte/beispiele.txt') else []
FN=['Schaufel','Herz','Kreuz','Ecken'];KN=['6','7','8','9','10','Bauer','Dame','König','Ass'];FK='SHKE'
def kk(c,x=''):return FK[c//9]+KN[c%9]+x
def kname(c):return FN[c//9]+'-'+KN[c%9]
def sortiert(h,a):return sorted(h,key=lambda c:(c//9!=a,c//9,-(c%9)))
def beispiel(j):
    if 'fehlt' in j:return ''
    a=j['ansage'];an=(FN[a]+' ist Trumpf') if a<4 else 'Es gilt '+('Obenabe' if a==4 else 'Undenufe')
    wer={0:'Du hast angesagt',2:'Dein Partner hat angesagt'}.get(j['rolle'],'Ein Gegner hat angesagt')
    nn=lambda q:{1:'Gegner rechts',2:'Partner',3:'Gegner links',0:'Du'}[(q-j['ich'])%4]
    V=j['verlauf'];t=len(V)%4;tisch=V[len(V)-t:] if t else [];weg=[c for _,c in V[:len(V)-t]]
    o=f'<p>{an}. {wer}. Es ist der {j["stich"]}. Stich, '+('Du spielst aus' if not t else f'auf dem Tisch liegt schon etwas')+'.</p>'
    if tisch:o+='<p class="kl">Auf dem Tisch</p><div class="hand tisch">'+''.join(f'<div class="kw"><span>{nn(q)}</span><div class="hand" data-k="{kk(c)}"></div></div>' for q,c in tisch)+'</div>'
    o+='<p class="kl">Deine Karten</p><div class="hand" data-k="'+','.join(kk(c,'!' if c==j['karte'] else '') for c in sortiert(j['hand'],a))+'"></div>'
    if weg:
        o+='<p class="kl">Schon gespielt</p><p class="weg">'+' · '.join(FN[f]+' '+', '.join(KN[c%9] for c in sorted([c for c in weg if c//9==f],key=lambda c:-(c%9))) for f in range(4) if any(c//9==f for c in weg))+'</p>'
    return o+f'<p>Die KI legt <b>{kname(j["karte"])}</b> und darf damit im Schnitt {n1(j["punkte"])} Punkte erwarten. Mit {kname(j["statt"])} wären es {n1(j["punkte_statt"])}.</p>'
for x,j in zip(L,BSP):x['bsp']=j
VG=json.load(open('messwerte/regelvergleich.json'))
for i,x in enumerate(L):
    x['alle']=all(VG[u][i][0]>2*VG[u][i][1] and abs(VG[u][i][2]-VG['KI'][i][2])<=10 for u in('u2','u3','u4'));x['mit']=VG['mit_u2'][i];x['re']=VG['mit_rechner'][i];x['nurki']=x['re'][1]<9 and x['re'][0]<2*x['re'][1]
def haeufig(f):return f'{n1(f)}-mal pro Spiel' if f>=1 else 'etwa einmal in 100 Spielen' if f<.015 else f'{round(f*100)}-mal in 100 Spielen'
def regel(i,x):
    grob='' if round(x['k'])>=80 else ' <span class="un">mit Ausnahmen</span>'
    o=f'<div class="regel"><h4>{i}. {x["satz"]}</h4>'+('<p><span class="un">unsicher</span></p>' if x['uns'] else '<p><span class="un">mit dem starken Rechner nicht belegt</span></p>' if x['nurki'] else '')+f'<p>{x["bed"]}</p>'+(f'<p><b>Ausnahme:</b> {x["aus"]}</p>' if x['aus'] else '')
    o+=f'<div class="fakt"><span>Bringt im Schnitt <b>{n1(x["m"])} Punkte</b> (± {n1(x["se"],2 if x["se"]<.1 else 1)})</span><span>Besser in <b>{x["b"]}</b>, gleich in <b>{x["g"]}</b>, schlechter in <b>{x["s"]}</b> von 100 Fällen</span><span>Die KI hält sich in <b>{round(x["k"])} von 100</b> Fällen daran{grob}</span></div>'
    z=f'<div class="fakt"><span>Kommt für Deine Partei <b>{haeufig(x["f"])}</b> vor</span><span>Mit einem anderen Schüler auf den drei anderen Plätzen: <b>{n1(x["mit"][0])} Punkte</b> (± {n1(x["mit"][1],2 if x["mit"][1]<.1 else 1)})</span>'+(f'<span>Mit dem starken Rechner auf den drei anderen Plätzen: <b>{n1(x["re"][0])} Punkte</b> (± {n1(x["re"][1])})</span>' if x['re'][1]<9 else '<span>Mit dem starken Rechner noch nicht gemessen</span>')+('<span>Alle verglichenen Schüler machen es gleich</span>' if x['alle'] else '<span>Nicht bei allen verglichenen Schülern klar belegt</span>')+'</div>'
    b=beispiel(x['bsp']) if x.get('bsp') else ''
    return o+f'<details><summary>{"Beispiel und Gegenprobe" if b else "Gegenprobe"}</summary>{b}{z}</details>'+'</div>'
