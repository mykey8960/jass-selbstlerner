PUNKTE=[[90112,-29.47,1.36],[344064,-4.85,1.21],[831488,0.61,1.24],[3802112,1.69,1.14],[9654272,5.0,1.11],[21553152,8.88,0.57],[32362480,9.22,0.56],[45510656,9.80,0.55],[48721920,11.29,0.56],[59470643,11.13,0.52]]
KOPF="""Die KI macht rund 11 Punkte pro Spiel mehr als die starke Messlatte, noch ohne Vorausdenken. Mit dem bisherigen Lernweg kommt sie kaum noch weiter, darum lernt die erste Gruppe jetzt auf einem neuen."""
STAND="""Stand: 2. Januar 2027, 08:10 Uhr. Die Zahlen sind vorläufig."""
ZAHLEN="""<div><b>651 Mio</b><span>Spiele haben alle Schüler zusammen gegen sich selbst gespielt</span></div>
<div><b>2</b><span>Gruppen lernen weiter, auf neun Rechnern. Die erste nutzt den neuen Lernweg</span></div>
<div><b>+11</b><span>Punkte pro Spiel mehr als die starke Messlatte, ohne Vorausdenken (± 0,5)</span></div>"""
KURVENTEXT="""<p>Die Kurve zeigt die KI ohne Vorausdenken: zuerst den ersten Versuch, dann den Durchschnitt der Schüler auf dem ersten Rechner. Danach folgt der Durchschnitt von je zwei starken Schülern. Der letzte Punkt ist die erste Gruppe allein: 11,1 Punkte (± 0,5).</p>
<p>Im direkten Vergleich schlägt die erste Gruppe ihren eigenen Stand von 3 Uhr nur noch um rund 0,2 Punkte pro Spiel. Die zweite Gruppe mit dem grösseren Netz hat 0,7 Punkte gewonnen, liegt aber noch 0,8 Punkte hinter der ersten.</p>
<p><b>Zwischenstand um 8 Uhr:</b> Die erste Gruppe schlägt auf dem neuen Lernweg ihren Stand von 7 Uhr um 0,2 Punkte pro Spiel (± 0,04). Die zweite Gruppe auf dem bisherigen Weg hat seit 5 Uhr 0,6 Punkte gewonnen (± 0,06) und liegt noch 0,5 Punkte hinter der ersten.</p>
<h3>Vorausdenken bringt noch einmal rund 4 Punkte</h3>
<p>Vor jeder Karte stellt sich die KI 100 mögliche Verteilungen vor und spielt sie in Gedanken zu Ende. Gemessen um Mitternacht: Ohne Vorausdenken lag der gemeinsame Schüler bei 9,4 Punkten (± 0,8), mit Vorausdenken bei 13,8 (± 1,3). Das ist mit neuen Karten bestätigt.</p>"""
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
FEHL="""<ul><li><b>Der neue Lernweg scheiterte zuerst.</b> In der ersten Fassung sollte der Schüler für jede Karte die Punkte schätzen, statt nur die beste zu wählen. Danach spielte er 3,3 Punkte pro Spiel schlechter (± 0,1). Die zweite, sanftere Fassung brachte im kurzen Test 0,1 Punkte (± 0,05), mit einem Zehntel der Rechenzeit der ersten Gruppe.</li>
<li><b>Zu festes Vorausdenken schadet.</b> In der ersten Fassung nahm die KI an, dass alle so spielen wie sie selbst. Gegen die Messlatte fiel ihr Vorsprung damit von 8,7 auf 1,3 Punkte (± 1,2). Seit sie vorsichtiger annimmt, hilft das Vorausdenken.</li>
<li><b>Gemeinsames Lernen mit grossen Schritten brachte nichts.</b> Erst mit viel kleineren Schritten hat es geholfen. Jetzt liegt der gemeinsame Schüler vor allen anderen.</li>
<li>Die Messlatte sollte jede Verteilung exakt durchrechnen. Bei vollen Händen dauert das mehrere Sekunden pro Verteilung. In den ersten vier Stichen spielt sie die Karten darum sehr oft durch und rechnet erst danach exakt.</li>
<li>Vier Lernvarianten sind angetreten. Die schwächste verlor gegen die beste mit 3,1 Punkten pro Spiel (± 0,2) und ist ausgeschieden.</li>
<li>Grössere Netze bringen bisher nur wenig. Mit gleich vielen Spielen sind sie leicht besser, dafür brauchen sie mehr Zeit pro Spiel.</li>
<li>Das zweite Lernverfahren (Deep Monte Carlo) ist ausgeschieden. Es verlor nach 18 Mio Spielen mit 1,6 Punkten pro Spiel (± 0,2) gegen Schüler 1, der nur 5 Mio gespielt hatte.</li></ul>"""
NAECHST="""<ul><li><b>Neuer Lernweg für die erste Gruppe:</b> Bisher probierte die KI Karten, die sie für schlecht hält, fast nie aus. Neu spielt sie an vielen Stellen jede erlaubte Karte einmal zu Ende und vergleicht die Punkte. Auch hier zählen nur die Endpunkte.</li>
<li>Die zweite Gruppe bleibt zum Vergleich beim bisherigen Weg. Die nächste Messung kommt gegen 9 Uhr.</li>
<li>Die zehn einzelnen Schüler bleiben auf ihrem letzten Stand stehen. Am Schluss zeigen sie, welche Gewohnheiten unabhängig voneinander entstanden sind.</li>
<li>Deine Jassregeln prüfe ich erst, wenn der beste Spieler feststeht.</li></ul>"""
FRAGEN="""<p>Im Moment keine. Deine zwei Regelfragen sind beantwortet: Beide Male ist die Regel richtig, mit der die KI schon lernt. Sie muss also nicht neu anfangen.</p>"""
