// Auswertung (nie im Training!): Faustregeln pruefen. regeln NETZ SEKUNDEN SAMEN [WELTEN]
// An jeder passenden Stelle wird mit verdeckten Karten, die zum bisherigen Spiel passen, verglichen: beste Karte NACH der Regel gegen beste andere Karte.
// WELTEN=0: das Netz waehlt auf beiden Seiten seine liebste Karte, gespielt wird mit den wirklich verteilten Karten (unverzerrter Mittelwert, schnell).
// Auswahl der besten Karte und Messung laufen auf getrennten Verteilungen (sonst zu rosig). Kontrolle "echt": nur die wirklich verteilten Karten.
#include "player.h"
#include <omp.h>
#include <string>
struct St{long n=0,plus=0,minus=0,netz=0;double s=0,s2=0,e=0,e2=0;void add(double d,double t,bool nz){n++;plus+=d>1;minus+=d<-1;netz+=nz;s+=d;s2+=d*d;e+=t;e2+=t*t;}};
typedef std::map<std::string,St> Tab;
struct Reg{std::string name;u64 R,O;};
// ---- feinere Lagen fuers Regelheft
#define ADD(n,R_,O_) {u64 R=(R_)&l,O=(O_)&l;if(R&&O)v.push_back({n,R,O});}
static void fein_an(const Game&g,u64 l,std::vector<Reg>&v){Lage x=lage(g);int p=x.p;std::string wer=x.d==0?"Ansager":x.d==2?"Partner":"Gegner";auto Z=[](int k,int m){return k>=m?std::to_string(m)+"+":std::to_string(k);};
  if(x.tm&&x.nT&&x.aus&&!(x.d&1)){bool zog=gezogen(g);int q=(p+2)&3;u64 dr=x.T&~g.played&~x.h;bool geg=((g.can[(p+1)&3]|g.can[(p+3)&3])&dr),par=g.can[q]&dr;bool hoch=x.h&x.T&x.bock;
    if(zog){std::string a="F Trumpf weiterziehen | "+wer+", ";ADD(a+(geg?"ein Gegner kann noch Trumpf haben":"nur der Partner kann noch Trumpf haben"),x.T,x.nt);
      if(geg&&x.d==0){ADD(a+Z(x.nT,4)+" eigene, "+Z(x.aus,4)+" draussen, "+(hoch?"hoechster Trumpf bei Dir":"hoechster Trumpf nicht bei Dir"),x.T,x.nt);ADD(a+(par?"Partner kann Trumpf haben, ":"Partner hat keinen mehr, ")+(hoch?"hoechster bei Dir":"hoechster nicht bei Dir"),x.T,x.nt);}}
    if(x.d==0&&g.trick<3){u64 b=1ULL<<(g.trump*9+8),n=b>>1,as=b>>2;if(!zog){if((x.h&b)&&(x.h&n))ADD("F Womit ziehen | Bauer und Nell in der Hand: Bauer statt anderer Trumpf",b,x.T&~b);
        if((x.h&b)&&!(x.h&n))ADD("F Womit ziehen | nur Bauer: Bauer statt anderer Trumpf",b,x.T&~b);if(!(x.h&b)&&(x.h&n))ADD("F Womit ziehen | nur Nell: kleiner Trumpf statt Nell",x.T&~n,n);if(!(x.h&b)&&!(x.h&n)&&(x.h&as))ADD("F Womit ziehen | Ass ohne Bauer und Nell: Ass statt kleiner",as,x.T&~as);}
      else if((g.played&b)&&(x.h&n))ADD("F Womit ziehen | Bauer ist weg, Nell in der Hand: mit dem Nell weiterziehen statt Nebenkarte",n,x.nt);}}
  if(x.tm&&x.d==2&&!gezogen(g)&&x.aus&&x.nT){ADD("F Partner zieht zuerst | mit "+Z(x.nT,3)+" Truempfen",x.T,x.nt);ADD("F Partner zieht zuerst mit dem hoechsten eigenen Trumpf statt einem kleinen",1ULL<<hi(x.h&x.T),x.T&~(1ULL<<hi(x.h&x.T)));}
  u64 nb=x.nt,B=x.bock&nb;int ph=g.trick<3?0:g.trick<6?1:2;const char*PH[]={"Stich 1 bis 3","Stich 4 bis 6","Stich 7 bis 9"};
  if(x.tm){bool aus=x.aus;u64 zwei=0;for(int s=0;s<4;s++)if((x.h&B&sm(s))&&pc(x.h&sm(s))>=2)zwei|=x.h&B&sm(s);
    if(x.h&B){std::string a="F Nebenbock anspielen | "+wer+", ";bool geg=((g.can[(p+1)&3]|g.can[(p+3)&3])&x.T&~g.played&~x.h);ADD(a+(geg?"ein Gegner kann stechen, ":"kein Gegner kann stechen, ")+PH[ph],B,ALL36&~B);}
    (void)aus;(void)zwei;}
  else{std::string ar=g.mode==OBEN?"Obenabe":"Undenufe";if(x.h&B)ADD("F "+ar+": Bock anspielen | "+wer+", "+PH[ph],B,ALL36&~B);
    if(x.h&B){u64 lang=0;int ml=0;for(int s=0;s<4;s++)if(x.h&B&sm(s))ml=std::max(ml,x.laeng[s]);for(int s=0;s<4;s++)if((x.h&B&sm(s))&&x.laeng[s]==ml)lang|=sm(s);ADD("F "+ar+": Bock aus der laengsten Farbe statt aus einer kuerzeren",B&lang,B&~lang);}
    if(!(x.h&B)){u64 lang=0;int ml=0;for(int s=0;s<4;s++)ml=std::max(ml,x.laeng[s]);for(int s=0;s<4;s++)if(x.laeng[s]==ml)lang|=sm(s);ADD("F "+ar+": ohne Bock die laengste Farbe anspielen | "+wer,lang,ALL36&~lang);}}
  // ohne Bock in den Nebenfarben: hoch oder tief, lang oder kurz
  u64 tiefk=0,hochk=0;for(int s=0;s<4;s++){u64 y=x.h&sm(s)&nb&~B;if(pc(y)>=2)tiefk|=1ULL<<lo(y),hochk|=1ULL<<hi(y);}ADD("F Anspielen ohne Bock: tiefe statt hohe Karte einer Farbe | "+std::string(x.tm?"Trumpf, ":g.mode==OBEN?"Obenabe, ":"Undenufe, ")+wer,tiefk,hochk);
  if(x.tm){u64 ein=0;for(int s=0;s<4;s++)if(x.laeng[s]==1)ein|=sm(s)&nb;ADD("F Einzelne Nebenkarte anspielen | "+wer+(x.nT?", hat Trumpf":", ohne Trumpf"),ein&~B,nb&~ein&~B);}
  u64 geg=0;for(int i=0;i<g.nh;i+=4)if((g.histp[i]^p)&1)geg|=sm(g.hist[i]/9);ADD(std::string("F Farbe der Gegner anspielen | ")+(x.tm?"Trumpf":"ohne Trumpf"),geg&nb,nb&~geg);
  u64 pk=0;int q=(p+2)&3;for(int s=0;s<4;s++)if(!(g.can[q]&sm(s)&~g.played&~x.h))pk|=sm(s);if(x.tm&&(g.can[q]&x.T&~g.played&~x.h))ADD("F Farbe anspielen, die der Partner nicht mehr hat (er kann stechen) | "+wer,pk&nb,nb&~pk);
  if(g.trick==6||g.trick==7){ADD(std::string("F Ende | Stich ")+(g.trick==6?"7":"8")+", Bock zuerst statt spaeter | "+(x.tm?"Trumpf":"ohne Trumpf"),x.bock,ALL36&~x.bock);}
  // Farbe des Partners nach Hoehe der angespielten Karte
  for(int i=0;i<g.nh;i+=4)if(g.histp[i]==q&&g.hist[i]/9!=g.trump){int c=g.hist[i],s=c/9;bool gew=g.hist[i]%9>=6;if((x.h&sm(s)))ADD(std::string("F Partnerfarbe zurueck | Partner hat ")+(gew?"hoch":"tief")+" angespielt, "+(x.tm?"Trumpf":"ohne Trumpf"),sm(s),nb&~sm(s));break;}}
