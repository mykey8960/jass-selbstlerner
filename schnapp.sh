#!/bin/bash
# schnapp.sh : behaelt von jeder Gruppe und jedem Einzelschueler alle 2 Mio Spiele einen Stand (laeufe/staende/NAME_MIO.bin), dauerhaft auch auf dem Zweig "staende".
# Welche Namen: steuerung/schnapp.txt. Gezaehlt werden die Spiele dieses einen Rechners (wie auf der Kurve). Mindestens aber jede Stunde einer (beim Vorausdenken zaehlen wenige Spiele viel).
cd "$(dirname "$0")"; S=laeufe/staende; mkdir -p $S; export GIT_INDEX_FILE=$PWD/.git/index.staende
while :; do neu=""
  for n in $(cat steuerung/schnapp.txt); do git fetch -q origin sicherung-$n 2>/dev/null && git show FETCH_HEAD:laeufe/$n/stand.bin > $S/tmp.$n || continue
    m=$(python3 -c "import struct;print(struct.unpack('q',open('$S/tmp.$n','rb').read(17)[9:])[0]//2000000*2)")
    f=$S/${n}_$(printf %04d $m).bin; l=$(ls -t $S/${n}_[0-9]*.bin 2>/dev/null | head -1); [ -f $f ] && [ -z "$(find $l -mmin -60)" ] && f=$S/${n}_$(printf %04d $m)_$(date -u +%d%H%M).bin
    if [ ! -f $f ]; then mv $S/tmp.$n $f; git update-index --add --cacheinfo 100644,$(git hash-object -w $f),$f; neu="$neu $n:$m"; else rm $S/tmp.$n; fi; done
  if [ -n "$neu" ]; then P=$(git ls-remote origin refs/heads/staende | cut -f1); [ -n "$P" ] && git fetch -q origin staende
    C=$(git -c user.name=Claude -c user.email=noreply@anthropic.com commit-tree $(git write-tree) ${P:+-p $P} -m "Staende$neu

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_014PDoy7yJym4zA5rB3baZ8N"); for v in 1 2 3; do git push -q origin $C:refs/heads/staende && break; sleep 10; done; echo "$(date -u +%H:%M)$neu"; fi
  sleep 420
done
