// Auswertung: Was bringt welche Ansage? ansagewerte NETZ SEK SAMEN > Datei. Je Hand werden alle Ansagen mit dem Netz zu Ende gespielt (wirklich verteilte Karten).
// Zeile: geschoben(0/1) Hand(hex, Farbe*9+Rang) Wahl-der-KI Punkte[Schaufel Herz Kreuz Ecken Obenabe Undenufe (Schieben)]
#include "player.h"
#include <omp.h>
int main(int ac,char**av){Brain*b=getBrain(av[1]);double sek=atof(av[2]),t0=omp_get_wtime();u64 sa=atoll(av[3]);
 #pragma omp parallel
 {Rng r(0x414E53ULL+sa*1000003+omp_get_thread_num()*7919);Denker d;d.b=b;while(omp_get_wtime()-t0<sek){u64 h[4];deal(r,h);auto w=[&](int m,bool ps){Game g;g.start(h,0,m,ps);return (int)d.ende(g);};int v[6],z[6];for(int m=0;m<6;m++)v[m]=w(m,false),z[m]=w(m,true);int p=b->bestBid(h[2],true),f=b->bestBid(h[0],false);
   #pragma omp critical
   {printf("0 %llx %d %d %d %d %d %d %d %d\n",(unsigned long long)h[0],f,v[0],v[1],v[2],v[3],v[4],v[5],z[p]);printf("1 %llx %d %d %d %d %d %d %d\n",(unsigned long long)h[2],p,z[0],z[1],z[2],z[3],z[4],z[5]);}}}}
