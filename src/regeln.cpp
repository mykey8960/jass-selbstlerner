// Auswertung (nie im Training!): Faustregeln pruefen. regeln NETZ SEKUNDEN SAMEN [WELTEN]
// An jeder passenden Stelle wird mit verdeckten Karten, die zum bisherigen Spiel passen, verglichen: beste Karte NACH der Regel gegen beste andere Karte.
// WELTEN=0: das Netz waehlt auf beiden Seiten seine liebste Karte, gespielt wird mit den wirklich verteilten Karten (unverzerrter Mittelwert, schnell).
// Auswahl der besten Karte und Messung laufen auf getrennten Verteilungen (sonst zu rosig). Kontrolle "echt": nur die wirklich verteilten Karten.
#include "player.h"
#include <omp.h>
#include <string>
struct St{long n=0,plus=0,minus=0,netz=0,wahl=0;double s=0,s2=0,e=0,e2=0;void add(double d,double t,bool nz,bool wa){wahl+=wa;n++;plus+=d>1;minus+=d<-1;netz+=nz;s+=d;s2+=d*d;e+=t;e2+=t*t;}};
typedef std::map<std::string,St> Tab;
#include "lagen.h"
int main(int ac,char**av){Brain*b=getBrain(av[1]);double sek=atof(av[2]);u64 sa=atoll(av[3]);int W=ac>4?atoi(av[4]):64;int nT=omp_get_max_threads();std::vector<Tab> tt(nT);double t0=omp_get_wtime();long sp=0;
  #pragma omp parallel reduction(+:sp)
  {int t=omp_get_thread_num();Rng r(0x52454745ULL+sa*1000003+t*7919);Tab&M=tt[t];Denker d;d.b=b;std::vector<Reg> v;std::vector<Game> ws;
   Player*M2=nullptr;
   #pragma omp critical
   if(ac>5)M2=mk(av[5]);
   if(M2)M2->r=Rng(sa*31+t); // andere Mitspieler: nur ein Platz ist die KI, die drei anderen spielen wie av[5]
   while(omp_get_wtime()-t0<sek){u64 h[4];deal(r,h);int f=r.below(4),m=b->bestBid(h[f],false);bool ps=m==PUSH;if(ps)m=b->bestBid(h[(f+2)&3],true);Game g;g.start(h,f,m,ps);sp++;
     int ich=r.below(4);while(!g.over()){int p=g.turn();if(M2&&p!=ich){g.play(M2->card(g));continue;}int c0=b->best(g,p);regeln(g,v);
       if(W==0&&!v.empty()){float o[36],act[2400];u16 ff[200];int nn;View vw;b->cards(g,p,o,act,ff,nn,vw);int E[36];memset(E,-1,sizeof E);auto wert=[&](int c){if(E[c]<0){Game y=g;y.play(c);int q;if(M2){while(!y.over())y.play(y.turn()==ich?b->best(y,ich):M2->card(y));q=y.pts[0];}else q=d.ende(y);E[c]=(p&1)?157-q:q;}return E[c];};
         auto bst=[&](u64 x){int a=-1;for(;x;x&=x-1){int c=lo(x);if(a<0||o[c]>o[a])a=c;}return a;};for(auto&q:v){double D=wert(bst(q.R))-wert(bst(q.O));M[q.name].add(D,D,q.R>>c0&1,(q.R|q.O)>>c0&1);}}
       else if(W&&!v.empty()&&r.uni()<0.5){d.welten(r,g,p,W,W*4,ws);int n=ws.size();u64 l=g.legal();
         if(n==W){double A[36][2],E[36];for(u64 x=l;x;x&=x-1){int c=lo(x);A[c][0]=A[c][1]=0;std::vector<int> o(n);for(int i=0;i<n;i++){Game y=ws[i];y.play(c);int q=d.ende(y);A[c][i&1]+=((p&1)?157-q:q)*2.0/n;}Game y=g;y.play(c);int q=d.ende(y);E[c]=(p&1)?157-q:q;}
           for(auto&q:v){double D=0,Tr=0;for(int k=0;k<2;k++){int a=-1,z=-1;for(u64 x=q.R;x;x&=x-1){int c=lo(x);if(a<0||A[c][k]>A[a][k])a=c;}for(u64 x=q.O;x;x&=x-1){int c=lo(x);if(z<0||A[c][k]>A[z][k])z=c;}D+=(A[a][1-k]-A[z][1-k])/2;Tr+=(E[a]-E[z])/2;}
             M[q.name].add(D,Tr,q.R>>c0&1,(q.R|q.O)>>c0&1);}}}
       g.play(c0);}}}
  Tab A;for(auto&t:tt)for(auto&x:t){St&a=A[x.first];const St&c=x.second;a.n+=c.n;a.plus+=c.plus;a.minus+=c.minus;a.netz+=c.netz;a.wahl+=c.wahl;a.s+=c.s;a.s2+=c.s2;a.e+=c.e;a.e2+=c.e2;}
  printf("%ld Spiele, %d Verteilungen je Stelle. Plus = Regel besser.\n",sp,W);
  for(auto&x:A){St&a=x.second;if(a.n<30)continue;double m=a.s/a.n,e=a.e/a.n;printf("%-78s n=%6ld  %+6.2f ± %.2f  echt %+6.2f ± %.2f  besser %3.0f%% schlechter %3.0f%%  KI macht es %3.0f%% von %6ld\n",x.first.c_str(),a.n,m,sqrt((a.s2/a.n-m*m)/a.n),e,sqrt((a.e2/a.n-e*e)/a.n),100.*a.plus/a.n,100.*a.minus/a.n,100.*a.netz/std::max(1L,a.wahl),a.wahl);}
}
