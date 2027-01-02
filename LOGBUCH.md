# Logbuch

**1.1.2027, Stufe A**
- Rechner: 4 Kerne, 15 GB Speicher, keine Grafikkarte. 1,7 Mio Zufallsspiele pro Sekunde und Kern.
- Spielkern (C++) und unabhaengige Zweitumsetzung (Rust, nur Regeltext): auf 200'000 Zufallsspielen in jedem erlaubten Zug und Punktestand gleich.
- Schummeltest: 218'160 Kartenentscheide und 12'120 Ansagen mit vertauschten verdeckten Karten, 0 Abweichungen.
- Messlatte 2 ("rechner:W:I:X"): W passende Verteilungen. Bis Karte X je Verteilung ein Suchbaum mit I zufaelligen Durchspielungen, ab Karte X exakt offen durchgerechnet. Grund: volle Haende exakt zu rechnen dauert Sekunden pro Verteilung.
- Masszahl ueberall: eigene Punkte minus Punkte der Gegner, pro Spiel, gleiche Karten zweimal mit vertauschten Parteien.

**Regelauslegungen (beide am 2.1.2027 von Max bestaetigt)**
- Hat man nur noch Truempfe, darunter hoehere und tiefere als der liegende: man muss den hoeheren legen.
- Trumpf-Bauer als einziger Trumpf: gilt fuer die Hand im Moment, nicht fuer die Anfangshand.

**Kleine Entscheide**
- Farben werden fuer das Netz nur umbenannt (Trumpf zuerst). Das folgt aus den Regeln, alle Farben sind gleichwertig.
- Bekannt ist auch: wer untertrumpft, hat nur noch tiefere Truempfe (zwingend aus den Regeln).

**1.1.2027, Stufe B**
- Nach 90'000 Spielen (50 s, 1 Kern) schlaegt der DMC-Schueler den Zufallsspieler um 53,7 ± 0,7 Punkte pro Spiel.
- Vergleich nach je 25 Minuten auf 1 Kern (messwerte/stufeB.txt): PPO mit allwissendem Bewerter (lam 0,5) ist am staerksten. Es schlaegt dmc2k um 3,1 ± 0,2; dmc8k schlaegt dmc2k um 1,8 ± 0,2.
- Messlatte festgelegt auf rechner:100:200:16. Mehr Verteilungen helfen mehr als mehr Durchspielungen.
- GitHub ist nicht verbunden: 4 Schueler laufen vorerst auf diesem Rechner, bei null gestartet, je 1 Kern (schueler.txt). Nur eigene alte Staende als Zusatzgegner, damit die Schueler unabhaengig bleiben.

