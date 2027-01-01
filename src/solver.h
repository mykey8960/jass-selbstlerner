// Exakter Rechner fuer offene Karten (Alpha-Beta mit Merktabelle). Nur fuer Messlatte und Auswertung.
#pragma once
#include "game.h"
#include <immintrin.h>
struct Solver{
  struct Ent{u64 key;uint8_t lo,hi;int8_t mv;};
  std::vector<Ent> tt; u64 mask; u64 nodes=0;
  const uint8_t*P; int T,M; int nz[4]; // nz = Anzahl tiefster Karten ohne Punkte je Farbe
  Solver(int bits=18){tt.assign(1u<<bits,Ent{0,0,0,-1});mask=(1u<<bits)-1;}
  struct S{u64 h[4];int lead,np,win,rem;int tc[4];int sum;};
  u64 legal(const S&s,u64 h){if(!s.np)return h;int L=s.tc[0]/9;u64 sl=h&sm(L);if(T<0)return sl?sl:h;
    if(L==T){if(!sl||sl==(1ULL<<(T*9+8)))return h;return sl;}
    u64 tr=h&sm(T);int w=s.tc[(s.win-s.lead)&3];if(w/9==T)tr&=~((2ULL<<w)-1);u64 l=(sl?sl:(h&~sm(T)))|tr;return l?l:h;}
  // Wert = restliche Punkte von Partei 0, rem = noch offene Punkte (inkl. 5)
  int search(S&s,int a,int b){
    nodes++; Ent*e=nullptr; u64 k=0; int best_mv=-1; u64 occ=s.h[0]|s.h[1]|s.h[2]|s.h[3];
    if(s.np==0){
      if(!occ)return 0;
      if(a>=s.rem)return s.rem; if(b<=0)return 0;
      pack(s,occ); occ=s.h[0]|s.h[1]|s.h[2]|s.h[3];
      int g[2]; sure(s,occ,g); if(g[0]>=b)return g[0]; if(s.rem-g[1]<=a)return s.rem-g[1];
      k=hash(s); e=&tt[k&mask];
      if(e->key==k){ if(e->lo>=b)return e->lo; if(e->hi<=a)return e->hi; if(e->lo==e->hi)return e->lo;
        if(e->lo>a)a=e->lo; if(e->hi<b)b=e->hi; best_mv=e->mv;}
    }
    int p=(s.lead+s.np)&3; u64 l=legal(s,s.h[p]); bool mx=!(p&1);
    // Zuege sortieren
    int mv[9],sc[9],n=0; int w=s.np?s.tc[(s.win-s.lead)&3]:-1; bool pw=s.np&&((s.win^p)&1)==0;
    u64 opp=s.h[(p+1)&3]|s.h[(p+3)&3];
    u64 inplay=occ; for(int i=0;i<s.np;i++)inplay|=1ULL<<s.tc[i];
    u64 x=l; while(x){int c=hi(x);x&=~(1ULL<<c);
      // gleichwertige Nachbarn (gleiche Punkte, nichts Fremdes dazwischen) nur einmal
      if(n){int d=mv[n-1]; if(d/9==c/9&&P[d]==P[c]){u64 btw=((1ULL<<d)-1)&~((2ULL<<c)-1); if(!(btw&inplay))continue;}}
      int q=0,pt=P[c];
      if(s.np==0){bool top=!(inplay&sm(c/9)&~((2ULL<<c)-1)); q=top?40+pt:(T>=0&&c/9==T?0:10-pt); if(top&&T>=0&&c/9!=T&&(opp&sm(T))&&!(opp&sm(c/9)))q-=30;}
      else{bool wn=(c/9==w/9)?c>w:c/9==T;
        if(s.np==3) q=wn?60+(c/9==T?-10-pt:pt):pw?30+pt:-pt;
        else q=wn?30-(c%9)/2+(c/9==T?-8:0):pw?10+pt:-pt;}
      if(c==best_mv)q=1000; int i=n++; mv[i]=c;sc[i]=q;}
    // (Liste erst nach vollstaendigem Aufbau sortieren, damit der Nachbarvergleich stimmt)
    for(int i=1;i<n;i++){int c=mv[i],q=sc[i],j=i-1;while(j>=0&&sc[j]<q){mv[j+1]=mv[j];sc[j+1]=sc[j];j--;}mv[j+1]=c;sc[j+1]=q;}
    int a0=a,b0=b,best=mx?-1:1000,bm=-1;
    for(int i=0;i<n;i++){int v=child(s,mv[i],p,a,b);
      if(mx){if(v>best){best=v;bm=mv[i];if(v>a)a=v;}}else{if(v<best){best=v;bm=mv[i];if(v<b)b=v;}}
      if(a>=b)break;}
    if(e){if(e->key!=k){e->key=k;e->lo=0;e->hi=s.rem;}
      if(best<=a0)e->hi=std::min<int>(e->hi,best);else if(best>=b0)e->lo=std::max<int>(e->lo,best);else e->lo=e->hi=best; e->mv=bm;}
    return best;}
  int child(const S&s,int c,int p,int a,int b){S t=s; t.h[p]&=~(1ULL<<c);
    if(!s.np)t.win=p;else{int w=s.tc[(s.win-s.lead)&3]; if(c/9==w/9?c>w:c/9==T)t.win=p;}
    t.tc[t.np++]=c; t.sum+=P[c];
    if(t.np==4){int pt=t.sum+(t.h[0]?0:5); t.rem-=pt; t.lead=t.win;t.np=0;t.sum=0; int g=(t.win&1)?0:pt; return g+search(t,a-g,b-g);}
    return search(t,a,b);}
  void setup(const Game&g,S&s){P=TB.pts[g.mode];T=g.trump;M=g.mode;for(int f=0;f<4;f++){nz[f]=0;while(nz[f]<9&&P[f*9+nz[f]]==0)nz[f]++;}s.lead=g.lead;s.np=g.np;s.win=g.win;s.rem=157-g.pts[0]-g.pts[1];s.sum=0;
    for(int i=0;i<g.np;i++){s.tc[i]=g.tc[i];s.sum+=P[g.tc[i]];}
    for(int p=0;p<4;p++){s.h[p]=g.hand[p];}}
  // punktlose tiefste Karten zusammenschieben: gleichwertige Stellungen werden identisch
  void pack(S&s,u64 occ){for(int f=0;f<4;f++){int z=nz[f];if(z<2)continue;u64 m=((1ULL<<z)-1)<<(9*f),o=occ&m;if(!o||!((o>>(9*f))&((o>>(9*f))+1)))continue;
      for(int p=0;p<4;p++)s.h[p]=(s.h[p]&~m)|(_pext_u64(s.h[p],o)<<(9*f));}}
  // sichere Punkte je Partei: oberste Truempfe immer; oberste Karten des Ausspielers, wenn der Gegner nicht stechen kann
  void sure(const S&s,u64 occ,int*g){g[0]=g[1]=0;bool opT=false;int l=s.lead;u64 opp=s.h[(l+1)&3]|s.h[(l+3)&3];
    if(T>=0){u64 o=occ&sm(T);opT=opp&sm(T);if(o){int c=hi(o);int sd=((s.h[0]|s.h[2])>>c&1)?0:1;u64 mine=s.h[sd]|s.h[sd+2];while(o){c=hi(o);if(!(mine>>c&1))break;g[sd]+=P[c];o&=~(1ULL<<c);}}}
    if(!opT)for(int f=0;f<4;f++){if(f==T)continue;u64 o=occ&sm(f);while(o){int c=hi(o);if(!(s.h[l]>>c&1))break;g[l&1]+=P[c];o&=~(1ULL<<c);}}}
  u64 hash(const S&s){u64 x=s.h[0]|((u64)s.lead<<36)|((u64)M<<40);x*=0x9E3779B97F4A7C15ULL;x^=x>>32;x+=s.h[1];x*=0xD6E8FEB86659FD93ULL;x^=x>>32;x+=s.h[2];x*=0xBF58476D1CE4E5B9ULL;x^=x>>29;x+=s.h[3];x*=0x94D049BB133111EBULL;return x^(x>>32);}
  // Endpunkte von Partei 0 bei bestem Spiel aller mit offenen Karten; schmale Fenster um eine Schaetzung
  int mtd(S&s,int guess){int L=0,H=s.rem,g=guess;while(L<H){int b=g==L?g+1:g;g=search(s,b-1,b);if(g<b)H=g;else L=g;}return g;}
  int solve(const Game&g,int guess=78){S s;setup(g,s);return g.pts[0]+mtd(s,std::max(0,std::min(guess-g.pts[0],s.rem)));}
  // exakter Endwert (Partei 0) fuer jeden erlaubten Zug
  void solveMoves(const Game&g,u64 l,int*val){S s;setup(g,s);int p=g.turn();int guess=s.rem/2;
    while(l){int c=lo(l);l&=l-1; S t=s;
      int L=0,H=s.rem,x=guess; while(L<H){int b=x==L?x+1:x;x=child(t,c,p,b-1,b);if(x<b)H=x;else L=x;} guess=x; val[c]=g.pts[0]+x;}}
};
