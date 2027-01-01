#!/bin/bash
# Stufe B: vier Lernverfahren gleich lange auf je einem Kern, danach messen
cd "$(dirname "$0")"; export OMP_NUM_THREADS=1; L=laeufe; M=messwerte/stufeB.txt
S=sek=1500
./lern dir=$L/dmc8k verf=dmc $S > $L/dmc8k.log 2>&1 &
./lern dir=$L/dmc2k verf=dmc mb=2048 $S > $L/dmc2k.log 2>&1 &
./lern dir=$L/ppo90 verf=ppo ep=1 mb=4096 $S > $L/ppo90.log 2>&1 &
./lern dir=$L/ppo50 verf=ppo ep=1 mb=2048 lam=0.5 $S > $L/ppo50.log 2>&1 &
( sleep 750; for x in dmc8k dmc2k ppo90 ppo50; do cp $L/$x/stand.bin $L/$x/halb.bin; done ) &
wait
R=rechner:10:1000:16; K="dmc8k dmc2k ppo90 ppo50"
{ echo "== gegen $R"; for x in $K; do ./arena $L/$x/stand.bin $R 500 101 & done; wait; for x in $K; do ./arena $L/$x/halb.bin $R 500 101 & done; wait
echo "== gegen Zufall"; for x in $K; do ./arena $L/$x/stand.bin random 10000 102 & done; wait
echo "== untereinander"; ./arena $L/dmc8k/stand.bin $L/dmc2k/stand.bin 20000 103 & ./arena $L/ppo90/stand.bin $L/ppo50/stand.bin 20000 103 & ./arena $L/dmc2k/stand.bin $L/ppo50/stand.bin 20000 103 & ./arena $L/dmc2k/stand.bin $L/ppo90/stand.bin 20000 103 & wait
echo "== Eichung der Messlatte gegen $R"; ./arena rechner:20:1000:16 $R 2000 104 - - 240 & ./arena rechner:40:500:16 $R 2000 104 - - 240 & ./arena rechner:40:2000:16 $R 2000 104 - - 240 & ./arena rechner:20:4000:16 $R 2000 104 - - 240 & wait; } > $M 2>&1
tail -n1 $L/*.log | grep fertig >> $M; cat $M
