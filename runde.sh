#!/bin/bash
# runde.sh ORDNER SAMEN N : neueste Staende holen, jeder gegen jeden; Rangliste nach mittlerem Vorsprung
cd "$(dirname "$0")"; export OMP_NUM_THREADS=1; D=laeufe/$1; mkdir -p $D
while read -r n opt; do [ -n "$n" ] && cp laeufe/$n/stand.bin $D/$n.bin; done < schueler.txt
for f in steuerung/u*.txt; do u=$(basename $f .txt); [ -f steuerung/STOPP-$u ] && continue; git fetch -q origin sicherung-$u && git show FETCH_HEAD:laeufe/$u/stand.bin > $D/$u.bin; done
for g in $(cat steuerung/gruppe.txt steuerung/gruppe-h.txt); do git fetch -q origin sicherung-$g && git show FETCH_HEAD:laeufe/$g/stand.bin > $D/$g.bin; done
K=$(ls $D | sed 's/.bin//'); for a in $K; do for b in $K; do [ $a \< $b ] && echo "$D/$a.bin $D/$b.bin $3 $2"; done; for r in s1_e1 $REFS; do echo "$D/$a.bin laeufe/$r.bin $3 $2"; done; done | xargs -P4 -L1 ./arena > messwerte/runde_$1.txt
python3 - $D messwerte/runde_$1.txt <<'P'
import sys,re,struct,collections
D=sys.argv[1];S=collections.defaultdict(list);R=collections.defaultdict(dict)
for l in open(sys.argv[2]):
    m=re.match(r'([+-][\d.]+) ± ([\d.]+).*?A=(\S+)\s+B=(\S+)',l)
    v=float(m[1]);a,b=[x.split('/')[-1][:-4] for x in(m[3],m[4])]
    if m[4].startswith(D):S[a].append(v);S[b].append(-v)
    else:R[a][b]=f'{v:+.2f}±{m[2]}'
def sp(n):
    f=open(f'{D}/{n}.bin','rb');f.read(9);return struct.unpack('q',f.read(8))[0]/1e6
for n,v in sorted(S.items(),key=lambda x:-sum(x[1])/len(x[1])):print(f'{n}: {sp(n):6.2f} Mio  Mittel gegen alle {sum(v)/len(v):+.2f}  {dict(R[n])}')
P
