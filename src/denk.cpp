// Lernen vom eigenen Vorausdenken (verf=denk). Der Schueler spielt gegen sich selbst. An Stellen, wo er schwankt, denkt er nach:
// W passende Verteilungen, jede Karte mit dem eigenen Netz zu Ende gespielt. Das Netz uebernimmt das Ergebnis. Einzige Quelle: Spielregeln und Endpunkte.
#include "player.h"
#include <omp.h>
#include <chrono>
#include <filesystem>
#include <deque>
static double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
struct Smp{u16 f[150];uint8_t n,kind;u64 legal;float t[9],w;};
int main(int ac,char**av){
  std::map<std::string,std::string> A{{"dir",""},{"seed","1"},{"sek","60"},{"W","100"},{"lr","0.0001"},{"tau","1.5"},{"puffer","300000"},{"wdh","8"},{"mb","1024"},{"sicher","0.1"},{"pool",""},{"poolanteil","0.2"},{"neu","512"},{"offline","0"}};
  for(int i=1;i<ac;i++){std::string s=av[i];auto p=s.find('=');A[s.substr(0,p)]=s.substr(p+1);} // Unbekanntes (Optionen von lern) wird uebergangen
  auto num=[&](const char*k){return atof(A[k].c_str());};std::string D=A["dir"];Brain B;if(!B.load(D+"/stand.bin"))return 2;int T=omp_get_max_threads(),W=num("W");u64 seed=atoll(A["seed"].c_str());
  Adam ad;std::vector<FV> g(T);for(auto&x:g)x.assign(B.pi.n,0);{FILE*f=fopen((D+"/adam_denk.bin").c_str(),"rb");if(f){size_t n;if(fread(&ad.t,8,1,f)==1&&fread(&n,8,1,f)==1&&n==B.pi.n){ad.m.resize(n);ad.v.resize(n);if(fread(ad.m.data(),4,n,f)!=n||fread(ad.v.data(),4,n,f)!=n){ad.m.clear();ad.v.clear();}}fclose(f);}}
  std::vector<Smp> R;size_t cap=num("puffer"),wp=0;{FILE*f=fopen((D+"/puffer.bin").c_str(),"rb");if(f){size_t n=0;if(fread(&n,8,1,f)==1&&fread(&wp,8,1,f)==1&&n<=cap){R.resize(n);if(fread(R.data(),sizeof(Smp),n,f)!=n){R.clear();wp=0;}}fclose(f);}}
  std::vector<std::shared_ptr<Brain>> pool;if(A["pool"]!=""&&std::filesystem::exists(A["pool"]))for(auto&e:std::filesystem::directory_iterator(A["pool"]))if(e.path().extension()==".bin"){auto b=std::make_shared<Brain>();if(b->load(e.path().string()))pool.push_back(b);}
  Denker d;d.b=&B;double t0=now(),sek=num("sek"),lg=t0;long ent=0,anders=0,sp=0,runde=0;double gew=0,ce=0;long cn=0;Rng r0(seed*7+B.games);float tau=num("tau"),lr=num("lr");
  while(now()-t0<sek){ runde++;std::vector<Smp> neu;int ziel=num("offline")>0?0:num("neu");
    #pragma omp parallel reduction(+:ent,anders,sp,gew)
    {Rng r(seed*1000003ULL+B.games*977ULL+runde*131071ULL+omp_get_thread_num()*0x1234567ULL);std::vector<Game> ws;float o[36],act[2400];
     while(true){bool voll;
       #pragma omp critical
       voll=(int)neu.size()>=ziel;
       if(voll||now()-t0>sek)break;
       u64 h[4];deal(r,h);int f=r.below(4);const Brain*S[4]={&B,&B,&B,&B};if(!pool.empty()&&r.uni()<num("poolanteil")){int w=r.below(3),s=r.below(2);const Brain*x=pool[r.below(pool.size())].get();if(w==0)S[s]=S[s+2]=x;else S[r.below(4)]=x;}
       int m=S[f]->bestBid(h[f],false);bool ps=m==PUSH;if(ps)m=S[(f+2)&3]->bestBid(h[(f+2)&3],true);Game G;G.start(h,f,m,ps);sp++;
       while(!G.over()){int p=G.turn();u64 l=G.legal();if(!(l&(l-1))){G.play(lo(l));continue;}if(S[p]!=&B){G.play(S[p]->best(G,p));continue;}
         Smp s;View v;int n;u16 ff[200];B.cards(G,p,o,act,ff,n,v);float mx=-1e9,z=0,pr[36];int b0=-1;u64 k=l;while(k){int c=lo(k);k&=k-1;if(o[c]>mx){mx=o[c];b0=c;}}k=l;while(k){int c=lo(k);k&=k-1;z+=pr[c]=expf(o[c]-mx);}
         bool klar=1/z>0.97f;if(klar&&r.uni()>num("sicher")){G.play(b0);continue;}
         d.welten(r,G,p,W,W*2,ws);if((int)ws.size()<W){G.play(b0);continue;}ent++;
         int v0[1024];double wert[36];wert[b0]=0;for(int i=0;i<W;i++){Game y=ws[i];y.play(b0);int q=d.ende(y);v0[i]=(p&1)?157-q:q;}
         k=l;while(k){int c=lo(k);k&=k-1;if(c==b0)continue;double a=0;int i=0;for(;i<W;i++){Game y=ws[i];y.play(c);int q=d.ende(y);a+=((p&1)?157-q:q)-v0[i];if(i==W/4&&a/i<-8){i++;break;}}wert[c]=a/i;}
         int be=b0;float y[36],ym=-1e9,ys=0;k=l;while(k){int c=lo(k);k&=k-1;if(wert[c]>wert[be])be=c;y[c]=logf(pr[c]/z+1e-4f)+wert[c]/tau;ym=std::max(ym,y[c]);}k=l;while(k){int c=lo(k);k&=k-1;ys+=y[c]=expf(y[c]-ym);}
         if(be!=b0){anders++;gew+=wert[be];}
         memcpy(s.f,ff,2*std::min(n,150));s.n=n;s.kind=v.kind;s.legal=0;float yy[36];k=l;while(k){int c=lo(k);k&=k-1;int q=mp(v,c);s.legal|=1ULL<<q;yy[q]=y[c]/ys;}int j=0;k=s.legal;while(k){s.t[j++]=yy[lo(k)];k&=k-1;}s.w=klar?3:1;
         #pragma omp critical
         neu.push_back(s);
         G.play(wert[be]>1?be:b0);}}}
    for(auto&s:neu){if(R.size()<cap)R.push_back(s);else{R[wp]=s;wp=(wp+1)%cap;}}
    int mb=num("mb");if(R.size()<4096)continue;int st=num("offline")>0?num("offline"):std::max(1.0,neu.size()*num("wdh")/mb);
    for(int q=0;q<st;q++){std::vector<int> id(mb);for(auto&i:id)i=r0.below(R.size());
      #pragma omp parallel reduction(+:ce,cn)
      {int t=omp_get_thread_num();std::fill(g[t].begin(),g[t].end(),0);float act[2400],tmp[2400],dd[36];
       #pragma omp for schedule(static)
       for(int i=0;i<mb;i++){Smp&s=R[id[i]];float*o=B.pi.fwd(s.f,s.n,s.kind*FB,act);memset(dd,0,sizeof dd);float m=-1e9,z=0,p[36];u64 k=s.legal;while(k){int x=lo(k);k&=k-1;m=std::max(m,o[x]);}k=s.legal;while(k){int x=lo(k);k&=k-1;z+=p[x]=expf(o[x]-m);}
         int j=0;k=s.legal;while(k){int x=lo(k);k&=k-1;p[x]/=z;dd[x]=s.w*(p[x]-s.t[j]);if(s.t[j]>1e-9f)ce+=s.t[j]*logf(s.t[j]/(p[x]+1e-9f));j++;}cn++;B.pi.bwd(s.f,s.n,s.kind*FB,act,dd,g[t].data(),tmp);}}
      ad.step(B.pi,g,1.f/mb,lr,0.5f);}
    if(num("offline")>0){printf("offline: %zu Stellen, %d Schritte, Abstand %.4f\n",R.size(),st,ce/cn);B.save(D+"/stand.bin");return 0;}
    if(now()-lg>std::min(60.0,sek/4)){lg=now();printf("denk: %ld Spiele, %ld Stellen (%.0f/s), andere Karte %.1f%%, dort %.2f Punkte, Abstand zum Vorausdenken %.4f, Puffer %zu\n",sp,ent,ent/(now()-t0),100.*anders/std::max(1L,ent),gew/std::max(1L,anders),ce/std::max(1L,cn),R.size());fflush(stdout);ce=cn=0;}}
  B.games+=sp;B.save(D+"/stand.bin");FILE*f=fopen((D+"/puffer.tmp").c_str(),"wb");size_t n=R.size();fwrite(&n,8,1,f);fwrite(&wp,8,1,f);fwrite(R.data(),sizeof(Smp),n,f);fclose(f);rename((D+"/puffer.tmp").c_str(),(D+"/puffer.bin").c_str());
  f=fopen((D+"/adam_denk.tmp").c_str(),"wb");n=ad.m.size();fwrite(&ad.t,8,1,f);fwrite(&n,8,1,f);fwrite(ad.m.data(),4,n,f);fwrite(ad.v.data(),4,n,f);fclose(f);rename((D+"/adam_denk.tmp").c_str(),(D+"/adam_denk.bin").c_str());
  printf("fertig denk: %ld Spiele, %ld Stellen, %ld Spiele gesamt\n",sp,ent,B.games);}
