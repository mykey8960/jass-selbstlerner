#!/bin/bash
# angriff.sh ZIEL NAME SEK LR : neuer Spieler lernt nur, den eingefrorenen Stand ZIEL zu schlagen (Start = Kopie des Ziels, beide Partner lernen)
cd "$(dirname "$0")"; D=laeufe/$2; mkdir -p $D/ziel; cp $1 $D/ziel/ziel.bin; [ -f $D/stand.bin ] || cp $1 $D/stand.bin
./lern dir=$D sek=$3 verf=ppo ep=1 G=8192 mb=4096 lam=0.5 lr=$4 lrmin=0.00002 lrhalb=1e12 pool=$D/ziel poolanteil=1 angriff=1 >> $D.log 2>&1
