# Logbuch

**1.1.2027, Stufe A**
- Rechner: 4 Kerne, 15 GB Speicher, keine Grafikkarte. 1,7 Mio Zufallsspiele pro Sekunde und Kern.
- Spielkern (C++) und unabhaengige Zweitumsetzung (Rust, nur Regeltext): auf 200'000 Zufallsspielen in jedem erlaubten Zug und Punktestand gleich.
- Schummeltest: 218'160 Kartenentscheide und 12'120 Ansagen mit vertauschten verdeckten Karten, 0 Abweichungen.
- Messlatte 2 ("rechner:W:I:X"): W passende Verteilungen. Bis Karte X je Verteilung ein Suchbaum mit I zufaelligen Durchspielungen, ab Karte X exakt offen durchgerechnet. Grund: volle Haende exakt zu rechnen dauert Sekunden pro Verteilung.
- Masszahl ueberall: eigene Punkte minus Punkte der Gegner, pro Spiel, gleiche Karten zweimal mit vertauschten Parteien.

**Regelauslegungen (Max fragen)**
- Hat man nur noch Truempfe, darunter hoehere und tiefere als der liegende: man muss den hoeheren legen.
- Trumpf-Bauer als einziger Trumpf: gilt fuer die Hand im Moment, nicht fuer die Anfangshand.

**Kleine Entscheide**
- Farben werden fuer das Netz nur umbenannt (Trumpf zuerst). Das folgt aus den Regeln, alle Farben sind gleichwertig.
- Bekannt ist auch: wer untertrumpft, hat nur noch tiefere Truempfe (zwingend aus den Regeln).
