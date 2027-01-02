#!/bin/bash
# Baut alle Programme fuer den aktuellen Rechner.
cd "$(dirname "$0")"; F="-O3 -march=native -mprefer-vector-width=512 -ffast-math -fopenmp -std=c++20 -Wno-unused-result"
for p in pruef arena lern schummel analyse regeln punkte unterschied denk heftsuche ansagewerte regeltest beispiel; do [ -f src/$p.cpp ] && g++ $F -o $p src/$p.cpp & done; wait
