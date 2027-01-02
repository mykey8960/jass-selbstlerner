#!/bin/bash
# kurven.sh : Kurve 1 (bester Lauf, gegen festen Gegner) und Kurve 2 (letzte 10 Mio). Ergebnis in messwerte/kurve1.txt, kurve2.txt
cd "$(dirname "$0")"; export OMP_NUM_THREADS=1; E=laeufe/staende; F=laeufe/best/g1_e8.bin; V=laeufe/e7/g1.bin
g(){ printf '%s\n' "$@" | xargs -P4 -L1 ./arena; }
A=("random $F 20000 921001"); for f in $E/u1_eigen_0101_1623 $E/u1_eigen_0101_1738 $E/u1_eigen_0101_1853 $E/g1_eigen_*; do f=${f%.bin}; A+=("$f.bin $F 40000 921001"); done; g "${A[@]}" > messwerte/kurve1.txt
B=(); for f in 0102_0515 0102_0616 0102_0718 0102_0819; do B+=("$E/g1_eigen_$f.bin $V 120000 922001"); done
B+=("$E/g1_eigen_0102_0819.bin $E/g1_eigen_0102_0515.bin 120000 922002" "$E/g1_eigen_0102_0718.bin $E/g1_eigen_0102_0414.bin 120000 922003" "$E/g1_eigen_0102_0616.bin $E/g1_eigen_0102_0414.bin 120000 922004" "$E/h1_0062.bin $E/h1_eigen_0102_0606.bin 120000 922005")
g "${B[@]}" > messwerte/kurve2.txt; cut -c1-120 messwerte/kurve1.txt messwerte/kurve2.txt
