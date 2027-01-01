// Spieler fuer Messungen: random | rechner:welten:durchspielungen:exaktAb | netz:datei
#pragma once
#include "solver.h"
#include "feat.h"
#include <memory>
#include <map>
struct Uct{struct Nd{int ch0;int8_t n,mv[9];int vis;float sum;};std::vector<Nd> t;
  static int rollout(Rng&r,Game&g){while(!g.over()){u64 l=g.legal();int k=pc(l);if(k>1){k=r.below(k);while(k--)l&=l-1;}g.play(lo(l));}return g.pts[0];}
  void expand(int i,const Game&g){u64 l=g.legal();int n=0;int8_t m[9];while(l){m[n++]=lo(l);l&=l-1;}int c=t.size();t.resize(c+n);Nd&d=t[i];d.ch0=c;d.n=n;for(int j=0;j<n;j++){d.mv[j]=m[j];t[c+j]=Nd{-1,0,{0},0,0};}}
  // ein Suchbaum je Verteilung; Wert und Besuche je Wurzelzug
  void run(Rng&r,const Game&root,int it){t.clear();t.reserve(it*6+100);t.push_back(Nd{-1,0,{0},0,0});expand(0,root);int path[40];
    for(int k=0;k<it;k++){Game g=root;int i=0,d=0;path[d++]=0;
      while(!g.over()){if(t[i].ch0<0){if(t[i].vis==0&&i)break;expand(i,g);}
        Nd&N=t[i];int b=0;if(N.n>1){bool mx=!(g.turn()&1);float bs=-1e9,lg=sqrtf(logf(N.vis+1.f));for(int j=0;j<N.n;j++){Nd&c=t[N.ch0+j];float s=c.vis?((mx?c.sum:c.vis-c.sum)/c.vis+0.35f*lg/sqrtf(c.vis)):1e6f+r.uni();if(s>bs){bs=s;b=j;}}}
        g.play(N.mv[b]);i=N.ch0+b;path[d++]=i;}
      float v=rollout(r,g)/157.f;while(d--){t[path[d]].vis++;t[path[d]].sum+=v;}}}
  float value(){Nd&N=t[0];int b=0;for(int j=1;j<N.n;j++)if(t[N.ch0+j].vis>t[N.ch0+b].vis)b=j;Nd&c=t[N.ch0+b];return 157*c.sum/c.vis;}
};
struct Player{virtual int bid(const u64 h[4],int fore,bool pushed)=0;virtual int card(const Game&g)=0;virtual ~Player(){} Rng r{1};};
struct RandomP:Player{int bid(const u64*,int,bool ps)override{return r.below(ps?6:7);}int card(const Game&g)override{u64 l=g.legal();int k=r.below(pc(l));while(k--)l&=l-1;return lo(l);}};
struct NetP:Player{const Brain*b;NetP(const Brain*x):b(x){}int bid(const u64 h[4],int fore,bool ps)override{return b->bestBid(h[ps?(fore+2)&3:fore],ps);}int card(const Game&g)override{return b->best(g,g.turn());}};
struct CalcP:Player{int W,I,X;Solver sv;Uct u;CalcP(int w,int i,int x):W(w),I(i),X(x),sv(19){}
  // mittlerer Wert je Spielart fuer die Partei des Ansagers, nur aus dessen eigener Hand
  void modes(u64 own,int seat,int fore,int worlds,int it,double*v){for(int m=0;m<6;m++)v[m]=0;for(int w=0;w<worlds;w++){u64 h[4];others(own,seat,h);for(int m=0;m<6;m++){Game g;g.start(h,fore,m,0);u.run(r,g,it);float x=u.value();v[m]+=((seat&1)?157-x:x)/worlds;}}}
  void others(u64 own,int seat,u64*h){int8_t c[27];int k=0;u64 x=ALL36&~own;while(x){c[k++]=lo(x);x&=x-1;}for(int i=26;i>0;i--)std::swap(c[i],c[r.below(i+1)]);h[seat]=own;for(int d=1;d<4;d++){u64 z=0;for(int i=0;i<9;i++)z|=1ULL<<c[(d-1)*9+i];h[(seat+d)&3]=z;}}
  int bid(const u64 h[4],int fore,bool ps)override{int s=ps?(fore+2)&3:fore;double v[7];modes(h[s],s,fore,W,I/4,v);int b=0;for(int m=1;m<6;m++)if(v[m]>v[b])b=m;if(ps)return b;
    // Schieben: Partner waehlt in jeder gedachten Verteilung selbst, nur aus seiner Hand
    double sum=0;int N=std::max(4,W/2);for(int w=0;w<N;w++){u64 x[4];others(h[s],s,x);int q=(s+2)&3;double pv[7];modes(x[q],q,fore,4,I/16,pv);int pb=0;for(int m=1;m<6;m++)if(pv[m]>pv[pb])pb=m;Game g;g.start(x,fore,pb,1);u.run(r,g,I/4);float y=u.value();sum+=((s&1)?157-y:y)/N;}
    return sum>v[b]?PUSH:b;}
  int card(const Game&g)override{u64 l=g.legal();if(!(l&(l-1)))return lo(l);int p=g.turn();double v[36]={0};
    for(int w=0;w<W;w++){Game o;if(!redeal(r,g,p,o))break;if(g.nh>=X){int x[36];sv.solveMoves(o,l,x);u64 k=l;while(k){int c=lo(k);k&=k-1;v[c]+=(p&1)?157-x[c]:x[c];}}
      else{u.run(r,o,I);auto&N=u.t[0];for(int j=0;j<N.n;j++)v[N.mv[j]]+=u.t[N.ch0+j].vis;}}
    int b=-1;while(l){int c=lo(l);l&=l-1;if(b<0||v[c]>v[b])b=c;}return b;}
};
static std::map<std::string,std::shared_ptr<Brain>> brains;
static Brain* getBrain(const std::string&f){auto&x=brains[f];if(!x){x=std::make_shared<Brain>();if(!x->load(f)){fprintf(stderr,"kann %s nicht laden\n",f.c_str());exit(1);}}return x.get();}
static Player* mk(const std::string&s){if(s=="random")return new RandomP;if(s.rfind("rechner",0)==0){int w=20,i=2000,x=16;sscanf(s.c_str(),"rechner:%d:%d:%d",&w,&i,&x);return new CalcP(w,i,x);}return new NetP(getBrain(s));}