**1.1.2027, Stufe C**
- GitHub verbunden. Programm auf main, Netze alle 25 Minuten auf den Zweigen sicherung-NAME (je ein ueberschriebener Commit, damit das Repository klein bleibt). Ohne Adam-Zwischenwerte, die bauen sich nach einem Verlust neu auf.
- Untersessions u1 bis u4 gestartet (16:07 Schweizer Zeit), je ein Schueler auf 4 Kernen, verschiedene Netzgroessen (steuerung/). Anhalten mit Datei steuerung/STOPP auf main.
- Session-Nummern: u1 session_014PDoy5wXmF3gL1bHe28Fxe, u2 session_014PDoy6hKn3rrN99ztgJBLZ, u3 session_014PDoy3poeqsV37z14gpvyb, u4 session_014PDoy6VtgqdXcCf12No9GE
- Etappe 1 (90 min, 4 Schueler je 1 Kern): s1 bis s4 schlagen ppo50 um 3,3 bis 4,4 ± 0,2. Gegen die Messlatte +0,5 bis +2,6 ± 1,1, im Schnitt +1,7. s2 (groesseres Netz) gestoppt, der vierte Kern wird zum Messen gebraucht.
- Vorausdenken ("such:NETZ:W"): W Verteilungen passend zum bisherigen Spiel, Kandidaten mit dem eigenen Netz zu Ende spielen. Erster Test W=40: +8,3 ± 2,1 gegen dasselbe Netz. Wird mit neuen Karten wiederholt.
- Vorausdenken bestaetigt (neue Karten, s1 nach Etappe 1): W=40 +4,0 ± 0,9, W=100 +7,3 ± 1,1 gegen dasselbe Netz ohne Vorausdenken. Der erste Wert (+8,3) war zu hoch. Gegen die Messlatte mit W=40 kein messbarer Vorsprung: +0,4 ± 1,3.
- Gewinne sind nicht uebertragbar: wer A schlaegt, der B schlaegt, schlaegt B nicht um die Summe. Darum immer gegen mehrere Gegner messen.
- Etappe 2 (18:12): gegen die Messlatte s1 +6,3 ± 1,1, s3 +5,5 ± 1,2, s4 +3,2 ± 1,1. Liga aller sieben (messwerte/liga2.txt): u1 und u2 fuehren, rund 2 Punkte vor s1. Fremde Partner: u1 mit u2 spielt gleich gut wie u1 mit u1 (-0,0 ± 0,1).
- Die Zahl der Spiele zaehlt bisher mehr als die Netzgroesse. s4 (DMC) ausgeschieden. s1 und s3 mit je 2 Kernen weiter.
- u5 bis u8 dazu: andere Groessen und Einstellungen. u8 spielt von Anfang an auch mit fremden Partnern (pool-u8.txt), die uebrigen bleiben unabhaengig.
- Etappe 3 (19:55): Rangliste messwerte/rang_e3.txt. u2 (25 Mio Spiele) vor u1 (18 Mio). u2 schlaegt seinen Stand von 18:12 um 2,9 ± 0,2. s1, s3 gegen die Messlatte +6,4 ± 1,1.
- Mitteln von Staenden desselben Laufs (30 min Abstand): +0,27 ± 0,06 gegen den neuesten. Darum Gruppe g1 bis g4 (Rechner von u5 bis u8): Start von u1, alle 10 Minuten mitteln, mit fremden Mitspielern aus pool-g.txt. u1 laeuft allein weiter als Vergleich. u5 bis u8 bleiben mit ihrem letzten Stand auf ihren Zweigen.
- u1 und u2 gegen die Messlatte (je zwei getrennte Kartensaetze): +9,0 ± 0,6 und +8,7 ± 0,6.
- 20:07: Hauptrechner ist als g5 in der Gruppe. s1 und s3 angehalten bei 9,5 und 11,5 Mio Spielen, bleiben als unabhaengige Schueler fuer die Auswertung.
- Etappe 4 (22:00): Rangliste messwerte/runde_e4.txt. g1 bis g5 und u1 bei rund 27 Mio Spielen gleich stark: Mitteln mit gleicher Schrittgroesse bringt nichts gegenueber u1 allein. Darum Gruppe mit doppelter Schrittgroesse (lr 0.001 statt 0.0005 am Anfang). u2 schlaegt seinen Stand e3 um 1,0 +- 0,2.
- Gegen die Messlatte: u2 +9,7 +- 0,8, g5 +8,7 +- 0,8 (messwerte/etappe4.txt).
- Vorausdenken W=100 mit g5 gegen die Messlatte nur +0,8 +- 1,6 und +1,9 +- 1,8 (zwei Kartensaetze), also klar schlechter als ohne. Vermutung: Gewichte der Verteilungen setzen voraus, dass alle spielen wie das eigene Netz. Test mit GLAUBE=0 und 0.3 laeuft (Umgebungsvariable, Samen 404505 und 404606).
- Reserviert fuer die Schlussmessung: Samen 990001 (20'000 Verteilungen). Nie vorher benutzen.
- Vorausdenken mit g5 (W=100) gegen die Messlatte, messwerte/glaube.txt: GLAUBE=0.3 +14,7 +- 1,8 und +11,0 +- 2,0; GLAUBE=0 +11,5 +- 1,9 und +7,6 +- 2,1. Ohne Vorausdenken +8,7 +- 0,8. Also viel besser als GLAUBE=1. Muss mit neuen Karten bestaetigt werden (naechste Messung).
- 2.1.2027: Max laesst das Repository oeffentlich, bis das Projekt fertig ist. Am Schluss daran erinnern, es auf privat zu stellen.
- Etappe 5 (2.1., 00:15): Rangliste messwerte/runde_e5.txt. u1 und u2 vorn, schlagen ihren Stand e4 um 0,94 +- 0,13 und 0,68 +- 0,12. Gruppe trotz fuenf Rechnern rund 0,5 dahinter: groessere Schritte (lr 0.001) waren falsch. Jetzt kleine Schritte (lr rund 0.00015, lrhalb 15 Mio, lrmin 0.00003).
- u3 (Netz 512,512) ist je Spiel besser als u1: mit 26,3 Mio Spielen +0,60 +- 0,14 gegen u1 mit 26,7 Mio. Groessere Netze koennten also weiter kommen.
- Gegen die Messlatte (messwerte/etappe5.txt): g5 +9,4 +- 0,8, u2 +10,2 +- 0,8. Vorausdenken GLAUBE=0.3 W=100 mit g5 auf neuen Karten +13,7 +- 1,7 und +13,9 +- 1,9. Damit bestaetigt: der Endspieler denkt voraus.
- Etappe 6 (2.1., 02:55): messwerte/runde_e6.txt. Gruppe mit kleinen Schritten: g5 schlaegt seinen Stand e5 um 1,72 +- 0,14 und fuehrt mit rund 0,7 vor u1. Allein: u1 +0,50, u2 +0,36, u3 +0,49, u4 +0,70 gegen eigene e5-Staende. Gegen die Messlatte (ohne Vorausdenken): g5 +11,5, u1 +11,0, u3 +10,6, u2 +9,6 (je +- 0,8).
- u1 bis u4 eingefroren (unabhaengige Schueler fuer die Auswertung). Ihre vier Rechner bilden die zweite Gruppe h1 bis h4: groesseres Netz (512,512), Start von u3, gleiche kleine Schritte.
- Etappe 7 (2.1., 05:15): messwerte/runde_e7.txt. Gruppe g (Schnitt) nur noch rund +0,25 gegen ihren Stand e6, Gruppe h (groesseres Netz) +0,65 gegen u3 e6, liegt aber noch 0,8 hinter g. Gegen die Messlatte: g5 +11,1 +- 0,5, h1 +10,5 +- 0,5 (je zwei Kartensaetze).
- Der Lernweg laeuft aus. Neuer Versuch verf=alle auf dem Hauptrechner (g5 pausiert): an 35 % der Stellen wird jede erlaubte Karte mit dem eigenen Netz zu Ende gespielt und die Endpunkte verglichen. Grund: bisher probiert der Schueler Karten, die er fuer schlecht haelt, fast nie aus. Belohnung bleibt allein die Endpunktzahl.
- verf=alle, erste Fassung (Kartenwerte an Punktunterschiede angleichen), 55 min ab g1: -3,3 +- 0,1 gegen g1. Gescheitert: das Netz muss ploetzlich Punkte schaetzen statt nur die beste Karte zu waehlen. Zweite Fassung: Wahrscheinlichkeiten direkt in Richtung der Punktunterschiede schieben, mit boden=0 (a2) und boden=0.03 (a3).
- Zweite Fassung (31 min, je 2 Kerne, ab g1 e7): boden=0 +0,11 +- 0,05, boden=0.03 +0,06 +- 0,05. Klein, aber mit einem Zehntel der Rechenzeit etwa so viel wie die Gruppe g in 30 min. Darum wechselt die Gruppe g (fuenf Rechner) darauf; h bleibt zum Vergleich beim bisherigen Lernweg.
- 06:50: Gruppe g lernt neu mit verf=alle, lr 0.0001. g5 startet mit dem Stand a2. Vergleichsstand: laeufe/g1_vor.bin
- 2.1., 08:10: Max moechte die Seite auch unter mykey8960.github.io/jass-selbstlerner sehen. bau.py schreibt sie jetzt auch als index.html ins Hauptverzeichnis. Zwischenstand: g gegen g1_vor +0,23 +- 0,04 (70 min), h gegen e7 +0,58 +- 0,06, g gegen h +0,49 +- 0,07.
- 2.1., 08:20: Max will klare Regeln und eine Empfehlung zum Weiterrechnen. Neues Programm regeln (src/regeln.cpp), 55 Lagen, messwerte/regeln_*.txt (z1 = Gruppe g 08:00, zh = Gruppe h, u2, u4, s1). Mittelwerte mit den wirklich verteilten Karten (WELTEN=0). Kontrolle mit gedachten Verteilungen (WELTEN=64) gibt fast ueberall dieselbe Richtung, aber beim Bock-Anspielen und Farbe-Zurueckspielen bis 3 Punkte tiefer: die gedachten Verteilungen sind nicht ganz treffend. Vor dem Endbericht klaeren.
- s1 (9,5 Mio Spiele) hat dieselben Regeln wie der beste Stand, 2 von 55 Lagen mit anderem Vorzeichen (beide unter 1 Punkt). Empfehlung an Max: heute Mittag aufhoeren.
- Etappe 8 (2.1., 08:45): messwerte/runde_e8.txt, etappe8.txt. g gegen g1_vor +0,22 +- 0,04 (um 08:00 schon +0,23): kein Fortschritt mehr. h gegen h1 e7 +0,67 +- 0,05, liegt noch 0,46 +- 0,06 hinter g. Gegen den starken Rechner: g1 +11,4 +- 0,6, h1 +10,9 +- 0,6. Fuer g erste Messung ohne klaren Fortschritt. Schrittgroesse von g auf 0.00003 gesenkt.
- 2.1., 09:25: Neuer Auftrag von Max: eigene Punkte als Paar, letzte 10 Mio Spiele, Ziel eingrenzen, Regelheft mit Regelspieler, weiterlernen bis zur 48-Stunden-Grenze (3.1., 14:08 Schweizer Zeit), Seite neu ordnen. schnapp.sh behaelt alle 2 Mio Spiele einen Stand (Zweig staende).
- Lernen vom Vorausdenken: src/denk.cpp (verf=denk). W=100 Verteilungen an Stellen, wo der Schueler schwankt (beste Karte unter 97 %), sonst nur an jeder zehnten. Ziel: eigene Wahrscheinlichkeiten mal exp(Vorteil/1,5). Versuch mit Gruppe g, Vergleich: Gruppe h lernt wie bisher.
- angriff.sh: Angreifer, lernt nur gegen den eingefrorenen Stand.
- 09:33: Gruppe g lernt mit verf=denk. Vergleichsstand: laeufe/staende/g1_0082.bin (83,6 Mio Spiele)
- 2.1., 09:35: Max: spaetestens heute 22 Uhr ist Schluss, dann der ganze Bericht. Plan: besten Spieler gegen 18:30 einfrieren, danach Schlussmessung (Samen 990001), Trainer-Vergleich, Regelheft fertig, Gegenpruefung.
- Hellseher (sieht alle Karten, hell:NETZ) gegen g1: +41,0 +- 0,7 und +41,2 +- 0,7, also rund 99 zu 58.
- 09:50: Vorausdenken 100 gegen denselben Stand ohne: +7,14 +- 0,73 (82,1 zu 74,9). Der Posten «Ansager spielt im 2./3. Stich aus» aus der ersten Unterschied-Messung (+1,16) hat sich mit neuen Karten nicht bestaetigt (+0,39 +- 0,26), darum nicht auf der Seite.
- 09:55: Neue Seite (Abschnitt 1, 2 und Teile von 3 bis 6) nach Pruefung durch frischen Unteragenten: Zahlen stimmten, 20 Saetze praezisiert, fehlende Regel «Ansager zieht weiter Trumpf» ergaenzt.
- 09:55: heftsuche (Lagen und einfache Kartenwahlen, Baum mit 30 Regeln): erster Versuch verliert auf der Pruefhaelfte noch rund 12 Punkte pro Partei und Spiel gegen die KI. Kartenwahlen und Ansage verbessern.
- 10:15: Vorausdenken 300 Verteilungen gegen ohne: +9,08 +- 0,60 (83,0 zu 74,0, 867 Verteilungen). 1000 laeuft auf zwei Rechnern.
- Ansage-Rechnung (messwerte/ansage_punkte.*): 91 % gleich wie die KI, -0,39 +- 0,09 Punkte als Vorhand, -0,20 +- 0,12 nach dem Schieben.
- regeln hat jetzt eine Option fuer andere Mitspieler (5. Angabe).
- 10:25: Die 30 Regeln (regelvergleich.py): bei drei unabhaengigen Schuelern (u2, u3, u4) und mit fremden Mitspielern (u2) alle mit gleichem Vorzeichen und fast gleichen Punkten. h3 verlaesst die Gruppe und prueft das Zurueckspielen mit gedachten Verteilungen.
- 11:05: Angreifer an1 misslungen (-3,0, zu grosse Schritte 0,0003). Neuer Versuch mit angriff2.sh (feinerer Lernweg, Schritt 0,0001). Vorausdenken 1000 Verteilungen: +11,28±0,71 und +10,21±0,80.
- 11:15: Zurueckspielen geklaert (gl_03, gl_1): Mit scharfer Annahme ueber die verdeckten Karten (1,0) weichen gedachte und echte Verteilungen an vielen Stellen ab, mit vorsichtiger (0,3) kaum. Regel 13: gedacht +1,14±0,07, echt +1,57±0,14. Nicht mehr unsicher. Bock anspielen frueh: gleiches Vorzeichen in allen Messungen.
- Neuer Lernweg nach 95 Min: +0,10±0,03 Differenz gegen g1_0082. Bisheriger (h) in der gleichen Stunde +0,03±0,05. Puffer auf 600000 erhoeht.
- 11:30: Seite mit Regelheft (30 Regeln, Beispiele, Gegenprobe, Heft-Spieler 70,0:87,0 gegen KI, 75,2:81,8 gegen starken Rechner) nach Gegenpruefung durch frischen Unteragenten korrigiert und aktualisiert. Regeln 12, 20, 29 genauer gefasst, alles neu gemessen (regelmessung.sh, Samen 950200).
- Kontrolle 10:23 UTC: alles lebt (g1-g5, h1-h3 lernen vom Vorausdenken, h4 Angreifer an2).
- 11:35: Neuer Lernweg bringt dem besten Schueler +0,09 in 2 Std, der bisherige +0,13 bis +0,16 pro Stunde. Gruppe g zurueck auf den bisherigen Weg. Gruppe h bleibt bis ca. 12:15 UTC auf dem neuen (Vergleichsstand staende/h1_vor_denk.bin).
- 12:10: Signal beim Wegwerfen nachgewiesen (signal.cpp, messwerte/signal*.txt), neue Regel 12 (weggeworfene Farbe des Partners meiden, +4,0), alte Regel 12 raus. Einhaltung neu gezaehlt: nur Faelle mit Wahl zwischen den beiden Moeglichkeiten. Seite gebaut, noch nicht aktualisiert (Pruefung zusammen mit den Resultaten um 14:15).
- 13:25: Angreifer an2 (2 Std): +0,17±0,05 zweimal. Lernwege: h neu +0,21±0,04, g alt +0,04±0,03; beide laufen weiter. Hauptrechner stand 11:06-12:07 UTC still (Sitzung im Leerlauf), g5 danach vom Stand g1 neu gestartet. regeln mit Rechner am Tisch laeuft auf h4.
- 13:30: Seite aktualisiert nach zweiter Gegenpruefung (Regel 12 enger gefasst: +3,4; Zeichen-Messung ohne eigenen Bock: 18 statt 39 / 34 statt 45).
- 13:35: Neue Anweisung von Max: rechnen bis Sonntag 3.1., Schlussbericht mit Empfehlungen auf 08:00 CH (07:00 UTC). Einfrieren neu ca. 04:00 CH (03:00 UTC). Ersetzt 22 Uhr.
- 14:15: Mitteln ueber die Zeit bringt nichts (+0,00 / -0,03 +- 0,03). g1 +0,05 +- 0,04 und h1 +0,05 +- 0,02 in 1 Std, g1 gegen h1 +0,35 +- 0,06. Neuer Versuch: breiteres Netz, das am Anfang genau gleich spielt (breiter.py, Kontrolle 0,00 +- 0,00). Gruppe k (k1 k2 auf g3, g4): 1024,512; Gruppe m (m1 auf h4): 512,512. lr 0.00006. Ausgang g1_1310. Gruppe g neu g1 g2 g5.
- 15:15 (1410 UTC), je gegen 1310er-Stand, 1 Std: g1 +0,11 +- 0,04; k1 (erst 40 Min) -0,02 +- 0,05; m1 -0,04 +- 0,05; h1 gegen eigenen Stand -0,03 +- 0,03. Breitere Netze und h: noch kein Fortschritt, bis zur naechsten Kontrolle weiterlaufen lassen. Hauptrechner nach 2-Std-Grenze neu gestartet.
