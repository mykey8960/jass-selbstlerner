// Bausteine fuers Regelheft: einfache Lagen (ja/nein) und einfache Kartenwahlen. Nur Auswertung, nie im Training.
#pragma once
#include "game.h"
#include <string>
struct Lage{u64 h,l,T,nt,bock,win;int p,d,L,pts,par;bool tm,par_w,hat;u64 parf;int aus,nT;int laeng[4];int zl;};
static inline Lage lage(const Game&g){Lage x;int p=x.p=g.turn();x.h=g.hand[p];x.l=g.legal();x.tm=g.trump>=0;x.T=x.tm?sm(g.trump):0;x.nt=ALL36&~x.T;x.d=(p-g.bidder)&3;x.bock=0;for(int s=0;s<4;s++){u64 u=sm(s)&~g.played;if(u)x.bock|=1ULL<<hi(u);x.laeng[s]=pc(x.h&sm(s));}
  x.L=g.np?g.tc[0]/9:-1;x.pts=0;for(int i=0;i<g.np;i++)x.pts+=TB.pts[g.mode][g.tc[i]];x.par_w=g.np&&((g.win-p)&3)==2;x.hat=g.np&&(x.h&sm(x.L));x.win=0;if(g.np){int w=g.tc[(g.win-g.lead)&3];for(u64 k=x.l;k;k&=k-1){int c=lo(k);if(c/9==w/9?c>w:c/9==g.trump)x.win|=1ULL<<c;}}
  x.parf=0;for(int i=0;i<g.nh-g.np;i+=4)if(g.histp[i]==((p+2)&3)&&g.hist[i]/9!=g.trump)x.parf|=sm(g.hist[i]/9);x.aus=pc(x.T&~g.played&~x.h);x.nT=pc(x.h&x.T);x.zl=g.nh-g.np>=4?(g.histp[g.nh-g.np-4]-p)&3:-1;return x;}
