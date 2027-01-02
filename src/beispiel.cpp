// Beispiele fuers Regelheft: beispiel NETZ SEK SAMEN WELTEN < Namen (je Zeile "tun|lassen;Lage") -> je Lage ein echtes Spiel der KI als JSON-Zeile.
// Beurteilt wird mit vielen moeglichen Verteilungen, die zum bisherigen Spiel passen, nicht mit den wirklich verteilten Karten.
#include "lagen.h"
#include <omp.h>
#include <iostream>
int main(int ac,char**av){Brain*b=getBrain(av[1]);double sek=atof(av[2]),t0=omp_get_wtime();u64 sa=atoll(av[3]);int W=atoi(av[4]);struct Au{std::string n;bool tun;int k=0;double best=1e9;std::string js;};std::vector<Au> A;std::string z;while(std::getline(std::cin,z)){auto i=z.find(';');if(i!=std::string::npos)A.push_back({z.substr(i+1),z.substr(0,i)=="tun"});}
 #pragma omp parallel
 {Rng r(0x42535053ULL+sa*1000003+omp_get_thread_num()*7919);Denker d;d.b=b;std::vector<Reg> v;std::vector<Game> ws;while(omp_get_wtime()-t0<sek){u64 h[4];deal(r,h);int f=r.below(4),m=b->bestBid(h[f],false);bool ps=m==PUSH;if(ps)m=b->bestBid(h[(f+2)&3],true);Game g;g.start(h,f,m,ps);
   while(!g.over()){int p=g.turn(),c0=b->best(g,p);if(g.trick<8){regeln(g,v);for(auto&q:v)for(auto&a:A)if(a.n==q.name){u64 gut=a.tun?q.R:q.O,sch=a.tun?q.O:q.R;if(!(gut>>c0&1)||a.k>=40)continue;
       float o[36],act[2400];u16 ff[200];int nn;View vw;b->cards(g,p,o,act,ff,nn,vw);int c1=-1;for(u64 x=sch;x;x&=x-1){int c=lo(x);if(c1<0||o[c]>o[c1])c1=c;}
       d.welten(r,g,p,W,W*4,ws);if((int)ws.size()<W)continue;double s0=0,s1=0,dd=0;int be=0,gl=0;for(auto&w:ws){Game y=w;y.play(c0);int u=d.ende(y);y=w;y.play(c1);int t=d.ende(y);if(p&1)u=157-u,t=157-t;s0+=u;s1+=t;double q2=u-t;dd+=q2*q2;be+=u-t>1;gl+=abs(u-t)<=1;}s0/=W;s1/=W;double se=sqrt((dd/W-(s0-s1)*(s0-s1))/W);
       // gesucht: klares, typisches Beispiel (Vorteil um 8 Punkte), bevorzugt frueh im Spiel
       double wert=fabs(s0-s1-8)+0.3*g.trick;if(s0-s1<2.5*se)continue;
       #pragma omp critical
       {a.k++;if(wert<a.best){a.best=wert;char B[3000];int n=0;auto K=[&](int c){n+=snprintf(B+n,3000-n,"%d",TB.toC[g.mode][c]);};n+=snprintf(B+n,3000-n,"{\"lage\":\"%s\",\"ansage\":%d,\"geschoben\":%d,\"rolle\":%d,\"stich\":%d,\"ich\":%d,\"ausspieler\":%d,\"hand\":[",a.n.c_str(),g.mode,(int)g.pushed,(p-g.bidder)&3,g.trick+1,p,g.lead);
           bool e=true;for(u64 x=g.hand[p];x;x&=x-1){if(!e)n+=snprintf(B+n,3000-n,",");e=false;K(lo(x));}n+=snprintf(B+n,3000-n,"],\"erlaubt\":[");e=true;for(u64 x=g.legal();x;x&=x-1){if(!e)n+=snprintf(B+n,3000-n,",");e=false;K(lo(x));}n+=snprintf(B+n,3000-n,"],\"verlauf\":[");for(int i=0;i<g.nh;i++){n+=snprintf(B+n,3000-n,"%s[%d,",i?",":"",g.histp[i]);K(g.hist[i]);n+=snprintf(B+n,3000-n,"]");}
           n+=snprintf(B+n,3000-n,"],\"karte\":");K(c0);n+=snprintf(B+n,3000-n,",\"statt\":");K(c1);snprintf(B+n,3000-n,",\"punkte\":%.1f,\"punkte_statt\":%.1f,\"se\":%.2f,\"besser\":%.0f,\"gleich\":%.0f,\"verteilungen\":%d}",s0,s1,se,100.*be/W,100.*gl/W,W);a.js=B;}}}}
     g.play(c0);}}}
 for(auto&a:A)printf("%s\n",a.js.empty()?("{\"lage\":\""+a.n+"\",\"fehlt\":1}").c_str():a.js.c_str());}
