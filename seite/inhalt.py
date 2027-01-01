PUNKTE=[[90112,-29.47,1.36],[344064,-4.85,1.21],[831488,0.61,1.24],[3802112,1.69,1.14],[9654272,5.0,1.11],[21553152,8.88,0.57]]
KOPF="""Die KI macht jetzt rund 9 Punkte pro Spiel mehr als die starke Messlatte. Mit jeder Stunde Üben wird sie noch besser, ein Ende ist nicht in Sicht."""
STAND="""Stand: 1. Januar 2027, 20:10 Uhr. Die Zahlen sind vorläufig."""
ZAHLEN="""<div><b>141 Mio</b><span>Spiele haben alle Schüler zusammen gegen sich selbst gespielt</span></div>
<div><b>5</b><span>Schüler lernen jetzt auf neun Rechnern, fünf Rechner davon gemeinsam an einem</span></div>
<div><b>+9</b><span>Punkte pro Spiel mehr als die starke Messlatte (± 0,6)</span></div>"""
KURVENTEXT="""<p>Die Punkte zeigen den jeweiligen Stand: zuerst den ersten Versuch, dann den Durchschnitt der Schüler auf dem ersten Rechner, zuletzt den Durchschnitt der beiden stärksten, u1 und u2. Diese zwei liegen einzeln bei 9,0 und 8,7 Punkten, der Unterschied kann Zufall sein.</p>
<p>Der Fortschritt ist echt: u2 schlägt seinen eigenen Stand von eineinhalb Stunden vorher um 2,9 Punkte pro Spiel (± 0,2).</p>"""
ERKENNTNISSE="""<h3>Ohne den Trumpf-Bauer sagt sie vierblättrig nicht an</h3>
<p>So oft wählt die Vorhand eine Farbe mit genau vier Karten als Trumpf. Gezeigt ist der Durchschnitt von sechs Schülern, die unabhängig voneinander bei null begonnen haben. Sie weichen höchstens 2 von 100 davon ab. Gemessen an 100'000 Händen.</p>
<div class="bal" data-max="100" data-e="%" data-w="Bauer und Nell=98.6;Nur Bauer=88.4;Nur Nell=1.6;Keines von beiden=0"></div>
<p>Muss der Partner nach dem Schieben wählen, ist es anders: Dann nimmt er die vierblättrige Farbe mit Nell ohne Bauer in 59 bis 64 von 100 Fällen.</p>
<h3 style="margin-top:36px">Sie schiebt mehr als jedes zweite Mal</h3>
<p>Die Vorhand schiebt je nach Schüler in 56 bis 60 von 100 Spielen. Obenabe sagt sie fast nie selbst an (1 von 100), Undenufe in 6 bis 8 von 100.</p>
<div class="zwei" style="margin-top:26px"><div><h3>Diese Hand schiebt sie</h3><div class="hand" data-k="SAss,S6,HAss,HKönig,H8,H6,KKönig,K7,E7"></div>
<p>So viele eigene Punkte erwartet sie je Ansage:</p><div class="bal" data-max="157" data-w="Schieben=116;Obenabe=111;Undenufe=104;Herz=99;Schaufel=77;Kreuz=73;Ecken=58"></div></div>
<div><h3>Hier macht sie Schaufel</h3><div class="hand" data-k="SAss,SBauer,S9,KBauer,K10,EAss,EDame,E10,E8"></div>
<p>So viele eigene Punkte erwartet sie je Ansage:</p><div class="bal" data-max="157" data-w="Schaufel=123;Schieben=105;Ecken=99;Obenabe=97;Kreuz=94;Undenufe=53;Herz=50"></div></div></div>
<p>Die erwarteten Punkte sind die eigene Schätzung eines der beiden stärksten Schüler. Drei Karten mit Bauer, Nell und Ass genügen ihr also.</p>
<h3 style="margin-top:36px">Fremde Partner verstehen sich fast sofort</h3>
<p>Die beiden stärksten Schüler sind sich nie begegnet. Als Partner spielen sie gleich gut wie ein eingespieltes Paar (Unterschied 0,0 ± 0,1 Punkte pro Spiel). Die KI hat also keine Geheimsprache gelernt. Das ist wichtig, damit ihre Erkenntnisse auch Dir etwas nützen.</p>"""
FEHL="""<ul><li>Die Messlatte sollte jede Verteilung exakt durchrechnen. Bei vollen Händen dauert das mehrere Sekunden pro Verteilung. In den ersten vier Stichen spielt sie die Karten darum sehr oft durch und rechnet erst danach exakt.</li>
<li>Vier Lernvarianten sind angetreten. Die schwächste verlor gegen die beste mit 3,1 Punkten pro Spiel (± 0,2) und ist ausgeschieden.</li>
<li>Grössere Netze bringen bisher nur wenig. Mit gleich vielen Spielen sind sie leicht besser, dafür brauchen sie mehr Zeit pro Spiel.</li>
<li>Das zweite Lernverfahren (Deep Monte Carlo) ist ausgeschieden. Es verlor nach 18 Mio Spielen mit 1,6 Punkten pro Spiel (± 0,2) gegen Schüler 1, der nur 5 Mio gespielt hatte.</li></ul>"""
NAECHST="""<ul><li>Fünf Rechner lernen jetzt gemeinsam an einem Schüler und gleichen sich alle zehn Minuten ab. Er übt auch mit fremden Partnern. So sollte er schneller stark werden.</li>
<li>Vier Schüler lernen weiter allein. So sehe ich, ob das gemeinsame Lernen wirklich mehr bringt.</li>
<li>Die Rechner arbeiten die Nacht durch. Die nächste Messung kommt gegen 22 Uhr.</li>
<li>Deine Jassregeln prüfe ich erst, wenn der beste Spieler feststeht.</li></ul>"""
FRAGEN="""<ol><li>Eine andere Farbe ist ausgespielt und schon gestochen. Du hast nur noch Trümpfe, höhere und tiefere als der im Stich. Musst Du den höheren legen? Die KI lernt im Moment: ja.</li>
<li>Der Trumpf-Bauer ist der letzte Trumpf in Deiner Hand, am Anfang hattest Du aber mehr. Darfst Du ihn behalten, wenn Trumpf ausgespielt wird? Die KI lernt im Moment: ja.</li></ol><p>Antworte einfach im Chat.</p>"""