// Partner hat den Stich mit Trumpf oder mit einer Karte, die niemand mehr ueberbieten kann (ausser mit Trumpf)
static inline bool sicher(const Game&g,const Lage&x){if(!x.par_w)return false;int w=g.tc[(g.win-g.lead)&3];if(w/9==g.trump)return true;u64 u=sm(w/9)&~g.played;return !u||hi(u)<w;}
static inline bool gsicher(const Game&g,const Lage&x){if(!g.np||x.par_w)return false;int w=g.tc[(g.win-g.lead)&3];if(w/9==g.trump)return true;u64 u=sm(w/9)&~g.played;return !u||hi(u)<w;}
static inline bool gezogen(const Game&g){for(int i=0;i<g.nh-g.np;i+=4)if(g.hist[i]/9==g.trump)return true;return false;}
static inline bool einzel(const Lage&x){for(int s=0;s<4;s++)if(x.laeng[s]==1&&!(x.T&sm(s)))return true;return false;}
// ---- Lagen
#define LG(n,e) {n,[](const Game&g,const Lage&x)->bool{(void)g;(void)x;return e;}}
struct LageDef{const char*n;bool(*f)(const Game&,const Lage&);};
static const LageDef LD[]={
 LG("Trumpfspiel",x.tm),LG("Undenufe",g.mode==UNDEN),LG("Du bist Ansager",x.d==0),LG("Dein Partner hat angesagt",x.d==2),LG("Du bist Gegner der Ansage",x.d&1),
 LG("erster Stich",g.trick==0),LG("Stich 1 bis 2",g.trick<2),LG("Stich 1 bis 3",g.trick<3),LG("Stich 1 bis 5",g.trick<5),LG("letzte drei Stiche",g.trick>=6),
 LG("Du hast Trumpf",x.nT>0),LG("Du hast 2 oder mehr Truempfe",x.nT>=2),LG("Du hast 3 oder mehr Truempfe",x.nT>=3),LG("Du hast 4 oder mehr Truempfe",x.nT>=4),
 LG("noch Truempfe bei den anderen",x.aus>0),LG("noch 2 oder mehr Truempfe bei den anderen",x.aus>=2),LG("noch 3 oder mehr Truempfe bei den anderen",x.aus>=3),LG("noch 5 oder mehr Truempfe bei den anderen",x.aus>=5),
 LG("Du hast den hoechsten Trumpf",x.T&x.h&x.bock),LG("Du hast einen Bock in einer Nebenfarbe",x.h&x.bock&x.nt),LG("Du hast 2 oder mehr Boecke in Nebenfarben",pc(x.h&x.bock&x.nt)>=2),
 LG("Dein Partner hat schon eine Nebenfarbe angespielt und Du hast davon",x.parf&x.h),
 LG("der Partner hat den Stich",x.par_w),LG("der Partner hat den Stich mit dem Bock oder mit Trumpf",sicher(g,x)),
 LG("Du bist Letzter",g.np==3),LG("Du bist Zweiter",g.np==1),LG("Du kannst die verlangte Farbe geben",x.hat),LG("Trumpf ist verlangt",x.tm&&x.L==g.trump),
 LG("Du kannst den Stich uebernehmen",x.win),LG("Du kannst mit einer Nebenfarbe uebernehmen",x.win&x.nt),LG("Du hast den Bock der verlangten Farbe",g.np&&(x.l&x.bock&sm(x.L))),
 LG("es liegen 5 oder mehr Punkte",x.pts>=5),LG("es liegen 10 oder mehr Punkte",x.pts>=10),LG("es liegen 15 oder mehr Punkte",x.pts>=15),LG("es wurde geschoben",g.pushed),
 LG("der Gegner hat den Stich mit dem Bock oder mit Trumpf",gsicher(g,x)),LG("nach Dir kommt noch ein Gegner",g.np>0&&g.np<3),LG("Du kannst mit dem Bock uebernehmen",x.win&x.bock&x.nt),
 LG("noch kein Trumpf gezogen",x.tm&&!gezogen(g)),LG("Dein Partner kann keinen Trumpf mehr haben",x.tm&&!(g.can[(x.p+2)&3]&x.T&~g.played&~x.h)),
 LG("nur noch Dein Partner kann Trumpf haben",x.tm&&x.aus&&!((g.can[(x.p+1)&3]|g.can[(x.p+3)&3])&x.T&~g.played&~x.h)),
 LG("Du hast mehr Truempfe als draussen sind",x.nT>x.aus),LG("Dein Partner hat zuletzt angespielt",x.zl==2),
 LG("Du hast eine Nebenfarbe mit nur einer Karte",einzel(x)),
};
static const int NL=sizeof LD/sizeof*LD;
// ---- Kartenwahlen: Kartengruppe (GR) mal Reihenfolge (RF). Ist die Gruppe leer, gilt die billigste erlaubte Karte.
static const char*GRA[]={"irgendeine Nebenkarte","Trumpf","Bock einer Nebenfarbe","Nebenkarte, die nicht Bock ist","Farbe, die der Partner schon angespielt hat","Farbe des Partners, aber nicht den Bock","Farbe, die noch nie gespielt wurde, nicht den Bock","Farbe, die ein Gegner angespielt hat","Farbe mit eigenem Bock, aber nicht den Bock","Farbe ohne eigenen Bock","Farbe ohne eigenen Bock, die der Partner nicht angespielt hat","Bock in einer Farbe, die beide Gegner noch haben koennen","Farbe, die der Partner nicht mehr haben kann","Farbe, die der Partner noch haben kann, nicht den Bock","Farbe mit nur einer Karte","zweithoechste noch vorhandene Karte"};
static const char*GRF[]={"irgendeine Karte","uebernehmen","mit einer Nebenkarte uebernehmen","mit Trumpf uebernehmen","nicht uebernehmen","Bock","nicht Bock","Nebenkarte","Nebenkarte, die nicht Bock ist","Farbe mit eigenem Bock, aber nicht den Bock","Farbe ohne eigenen Bock","Farbe, die der Partner schon angespielt hat, nicht Bock","Farbe, die der Partner nicht angespielt hat, nicht Bock","Farbe, die ein Gegner angespielt hat, nicht Bock","Trumpf, aber nicht Bauer oder Nell","mit dem Bock uebernehmen"};
static const char*RF[]={"tiefste","hoechste","billigste","teuerste","tiefste aus der laengsten Farbe","hoechste aus der laengsten Farbe","tiefste aus der kuerzesten Farbe","hoechste aus der kuerzesten Farbe","tiefste aus der Farbe, von der am meisten draussen ist"};
static const int NG=16,NR=9,NW=NG*NR;
static inline void gruppen(const Game&g,const Lage&x,u64*G){u64 l=x.l,nb=l&x.nt,B=x.bock;for(int i=0;i<NG;i++)G[i]=0;u64 mb=0,nie=0,geg=0,pk=0,ge=0,ein=0;int p=x.p;
  for(int s=0;s<4;s++){if(x.h&B&sm(s))mb|=sm(s);if(!(g.played&sm(s)))nie|=sm(s);if(x.laeng[s]==1)ein|=sm(s);u64 dr=sm(s)&~g.played&~x.h;if(!(g.can[(p+2)&3]&dr))pk|=sm(s);if((g.can[(p+1)&3]&dr)&&(g.can[(p+3)&3]&dr))ge|=sm(s);}
  for(int i=0;i<g.nh-g.np;i+=4)if((g.histp[i]^p)&1)geg|=sm(g.hist[i]/9);
  if(!g.np){u64 zw=0;for(int s=0;s<4;s++){u64 u=sm(s)&~g.played;if(u){u&=~(1ULL<<hi(u));if(u)zw|=1ULL<<hi(u);}}
    u64 q[]={nb,l&x.T,nb&B,nb&~B,nb&x.parf,nb&x.parf&~B,nb&nie&~B,nb&geg,nb&mb&~B,nb&~mb,nb&~mb&~x.parf,nb&B&ge,nb&pk,nb&~pk&~B,nb&ein,nb&zw};for(int i=0;i<NG;i++)G[i]=q[i];}
  else{u64 bn=x.tm?3ULL<<(g.trump*9+7):0;u64 q[]={l,x.win,x.win&x.nt,x.win&x.T,l&~x.win,l&B,l&~B,nb,nb&~B,nb&mb&~B,nb&~mb,nb&x.parf&~B,nb&~x.parf&~B,nb&geg&~B,l&x.T&~bn,x.win&B};for(int i=0;i<NG;i++)G[i]=q[i];}}
static inline int ordne(const Game&g,const Lage&x,u64 X,int o){int b=-1,bv=-1e9;for(;X;X&=X-1){int c=lo(X),s=c/9,r=c%9,P=TB.pts[g.mode][c],t=s==g.trump?60:0,L=x.laeng[s],v=0;switch(o){case 0:v=-r-t;break;case 1:v=r+t;break;case 2:v=-P*100-t*10-r*10+L;break;case 3:v=P*100-r*10;break;case 4:v=L*100-r;break;case 5:v=L*100+r;break;case 6:v=-L*100-r;break;case 7:v=-L*100+r;break;case 8:v=pc(sm(s)&~g.played&~x.h)*100-r;break;}if(v>bv)bv=v,b=c;}return b;}
static inline int wahl(const Game&g,const Lage&x,int a){u64 G[NG];gruppen(g,x,G);u64 X=G[a/NR];return X?ordne(g,x,X,a%NR):ordne(g,x,x.l,2);}
static inline std::string wname(int k,int a){return std::string(k?GRF[a/NR]:GRA[a/NR])+": "+RF[a%NR];}
