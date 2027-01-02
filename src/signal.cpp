// signal.cpp : Ist Wegwerfen ein Zeichen? Jede erste Abwurfkarte: Hat der Werfer den Bock eher in der weggeworfenen oder in einer anderen Farbe? Und was spielt der Partner danach an?
// ./signal NETZ SEK SAMEN
#include "player.h"
#include "heftregeln.h"
#include <omp.h>
#include <map>
#include <string>
struct Z{double n=0,s=0;void add(bool b){n++;s+=b;}};
int main(int ac,char**av){const Brain*B=getBrain(av[1]);double sek=atof(av[2]),t0=omp_get_wtime();u64 seed=atoll(av[3]);std::map<std::string,Z> M;long sp=0;
 #pragma omp parallel reduction(+:sp)
 {std::map<std::string,Z> m;Rng r(seed*1000003ULL+omp_get_thread_num()*7919ULL);
  while(omp_get_wtime()-t0<sek){u64 h[4];deal(r,h);int f=r.below(4);int a=B->bestBid(h[f],false);bool ps=a==PUSH;if(ps)a=B->bestBid(h[(f+2)&3],true);Game g;g.start(h,f,a,ps);sp++;
   int wf[4]={-1,-1,-1,-1},art[4]={0,0,0,0};bool fertig[4]={0,0,0,0};
   while(!g.over()){int p=g.turn();u64 l=g.legal();int c=(l&(l-1))?B->best(g,p):lo(l);int q=(p+2)&3;std::string mo=g.trump>=0?"Trumpf":"ohne Trumpf";
    if(g.np>0&&wf[p]<0){int L=g.tc[0]/9,s=c/9;if(s!=L&&s!=g.trump&&L!=g.trump){bool pw=((g.win-p)&3)==2;wf[p]=s;int hoch=TB.pts[g.mode][c]>=10;art[p]=hoch;
      std::string w=mo+", "+(pw?"Partner hat Stich":"Gegner hat Stich")+(hoch?", teure Karte":", billige Karte");
      for(int t=0;t<4;t++){if(t==g.trump||t==L)continue;u64 rest=sm(t)&~g.played&~(1ULL<<c);if(!rest)continue;u64 b=1ULL<<hi(rest);if(g.hand[q]&b)continue; // aus Sicht des Partners offen
        m["A Werfer hat den Bock | "+w+" | "+(t==s?"weggeworfene Farbe":"andere Farbe")].add((g.hand[p]&b)!=0);}}}
    if(g.np==0&&wf[q]>=0&&!fertig[q]){int s=wf[q];u64 nt=l;if(g.trump>=0)nt&=~sm(g.trump);bool ja=nt&sm(s);int and_=0;for(int t=0;t<4;t++)if(t!=s&&t!=g.trump&&(nt&sm(t)))and_++;
      if(ja&&and_&&c/9!=g.trump){fertig[q]=1;u64 rest=sm(s)&~g.played;bool bs=g.hand[p]&(1ULL<<hi(rest));bool an=false;for(int t=0;t<4;t++)if(t!=s&&t!=g.trump){u64 y=sm(t)&~g.played;if(y&&(g.hand[p]&(1ULL<<hi(y))))an=true;}std::string w=mo+(bs?", Bock in der weggeworfenen Farbe":an?", Bock nur in anderer Farbe":", nirgends Bock");m["B Partner spielt die weggeworfene Farbe an | "+w].add(c/9==s);double e=1.0/(1+and_);auto&x=m["C ... bei blindem Zufall unter den Farben | "+w];x.n++;x.s+=e;}}
    g.play(c);}}
  #pragma omp critical
  for(auto&x:m){M[x.first].n+=x.second.n;M[x.first].s+=x.second.s;}}
 printf("%ld Spiele\n",sp);for(auto&x:M){double y=x.second.s/x.second.n;printf("%-95s n=%8.0f  %5.1f%% ± %.1f\n",x.first.c_str(),x.second.n,100*y,100*sqrt(y*(1-y)/x.second.n));}}
