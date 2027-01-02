# Regelheft. Jede Regel: (Schluessel in regeln_best*, tun?, Satz, Bedingungen, Ausnahme, unsicher?)
T='Trumpf anspielen | ';A='Ass anspielen (Nebenfarbe) | ';S='Mit Trumpf stechen, Gegner gewinnt | ';U='Partner mit Trumpf ueberstechen | ';B='Hoechste Karte einer Farbe (Bock) anspielen | ';Q='Schmieren (10er-Karte oder mehr geben), Partner gewinnt | '
H=[
([T+'Ansager erstes Mal mit 4 Truempfen',T+'Ansager erstes Mal mit 5 Truempfen',T+'Ansager erstes Mal mit 6+ Truempfen'],1,'Als Ansager mit 4 oder mehr Trümpfen zuerst Trumpf ziehen.','Du hast Trumpf gemacht, bist am Ausspielen, und noch niemand hat Trumpf gezogen.','Mit nur 1 oder 2 Trümpfen in der Hand nicht ziehen. Mit 3 Trümpfen zieht sie in '+str(round(R[T+'Ansager erstes Mal mit 3 Truempfen'][5]))+' von 100 Fällen.',0),
([T+'Partner des Ansagers (erstes Mal)'],1,'Auch der Partner des Ansagers zieht zuerst Trumpf.','Dein Partner hat Trumpf gemacht, Du bist am Ausspielen, und noch niemand hat Trumpf gezogen.','',0),
([T+'Partner des Ansagers (schon gezogen)'],0,'Als Partner des Ansagers kein zweites Mal Trumpf ziehen.','Dein Partner hat Trumpf gemacht, Trumpf wurde schon einmal gezogen, und es sind noch Trümpfe draussen.','',0),
([T+'Gegner (erstes Mal)',T+'Gegner (schon gezogen)'],0,'Als Gegner keinen Trumpf anspielen.','Die andere Partei hat Trumpf gemacht, Du bist am Ausspielen und hast Trumpf.','',0),
([A+'Ansager, Truempfe noch draussen'],0,'Als Ansager kein Nebenass anspielen, solange noch Trümpfe draussen sind.','Du hast Trumpf gemacht und bist am Ausspielen. Ein Trumpf, den Du nicht selbst hast, ist noch im Spiel.','',0),
([A+'Partner des Ansagers, Truempfe noch draussen'],0,'Als Partner des Ansagers auch nicht.','Gleiche Lage, aber Dein Partner hat Trumpf gemacht.','',0),
([A+'Ansager, keine Truempfe mehr draussen',A+'Partner des Ansagers, keine Truempfe mehr draussen'],1,'Sind keine Trümpfe mehr draussen, das Ass anspielen.','Deine Partei hat Trumpf gemacht, und die anderen haben keinen Trumpf mehr.','',0),
(['Ass wegwerfen, Gegner gewinnt | Trumpf'],0,'Im Trumpfspiel kein Ass wegwerfen, wenn der Gegner den Stich hat.','Du kannst nicht bekennen, und der Stich gehört im Moment dem Gegner.','',0),
([S+'10+ Punkte liegen',S+'10+ Punkte liegen, Letzter'],1,'Liegen 10 oder mehr Punkte, mit Trumpf stechen.','Du kannst nicht bekennen, der Gegner hat den Stich, und Du kannst stechen.','',0),
([S+'0-3 Punkte liegen',S+'0-3 Punkte liegen, Letzter'],0,'Liegen nur 0 bis 3 Punkte, nicht stechen.','Gleiche Lage, aber im Stich liegt fast nichts.','',0),
([k for k in R if k.startswith(U)],0,'Den Partner nicht mit Trumpf überstechen.','Du kannst nicht bekennen, und der Stich gehört im Moment dem Partner.','',0),
([Q+'Trumpf, ich bin Letzter'],1,'Schmieren, wenn der Partner den Stich hat und Du Letzter bist.','Trumpfspiel. Du kannst eine Karte mit 10 oder mehr Punkten geben, die nicht Bock ist.','Kommt nach Dir noch ein Gegner, bringt Schmieren im Schnitt nichts.',0),
([B+'Undenufe, Gegner',B+'Obenabe, Gegner'],1,'Bei Obenabe und Undenufe als Gegner den Bock anspielen.','Die andere Partei hat Obenabe oder Undenufe gemacht. Bock heisst: die höchste Karte, die in dieser Farbe noch im Spiel ist.','',1),
(['Ass wegwerfen, Gegner gewinnt | Undenufe','Ass wegwerfen, Gegner gewinnt | Obenabe'],0,'Bei Undenufe keinen Sechser, bei Obenabe kein Ass wegwerfen.','Du kannst nicht bekennen, und der Stich gehört im Moment dem Gegner.','',0),
(['Farbe des Partners zurueckspielen | Trumpfspiel'],1,'Die Farbe des Partners zurückspielen.','Trumpfspiel. Dein Partner hat vorher eine Nebenfarbe angespielt, und Du hast davon noch eine Karte.','',1),
(['Zu zweit die 7 auf den Sechser | Partner spielt aus'],0,'Undenufe: die 7 zu zweit nicht auf den Sechser des Partners legen.','Dein Partner spielt den Sechser aus. Du hast in dieser Farbe die 7 und genau eine weitere Karte.','Unter Menschen kann das anders sein, wenn die 7 als Zeichen abgemacht ist.',0)]
def zus(ks):
    n=sum(R[k][0] for k in ks);w=lambda i:sum(R[k][0]*R[k][i] for k in ks)/n
    return n,w(1),(sum((R[k][0]*R[k][2])**2 for k in ks))**.5/n,w(3),w(4),w(5)
L=[]
for ks,tun,satz,bed,aus,uns in H:
    n,m,se,b,s,k=zus(ks)
    if not tun:m=-m;b,s=s,b;k=100-k
    L.append((m*n/SP/2,n/SP/2,m,se,b,100-round(b)-round(s),s,k,satz,bed,aus,uns))
L.sort(key=lambda x:-x[0]*(0 if x[11] else 1)-(0 if not x[11] else x[0]/1000))
def haeufig(f):return f'{n1(f)}-mal pro Spiel' if f>=1 else f'{round(f*100)}-mal in 100 Spielen'
def regel(i,x):
    w,f,m,se,b,g,s,k,satz,bed,aus,uns=x
    grob='' if k>=80 else ' <span class="un">noch zu grob</span>'
    return f'<div class="regel"><h4>{i}. {satz}</h4>'+('<p><span class="un">unsicher</span></p>' if uns else '')+f'<p>{bed}</p>'+(f'<p><b>Ausnahme:</b> {aus}</p>' if aus else '')+f'<div class="fakt"><span>Bringt im Schnitt <b>{n1(m)} Punkte</b> (± {n1(se,2 if se<.1 else 1)})</span><span>Besser in <b>{round(b)}</b>, gleich in <b>{g}</b>, schlechter in <b>{round(s)}</b> von 100 Fällen</span><span>Die KI hält sich in <b>{round(k)} von 100</b> Fällen daran{grob}</span><span>Kommt für Deine Partei <b>{haeufig(f)}</b> vor</span></div></div>'
