#!/bin/bash
# liga.sh ORDNER SAMEN [N] : alle Netze im Ordner gegen s1 nach Etappe 1 und gegeneinander, dazu als fremde Partner
cd "$(dirname "$0")"; export OMP_NUM_THREADS=1; D=$1; SE=$2; N=${3:-15000}; K=$(ls $D | sed 's/.bin//')
{ for a in $K; do echo "$D/$a.bin laeufe/s1_e1.bin $N $SE"; for b in $K; do [ $a \< $b ] && { echo "$D/$a.bin $D/$b.bin $N $SE"; echo "$D/$a.bin $D/$a.bin $N $SE $D/$b.bin $D/$a.bin"; }; done; done; } | xargs -P4 -L1 ./arena | sed "s#$D/##g;s#laeufe/##g;s#\.bin##g;s/Ansagen.*//;s/(N=.*s)//" | sort -k4
