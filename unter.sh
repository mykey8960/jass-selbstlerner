#!/bin/bash
# unter.sh NAME : Dauerlauf eines Schuelers auf einem eigenen Rechner. Alle 25 Minuten: sichern, Steuerung lesen, weiterlernen.
# Steuerung (nur Hauptsession aendert sie, auf main): steuerung/NAME.txt = Optionen, steuerung/pool.txt = fremde Staende, steuerung/STOPP oder STOPP-NAME = aufhoeren
cd "$(dirname "$0")"; N=$1; mkdir -p laeufe/$N/alt; F=0
# nach einem Rechnerverlust den letzten gesicherten Stand holen
if [ ! -f laeufe/$N/stand.bin ] && git fetch -q origin sicherung-$N 2>/dev/null; then for f in stand bewerter; do git show FETCH_HEAD:laeufe/$N/$f.bin > laeufe/$N/$f.bin; done; fi
while :; do
  git fetch -q origin +main:refs/remotes/origin/main
  if git cat-file -e origin/main:steuerung/STOPP 2>/dev/null || git cat-file -e origin/main:steuerung/STOPP-$N 2>/dev/null; then ./sicherung.sh $N; echo "STOPP gelesen, fertig"; touch laeufe/$N/FERTIG; exit 0; fi
  OPT=$(git show origin/main:steuerung/$N.txt)
  { git show origin/main:steuerung/pool.txt; git show origin/main:steuerung/pool-$N.txt; } 2>/dev/null | while read -r zweig datei ziel; do [ -z "$ziel" ] && continue; mkdir -p laeufe/$N/alt; git fetch -q origin $zweig && git show FETCH_HEAD:$datei > /tmp/p.$$ && mv /tmp/p.$$ laeufe/$N/alt/fremd_$ziel.bin; done
  if ./lern dir=laeufe/$N sek=1500 pool=laeufe/$N/alt $OPT >> laeufe/$N.log 2>&1; then F=0; else F=$((F+1)); echo "lern abgestuerzt ($F)"; [ $F -ge 3 ] && exit 1; sleep 20; continue; fi
  C=$((C+1)); [ $((C%3)) = 0 ] && cp laeufe/$N/stand.bin laeufe/$N/alt/eigen_$(date +%m%d_%H%M).bin
  ls -t laeufe/$N/alt/eigen_* 2>/dev/null | tail -n +25 | xargs -r rm
  ./sicherung.sh $N
done
