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
// Netz mit Vorausdenken: verdeckte Karten passend zum bisherigen Spiel verteilen (gewichtet damit, wie gut die bisherigen
// Karten und Ansagen zu den Gewohnheiten des eigenen Netzes passen), jede Kandidatenkarte mit dem eigenen Netz zu Ende spielen.
static const float GLAUBE=getenv("GLAUBE")?atof(getenv("GLAUBE")):0.3f; // 1 = Gewichte voll, 0 = alle moeglichen Verteilungen gleich
struct Denker{const Brain*b;
  float prob(const Game&g,int c)const{u64 l=g.legal();int n=pc(l);if(n<2)return 1;float o[36],act[2400];u16 f[200];int k;View v;b->cards(g,g.turn(),o,act,f,k,v);float m=-1e9,z=0;u64 x=l;while(x){int q=lo(x);x&=x-1;m=std::max(m,o[q]);}x=l;float s=b->type?8.f:1.f;while(x){int q=lo(x);x&=x-1;z+=expf((o[q]-m)*s);}return 0.95f*expf((o[c]-m)*s)/z+0.05f/n;}
  static Game anfang(const Game&o){Game z=o;z.nh=0;z.np=0;z.trick=0;z.played=0;z.pts[0]=z.pts[1]=0;z.lead=z.win=o.fore;for(int p=0;p<4;p++)z.can[p]=ALL36;for(int i=0;i<o.nh;i++)z.hand[o.histp[i]]|=1ULL<<o.hist[i];return z;}
  float bidp(const Game&z,int p,int m,bool ps)const{u64 h=z.hand[p],raw=0;while(h){raw|=1ULL<<TB.toC[z.mode][lo(h)];h&=h-1;}float q[7];b->bidQ(raw,ps,q);int n=ps?6:7;float mx=-1e9,s=0;for(int i=0;i<n;i++)mx=std::max(mx,q[i]);for(int i=0;i<n;i++)s+=expf((q[i]-mx)/3);return 0.95f*expf((q[m]-mx)/3)/s+0.05f/n;}
  // log-Gewicht einer gedachten Verteilung aus Sicht von p
  float logw(const Game&o,int p)const{Game z=anfang(o);float w=0;if(o.pushed){if(o.fore!=p)w+=logf(bidp(z,o.fore,PUSH,false));int q=(o.fore+2)&3;if(q!=p)w+=logf(bidp(z,q,o.mode,true));}else if(o.fore!=p)w+=logf(bidp(z,o.fore,o.mode,false));
    for(int i=0;i<o.nh;i++){if(o.histp[i]!=p)w+=logf(prob(z,o.hist[i]));z.play(o.hist[i]);}return w;}
  // W gewichtete Verteilungen aus M Kandidaten ziehen
  void welten(Rng&r,const Game&g,int p,int W,int M,std::vector<Game>&out)const{std::vector<Game> c;std::vector<double> w;float mx=-1e9;std::vector<float> lw;for(int i=0;i<M;i++){Game o;if(!redeal(r,g,p,o))break;float l=GLAUBE*logw(o,p);c.push_back(o);lw.push_back(l);mx=std::max(mx,l);}
    double s=0;for(float l:lw){s+=exp(l-mx);w.push_back(s);}out.clear();double u=r.uni()*s/W;size_t j=0;for(int i=0;i<W&&!c.empty();i++){double t=u+i*s/W;while(j+1<w.size()&&w[j]<t)j++;out.push_back(c[j]);}}
  int ende(Game g)const{while(!g.over())g.play(b->best(g,g.turn()));return g.pts[0];}
};
struct SuchP:NetP{Denker d;int W;SuchP(const Brain*x,int w):NetP(x),W(w){d.b=x;}
  int card(const Game&g)override{u64 l=g.legal();int n=pc(l);if(n<2)return lo(l);int p=g.turn(),b0=b->best(g,p);std::vector<Game> ws;d.welten(r,g,p,W,W*3,ws);if(ws.empty())return b0;int cs[9],k=0;cs[k++]=b0;u64 x=l;while(x){int c=lo(x);x&=x-1;if(c!=b0)cs[k++]=c;}
    std::vector<float> v0;int best=b0;double bd=0;for(int i=0;i<k;i++){double s=0,s2=0;int m=0;for(auto&w:ws){Game z=w;z.play(cs[i]);float v=d.ende(z);if(p&1)v=157-v;if(!i){v0.push_back(v);continue;}float e=v-v0[m++];s+=e;s2+=e*e;if(m==W/4&&s/m<-6)break;}
      if(i&&m==(int)ws.size()){double mu=s/m,se=sqrt(std::max(0.0,s2/m-mu*mu)/m)+0.05;if(mu-se>bd){bd=mu-se;best=cs[i];}}}
    return best;}
};
// Regelspieler: spielt nur nach dem Regelheft (Regelbaum aus heftsuche). Ansage: nach Tabelle in DATEI.ansage, sonst wie das Netz b.
#include "heftregeln.h"
struct HeftP:Player{struct Kn{int f,l,r,a;};std::vector<Kn> K[2];const Brain*b;double AG[2][7][48];bool ag=false;
  HeftP(const std::string&d,const Brain*x,const std::string&an=""):b(x){FILE*f;if(d=="-"){f=fopen(an.c_str(),"r");if(!f)exit(1);ag=true;for(auto&x:AG)for(auto&y:x)for(auto&z:y)if(fscanf(f,"%lf",&z)!=1)exit(1);fclose(f);return;}f=fopen(d.c_str(),"r");if(!f){fprintf(stderr,"kein Heft %s\n",d.c_str());exit(1);}for(auto&k:K){int n;if(fscanf(f,"%d",&n)!=1)exit(1);k.resize(n);for(auto&q:k)if(fscanf(f,"%d %d %d %d",&q.f,&q.l,&q.r,&q.a)!=4)exit(1);}fclose(f);
    f=fopen((d+".ansage").c_str(),"r");if(f){ag=true;for(auto&x:AG)for(auto&y:x)for(auto&z:y)if(fscanf(f,"%lf",&z)!=1)exit(1);fclose(f);}}
  // Merkmale einer Hand fuer Ansage m: Anzahl je Art (siehe ansage_fit.py)
  static void mk(u64 h,int m,int*v){for(int i=0;i<48;i++)v[i]=0;v[0]=1;if(m<4){u64 t=h>>(9*m)&511;int n=pc(t),k=(t>>5&1?2:0)+(t>>3&1);v[1+std::min(n,6)*4+k]=1;for(int s=0;s<4;s++)if(s!=m){u64 y=h>>(9*s)&511;v[30]+=y>>8&1;v[31]+=(y>>7&3)==3;v[32]+=(y>>7&1)&&!(y>>8&1)&&pc(y)>=2;v[33]+=!y;}}
    else if(m<6){for(int s=0;s<4;s++){u64 y=h>>(9*s)&511;int a=0;while(a<9&&(m==OBEN?y>>(8-a)&1:y>>a&1))a++;v[10+std::min(a,5)]++;v[20]+=y>>2&1;int zw=m==OBEN?y>>7&1:y>>1&1;v[21]+=!a&&zw&&pc(y)>=2;v[22]+=!a&&!zw;if(a)v[23]+=pc(y);}}
    else {for(int s=0;s<4;s++){u64 y=h>>(9*s)&511;v[1]+=y>>8&1;v[2]+=y&1;v[3]+=y>>5&1;v[4]+=y>>3&1;}}}
  int bid(const u64 h[4],int fore,bool ps)override{u64 H=h[ps?(fore+2)&3:fore];if(!ag)return b->bestBid(H,ps);int be=0;double bw=-1e9;for(int m=0;m<(ps?6:7);m++){int v[48];mk(H,m,v);double w=0;for(int i=0;i<48;i++)w+=AG[ps][m][i]*v[i];if(w>bw)bw=w,be=m;}return be;}
  int card(const Game&g)override{u64 l=g.legal();if(!(l&(l-1)))return lo(l);Lage x=lage(g);auto&k=K[g.np?1:0];int n=0;while(k[n].f>=0)n=LD[k[n].f].f(g,x)?k[n].l:k[n].r;return wahl(g,x,k[n].a);}};