static void fein_zu(const Game&g,u64 l,std::vector<Reg>&v){Lage x=lage(g);int p=x.p;std::string wer=x.d==0?"Ansager":x.d==2?"Partner":"Gegner",ar=x.tm?"Trumpf":g.mode==OBEN?"Obenabe":"Undenufe";u64 nb=x.nt,B=x.bock&nb;auto P=[&](int c){return (int)TB.pts[g.mode][c];};std::string platz=g.np==1?"Zweiter":g.np==2?"Dritter":"Letzter";
  if(x.hat&&x.L!=g.trump){u64 f=sm(x.L);if(x.l&x.bock&f)ADD("F Bock der verlangten Farbe zugeben | "+ar+", "+platz+(x.par_w?", Partner hat den Stich":", Gegner hat den Stich"),x.bock&f,f&~x.bock);
    u64 zehn=0;for(u64 k=l&f;k;k&=k-1)if(P(lo(k))>=8&&!((1ULL<<lo(k))&x.bock))zehn|=1ULL<<lo(k);if(!x.win)ADD("F Zehner sparen, wenn der Gegner den Stich hat und Du nicht uebernehmen kannst | "+ar+", "+platz,f&~zehn,zehn);
    if(x.win&&!(x.win&x.bock)&&!x.par_w)ADD("F Mit einer mittleren Karte uebernehmen, die nicht Bock ist | "+ar+", "+platz,x.win&f,f&~x.win);}
  if(!x.hat&&x.L!=g.trump){ // wegwerfen
    u64 par=0;u64 kurz=0,lang=0;int ml=0,mk=99;for(int s=0;s<4;s++)if(x.laeng[s]&&!(x.T&sm(s))){ml=std::max(ml,x.laeng[s]);mk=std::min(mk,x.laeng[s]);}for(int s=0;s<4;s++)if(!(x.T&sm(s))){if(x.laeng[s]==ml)lang|=sm(s);if(x.laeng[s]==mk)kurz|=sm(s);}(void)par;
    std::string wo=x.par_w?"Partner hat den Stich":"Gegner hat den Stich";if(ml>mk)ADD("F Wegwerfen aus der kuerzesten statt aus der laengsten Farbe | "+ar+", "+wo,kurz&nb,lang&nb);
    u64 mb=0;for(int s=0;s<4;s++)if(x.h&B&sm(s))mb|=sm(s);ADD("F Wegwerfen aus einer Farbe ohne eigenen Bock statt aus der Farbe mit Bock | "+ar+", "+wo,nb&~mb,nb&mb&~B);
    u64 z=0;for(int s=0;s<4;s++)if(x.laeng[s]==2&&(x.h&sm(s)&(1ULL<<(s*9+7)))&&!(x.h&B&sm(s))&&!(x.T&sm(s)))z|=sm(s)&~(1ULL<<(s*9+7));ADD("F Zweithoechste Karte zu zweit nicht blosslegen | "+ar+", "+wo,nb&~z&~B,z);
    u64 zehn=0;for(u64 k=l&nb&~B;k;k&=k-1)if(P(lo(k))>=8)zehn|=1ULL<<lo(k);if(!x.par_w)ADD("F Keinen Zehner (bei Obenabe und Undenufe auch keinen Achter) wegwerfen, Gegner hat den Stich | "+ar,nb&~zehn&~B,zehn);
    if(x.par_w)ADD("F Schmieren, Partner hat den Stich "+std::string(sicher(g,x)?"sicher":"nicht sicher")+" | "+ar+", "+platz,zehn,nb&~zehn&~B);}
  if(x.tm&&x.L==g.trump&&!(x.d&1)&&x.hat&&x.par_w){u64 f=x.T;(void)f;ADD("F Partner zieht Trumpf: teuren Trumpf geben | "+wer+", "+platz,[&]{u64 t=0;for(u64 k=l&x.T;k;k&=k-1){int q=P(lo(k));if(q>=10&&q<14)t|=1ULL<<lo(k);}return t;}(),[&]{u64 t=0;for(u64 k=l&x.T;k;k&=k-1)if(P(lo(k))<5)t|=1ULL<<lo(k);return t;}());}
  if(x.tm&&!x.hat&&x.L!=g.trump&&x.win&x.T&&x.nT>=2){u64 t=1ULL<<lo(x.win&x.T);ADD("F Stechen mit dem tiefsten statt mit einem hoeheren Trumpf",t,x.win&x.T&~t);}
  (void)p;}
