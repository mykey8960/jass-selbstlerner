// Spielkern: Schieber nach AUFTRAG.txt Abschnitt 2.
// Aussen: Karte = Farbe*9+Rang. Innen (nach der Ansage): "Staerkekarte" = Farbe*9+Staerke,
// so dass hoehere Bits immer die staerkere Karte sind.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
typedef uint64_t u64; typedef uint32_t u32;
static const u64 ALL36=(1ULL<<36)-1;
static inline u64 sm(int s){return 0x1FFULL<<(9*s);}
static inline int pc(u64 x){return __builtin_popcountll(x);}
static inline int lo(u64 x){return __builtin_ctzll(x);}
static inline int hi(u64 x){return 63-__builtin_clzll(x);}
enum{OBEN=4,UNDEN=5,PUSH=6};
// Rang 0=6 1=7 2=8 3=9 4=10 5=Bauer 6=Dame 7=Koenig 8=Ass
static const int TR_STR[9]={0,1,2,7,3,8,4,5,6};
static const int P_NORM[9]={0,0,0,0,10,2,3,4,11}, P_TR[9]={0,0,0,14,10,20,3,4,11},
                 P_OB[9]={0,0,8,0,10,2,3,4,11}, P_UN[9]={11,0,8,0,10,2,3,4,0};
struct Tables{ uint8_t toS[6][36], toC[6][36]; uint8_t pts[6][36];
  Tables(){for(int m=0;m<6;m++)for(int c=0;c<36;c++){int s=c/9,r=c%9,t=r,p=P_NORM[r];
    if(m<4&&s==m){t=TR_STR[r];p=P_TR[r];} if(m==OBEN)p=P_OB[r]; if(m==UNDEN){t=8-r;p=P_UN[r];}
    toS[m][c]=s*9+t; toC[m][s*9+t]=c; pts[m][s*9+t]=p;}}};
static const Tables TB;
struct Rng{u64 s[2]; Rng(u64 seed=1){s[0]=sm64(seed);s[1]=sm64(seed);}
  static u64 sm64(u64&x){u64 z=(x+=0x9E3779B97F4A7C15ULL);z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL;z=(z^(z>>27))*0x94D049BB133111EBULL;return z^(z>>31);}
  u64 next(){u64 a=s[0],b=s[1],r=a+b;b^=a;s[0]=((a<<24)|(a>>40))^b^(b<<16);s[1]=(b<<37)|(b>>27);return r;}
  u32 below(u32 n){return (u32)(((next()>>32)*(u64)n)>>32);}
  float uni(){return (next()>>40)*(1.0f/16777216.0f);}};
