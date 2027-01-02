#!/bin/bash
# versuch.sh ORDNER BODEN KERNE : neuer Lernweg verf=alle, Start = ORDNER/stand.bin, kleine Schritte
cd "$(dirname "$0")"; D=laeufe/$1; B=$2; export OMP_NUM_THREADS=$3; i=0
while read -r lr sek; do i=$((i+1)); ./lern_neu dir=$D verf=alle boden=$B sek=$sek seed=$((60+i)) G=2048 mb=4096 lr=$lr lrmin=0.00001 lrhalb=1e12 pool=laeufe/g5/alt poolanteil=0.2 >> $D.log 2>&1 || exit 1; cp $D/stand.bin $D/phase$i.bin; done <<X
0.0001 1000
0.00004 800
X
