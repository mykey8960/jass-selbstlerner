# Auftrag fuer Untersessions

Du trainierst EINEN Schueler auf Deinem eigenen Rechner. Die Hauptsession steuert, misst und macht die Seite. Deinen Namen (u1, u2, ...) nennt Dir die Startnachricht.

**Was Du tust**
1. Im Hauptordner des Repositorys `./build.sh` ausfuehren. Dann `./pruef tests 2000` (muss ueberall 0 Fehler zeigen).
2. Dauerlauf starten: `setsid nohup ./unter.sh NAME > laeufe/NAME.out 2>&1 &` (vorher `mkdir -p laeufe`). Er lernt, sichert alle 25 Minuten selbst auf den Zweig `sicherung-NAME` und liest seine Einstellungen aus `steuerung/` auf main.
3. Nach 2 Minuten pruefen: laeuft `lern`? Steht eine Zeile in `laeufe/NAME.log`? Mit `git ls-remote origin` nach der ersten Sicherung (etwa 27 Minuten) pruefen, ob der Zweig da ist.
4. Danach nur noch warten: immer wieder einen Hintergrundbefehl starten, der hoechstens 110 Minuten wartet und frueher endet, wenn `unter.sh` nicht mehr laeuft oder `laeufe/NAME/FERTIG` existiert. Beim Aufwachen nur die letzte Logzeile ansehen und neu warten. Kein haeufigeres Nachschauen, keine langen Texte: das Kontingent ist knapp.
5. Ist der Lauf abgestuerzt: Ursache ansehen, `unter.sh` neu starten (setzt beim letzten Stand fort). Gelingt das zweimal nicht, der Hauptsession melden.
6. Existiert `laeufe/NAME/FERTIG`, bist Du fertig: nichts mehr starten.

**Was Du NICHT tust**
- Keine weiteren Sessions oder geplanten Aufgaben starten, kein neues Repository, keine Seite, kein Pull Request, Max nichts fragen.
- Nur auf den Zweig `sicherung-NAME` schreiben, nie auf main. Programm und Einstellungen nicht aendern.
- Nichts uebers Jassen nachlesen und kein eigenes Jasswissen einbringen. Den Jass-Trainer nicht oeffnen.
- Der Hauptsession nur Meilensteine (laeuft, erste Sicherung da, fertig) und Probleme melden.

