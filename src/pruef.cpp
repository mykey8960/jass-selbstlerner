// Pruefprogramm: "pruef trace" = Austauschformat; "pruef tests N" = innere Tests; "pruef tempo"
#include "solver.h"
#include <cstdio>
#include <string>
#include <iostream>
#include <chrono>
static double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
static int brute(Game g){if(g.over())return g.pts[0];u64 l=g.legal();bool mx=!(g.turn()&1);int b=mx?-1:999;while(l){int c=lo(l);l&=l-1;Game h=g;h.play(c);int v=brute(h);b=mx?std::max(b,v):std::min(b,v);}return b;}
int main(int ac,char**av){std::string m=ac>1?av[1]:"";
 if(m=="gen"){int n=atoi(av[2]);Rng r(atoi(av[3]));while(n--){u64 h[4];deal(r,h);for(int c=0;c<36;c++)for(int p=0;p<4;p++)if(h[p]>>c&1)printf("%d ",p);printf("%d %u %u",r.below(4),r.below(1u<<31),r.below(1u<<31));for(int i=0;i<36;i++)printf(" %u",r.below(1u<<31));puts("");}}
 else if(m=="trace"){int o;while(scanf("%d",&o)==1){u64 h[4]={0,0,0,0};h[o]|=1;for(int c=1;c<36;c++){scanf("%d",&o);h[o]|=1ULL<<c;}int f;u32 r1,r2;scanf("%d %u %u",&f,&r1,&r2);
   int b=r1%7;bool ps=b==6;if(ps)b=r2%6;Game g;g.start(h,f,b,ps);printf("%d",b);
   for(int k=0;k<36;k++){u32 z;scanf("%u",&z);u64 l=g.legal(),L=0;while(l){L|=1ULL<<TB.toC[b][lo(l)];l&=l-1;}int i=z%pc(L);u64 x=L;while(i--)x&=x-1;int c=lo(x),p=g.turn();g.play(TB.toS[b][c]);printf(" %d:%lx:%d:%d:%d",p,L,c,g.pts[0],g.pts[1]);}puts("");}}
 else if(m=="tests"){Rng r(5);int n=atoi(av[2]);Solver sv;int bad=0,badc=0,sum=0;
   for(int i=0;i<n;i++){u64 h[4];deal(r,h);Game g;g.start(h,r.below(4),r.below(6),0);
     while(!g.over()){ // zwingende Schluesse duerfen nie falsch sein; Neuverteilung muss passen
       for(int p=0;p<4;p++)if(g.hand[p]&~g.can[p])badc++;
       int p=g.turn();Game o;if(!redeal(r,g,p,o))badc++;u64 all=0;for(int q=0;q<4;q++){if(pc(o.hand[q])!=g.cnt(q)||(o.hand[q]&~o.can[q]))badc++;all|=o.hand[q];}if(all!=(ALL36&~g.played)||o.hand[p]!=g.hand[p])badc++;
       if(g.nh==22+(i%8)){int v=sv.solve(g),b=brute(g);if(v!=b)bad++;int val[36];u64 l=g.legal();sv.solveMoves(g,l,val);while(l){int c=lo(l);l&=l-1;Game q=g;q.play(c);if(brute(q)!=val[c])bad++;}}
       u64 l=g.legal();int k=r.below(pc(l));while(k--)l&=l-1;g.play(lo(l));}
     if(g.pts[0]+g.pts[1]!=157)sum++;}
   printf("Spiele %d, Rechnerfehler %d, Schlussfehler %d, Summe!=157: %d\n",n,bad,badc,sum);}
 else if(m=="tempo"){Rng r(7);double t=now();int n=1000000;for(int i=0;i<n;i++){u64 h[4];deal(r,h);Game g;g.start(h,0,i%6,0);while(!g.over()){u64 l=g.legal();int k=r.below(pc(l));while(k--)l&=l-1;g.play(lo(l));}}
   printf("Zufallsspiele/s (1 Kern): %.0f\n",n/(now()-t));}
 else if(m=="tief"){int k=atoi(av[2]);double lim=atof(av[3]);Rng r(7);Solver sv(22);double t=now(),mx=0;int N=0;while(now()-t<lim){u64 h[4];deal(r,h);Game g;g.start(h,0,N%6,0);while(g.nh<k){u64 l=g.legal();int q=r.below(pc(l));while(q--)l&=l-1;g.play(lo(l));}double a=now();sv.solve(g);mx=std::max(mx,now()-a);N++;}
   printf("nach %d Karten: %.3f ms im Mittel, max %.0f ms, %.0f Knoten, N=%d\n",k,1e3*(now()-t)/N,mx*1e3,(double)sv.nodes/N,N);}
}
