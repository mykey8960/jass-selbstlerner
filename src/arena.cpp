// arena A B N samen [A2] [B2] : gleiche Karten zweimal, Parteien vertauscht. Ergebnis = Punkte A minus Punkte B pro Spiel.
#include "player.h"
#include <omp.h>
#include <chrono>
int main(int ac,char**av){if(ac<5){puts("arena A B N samen [PartnerA] [PartnerB] [maxSekunden]");return 1;}
  std::string s[4]={av[1],av[2],ac>5&&av[5][0]!='-'?av[5]:av[1],ac>6&&av[6][0]!='-'?av[6]:av[2]};int N=atoi(av[3]);u64 seed=strtoull(av[4],0,10);double lim=ac>7?atof(av[7]):1e9;
  for(auto&x:s)delete mk(x);
  double S=0,S2=0;long n=0;int modes[2][7]={{0}};auto t0=std::chrono::steady_clock::now();
  #pragma omp parallel
  {Player*P[4];for(int i=0;i<4;i++)P[i]=mk(s[i]); // 0=A 1=B 2=A2 3=B2
   #pragma omp for schedule(dynamic,1) reduction(+:S,S2,n)
   for(int i=0;i<N;i++){if(std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count()>lim)continue;
     Rng r(0x4D455353ULL*1000003ULL+seed*1000000007ULL+i);u64 h[4];deal(r,h);int f=i&3;double d=0;
     for(int sw=0;sw<2;sw++){Player*Q[4];for(int p=0;p<4;p++){Q[p]=P[((p^sw)&1)+((p&2)?2:0)];Q[p]->r=Rng(seed*77777+i*8ULL+p+4*sw);}
       int b=Q[f]->bid(h,f,false);bool ps=b==PUSH;int side=(f^sw)&1;
       #pragma omp atomic
       modes[side][b]++;
       if(ps)b=Q[(f+2)&3]->bid(h,f,true);Game g;g.start(h,f,b,ps);while(!g.over())g.play(Q[g.turn()]->card(g));
       d+=(g.pts[sw]-g.pts[sw^1])*0.5;}
     S+=d;S2+=d*d;n++;}
  }
  double m=S/n,se=sqrt((S2/n-m*m)/(n-1));double T=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();
  printf("%+.2f ± %.2f  (N=%ld Verteilungen x2, %.1fs)  A=%s%s%s  B=%s%s%s  Ansagen A S/H/K/E/Ob/Un/Schieb %d/%d/%d/%d/%d/%d/%d\n",m,se,n,T,av[1],s[2]!=s[0]?"+":"",s[2]!=s[0]?s[2].c_str():"",av[2],s[3]!=s[1]?"+":"",s[3]!=s[1]?s[3].c_str():"",modes[0][0],modes[0][1],modes[0][2],modes[0][3],modes[0][4],modes[0][5],modes[0][6]);}
