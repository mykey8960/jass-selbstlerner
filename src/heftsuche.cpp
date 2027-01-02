// Regelheft suchen: heftsuche NETZ SEK SAMEN BLAETTER_AUS BLAETTER_ZU AUSGABE
// An Stellen aus Spielen der KI wird jede erlaubte Karte mit den wirklich verteilten Karten und dem Netz zu Ende gespielt.
// Danach wird ein Regelbaum gewachsen: Lage -> einfache Kartenwahl, immer der Schnitt mit dem groessten Gewinn. Geprueft auf einer getrennten Haelfte.
#include <functional>
#include "player.h"
#include <omp.h>
struct Z{u64 f;int16_t w[9];int8_t sel[NW];int8_t ki;bool test;};
struct Kn{int f=-1,l=-1,r=-1,a=0;};
int main(int ac,char**av){Brain*b=getBrain(av[1]);double sek=atof(av[2]);u64 sa=atoll(av[3]);int T=omp_get_max_threads();std::vector<std::vector<Z>> D[2];D[0].resize(T);D[1].resize(T);double t0=omp_get_wtime();long sp=0;const char*kr=ac>7?av[7]:"";std::vector<Player*> hp(T,nullptr);if(*kr)for(auto&q:hp)q=mk(kr); // kr: Spieler, dessen Spiele die Stellen liefern (sonst die KI)
 #pragma omp parallel reduction(+:sp)
 {int t=omp_get_thread_num();Rng r(0x48454654ULL+sa*1000003+t*7919);Denker d;d.b=b;while(omp_get_wtime()-t0<sek){u64 h[4];deal(r,h);int f=r.below(4),m=b->bestBid(h[f],false);bool ps=m==PUSH;if(ps)m=b->bestBid(h[(f+2)&3],true);Game g;g.start(h,f,m,ps);bool te=sp++%4==0;
   while(!g.over()){int p=g.turn(),c0=b->best(g,p);u64 l=g.legal();if(l&(l-1)){Lage x=lage(g);Z z;z.f=0;z.test=te;int ix[36],n=0;for(u64 k=l;k;k&=k-1){int c=lo(k);ix[c]=n;Game y=g;y.play(c);int q=d.ende(y);z.w[n++]=(p&1)?157-q:q;}z.ki=ix[c0];int e0=z.w[z.ki];for(int i=0;i<n;i++)z.w[i]-=e0;
      int k=g.np?1:0;for(int i=0;i<NL;i++)if(LD[i].f(g,x))z.f|=1ULL<<i;u64 G[NG];gruppen(g,x,G);int ers=ix[ordne(g,x,l,2)];for(int i=0;i<NG;i++)for(int o=0;o<NR;o++)z.sel[i*NR+o]=G[i]?ix[ordne(g,x,G[i],o)]:ers;D[k][t].push_back(z);}
     g.play(hp[t]&&(r.below(4)||1)?hp[t]->card(g):c0);}}}
 FILE*out=fopen(av[6],"w");double ges=0;for(int k=0;k<2;k++){std::vector<Z> a;for(auto&v:D[k]){a.insert(a.end(),v.begin(),v.end());v.clear();v.shrink_to_fit();}int B=atoi(av[4+k]);
  struct Bl{std::vector<u32> id;int kn;int a;double s;int f,al,ar;double g;};std::vector<Kn> K(1);std::vector<Bl> bl;typedef std::vector<float> VF;
  auto best=[&](Bl&q){std::vector<double> S(NW,0),M(NL*NW,0);
    #pragma omp parallel
    {std::vector<float> s(NW,0),m(NL*NW,0);float y[NW];long c=0;auto leer=[&]{
      #pragma omp critical
      {for(int j=0;j<NW;j++)S[j]+=s[j];for(int j=0;j<NL*NW;j++)M[j]+=m[j];}
      std::fill(s.begin(),s.end(),0);std::fill(m.begin(),m.end(),0);};
     #pragma omp for
     for(size_t i=0;i<q.id.size();i++){const Z&z=a[q.id[i]];if(z.test)continue;for(int j=0;j<NW;j++)y[j]=z.w[z.sel[j]];for(int j=0;j<NW;j++)s[j]+=y[j];for(u64 f=z.f;f;f&=f-1){float*w=&m[lo(f)*NW];for(int j=0;j<NW;j++)w[j]+=y[j];}if(++c%60000==0)leer();}
     leer();}
    q.a=0;for(int j=1;j<NW;j++)if(S[j]>S[q.a])q.a=j;q.s=S[q.a];q.g=0;q.f=-1;for(int i=0;i<NL;i++){double*w=&M[i*NW];int x=0,y=0;for(int j=1;j<NW;j++){if(w[j]>w[x])x=j;if(S[j]-w[j]>S[y]-w[y])y=j;}double G=w[x]+S[y]-w[y]-q.s;if(G>q.g+1e-3)q.g=G,q.f=i,q.al=x,q.ar=y;}};
  bl.push_back({{},0,0,0,0,0,0,0});for(u32 i=0;i<a.size();i++)bl[0].id.push_back(i);best(bl[0]);
  while((int)bl.size()<B){int w=-1;for(size_t i=0;i<bl.size();i++)if(bl[i].f>=0&&(w<0||bl[i].g>bl[w].g))w=i;if(w<0)break;Bl o=std::move(bl[w]);Bl x{{},(int)K.size(),0,0,0,0,0,0},y{{},(int)K.size()+1,0,0,0,0,0,0};K.resize(K.size()+2);K[o.kn].f=o.f;K[o.kn].l=x.kn;K[o.kn].r=y.kn;for(u32 i:o.id)(a[i].f>>o.f&1?x:y).id.push_back(i);best(x);best(y);bl[w]=std::move(x);bl.push_back(std::move(y));}
  double v=0;for(auto&q:bl){K[q.kn].a=q.a;double s=0;for(u32 i:q.id)if(a[i].test)s+=a[i].w[a[i].sel[q.a]];v+=s;}
  double tg=sp/4.;printf("%s: %zu Stellen, %zu Blaetter, Pruefhaelfte %.2f Punkte pro Spiel gegen die Karte der KI (beide Parteien zusammen)\n",k?"Zugeben":"Ausspielen",a.size(),bl.size(),v/tg);ges+=v/tg;
  fprintf(out,"%zu\n",K.size());for(auto&q:K)fprintf(out,"%d %d %d %d\n",q.f,q.l,q.r,q.a);
  std::function<void(int,std::string,std::vector<u32>)> zeig=[&](int n,std::string t,std::vector<u32> id){if(K[n].f>=0){std::vector<u32> x,y;for(u32 i:id)(a[i].f>>K[n].f&1?x:y).push_back(i);zeig(K[n].l,t+" + "+LD[K[n].f].n,x);zeig(K[n].r,t+" + NICHT "+LD[K[n].f].n,y);return;}
    double s=0,g=0;long m=0;for(u32 i:id)if(a[i].test){m++;int c=a[i].sel[K[n].a];s+=a[i].w[c];g+=c==a[i].ki;}printf("  [%s] n/Spiel %.2f wie KI %.0f%% pro Fall %+.2f |%s\n",wname(k,K[n].a).c_str(),m/tg,100*g/std::max(1L,m),s/std::max(1L,m),t.c_str());};
  std::vector<u32> alle(a.size());for(u32 i=0;i<a.size();i++)alle[i]=i;zeig(0,"",alle);}
 fclose(out);printf("zusammen %.2f pro Spiel\n",ges);}
