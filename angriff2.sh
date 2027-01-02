#!/bin/bash
# angriff2.sh ZIEL BEWERTER NAME SEK LR : wie angriff.sh, aber mit dem feineren Lernweg (alle Karten bewertet, kleine Schritte, geuebter Bewerter)
cd "$(dirname "$0")"; D=laeufe/$3; mkdir -p $D/ziel; cp $1 $D/ziel/ziel.bin; [ -f $D/stand.bin ] || { cp $1 $D/stand.bin; cp $2 $D/bewerter.bin; }
./lern dir=$D sek=$4 verf=alle boden=0 G=2048 mb=4096 lr=$5 lrmin=0.00001 lrhalb=1e12 h=512,256 pool=$D/ziel poolanteil=1 angriff=1 >> $D.log 2>&1
