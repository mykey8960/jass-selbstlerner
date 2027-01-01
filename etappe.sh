#!/bin/bash
# etappe.sh SEKUNDEN NAME : alle Schueler aus schueler.txt weiterlernen lassen (je 1 Kern), Zwischenstaende ablegen, dann messen
cd "$(dirname "$0")"; export OMP_NUM_THREADS=1; KERNE=${3:-1}; L=laeufe; M=messwerte/$2.txt; R=rechner:100:200:16; REF=$L/ppo50/stand.bin
SE=$(( $(date +%s)%1000000 )); K=""; i=0
while read -r n opt; do [ -z "$n" ] && continue; mkdir -p $L/$n/alt; OMP_NUM_THREADS=$KERNE ./lern dir=$L/$n sek=$1 pool=$L/$n/alt poolanteil=0.15 $opt >> $L/$n.log 2>&1 & P="$P $!"; K="$K $n"; done < schueler.txt
( while sleep 1800; do for n in $K; do [ -f $L/$n/stand.bin ] && cp $L/$n/stand.bin $L/$n/alt/$(date +%m%d_%H%M).bin; done; done ) & SNAP=$!
wait $P; kill $SNAP
T=$(date +%m%d_%H%M); for n in $K; do cp $L/$n/stand.bin $L/$n/alt/$T.bin; done
{ echo "== $2 $(date -u) Samen $SE"; for n in $K; do tail -n1 $L/$n.log | sed "s/^/$n /"; done
echo "== gegen Messlatte $R"; for n in $K; do ./arena $L/$n/stand.bin $R 5000 $SE - - 240 & done; wait $(jobs -p)
echo "== gegen Zufall"; for n in $K; do ./arena $L/$n/stand.bin random 10000 $SE & done; wait
echo "== gegen Schueler aus Stufe B (ppo50)"; for n in $K; do ./arena $L/$n/stand.bin $REF 20000 $SE & done; wait
echo "== untereinander und mit fremdem Partner (Partei A = zwei Fremde, B = Zwillinge des ersten)"
for a in $K; do for b in $K; do [ $a \< $b ] && { ./arena $L/$a/stand.bin $L/$b/stand.bin 20000 $SE & ./arena $L/$a/stand.bin $L/$a/stand.bin 20000 $SE $L/$b/stand.bin & }; done; wait; done; } > $M 2>/dev/null
sed -i 's#laeufe/##g;s#/stand.bin##g' $M; cat $M
git add -A; git -c user.name=Claude -c user.email=noreply@anthropic.com commit -qm "$2: Staende und Messwerte

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_014PDoy7yJym4zA5rB3baZ8N"
git push -q origin main 2>/dev/null; ./sicherung.sh haupt
