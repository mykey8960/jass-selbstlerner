#!/bin/bash
# gruppe.sh NAME [SEKUNDEN] : mehrere Rechner lernen gemeinsam EINEN Schueler. Jede Runde: Staende der anderen holen, mitteln, weiterlernen, sichern.
# Gruppen: Namen mit g (gruppe*.txt), h, k, m (gruppe*-h.txt usw.; k und m = breitere Netze). Steuerung auf main: gruppe.txt (Mitglieder), gruppe-basis.txt (Zweig Ordner), gruppe-opt.txt (Optionen), pool-g.txt (fremde Mitspieler), STOPP / STOPP-NAME
cd "$(dirname "$0")"; N=$1; SEK=${2:-600}; X=""; case ${N:0:1} in h|k|m) X=-${N:0:1};; esac; D=laeufe/$N; T=$(mktemp -d); mkdir -p $D/alt; F=0; C=0
m(){ git show origin/main:steuerung/$1 2>/dev/null; }
hol(){ git fetch -q origin $1 2>/dev/null && git show FETCH_HEAD:$2/stand.bin > $3.s && git show FETCH_HEAD:$2/bewerter.bin > $3.b; }
git fetch -q origin +main:refs/remotes/origin/main
if [ ! -f $D/stand.bin ]; then hol sicherung-$N $D $T/b || hol $(m gruppe-basis$X.txt) $T/b || { echo "keine Basis"; exit 1; }; cp $T/b.s $D/stand.bin; cp $T/b.b $D/bewerter.bin; fi
while :; do
  git fetch -q origin +main:refs/remotes/origin/main
  if m STOPP >/dev/null || m STOPP-$N >/dev/null; then ./sicherung.sh $N; echo "STOPP gelesen, fertig"; touch $D/FERTIG; exit 0; fi
  S=""; B=""; for g in $(m gruppe$X.txt); do [ $g = $N ] && continue; hol sicherung-$g laeufe/$g $T/$g && S="$S $T/$g.s" && B="$B $T/$g.b"; done
  [ -n "$S" ] && { python3 mittel.py stand $D/stand.bin $D/stand.bin $S; python3 mittel.py bewerter $D/bewerter.bin $D/bewerter.bin $B; }
  [ $((C%6)) = 0 ] && m pool-${N:0:1}.txt | while read -r z d q; do [ -n "$q" ] && git fetch -q origin $z && git show FETCH_HEAD:$d > $T/p && mv $T/p $D/alt/fremd_$q.bin; done
  if ./lern dir=$D sek=$SEK pool=$D/alt seed=$(( $(echo $N | cksum | cut -d' ' -f1) % 100000 )) $(m gruppe-opt$X.txt) >> laeufe/$N.log 2>&1; then F=0; else F=$((F+1)); echo "lern abgestuerzt ($F)"; [ $F -ge 3 ] && exit 1; sleep 20; continue; fi
  C=$((C+1)); [ $((C%6)) = 0 ] && cp $D/stand.bin $D/alt/eigen_$(date +%m%d_%H%M).bin; ls -t $D/alt/eigen_* 2>/dev/null | tail -n +25 | xargs -r rm
  ./sicherung.sh $N
done
