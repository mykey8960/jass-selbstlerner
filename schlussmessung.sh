#!/bin/bash
# schlussmessung.sh NETZ : Schlussmessung mit nie benutzten Karten (Samen 990001). Je 2 x N Spiele. Erst nach dem Einfrieren laufen lassen!
cd "$(dirname "$0")"; B=$1; S=990001; Z=messwerte/schluss.txt; : > $Z
./arena_neu $B random 20000 $S - - 120 >> $Z
./arena_neu $B laeufe/best/g1_e8.bin 100000 $S - - 200 >> $Z
for u in s1 u2 u3 u4; do ./arena_neu $B laeufe/fertig/$u.bin 50000 $S - - 200 >> $Z; done
./arena_neu regel:messwerte/regelspieler.txt:messwerte/ansage_punkte.txt:$B $B 50000 $S - - 200 >> $Z
./punkte $B 200000 $S > messwerte/punkte_schluss.txt