struct Game{
  u64 hand[4];   // Staerkekarten der Spieler
  u64 can[4];    // was ein Spieler noch halten KOENNTE (nur zwingend aus den Regeln)
  int mode,trump,lead,np,trick,fore,bidder; bool pushed;
  int8_t tc[4]; int win; // Karten des laufenden Stichs, Sitz des bisherigen Gewinners
  int pts[2];
  int8_t hist[36]; int8_t histp[36]; int nh; u64 played;
  void start(const u64 rawHand[4],int f,int m,bool psh){
    mode=m;trump=m<4?m:-1;fore=f;pushed=psh;bidder=psh?(f+2)&3:f;lead=f;np=0;trick=0;pts[0]=pts[1]=0;nh=0;played=0;win=f;
    for(int p=0;p<4;p++){hand[p]=0;u64 h=rawHand[p];while(h){int c=lo(h);h&=h-1;hand[p]|=1ULL<<TB.toS[m][c];}can[p]=ALL36;}}
  int turn()const{return (lead+np)&3;}
  u64 legal()const{u64 h=hand[turn()]; if(np==0)return h; int L=tc[0]/9; u64 sl=h&sm(L);
    if(trump<0)return sl?sl:h;
    if(L==trump){ if(!sl||sl==(1ULL<<(trump*9+8)))return h; return sl;}
    u64 tr=h&sm(trump), up=tr; int w=tc[(win-lead)&3];
    if(w/9==trump) up=tr&~((2ULL<<w)-1);
    u64 l=(sl?sl:(h&~sm(trump)))|up; return l?l:h;}
  void play(int c){ int p=turn(); int w=np?tc[(win-lead)&3]:-1;
    if(np){int L=tc[0]/9,s=c/9;            // zwingende Schluesse
      if(L==trump){if(s!=L)can[p]&=~(sm(L)&~(1ULL<<(L*9+8)));}
      else if(s!=L){ if(s!=trump)can[p]&=~sm(L);
        else if(w/9==trump&&c<w) can[p]&=sm(trump)&((1ULL<<w)-1); }}
    hand[p]&=~(1ULL<<c); played|=1ULL<<c; hist[nh]=c; histp[nh++]=p;
    if(!np)win=p; else if(c/9==w/9?c>w:c/9==trump)win=p;
    tc[np++]=c;
    if(np==4){int s=0;for(int i=0;i<4;i++)s+=TB.pts[mode][tc[i]]; if(++trick==9)s+=5; pts[win&1]+=s; lead=win;np=0;}}
  bool over()const{return trick==9;}
  // moegliche verdeckte Karten von q aus Sicht von p
  u64 maybe(int p,int q)const{return q==p?hand[p]:can[q]&~played&~hand[p];}
  int cnt(int q)const{return 9-trick-(((q-lead)&3)<np);}
};
static inline void deal(Rng&r,u64 h[4]){int8_t c[36];for(int i=0;i<36;i++)c[i]=i;for(int i=35;i>0;i--)std::swap(c[i],c[r.below(i+1)]);
  for(int p=0;p<4;p++){h[p]=0;for(int i=0;i<9;i++)h[p]|=1ULL<<c[p*9+i];}}
// Verdeckte Karten aus Sicht von p neu verteilen, passend zu allen zwingenden Schluessen.
static inline bool redeal(Rng&r,const Game&g,int p,Game&o){
  o=g; int q[3]={(p+1)&3,(p+2)&3,(p+3)&3}; u64 un=ALL36&~g.played&~g.hand[p]; u64 m[3];int n[3];
  for(int i=0;i<3;i++){m[i]=g.can[q[i]]&un;n[i]=g.cnt(q[i]);}
  int8_t c[36];int k=0; while(un){c[k++]=lo(un);un&=un-1;}
  for(int tr=0;tr<200;tr++){ int rem[3]={n[0],n[1],n[2]};u64 h[3]={0,0,0};
    for(int i=k-1;i>0;i--)std::swap(c[i],c[r.below(i+1)]);
    // eingeschraenkte Karten zuerst
    bool ok=true;
    for(int w=1;w<=3&&ok;w++)for(int i=0;i<k&&ok;i++){int a=0;for(int j=0;j<3;j++)a+=(m[j]>>c[i])&1; if(a!=w)continue;
      int tot=0;for(int j=0;j<3;j++)if((m[j]>>c[i])&1)tot+=rem[j]; if(!tot){ok=false;break;}
      int x=r.below(tot);for(int j=0;j<3;j++)if((m[j]>>c[i])&1){x-=rem[j];if(x<0){h[j]|=1ULL<<c[i];rem[j]--;break;}}}
    if(!ok)continue;
    // Tausch-Schritte, damit jede passende Verteilung gleich wahrscheinlich wird
    bool restricted=false;for(int j=0;j<3;j++)if(pc(m[j])!=k&&n[j])restricted=true;
    if(restricted){int8_t ow[36];for(int i=0;i<k;i++)for(int j=0;j<3;j++)if((h[j]>>c[i])&1)ow[i]=j;
      for(int s=0;s<6*k;s++){int a=r.below(k),b=r.below(k);int x=ow[a],y=ow[b];if(x!=y&&((m[y]>>c[a])&1)&&((m[x]>>c[b])&1)){ow[a]=y;ow[b]=x;}}
      h[0]=h[1]=h[2]=0;for(int i=0;i<k;i++)h[ow[i]]|=1ULL<<c[i];}
    for(int j=0;j<3;j++)o.hand[q[j]]=h[j]; return true;}
  return false;}
