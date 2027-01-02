// Bausteine fuers Regelheft: einfache Lagen (ja/nein) und einfache Kartenwahlen. Nur Auswertung, nie im Training.
#pragma once
#include "game.h"
#include <string>
struct Lage{u64 h,l,T,nt,bock,win;int p,d,L,pts,par;bool tm,par_w,hat;u64 parf;int aus,nT;int laeng[4];};
static inline Lage lage(const Game&g){Lage x;int p=x.p=g.turn();x.h=g.hand[p];x.l=g.legal();x.tm=g.trump>=0;x.T=x.tm?sm(g.trump):0;x.nt=ALL36&~x.T;x.d=(p-g.bidder)&3;x.bock=0;for(int s=0;s<4;s++){u64 u=sm(s)&~g.played;if(u)x.bock|=1ULL<<hi(u);x.laeng[s]=pc(x.h&sm(s));}
  x.L=g.np?g.tc[0]/9:-1;x.pts=0;for(int i=0;i<g.np;i++)x.pts+=TB.pts[g.mode][g.tc[i]];x.par_w=g.np&&((g.win-p)&3)==2;x.hat=g.np&&(x.h&sm(x.L));x.win=0;if(g.np){int w=g.tc[(g.win-g.lead)&3];for(u64 k=x.l;k;k&=k-1){int c=lo(k);if(c/9==w/9?c>w:c/9==g.trump)x.win|=1ULL<<c;}}
  x.parf=0;for(int i=0;i<g.nh-g.np;i+=4)if(g.histp[i]==((p+2)&3)&&g.hist[i]/9!=g.trump)x.parf|=sm(g.hist[i]/9);x.aus=pc(x.T&~g.played&~x.h);x.nT=pc(x.h&x.T);return x;}
// Partner hat den Stich mit Trumpf oder mit einer Karte, die niemand mehr ueberbieten kann (ausser mit Trumpf)
static inline bool sicher(const Game&g,const Lage&x){if(!x.par_w)return false;int w=g.tc[(g.win-g.lead)&3];if(w/9==g.trump)return true;u64 u=sm(w/9)&~g.played;return !u||hi(u)<w;}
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
};
static const int NL=sizeof LD/sizeof*LD;
// ---- Kartenwahlen. Trifft die Wahl nicht zu, gilt die Ersatzwahl (billigste Karte).
static inline int wahl(const Game&g,const Lage&x,int a){ auto P=[&](int c){return (int)TB.pts[g.mode][c];};
  // billigste Karte aus X: wenig Punkte, dann tief
  auto bil=[&](u64 X){int b=-1,bv=1e9;for(;X;X&=X-1){int c=lo(X);int v=P(c)*100+(c/9==g.trump?600:0)+c%9*10-x.laeng[c/9];if(v<bv)bv=v,b=c;}return b;};
  auto teu=[&](u64 X){int b=-1,bv=-1e9;for(;X;X&=X-1){int c=lo(X);int v=P(c)*100-c%9*10;if(v>bv)bv=v,b=c;}return b;};
  auto tief=[&](u64 X,int lang){int b=-1,bv=1e9;for(;X;X&=X-1){int c=lo(X);int v=c%9+(lang>0?-100*x.laeng[c/9]:lang<0?100*x.laeng[c/9]:0);if(v<bv)bv=v,b=c;}return b;};
  auto hoch=[&](u64 X,int lang){int b=-1,bv=-1e9;for(;X;X&=X-1){int c=lo(X);int v=c%9+(lang>0?100*x.laeng[c/9]:lang<0?-100*x.laeng[c/9]:0);if(v>bv)bv=v,b=c;}return b;};
  u64 l=x.l,tr=l&x.T,nb=l&x.nt,f=0;int r=-1;
  if(!g.np){switch(a){
    case 0:r=hoch(tr,0);break; case 1:r=tief(tr,0);break; case 2:r=tr?(tr&x.bock?hoch(tr,0):tief(tr,0)):-1;break;
    case 3:r=hoch(nb&x.bock,1);break; case 4:r=hoch(nb&x.bock,-1);break; case 5:r=tief(nb&x.parf,1);break; case 6:r=hoch(nb&x.parf,1);break;
    case 7:r=tief(nb,1);break; case 8:r=tief(nb,-1);break; case 9:r=hoch(nb&~x.bock,1);break; case 10:r=hoch(nb&~x.bock,-1);break;
    case 11:for(int s=0;s<4;s++)if(!(x.h&x.bock&sm(s)))f|=sm(s);r=tief(nb&f,-1);break; case 12:for(int s=0;s<4;s++)if(!(x.h&x.bock&sm(s)))f|=sm(s);r=tief(nb&f,1);break;
    case 13:r=bil(l&~(x.bock&x.nt));break;}
    return r>=0?r:(nb?tief(nb,1):tief(l,0));}
  u64 W=x.win;switch(a){
    case 0:r=bil(l);break; case 1:r=tief(l&(x.hat?sm(x.L):x.nt),0);break; case 2:r=teu(nb&~x.bock);break; case 3:r=teu(nb);break;
    case 4:r=bil(W);break; case 5:r=hoch(W&x.nt,0);break; case 6:r=tief(W&x.T,0);break; case 7:r=hoch(W&x.T,0);break; case 8:r=teu(W&x.nt);break;
    case 9:r=hoch(nb&~x.bock,1);break; case 10:r=hoch(nb&~x.bock,-1);break; case 11:r=tief(nb,1);break; case 12:r=tief(nb,-1);break;
    case 13:for(int s=0;s<4;s++)if(!(x.h&x.bock&sm(s)))f|=sm(s);r=bil(nb&f);break; case 14:r=teu(l&~(1ULL<<(x.tm?g.trump*9+8:63))&~(1ULL<<(x.tm?g.trump*9+7:63)));break; case 15:r=(l&x.bock&sm(x.L))&&!(x.L==g.trump)?hi(l&x.bock&sm(x.L)):-1;break;}
  return r>=0?r:bil(l);}
static const char*WA[]={"hoechsten Trumpf anspielen","tiefsten Trumpf anspielen","hoechsten Trumpf anspielen, wenn er Bock ist, sonst den tiefsten","Bock aus der laengsten Farbe anspielen","Bock aus der kuerzesten Farbe anspielen","tiefste Karte der Partnerfarbe","hoechste Karte der Partnerfarbe","tiefste Karte der laengsten Nebenfarbe","tiefste Karte der kuerzesten Nebenfarbe","hoechste Karte der laengsten Nebenfarbe, die nicht Bock ist","hoechste Karte der kuerzesten Nebenfarbe, die nicht Bock ist","tiefste Karte der kuerzesten Farbe ohne eigenen Bock","tiefste Karte der laengsten Farbe ohne eigenen Bock","billigste Karte ausser Bock"};
static const char*WF[]={"billigste Karte","tiefste Karte","teuerste Karte, die nicht Bock ist","teuerste Karte","so billig wie moeglich uebernehmen","mit der hoechsten Nebenkarte uebernehmen","mit dem tiefsten Trumpf stechen","mit dem hoechsten Trumpf stechen","mit der teuersten Nebenkarte uebernehmen","hohe Karte aus der laengsten Farbe, nicht Bock","hohe Karte aus der kuerzesten Farbe, nicht Bock","tiefste Karte der laengsten Farbe","tiefste Karte der kuerzesten Farbe","billige Karte aus einer Farbe ohne eigenen Bock","teuerste Karte ausser Bauer und Nell","den Bock der verlangten Farbe geben"};
static const int NA=14,NF=16;
