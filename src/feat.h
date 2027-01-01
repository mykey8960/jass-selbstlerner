// Neutrale Eingaben: nur Karten, Reihenfolge, Spieler, Spielart, Ansager, Punkte, zwingende Ausschluesse.
// Farben werden nur umbenannt (Trumpf = Platz 0, Rest nach eigener Anfangshand), weil alle Farben gleichwertig sind.
#pragma once
#include "net.h"
enum{FB=2000,FC=2108,KINDS=3,BF=4*36*2};
struct View{int sl[4];int kind;}; 
static inline void sortSuits(u64 h,int trump,int*sl){int o[4],n=0;if(trump>=0)o[n++]=trump;int st=n;for(int f=0;f<4;f++)if(f!=trump)o[n++]=f;
  std::stable_sort(o+st,o+n,[&](int a,int b){return ((h>>(9*a))&511)>((h>>(9*b))&511);});for(int i=0;i<4;i++)sl[o[i]]=i;}
static inline View view(const Game&g,int p){View v;u64 h=g.hand[p];for(int i=0;i<g.nh;i++)if(g.histp[i]==p)h|=1ULL<<g.hist[i];sortSuits(h,g.trump,v.sl);v.kind=g.mode<4?0:g.mode-3;return v;}
static inline int mp(const View&v,int c){return v.sl[c/9]*9+c%9;}
// Spielersicht: NIE g.hand eines anderen lesen
static inline int feats(const Game&g,int p,const View&v,u16*f){int n=0;u64 h=g.hand[p];while(h){f[n++]=mp(v,lo(h));h&=h-1;}
  for(int i=0;i<g.nh;i++){int c=mp(v,g.hist[i]),q=(g.histp[i]-p)&3,t=i/4;f[n++]=36+(q*36+c)*9+t;f[n++]=1332+q*36+c;if(i%4==0)f[n++]=1476+q*36+c;if(t==g.trick)f[n++]=1620+q*36+c;}
  for(int d=1;d<4;d++){int q=(p+d)&3;u64 x=ALL36&~g.can[q]&~g.played&~g.hand[p];while(x){f[n++]=1764+(d-1)*36+mp(v,lo(x));x&=x-1;}}
  f[n++]=1872+((g.bidder-p)&3)*2+g.pushed; f[n++]=1880+g.trick*4+g.np; int me=p&1;
  f[n++]=1916+g.pts[me]/8; f[n++]=1936+g.pts[me^1]/8;
  if(g.np){f[n++]=1956+mp(v,g.tc[(g.win-g.lead)&3]);f[n++]=1992+((g.win-p)&3);}
  return n;}
// Zusatz nur fuer den Bewerter im Training (offene Karten)
static inline int oracleFeats(const Game&g,int p,const View&v,u16*f){int n=0;for(int d=1;d<4;d++){u64 x=g.hand[(p+d)&3];while(x){f[n++]=FB+(d-1)*36+mp(v,lo(x));x&=x-1;}}return n;}
static inline int bidFeats(u64 raw,int opt,bool pushed,u16*f){u64 h=0;int m=opt==PUSH?OBEN:opt;u64 x=raw;while(x){int c=lo(x);x&=x-1;h|=1ULL<<TB.toS[m][c];}int sl[4];sortSuits(h,opt<4?opt:-1,sl);int k=opt<4?0:opt-3;int n=0;while(h){int c=lo(h);h&=h-1;f[n++]=(k*2+pushed)*36+sl[c/9]*9+c%9;}return n;}
struct Brain{Net pi,bid;int type=0; // type 0 = Wahrscheinlichkeiten (PPO), 1 = Punkteschaetzung je Karte (DMC)
  long games=0; std::string name;
  void bidQ(u64 raw,bool pushed,float*q)const{u16 f[16];float act[1024];for(int o=0;o<(pushed?6:7);o++){int n=bidFeats(raw,o,pushed,f);q[o]=78.5f+40*bid.fwd(f,n,0,act)[0];}}
  // logits/Q je Staerkekarte
  void cards(const Game&g,int p,float*out,float*act,u16*f,int&n,View&v)const{v=view(g,p);n=feats(g,p,v,f);float*o=pi.fwd(f,n,v.kind*FB,act);for(int c=0;c<36;c++)out[c]=o[mp(v,c)];}
  int best(const Game&g,int p)const{u64 l=g.legal();if(!(l&(l-1)))return lo(l);float o[36],act[2048];u16 f[200];int n;View v;cards(g,p,o,act,f,n,v);int b=-1;while(l){int c=lo(l);l&=l-1;if(b<0||o[c]>o[b])b=c;}return b;}
  int bestBid(u64 raw,bool pushed)const{float q[7];bidQ(raw,pushed,q);int b=0;for(int i=1;i<(pushed?6:7);i++)if(q[i]>q[b])b=i;return b;}
  void save(const std::string&fn)const{std::string t=fn+".tmp";FILE*f=fopen(t.c_str(),"wb");fwrite("JASS1",1,5,f);fwrite(&type,4,1,f);fwrite(&games,8,1,f);pi.save(f);bid.save(f);fclose(f);rename(t.c_str(),fn.c_str());}
  bool load(const std::string&fn){FILE*f=fopen(fn.c_str(),"rb");if(!f)return false;char m[5];bool ok=fread(m,1,5,f)==5&&!memcmp(m,"JASS1",5)&&fread(&type,4,1,f)==1&&fread(&games,8,1,f)==1&&pi.load(f)&&bid.load(f);fclose(f);name=fn;return ok;}
};