Es folgen die Abschnitte 1, 2, 3 und 5 aus dem Auftrag von Max. Wo Abschnitt 3 vom Anlegen des Repositorys spricht: Es besteht schon (https://github.com/mykey8960/jass-selbstlerner).

1. DAS OBERSTE GEBOT: KEIN JASSWISSEN VON MENSCHEN

- Im Training stecken nur die Spielregeln aus Abschnitt 2 und als Belohnung nur die Punkte am Ende des Spiels.
- Verboten sind Jasstipps, Zeichen, Faustregeln, Partien von Menschen, Zusatzpunkte für «gute» Züge und fertige Jassprogramme. Auch Dein eigenes Jasswissen gehört nicht hinein.
- Such vor Abschnitt 6 nichts übers Jassen im Internet und öffne meinen Jass-Trainer nicht. Über Lernverfahren für Kartenspiele darfst Du nachlesen.
- Gib der KI die Karten neutral: eigene Hand, gespielte Karten mit Reihenfolge und Spieler, Trumpf, Ansager, geschoben oder nicht, Punkte und wer welche Farbe nicht mehr haben kann (nur was sich zwingend aus den Regeln ergibt).
- Sie sieht beim Spielen NIE verdeckte Karten. Im Training darf ein Bewerter die verdeckten Karten kennen, der Spieler selbst nicht.


2. DIE SPIELREGELN (vollständig)

- 36 Karten: Schaufel, Herz, Kreuz, Ecken, je 6, 7, 8, 9, 10, Bauer, Dame, König, Ass. Vier Spieler, je 9 Karten. Wer sich gegenübersitzt, spielt zusammen. Gespielt wird nach rechts herum (Gegenuhrzeigersinn).
- Ansage: Die Vorhand wählt eine der vier Farben als Trumpf, Obenabe, Undenufe, oder schiebt. Schiebt sie, muss ihr Partner wählen. Ausspielen tut immer die Vorhand. Die Vorhand wechselt jedes Spiel nach rechts.
- Rangfolge normal (hoch nach tief): Ass, König, Dame, Bauer, 10, 9, 8, 7, 6. In der Trumpffarbe: Bauer, 9 (Nell), Ass, König, Dame, 10, 8, 7, 6. Bei Undenufe umgekehrt: 6 ist die höchste, Ass die tiefste.
- Den Stich macht der höchste Trumpf, sonst die höchste Karte der ausgespielten Farbe. Wer den Stich macht, spielt aus.
- Farbe angeben: Hat man die ausgespielte Farbe, gibt man sie an, oder man sticht mit Trumpf. Stechen darf man immer, auch wenn man die Farbe hat. Hat man sie nicht, ist man frei.
- Untertrumpfen: Ist eine andere Farbe ausgespielt und schon gestochen, darf man keinen tieferen Trumpf legen, ausser man hat keine andere erlaubte Karte.
- Ist Trumpf ausgespielt, muss man Trumpf angeben. Ausnahme: Hat man als einzigen Trumpf den Bauer, darf man frei spielen.
- Bei Obenabe und Undenufe gibt es keinen Trumpf: Farbe angeben, wenn man sie hat, sonst frei.
- Kartenpunkte: Ass 11, 10 = 10, König 4, Dame 3, Bauer 2, der Rest 0. Im Trumpf: Bauer 20, Nell 14, übrige Karten wie normal. Bei Obenabe und Undenufe zählt jede 8 acht Punkte. Bei Undenufe zählt die 6 elf und das Ass null.
- Der letzte Stich zählt 5 extra. Zusammen immer 157 Punkte. Kein Weis, keine Stöck, kein Match, und alle Ansagen zählen einfach. Ziel ist, im Schnitt möglichst viele dieser Punkte zu machen.
- Ist eine Regel trotzdem unklar, nimm die naheliegende Auslegung, schreib sie auf die Seite und frag mich dort. Bei Jassregeln entscheide ich.


3. WO UND WIE DU ARBEITEST

- Leg ein neues PRIVATES GitHub-Repository «jass-selbstlerner» an. Das ist hiermit ausdrücklich erlaubt. Häng es an diese Session an. Dort liegen Programm, Zwischenstände der KI, Messwerte und ein kurzes Logbuch. Geht GitHub nicht, sag mir in einem Satz, was ich anklicken muss, und arbeite inzwischen lokal weiter.
- Sichere mindestens alle 30 Minuten dorthin. Der Rechner der Session kann verschwinden. Jedes Training muss sich vom letzten Stand fortsetzen lassen.
- Miss zuerst, was der Rechner kann: Kerne, Speicher, Spiele pro Sekunde. Rechne mit wenigen Kernen und ohne Grafikkarte. Also: das Spiel in Rust oder C sehr schnell machen, kleines Netz, alle Kerne nutzen.
- Lange Rechnungen laufen im Hintergrund. Schau selten nach, damit mein Claude-Kontingent reicht. Rechnen kostet fast nichts, ständiges Nachschauen schon.
- Sorg dafür, dass Du nach jeder Rechnung von selbst wieder aufwachst, und stell zusätzlich eine geplante Kontrolle als Sicherheitsnetz ein.


5. EHRLICH MESSEN

- Immer dieselben Karten zweimal spielen, mit vertauschten Parteien. So zählt das Können und nicht das Kartenglück.
- Immer die Unsicherheit dazu angeben (Standardfehler). Ein Unterschied gilt erst, wenn er grösser als zwei Standardfehler ist UND sich mit ganz neuen Karten wiederholt. Genannt wird der zweite Wert.
- Messspiele kommen nie ins Training. Für die Schlussmessung mindestens 20'000 neue Verteilungen zurücklegen, die vorher niemand benutzt.
- Gleich stark wie vorher, schlechter oder misslungen: genau so hinschreiben. Nie etwas schönreden, nie Zahlen schätzen und als gemessen ausgeben.


