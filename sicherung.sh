#!/bin/bash
# sicherung.sh ZWEIG [endlos] : neueste Netze als EINEN Commit auf einen eigenen Sicherungszweig legen (ueberschreibt nur diesen Zweig)
cd "$(dirname "$0")"; Z=$1
while :; do
  export GIT_INDEX_FILE=$PWD/.git/index.sicherung; rm -f $GIT_INDEX_FILE
  for f in laeufe/*/stand.bin laeufe/*/bewerter.bin laeufe/*.log schueler.txt; do [ -f "$f" ] && git update-index --add --cacheinfo 100644,$(git hash-object -w "$f"),"$f"; done
  C=$(git -c user.name=Claude -c user.email=noreply@anthropic.com commit-tree $(git write-tree) -m "Sicherung $(date -u +%F_%H:%M)

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_014PDoy7yJym4zA5rB3baZ8N"); unset GIT_INDEX_FILE
  for v in 1 2 3 4; do git push -q -f origin $C:refs/heads/sicherung-$Z && echo "$(date -u) gesichert $C" && break; sleep $((v*10)); done
  [ "$2" = endlos ] || break; sleep 1500
done