static void regeln(const Game&g,std::vector<Reg>&v){v.clear();int p=g.turn();u64 h=g.hand[p],l=g.legal();auto add=[&](std::string n,u64 R,u64 O){R&=l;O&=l;if(R&&O)v.push_back({n,R,O});};
  bool tm=g.trump>=0;u64 T=tm?sm(g.trump):0,bock=0,nt=ALL36&~T;for(int s=0;s<4;s++){u64 u=sm(s)&~g.played;if(u)bock|=1ULL<<hi(u);}
  int d=(p-g.bidder)&3;std::string wer=d==0?"Ansager":d==2?"Partner des Ansagers":"Gegner";const char*art=g.mode==OBEN?"Obenabe":g.mode==UNDEN?"Undenufe":"Trumpf";
  u64 asse=0;for(int s=0;s<4;s++)asse|=1ULL<<(s*9+8);asse&=nt;
  auto P=[&](int c){return (int)TB.pts[g.mode][c];};u64 teuer=0;for(u64 x=l&nt;x;x&=x-1)if(P(lo(x))>=10)teuer|=1ULL<<lo(x);
  if(g.np==0){
    if(tm){u64 aussen=T&~g.played&~h;bool zog=false;for(int i=0;i<g.nh;i+=4)zog|=g.hist[i]/9==g.trump;
      if(aussen&&(h&T)){std::string z=zog?" (schon gezogen)":" (erstes Mal)";add("Trumpf anspielen | "+wer+z,T,nt);
        if(d==0&&!zog){int k=pc(h&T);add("Trumpf anspielen | Ansager erstes Mal mit "+std::to_string(std::min(k,6))+(k>=6?"+":"")+" Truempfen",T,nt);}}
      if(aussen&&!zog&&d==0){u64 b=1ULL<<(g.trump*9+8),n=b>>1;if(h&b)add("Mit dem Bauer ziehen statt mit anderem Trumpf | Ansager",b,T&~b);else if(h&n)add("Mit dem Nell ziehen ohne Bauer | Ansager",n,T&~n);}
      add(std::string("Ass anspielen (Nebenfarbe) | ")+wer+(aussen?", Truempfe noch draussen":", keine Truempfe mehr draussen"),asse,ALL36&~asse);}
    else add(std::string("Hoechste Karte einer Farbe (Bock) anspielen | ")+art+", "+wer,bock,ALL36&~bock);
    u64 pf=0;for(int i=0;i<g.nh;i+=4)if(g.histp[i]==((p+2)&3)&&g.hist[i]/9!=g.trump)pf|=sm(g.hist[i]/9);
    if(pf)add(std::string("Farbe des Partners zurueckspielen | ")+(tm?"Trumpfspiel":art),pf,nt&~pf);
    fein_an(g,l,v);return;}
  fein_zu(g,l,v);
  int L=g.tc[0]/9,pts=0;for(int i=0;i<g.np;i++)pts+=P(g.tc[i]);bool pw=((g.win-p)&3)==2;bool hat=h&sm(L);
  if(pw&&L!=g.trump){add(std::string("Schmieren (10er-Karte oder mehr geben), Partner gewinnt | ")+(tm?"Trumpf":art)+(g.np==3?", ich bin Letzter":", ein Gegner kommt noch"),teuer&~bock,nt&~teuer);
    if(g.np==3)add("Ass (Bock) dem Partner geben, ich bin Letzter",bock&teuer,nt&~teuer);}
  if(!hat&&L!=g.trump&&!pw)add(std::string("Ass wegwerfen, Gegner gewinnt | ")+(tm?"Trumpf":art),asse,nt&~asse);
  if(tm&&!hat&&L!=g.trump){std::string q=pts>=10?"10+ Punkte liegen":pts>=4?"4-9 Punkte liegen":"0-3 Punkte liegen";add(std::string(pw?"Partner mit Trumpf ueberstechen | ":"Mit Trumpf stechen, Gegner gewinnt | ")+q+(g.np==3?", Letzter":""),T,nt);}
  if(!tm&&hat&&g.np>=1&&g.tc[0]%9==8&&pc(h&sm(L))==2&&(h>>(L*9+7)&1)){u64 z=1ULL<<(L*9+7);bool par=((g.lead-p)&3)==2;add(std::string(g.mode==UNDEN?"Zu zweit die 7 auf den Sechser":"Zu zweit den Koenig auf das Ass")+(par?" | Partner spielt aus":" | Gegner spielt aus"),z,sm(L)&~z);}
}
int main(int ac,char**av){Brain*b=getBrain(av[1]);double sek=atof(av[2]);u64 sa=atoll(av[3]);int W=ac>4?atoi(av[4]):64;int nT=omp_get_max_threads();std::vector<Tab> tt(nT);double t0=omp_get_wtime();long sp=0;
  #pragma omp parallel reduction(+:sp)
  {int t=omp_get_thread_num();Rng r(0x52454745ULL+sa*1000003+t*7919);Tab&M=tt[t];Denker d;d.b=b;std::vector<Reg> v;std::vector<Game> ws;
   while(omp_get_wtime()-t0<sek){u64 h[4];deal(r,h);int f=r.below(4),m=b->bestBid(h[f],false);bool ps=m==PUSH;if(ps)m=b->bestBid(h[(f+2)&3],true);Game g;g.start(h,f,m,ps);sp++;
     while(!g.over()){int p=g.turn(),c0=b->best(g,p);regeln(g,v);
       if(W==0&&!v.empty()){float o[36],act[2400];u16 ff[200];int nn;View vw;b->cards(g,p,o,act,ff,nn,vw);int E[36];memset(E,-1,sizeof E);auto wert=[&](int c){if(E[c]<0){Game y=g;y.play(c);int q=d.ende(y);E[c]=(p&1)?157-q:q;}return E[c];};
         auto bst=[&](u64 x){int a=-1;for(;x;x&=x-1){int c=lo(x);if(a<0||o[c]>o[a])a=c;}return a;};for(auto&q:v){double D=wert(bst(q.R))-wert(bst(q.O));M[q.name].add(D,D,q.R>>c0&1);}}
       else if(W&&!v.empty()&&r.uni()<0.5){d.welten(r,g,p,W,W*4,ws);int n=ws.size();u64 l=g.legal();
         if(n==W){double A[36][2],E[36];for(u64 x=l;x;x&=x-1){int c=lo(x);A[c][0]=A[c][1]=0;std::vector<int> o(n);for(int i=0;i<n;i++){Game y=ws[i];y.play(c);int q=d.ende(y);A[c][i&1]+=((p&1)?157-q:q)*2.0/n;}Game y=g;y.play(c);int q=d.ende(y);E[c]=(p&1)?157-q:q;}
           for(auto&q:v){double D=0,Tr=0;for(int k=0;k<2;k++){int a=-1,z=-1;for(u64 x=q.R;x;x&=x-1){int c=lo(x);if(a<0||A[c][k]>A[a][k])a=c;}for(u64 x=q.O;x;x&=x-1){int c=lo(x);if(z<0||A[c][k]>A[z][k])z=c;}D+=(A[a][1-k]-A[z][1-k])/2;Tr+=(E[a]-E[z])/2;}
             M[q.name].add(D,Tr,q.R>>c0&1);}}}
       g.play(c0);}}}
  Tab A;for(auto&t:tt)for(auto&x:t){St&a=A[x.first];const St&c=x.second;a.n+=c.n;a.plus+=c.plus;a.minus+=c.minus;a.netz+=c.netz;a.s+=c.s;a.s2+=c.s2;a.e+=c.e;a.e2+=c.e2;}
  printf("%ld Spiele, %d Verteilungen je Stelle. Plus = Regel besser.\n",sp,W);
  for(auto&x:A){St&a=x.second;if(a.n<30)continue;double m=a.s/a.n,e=a.e/a.n;printf("%-78s n=%6ld  %+6.2f ± %.2f  echt %+6.2f ± %.2f  besser %3.0f%% schlechter %3.0f%%  KI macht es %3.0f%%\n",x.first.c_str(),a.n,m,sqrt((a.s2/a.n-m*m)/a.n),e,sqrt((a.e2/a.n-e*e)/a.n),100.*a.plus/a.n,100.*a.minus/a.n,100.*a.netz/a.n);}
}
