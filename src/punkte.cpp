// Auswertung: Punkte im Spiel der KI gegen sich selbst. punkte NETZ N SAMEN
#include "player.h"
#include <omp.h>
#include <string>
struct Z{long n=0,u79=0,h100=0,match=0;double s=0,s2=0;void add(int x,bool m){n++;s+=x;s2+=(double)x*x;u79+=x<79;h100+=x>=100;match+=m;}void plus(const Z&o){n+=o.n;u79+=o.u79;h100+=o.h100;match+=o.match;s+=o.s;s2+=o.s2;}};
int main(int ac,char**av){Brain*b=getBrain(av[1]);long N=atol(av[2]);u64 sa=atoll(av[3]);static const char*K[10]={"Ansagerpartei gesamt","Vorhand sagt selbst an","nach dem Schieben","selbst: Farbe","selbst: Obenabe","selbst: Undenufe","geschoben: Farbe","geschoben: Obenabe","geschoben: Undenufe","Partei der Vorhand"};Z A[10];
 #pragma omp parallel
 {Z B[10];
  #pragma omp for schedule(static)
  for(long i=0;i<N;i++){Rng r(0x50554E4BULL+sa*0x9E3779B97ULL+i*0x1234567ULL);u64 h[4];deal(r,h);int f=i&3,m=b->bestBid(h[f],false);bool ps=m==PUSH;if(ps)m=b->bestBid(h[(f+2)&3],true);Game g;g.start(h,f,m,ps);int st=0;while(!g.over()){int t=g.trick;g.play(b->best(g,g.turn()));if(g.trick!=t)st+=(g.lead&1)==(f&1);}
   int x=g.pts[f&1];bool mt=st==9;int a=m<4?0:m-3;B[0].add(x,mt);B[ps?2:1].add(x,mt);B[(ps?6:3)+a].add(x,mt);B[9].add(x,mt);}
  #pragma omp critical
  for(int i=0;i<10;i++)A[i].plus(B[i]);}
 for(int i=0;i<9;i++){Z&z=A[i];double m=z.s/z.n;printf("%-24s n=%7ld (%4.1f%%)  Punkte %6.2f ± %.2f  unter 79: %4.1f%%  100 und mehr: %4.1f%%  alle Stiche: %4.1f%%\n",K[i],z.n,100.*z.n/N,m,sqrt((z.s2/z.n-m*m)/z.n),100.*z.u79/z.n,100.*z.h100/z.n,100.*z.match/z.n);}}
