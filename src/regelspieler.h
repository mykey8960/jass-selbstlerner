// Regelspieler: spielt Schritt fuer Schritt nach dem Regelheft. Die Zahlen (Schrauben) werden nur nach gemessenen Punkten eingestellt (regeltest.cpp).
#pragma once
#include "heftregeln.h"
struct Schr{const char*n;int v,max;}; // Name, Vorgabe, groesster Wert
static const Schr SCH[]={
 {"Ansager zieht zuerst Trumpf ab so vielen Truempfen",3,6},{"Ansager mit Bauer und Nell: 0 Bauer 1 Nell 2 kleiner",0,2},{"Ansager nur mit Bauer: 0 Bauer 1 kleiner",0,1},{"Ansager ohne Bauer: 0 kleinster 1 groesster",0,1},
 {"Partner zieht zuerst ab so vielen",1,5},{"Partner zieht mit: 0 kleinstem 1 groesstem 2 groesstem nur wenn Bauer",0,2},
 {"Ansager zieht weiter ab so vielen",3,6},{"Ansager zieht weiter mit 2 wenn genau so viele draussen (0 nie)",3,5},{"Ansager zieht weiter, wenn Partner keinen mehr hat und hoechster bei Dir",1,1},{"Weiterziehen mit: 0 Bock sonst klein 1 klein 2 groesster",0,2},
 {"Partner zieht weiter ab so vielen (6=nie)",6,6},{"Gegner zieht Trumpf ab so vielen (6=nie)",6,6},{"kein Trumpf, wenn nur der Partner noch hat",1,1},
 {"Ansager Bock ab Stich",3,8},{"Partner Bock ab Stich",3,8},{"Gegner Bock ab Stich",6,8},{"Bock frueher, wenn kein Gegner stechen kann",1,1},{"Bock aus: 0 laengster 1 kuerzester 2 teuerster 3 billigster",1,3},
 {"ohne Trumpf: Ansager Bock ab Stich",2,8},{"ohne Trumpf: Partner Bock ab Stich",3,8},{"ohne Trumpf: Gegner Bock ab Stich",0,8},{"ohne Trumpf: Bock aus 0 laengster 1 kuerzester",0,1},
 {"Partner anspielen, was er stechen kann (1 Partnerrolle 2 alle)",1,2},{"Partnerfarbe zurueck (0 nie 1 Trumpf 2 ohne 3 immer)",3,3},{"Partnerfarbe mit 0 tief 1 hoch",1,1},{"Partnerfarbe ohne Bockkarte",0,1},
 {"sonst Farbe: 0 laengste 1 kuerzeste 2 mit meisten draussen",0,2},{"sonst keine Farbe der Gegner",1,1},{"sonst keine Farbe mit eigenem Bock",0,1},{"sonst 0 tief 1 hoch (Trumpf)",1,1},{"sonst 0 tief 1 hoch (ohne)",1,1},{"sonst keine Einzelkarte",1,1},
 {"Schmieren: 0 nur Letzter 1 auch wenn Partner sicher 2 immer",1,2},{"Schmieren auch mit Bock, wenn Letzter",0,2},{"Partner zieht Trumpf: teuren geben (1 Partner 2 beide)",1,2},
 {"Partner unsicher, Dritter: Bock legen (0 nie 1 Trumpf 2 ohne 3 immer)",2,3},{"Partner unsicher, Dritter: stechen ab Punkten",30,40},
 {"Letzter: mit Nebenkarte nehmen ab Punkten",0,20},{"Letzter: Bock nehmen ab Punkten",4,20},{"Letzter: stechen ab Punkten",10,24},
 {"Dritter: mittlere Karte nehmen ab Punkten",0,20},{"Dritter: Bock nehmen ab Punkten Trumpf",5,24},{"Dritter: Bock nehmen ab Punkten ohne",0,24},{"Dritter: stechen ab Punkten",8,24},
 {"Zweiter: mittlere Karte nehmen ab Punkten",11,20},{"Zweiter: Bock nehmen ab Punkten Trumpf",10,24},{"Zweiter: Bock nehmen ab Punkten ohne",10,24},{"Zweiter: stechen ab Punkten",10,24},{"stechen mit 0 tiefstem 1 hoechstem",0,1},
 {"wegwerfen: Zehner sparen",1,1},{"wegwerfen: Zweithoechste zu zweit schuetzen (1 Trumpf 2 ohne 3 immer)",3,3},{"wegwerfen: Farbe mit Bock schuetzen",1,1},{"wegwerfen aus 0 laengster 1 kuerzester (Trumpf)",0,1},{"wegwerfen aus 0 laengster 1 kuerzester (ohne)",0,1},{"bekennen: Zehner sparen",1,1},
 {"Trumpf verlangt: uebernehmen wenn moeglich ab Punkten (Gegner hat Stich)",0,24},{"Trumpf verlangt: uebernehmen mit 0 tiefstem 1 hoechstem",0,1},{"Trumpf verlangt: Bauer sparen unter Punkten",0,24},
 {"Mit Trumpf ansagen wie Tabelle",1,1},{"Ansager: nach Trumpf Nebenkarte hoch statt tief",0,1},{"letzte Trumpfkarte sparen beim Weiterziehen",0,1},{"Partnerfarbe vor Bock",0,1},
 {"Trumpf verlangt: mit dem hoechsten Trumpf uebernehmen ab Punkten",12,24},{"Partner hat den Trumpfstich: nicht uebernehmen",1,1},{"Zweiter: mittlere Karte vor dem Bock",1,1},{"Zweiter: mittlere Karte 0 hoch 1 tief 2 teuer",0,2},
 {"Dritter: mittlere Karte vor dem Bock",0,1},{"Dritter: mittlere Karte 0 hoch 1 tief 2 teuer",0,2},{"Letzter: 0 teuerste mittlere 1 Bock vor mittlerer 2 tiefste mittlere",0,2},{"Partner unsicher, Dritter: mittlere Karte (0 nie 1 Trumpf 2 ohne 3 immer)",1,3},
 {"Bekennen ohne Uebernahme: 0 tiefste 1 billigste",0,1},{"Bekennen: Bock behalten",1,1},{"vom Partner zuerst weggeworfene Farbe meiden (0 nie 1 Trumpf 2 ohne 3 immer)",3,3}};
