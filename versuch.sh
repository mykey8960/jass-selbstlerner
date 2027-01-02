#!/bin/bash
# versuch.sh ORDNER : neuer Lernweg verf=alle in drei Phasen mit immer kleineren Schritten (ORDNER/stand.bin muss da sein)
cd "$(dirname "$0")"; D=laeufe/$1; i=0
for x in "0.0003 1200" "0.0001 1200" "0.00003 900"; do set -- $x; i=$((i+1)); ./lern_neu dir=$D verf=alle sek=$2 seed=$((50+i)) G=2048 mb=4096 lr=$1 lrmin=0.00001 lrhalb=1e12 pool=laeufe/g5/alt poolanteil=0.2 >> $D.log 2>&1 || exit 1; cp $D/stand.bin $D/phase$i.bin; done
