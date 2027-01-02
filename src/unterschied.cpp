// Auswertung: wo entscheiden zwei Staende anders, und was bringt das? unterschied ALT NEU N SAMEN
// Gespielt wird von NEU gegen sich selbst. Wo ALT anders spielen wuerde, werden beide Karten mit den wirklich verteilten Karten von NEU zu Ende gespielt.
#include "player.h"
#include "regelspieler.h"
#include <omp.h>
#include <string>
struct S{long n=0,d=0;double s=0,s2=0;};typedef std::map<std::string,S> M;
int main(int ac,char**av){Brain*B=getBrain(av[2]),*A=B;bool rh=!strncmp(av[1],"regel:",6);Regelheft RH;if(rh)RH.lade(av[1]+6);else A=getBrain(av[1]);long N=atol(av[3]);u64 sa=atoll(av[4]);std::vector<M> mm(omp_get_max_threads());Denker D;D.b=B;
 static const char*MN[3]={"Trumpf","Obenabe","Undenufe"};
 #pragma omp parallel
 {M&m=mm[omp_get_thread_num()];auto add=[&](const std::string&k,bool an,double v){S&s=m[k];s.n++;if(an){s.d++;s.s+=v;s.s2+=v*v;}};
  #pragma omp for schedule(dynamic,64)
  for(long i=0;i<N;i++){Rng r(0x554E54ULL+sa*0x9E3779B97ULL+i*0x1234567ULL);u64 h[4];deal(r,h);int f=i&3;
   auto wert=[&](int b,bool ps){Game g;if(!ps&&b==PUSH){g.start(h,f,B->bestBid(h[(f+2)&3],true),true);}else g.start(h,f,b,ps);int q=D.ende(g);return (f&1)?157-q:q;};
   int b=B->bestBid(h[f],false),a=A->bestBid(h[f],false);add("A Ansage Vorhand",a!=b,a!=b?wert(b,false)-wert(a,false):0);bool ps=b==PUSH;int mo=b;
   if(ps){mo=B->bestBid(h[(f+2)&3],true);int y=A->bestBid(h[(f+2)&3],true);add("A Ansage nach dem Schieben",y!=mo,y!=mo?wert(mo,true)-wert(y,true):0);}
   Game g;g.start(h,f,mo,ps);while(!g.over()){int p=g.turn();u64 l=g.legal();int c=B->best(g,p);if(l&(l-1)){int o=rh?RH.karte(g):A->best(g,p);double v=0;if(o!=c){Game y=g,z=g;y.play(c);z.play(o);int q=D.ende(y)-D.ende(z);v=(p&1)?-q:q;}
      int d=(p-g.bidder)&3;std::string rolle=d==0?"Ansager":d==2?"Partner":"Gegner",art=MN[g.trump>=0?0:g.mode-3];bool sf=g.np&&(g.hand[p]&sm(g.tc[0]/9));std::string was=!g.np?"Ausspielen":sf?"Farbe bekennen":(g.trump>=0&&(l&sm(g.trump)))?"Stechen oder abwerfen":"Abwerfen";
      add("B alle Karten",o!=c,v);add("C "+art+", "+was,o!=c,v);add("D "+rolle+", "+was+", Stich "+(g.trick<1?"1":g.trick<3?"2-3":g.trick<6?"4-6":"7-9"),o!=c,v);}
     if(rh&&g.np&&g.trump>=0&&(l&(l-1))){Lage x=lage(g);if(x.hat){int o=RH.karte(g);double v=0;if(o!=c){Game y=g,z=g;y.play(c);z.play(o);int q=D.ende(y)-D.ende(z);v=(p&1)?-q:q;}auto K=[&](int k){u64 b=1ULL<<k;std::string t=x.win&b?(x.bock&b?"nimmt mit Bock":"nimmt mittel"):(x.bock&b?"Bock unter":TB.pts[g.mode][k]>=10?"Zehner+ unter":"klein unter");return t;};
       add(std::string("E ")+(x.L==g.trump?"Trumpf":"Neben")+(x.par_w?", Partner hat":", Gegner hat")+(g.np==1?", 2.":g.np==2?", 3.":", 4.")+": Heft "+K(o)+" / KI "+K(c),o!=c,v);}}
     g.play(c);}}}
 M T;for(auto&m:mm)for(auto&x:m){S&s=T[x.first];s.n+=x.second.n;s.d+=x.second.d;s.s+=x.second.s;s.s2+=x.second.s2;}
 for(auto&x:T){S&s=x.second;double k=s.d?s.s/s.d:0;printf("%-52s anders %5.1f%% (%7ld von %8ld)  pro Fall %+5.2f ± %.2f  pro Spiel %+.3f\n",x.first.c_str(),100.*s.d/s.n,s.d,s.n,k,s.d>1?sqrt((s.s2/s.d-k*k)/s.d):0,s.s/N);}}