static const int NS=sizeof SCH/sizeof*SCH;
struct Regelheft{int q[NS];void lade(const char*d){FILE*f=fopen(d,"r");if(!f){fprintf(stderr,"kein %s\n",d);exit(1);}int i=0,v;while(i<NS&&fscanf(f,"%d%*[^\n]",&v)==1)q[i++]=v;fclose(f);}Regelheft(){for(int i=0;i<NS;i++)q[i]=SCH[i].v;}
  int karte(const Game&g)const{u64 l=g.legal();if(!(l&(l-1)))return lo(l);Lage x=lage(g);int p=x.p;auto P=[&](int c){return (int)TB.pts[g.mode][c];};u64 B=x.bock&x.nt,nb=l&x.nt,tr=l&x.T;
   auto O=[&](u64 X,int o){return ordne(g,x,X,o);};u64 dr=x.T&~g.played&~x.h;bool geg=(g.can[(p+1)&3]|g.can[(p+3)&3])&dr,par=g.can[(p+2)&3]&dr;
   if(!g.np){ // ---- Ausspielen
     if(!nb)return x.T&x.bock&l?hi(tr):lo(tr);
     if(x.tm&&tr&&x.aus&&!(q[12]&&!geg)){bool zog=gezogen(g);u64 b=1ULL<<(g.trump*9+8),n=b>>1;
       if(!zog&&x.d==0&&x.nT>=q[0]){if((tr&b)&&(tr&n))return q[1]==0?hi(tr):q[1]==1?hi(tr&~b):lo(tr);if(tr&b)return q[2]?lo(tr):hi(tr);return q[3]?hi(tr):lo(tr);}
       if(!zog&&x.d==2&&x.nT>=q[4])return q[5]==1||(q[5]==2&&(tr&b))?hi(tr):lo(tr);
       bool w=false;if(zog&&x.d==0)w=x.nT>=q[6]||(x.nT==2&&q[7]&&x.aus==q[7])||(q[8]&&!par&&(tr&x.bock)&&!(q[60]&&x.nT==1));if(zog&&x.d==2)w=x.nT>=q[10];if(x.d&1)w=x.nT>=q[11];
       if(w)return q[9]==0?(tr&x.bock?hi(tr):lo(tr)):q[9]==1?lo(tr):hi(tr);}
     u64 wf=0;if(q[72]&(x.tm?1:2)){int pa=(p+2)&3;for(int i=0;i<g.nh;i++)if(g.histp[i]==pa){int L=g.hist[i/4*4]/9,f=g.hist[i]/9;if(f==L||f==g.trump||L==g.trump)continue;wf=sm(f)&~B;break;}}
     auto bock=[&]()->int{if(!(nb&B))return -1;int ab=x.tm?q[x.d==0?13:x.d==2?14:15]:q[x.d==0?18:x.d==2?19:20];if(g.trick>=ab||(x.tm&&q[16]&&!geg)){int w=x.tm?q[17]:q[21];return O(nb&B,w==0?5:w==1?7:w==2?3:2);}return -1;};
     auto pfarbe=[&]()->int{if(q[23]&(x.tm?1:2)){u64 y=nb&x.parf&~wf;if(q[25]&&(y&~B))y&=~B;if(y)return q[24]?hi(y):lo(y);}return -1;};
     int c=q[61]?pfarbe():bock();if(c<0)c=q[61]?bock():-1;if(c>=0)return c;
     if(x.tm&&par&&(q[22]==2||(q[22]==1&&x.d==2))){u64 pk=0;for(int s=0;s<4;s++)if(!(g.can[(p+2)&3]&sm(s)&~g.played&~x.h))pk|=sm(s);if(nb&pk&~B)return lo(nb&pk&~B);}
     if(!q[61]){c=pfarbe();if(c>=0)return c;}
     u64 X=nb&~B?nb&~B:nb;if(X&~wf)X&=~wf;if(q[27]){u64 ge=0;for(int i=0;i<g.nh;i+=4)if((g.histp[i]^p)&1)ge|=sm(g.hist[i]/9);if(X&~ge)X&=~ge;}
     if(q[28]){u64 mb=0;for(int s=0;s<4;s++)if(x.h&B&sm(s))mb|=sm(s);if(X&~mb)X&=~mb;}if(q[31]){u64 e=0;for(int s=0;s<4;s++)if(x.laeng[s]==1)e|=sm(s);if(X&~e)X&=~e;}
     bool h=x.tm?q[29]:q[30];if(q[59]&&x.d==0)h=true;if(q[26]==2){int c=O(X,8);return h?hi(X&sm(c/9)):c;}return O(X,(q[26]?6:4)+h);}
   // ---- Zugeben
   int pu=x.pts,pl=g.np;u64 f=x.L>=0?sm(x.L):0;
   auto weg=[&]()->int{ // billig wegwerfen oder zugeben
     if(x.hat){u64 X=l&f;if(!X)X=l;u64 z=0;for(u64 k=X;k;k&=k-1)if(P(lo(k))>=8)z|=1ULL<<lo(k);if(q[54]&&(X&~z))X&=~z;if(q[71]&&x.L!=g.trump&&(X&~B))X&=~B;if(x.L==g.trump&&(X&~x.bock))X&=~x.bock;return O(X,x.L==g.trump||q[70]?2:0);}
     u64 X=nb?nb:l;if(X&~B)X&=~B;u64 z=0;for(u64 k=X;k;k&=k-1)if(P(lo(k))>=8)z|=1ULL<<lo(k);if(q[49]&&(X&~z))X&=~z;
     if(q[50]&(x.tm?1:2)){u64 y=0;for(int s=0;s<4;s++)if(x.laeng[s]==2&&(x.h&sm(s)&(1ULL<<(s*9+7)))&&!(x.h&B&sm(s)))y|=sm(s);if(X&~y)X&=~y;}
     if(q[51]){u64 mb=0;for(int s=0;s<4;s++)if(x.h&B&sm(s))mb|=sm(s);if(X&~mb)X&=~mb;}return O(X,(x.tm?q[52]:q[53])?6:4);};
   auto schmier=[&]()->int{u64 X=x.hat?l&f:nb;if(!X)return weg();if(!(q[33]==2||(q[33]==1&&pl==3))&&(X&~B))X&=~B;return O(X,3);};
   if(x.L==g.trump){if(x.par_w){if(x.hat&&(q[34]==2||(q[34]==1&&x.d==2))){u64 X=l&x.T;u64 n=3ULL<<(g.trump*9+7);if(X&~n)X&=~n;if(q[63]&&(X&~x.win))X&=~x.win;return O(X,3);}if(x.hat&&q[63]){u64 X=l&x.T;if(X&~x.win)X&=~x.win;return O(X,2);}if(!x.hat)return schmier();return weg();}
     if(x.win&&x.hat&&pu>=q[55]){u64 w=x.win;if(pu<q[62])w&=~x.bock;u64 b=1ULL<<(g.trump*9+8);if((w&b)&&pu<q[57])w&=~b;if(w)return q[56]?hi(w):lo(w);}return weg();}
   if(x.par_w){if(pl==3||q[32]==2||(q[32]==1&&sicher(g,x)))return schmier();
     if(pl==2&&x.hat&&(x.win&B)&&(q[35]&(x.tm?1:2)))return hi(x.win&B);if(pl==2&&x.hat&&(x.win&x.nt&~B)&&(q[69]&(x.tm?1:2)))return hi(x.win&x.nt&~B);if(!x.hat&&(x.win&x.T)&&pu>=q[36])return lo(x.win&x.T);return weg();}
   u64 wn=x.win&x.nt,wm=wn&~B,wb=wn&B;
   auto mit=[&](u64 X,int o){return o==0?hi(X):o==1?lo(X):O(X,3);};
   if(pl==3){if(q[68]==1&&wb&&pu>=q[38])return hi(wb);if(wm&&pu>=q[37]&&q[68]==2)return lo(wm);if(wm&&pu>=q[37])return O(wm,3);if(wb&&pu>=q[38])return hi(wb);if((x.win&x.T)&&!wn&&pu>=q[39])return lo(x.win&x.T);return weg();}
   if(pl==2){if(q[66]&&wm&&pu>=q[40])return mit(wm,q[67]);if(wb&&pu>=(x.tm?q[41]:q[42]))return hi(wb);if(wm&&pu>=q[40])return mit(wm,q[67]);if((x.win&x.T)&&!wn&&pu>=q[43])return q[48]?hi(x.win&x.T):lo(x.win&x.T);return weg();}
   if(q[64]&&wm&&pu>=q[44])return mit(wm,q[65]);if(wb&&pu>=(x.tm?q[45]:q[46]))return hi(wb);if(wm&&pu>=q[44])return mit(wm,q[65]);if((x.win&x.T)&&!wn&&pu>=q[47])return q[48]?hi(x.win&x.T):lo(x.win&x.T);return weg();}};
