// Regelheft suchen: heftsuche NETZ SEK SAMEN BLAETTER_AUS BLAETTER_ZU AUSGABE
// An Stellen aus Spielen der KI wird jede erlaubte Karte mit den wirklich verteilten Karten und dem Netz zu Ende gespielt.
// Danach wird ein Regelbaum gewachsen: Lage -> einfache Kartenwahl, immer der Schnitt mit dem groessten Gewinn. Geprueft auf einer getrennten Haelfte.
#include "player.h"
#include "heftregeln.h"
#include <omp.h>
struct Z{u64 f;float v[16];float w;bool test;uint8_t eq;u32 gl;};
struct Kn{int f=-1,l=-1,r=-1,a=0;};
int main(int ac,char**av){Brain*b=getBrain(av[1]);double sek=atof(av[2]);u64 sa=atoll(av[3]);int T=omp_get_max_threads();std::vector<std::vector<Z>> D[2];D[0].resize(T);D[1].resize(T);double t0=omp_get_wtime();long sp=0;
 #pragma omp parallel reduction(+:sp)
 {int t=omp_get_thread_num();Rng r(0x48454654ULL+sa*1000003+t*7919);Denker d;d.b=b;while(omp_get_wtime()-t0<sek){u64 h[4];deal(r,h);int f=r.below(4),m=b->bestBid(h[f],false);bool ps=m==PUSH;if(ps)m=b->bestBid(h[(f+2)&3],true);Game g;g.start(h,f,m,ps);bool te=sp++%3==0;
   while(!g.over()){int p=g.turn(),c0=b->best(g,p);u64 l=g.legal();if(l&(l-1)){Lage x=lage(g);int E[36];memset(E,-1,sizeof E);auto wert=[&](int c){if(E[c]<0){Game y=g;y.play(c);int q=d.ende(y);E[c]=(p&1)?157-q:q;}return E[c];};
      int k=g.np?1:0;Z z;z.f=0;z.gl=0;z.test=te;z.w=1;for(int i=0;i<NL;i++)if(LD[i].f(g,x))z.f|=1ULL<<i;int e0=wert(c0);for(int a=0;a<(k?NF:NA);a++){int c=wahl(g,x,a);if(!(l>>c&1)){printf("FEHLER Wahl %d\n",a);exit(1);}z.v[a]=wert(c)-e0;if(c==c0)z.gl|=1u<<a;}D[k][t].push_back(z);}
     g.play(c0);}}}
 FILE*out=fopen(av[6],"w");double ges=0;for(int k=0;k<2;k++){std::vector<Z> a;for(auto&v:D[k])a.insert(a.end(),v.begin(),v.end());int A=k?NF:NA,B=atoi(av[4+k]);
  struct Bl{std::vector<u32> id;int kn;int a;double s;int f,al,ar;double g;};std::vector<Kn> K(1);std::vector<Bl> bl;
  auto best=[&](Bl&q){double S[16]={0};std::vector<std::array<double,16>> M(NL);for(auto&m:M)m.fill(0);
    #pragma omp parallel
    {double s[16]={0};std::vector<std::array<double,16>> m(NL);for(auto&y:m)y.fill(0);std::vector<long> nn(NL);
     #pragma omp for
     for(size_t i=0;i<q.id.size();i++){const Z&z=a[q.id[i]];if(z.test)continue;for(int j=0;j<A;j++)s[j]+=z.v[j];for(u64 f=z.f;f;f&=f-1){auto&y=m[lo(f)];for(int j=0;j<A;j++)y[j]+=z.v[j];}}
     #pragma omp critical
     {for(int j=0;j<A;j++)S[j]+=s[j];for(int i=0;i<NL;i++)for(int j=0;j<A;j++)M[i][j]+=m[i][j];}}
    q.a=0;for(int j=1;j<A;j++)if(S[j]>S[q.a])q.a=j;q.s=S[q.a];q.g=0;q.f=-1;for(int i=0;i<NL;i++){int x=0,y=0;for(int j=1;j<A;j++){if(M[i][j]>M[i][x])x=j;if(S[j]-M[i][j]>S[y]-M[i][y])y=j;}double G=M[i][x]+S[y]-M[i][y]-q.s;if(G>q.g+1e-6)q.g=G,q.f=i,q.al=x,q.ar=y;}};
  bl.push_back({{},0,0,0,0,0,0,0});for(u32 i=0;i<a.size();i++)bl[0].id.push_back(i);best(bl[0]);
  while((int)bl.size()<B){int w=-1;for(size_t i=0;i<bl.size();i++)if(bl[i].f>=0&&(w<0||bl[i].g>bl[w].g))w=i;if(w<0)break;Bl o=std::move(bl[w]);Bl x{{},(int)K.size(),0,0,0,0,0,0},y{{},(int)K.size()+1,0,0,0,0,0,0};K.resize(K.size()+2);K[o.kn].f=o.f;K[o.kn].l=x.kn;K[o.kn].r=y.kn;for(u32 i:o.id)(a[i].f>>o.f&1?x:y).id.push_back(i);best(x);best(y);bl[w]=std::move(x);bl.push_back(std::move(y));}
  double v=0;for(auto&q:bl){K[q.kn].a=q.a;double s=0;for(u32 i:q.id)if(a[i].test)s+=a[i].v[q.a];v+=s;}
  long tg=(sp+2)/3;printf("%s: %zu Stellen, %zu Blaetter, Verlust gegen die KI auf der Prüfhälfte %.2f Punkte pro Spiel (beide Parteien zusammen)\n",k?"Zugeben":"Ausspielen",a.size(),bl.size(),v/tg);ges+=v/tg;
  fprintf(out,"%zu\n",K.size());for(auto&q:K)fprintf(out,"%d %d %d %d\n",q.f,q.l,q.r,q.a);
  std::function<void(int,std::string,std::vector<u32>)> zeig=[&](int n,std::string t,std::vector<u32> id){if(K[n].f>=0){std::vector<u32> x,y;for(u32 i:id)(a[i].f>>K[n].f&1?x:y).push_back(i);zeig(K[n].l,t+" + "+LD[K[n].f].n,x);zeig(K[n].r,t+" + NICHT "+LD[K[n].f].n,y);return;}
    double s=0,g=0;long m=0;for(u32 i:id)if(a[i].test){m++;s+=a[i].v[K[n].a];g+=a[i].gl>>K[n].a&1;}printf("  %-60s n/Spiel %.2f  gleich wie KI %3.0f%%  Verlust pro Fall %+.2f |%s\n",(k?WF:WA)[K[n].a],(double)m/tg,100*g/std::max(1L,m),s/std::max(1L,m),t.c_str());};
  std::vector<u32> alle(a.size());for(u32 i=0;i<a.size();i++)alle[i]=i;zeig(0,"",alle);}
 fclose(out);printf("zusammen %.2f pro Spiel\n",ges);}
