#!/bin/bash
# regelmessung.sh NETZ SAMEN : misst alle Regeln neu (KI, drei andere Schueler, KI mit anderem Schueler am Tisch) und rechnet den Vergleich
cd "$(dirname "$0")"; B=$1; S=$2
for i in 1 2 3; do ./regeln $B 100 $((S+i)) 0 > laeufe/rm_$i.txt && cp laeufe/rm_$i.txt messwerte/regeln_best$i.txt; done
for i in 1 2; do ./regeln $B 90 $((S+10+i)) 0 laeufe/fertig/u2.bin > laeufe/rm_m$i.txt && cp laeufe/rm_m$i.txt messwerte/regeln_mit_u2_$i.txt; done
for u in 2 3 4; do ./regeln laeufe/fertig/u$u.bin 70 $((S+20+u)) 0 > laeufe/rm_u$u.txt && cp laeufe/rm_u$u.txt messwerte/regeln_fein_u$u.txt; done
python3 regelvergleich.py > laeufe/regelvergleich.log