// Regelspieler: regel:SCHRAUBEN:ANSAGEDATEI:NETZ (Netz wird nur zum Laden gebraucht, entscheidet nichts)
#include "regelspieler.h"
struct RegelP:HeftP{Regelheft R;RegelP(const std::string&d,const std::string&an,const Brain*x):HeftP("-",x,an){R.lade(d.c_str());}int card(const Game&g)override{return R.karte(g);}};
// Hellseher (nur zum Messen der Obergrenze): sieht alle Karten. Bis Karte X jede Karte mit dem Netz zu Ende spielen, danach exakt rechnen.
struct HellP:NetP{Denker d;Solver sv;int X;HellP(const Brain*x,int k):NetP(x),sv(20),X(k){d.b=x;}
  int bid(const u64 h[4],int fore,bool ps)override{int be=0,bw=-1;for(int m=0;m<(ps?6:7);m++){Game g;if(m==PUSH){int bb=-1;for(int k=0;k<6;k++){g.start(h,fore,k,true);int q=d.ende(g);if(fore&1)q=157-q;bb=std::max(bb,q);}if(bb>bw){bw=bb;be=m;}continue;}g.start(h,fore,m,ps);int q=d.ende(g);if(fore&1)q=157-q;if(q>bw){bw=q;be=m;}}return be;}
  int card(const Game&g)override{u64 l=g.legal();if(!(l&(l-1)))return lo(l);int p=g.turn(),x[36];if(g.nh>=X)sv.solveMoves(g,l,x);else for(u64 k=l;k;k&=k-1){Game y=g;y.play(lo(k));x[lo(k)]=d.ende(y);}int b=b_(g,p),c0=b;for(u64 k=l;k;k&=k-1){int c=lo(k);if((p&1)?x[c]<x[b]:x[c]>x[b])b=c;}(void)c0;return b;}
  int b_(const Game&g,int p){return b->best(g,p);}
};
static std::map<std::string,std::shared_ptr<Brain>> brains;
static Brain* getBrain(const std::string&f){auto&x=brains[f];if(!x){x=std::make_shared<Brain>();if(!x->load(f)){fprintf(stderr,"kann %s nicht laden\n",f.c_str());exit(1);}}return x.get();}
static Player* mk(const std::string&s){if(s=="random")return new RandomP;if(s.rfind("rechner",0)==0){int w=20,i=2000,x=16;sscanf(s.c_str(),"rechner:%d:%d:%d",&w,&i,&x);return new CalcP(w,i,x);}if(s.rfind("heft:",0)==0){auto q=s.find(':',5);return new HeftP(s.substr(5,q-5),getBrain(s.substr(q+1)));}if(s.rfind("regel:",0)==0){auto a=s.find(':',6),c=s.find(':',a+1);return new RegelP(s.substr(6,a-6),s.substr(a+1,c-a-1),getBrain(s.substr(c+1)));}if(s.rfind("hell:",0)==0)return new HellP(getBrain(s.substr(5)),12);if(s.rfind("such:",0)==0){size_t q=s.rfind(':');return new SuchP(getBrain(s.substr(5,q-5)),atoi(s.c_str()+q+1));}return new NetP(getBrain(s));}
