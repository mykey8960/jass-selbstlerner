// Lernen durch Spiel gegen sich selbst. Belohnung: nur die Endpunkte. Kein Jasswissen.
// verf=ppo : Spieler mit Wahrscheinlichkeiten, Bewerter sieht beim Training die offenen Karten (nur er)
// verf=dmc : Deep Monte Carlo, Spieler schaetzt Endpunkte je Karte
// verf=alle: an ausgelosten Stellen JEDE erlaubte Karte mit dem eigenen Netz zu Ende spielen und die Endpunkte vergleichen (Belohnung bleibt: nur Endpunkte)
#include "player.h"
#include <omp.h>
#include <chrono>
#include <map>
#include <filesystem>
#include <unistd.h>
namespace fs=std::filesystem;
static double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
struct Smp{u16 f[150];u16 fo[27];uint8_t n,no,kind,a;u64 legal;float lp,adv,ret,v,base;float qa[9];};
struct BidS{u16 f[9];uint8_t n;float y;};
int main(int ac,char**av){
  for(int i=1;i<ac;i++)if(!strcmp(av[i],"verf=denk")){execv("./denk",av);perror("denk");return 1;}
  std::map<std::string,std::string> A{{"dir","lauf"},{"verf","ppo"},{"seed","1"},{"h","256,256"},{"hc","256,256"},{"G","4096"},{"lr","0.0005"},{"lrmin","0.0001"},{"lrhalb","20e6"},{"ent","0.01"},{"entmin","0.002"},{"lam","0.9"},{"ep","2"},{"mb","8192"},{"clip","0.2"},{"eps","0.05"},{"tau","3"},{"sek","60"},{"spiele","1e12"},{"pool",""},{"poolanteil","0.3"},{"sichern","300"},{"orakel","1"},{"angriff","0"},{"anteil","0.35"},{"temp","8"},{"scharf","1"},{"boden","0"}};
  for(int i=1;i<ac;i++){std::string s=av[i];auto p=s.find('=');std::string k=s.substr(0,p);if(!A.count(k)){fprintf(stderr,"unbekannt: %s\n",k.c_str());return 1;}A[k]=s.substr(p+1);}
  auto num=[&](const char*k){return atof(A[k].c_str());};auto lst=[&](const char*k){std::vector<int>v;const char*s=A[k].c_str();while(*s){v.push_back(strtol(s,(char**)&s,10));if(*s==',')s++;}return v;};
  int T=omp_get_max_threads();std::string D=A["dir"];fs::create_directories(D);u64 seed=atoll(A["seed"].c_str());bool ppo=A["verf"]=="ppo",alle=A["verf"]=="alle",orc=num("orakel")>0;
  Rng r0(seed*7919+13);Brain B;Net V;Adam aP,aV,aB;double spent=0;
  if(B.load(D+"/stand.bin")){FILE*f=fopen((D+"/bewerter.bin").c_str(),"rb");if(f){if((ppo||alle)&&!V.load(f))return 2;if(fread(&spent,8,1,f)!=1)spent=0;fclose(f);}
    f=fopen((D+"/adam.bin").c_str(),"rb");if(f){for(Adam*a:{&aP,&aV,&aB}){size_t n;if(fread(&a->t,8,1,f)!=1||fread(&n,8,1,f)!=1)break;a->m.resize(n);a->v.resize(n);if(fread(a->m.data(),4,n,f)!=n||fread(a->v.data(),4,n,f)!=n){a->m.clear();a->v.clear();break;}}fclose(f);}
    r0=Rng(seed*7919+13+(u64)B.games*31);printf("fortgesetzt bei %ld Spielen\n",B.games);}
  else{B.type=ppo||alle?0:1;B.pi.init(KINDS*FB,lst("h"),36,r0);B.bid.init(BF,{128,64},1,r0);}
  if((ppo||alle)&&!V.n)V.init(KINDS*FC,lst("hc"),1,r0);
  int G=num("G");std::vector<std::vector<Smp>> buf(T);std::vector<std::vector<BidS>> bb(T);std::vector<FV> gP(T),gV(T),gB(T);
  for(int t=0;t<T;t++){gP[t].assign(B.pi.n,0);gV[t].assign(V.n,0);gB[t].assign(B.bid.n,0);}
  std::vector<std::string> pool;auto scan=[&]{pool.clear();if(A["pool"]!=""&&fs::exists(A["pool"]))for(auto&e:fs::directory_iterator(A["pool"]))if(e.path().extension()==".bin")pool.push_back(e.path().string());std::sort(pool.begin(),pool.end());};scan();
  double t0=now(),last=t0,lastLog=t0;long g0=B.games;int it=0;double sek=num("sek"),maxG=num("spiele");double roll=0,lern=0;
  auto save=[&]{double tot=spent+now()-t0;{FILE*f=fopen((D+"/bewerter.tmp").c_str(),"wb");if(ppo||alle)V.save(f);fwrite(&tot,8,1,f);fclose(f);rename((D+"/bewerter.tmp").c_str(),(D+"/bewerter.bin").c_str());}
    {FILE*f=fopen((D+"/adam.tmp").c_str(),"wb");for(Adam*a:{&aP,&aV,&aB}){size_t n=a->m.size();fwrite(&a->t,8,1,f);fwrite(&n,8,1,f);fwrite(a->m.data(),4,n,f);fwrite(a->v.data(),4,n,f);}fclose(f);rename((D+"/adam.tmp").c_str(),(D+"/adam.bin").c_str());}B.save(D+"/stand.bin");};
  while(now()-t0<sek&&B.games<maxG){
    double dec=pow(0.5,B.games/num("lrhalb"));float lr=std::max(num("lrmin"),num("lr")*dec),ent=std::max(num("entmin"),num("ent")*dec),lam=num("lam"),eps=num("eps"),tau=num("tau");
    double a0=now(); std::vector<std::shared_ptr<Brain>> opp; if(!pool.empty())for(int k=0;k<6;k++){auto b=std::make_shared<Brain>();if(b->load(pool[r0.below(pool.size())]))opp.push_back(b);}
    double sEnt=0,sVe=0;long nS=0;
    #pragma omp parallel reduction(+:sEnt,sVe,nS)
    {int t=omp_get_thread_num();auto&bu=buf[t];bu.clear();auto&bd=bb[t];bd.clear();Rng r(seed*1000003ULL+0x4C45524EULL*(u64)(B.games/G+1)+t*0x1234567ULL);float act[2400],o[36],q[7];
     #pragma omp for schedule(dynamic,8)
     for(int gi=0;gi<G;gi++){u64 h[4];deal(r,h);int f=r.below(4);const Brain*seat[4]={0,0,0,0}; // 0 = Schueler
       if(!opp.empty()&&r.uni()<num("poolanteil")){int w=num("angriff")>0?0:r.below(3),s=r.below(2);const Brain*x=opp[r.below(opp.size())].get(),*y=opp[r.below(opp.size())].get();
         if(w==0){seat[s]=seat[s+2]=x;}              // fremde Gegner
         else if(w==1){seat[r.below(4)]=x;}          // ein fremder Mitspieler oder Gegner
         else {seat[s]=x;seat[s+2]=x;seat[(s+1)&3]=y;}} // Schueler mit fremdem Partner gegen Fremde
       auto bid=[&](int p,bool ps){if(seat[p])return seat[p]->bestBid(h[p],ps);int n=ps?6:7;B.bidQ(h[p],ps,q);float m=-1e9,s=0;for(int i=0;i<n;i++)m=std::max(m,q[i]);for(int i=0;i<n;i++)s+=q[i]=expf((q[i]-m)/tau);float u=r.uni()*s;int b=0;while(b<n-1&&(u-=q[b])>0)b++;return b;};
       int b=bid(f,false);bool ps=b==PUSH;int nb=0;BidS bs[2];int bt[2];if(!seat[f]){bs[nb].n=bidFeats(h[f],b,false,bs[nb].f);bt[nb++]=f&1;}
       if(ps){int p=(f+2)&3;b=bid(p,true);if(!seat[p]){bs[nb].n=bidFeats(h[p],b,true,bs[nb].f);bt[nb++]=p&1;}}
       Game g;g.start(h,f,b,ps);size_t st=bu.size();
       // Kette aller Entscheidungen (auch fremde, falls Bewerter noetig)
       struct C{float v;int team;int idx;};C ch[36];int nc=0;
       while(!g.over()){u64 l=g.legal();if(!(l&(l-1))){g.play(lo(l));continue;}int p=g.turn();
         if(seat[p]&&!ppo){g.play(seat[p]->best(g,p));continue;}
         Smp s;View v;int n;u16 ff[200];
         if(seat[p]){v=view(g,p);n=feats(g,p,v,ff);}else B.cards(g,p,o,act,ff,n,v);
         memcpy(s.f,ff,2*std::min(n,150));s.n=n;s.kind=v.kind;s.no=orc?oracleFeats(g,p,v,s.fo):0;int me=g.pts[p&1],rem=157-g.pts[0]-g.pts[1];s.base=me+rem*0.5f;int c=-1;
         if(ppo){u16 fv[200];memcpy(fv,s.f,2*n);memcpy(fv+n,s.fo,2*s.no);float a2[2400];s.v=s.base+40*V.fwd(fv,n+s.no,v.kind*FC,a2)[0];ch[nc++]={s.v,p&1,seat[p]?-1:(int)(bu.size())};}
         if(seat[p]){g.play(seat[p]->best(g,p));continue;}
         if(ppo){float m=-1e9,z=0;u64 k=l;while(k){int x=lo(k);k&=k-1;m=std::max(m,o[x]);}k=l;while(k){int x=lo(k);k&=k-1;z+=o[x]=expf(o[x]-m);}float u=r.uni()*z;k=l;while(k){c=lo(k);k&=k-1;if((u-=o[c])<=0)break;}s.lp=logf(o[c]/z+1e-12f);k=l;while(k){int x=lo(k);k&=k-1;float pr=o[x]/z;sEnt-=pr*logf(pr+1e-12f);}}
         else if(alle){float m=-1e9,z=0,sh=num("scharf");u64 k=l;while(k){int x=lo(k);k&=k-1;m=std::max(m,o[x]);}k=l;while(k){int x=lo(k);k&=k-1;z+=o[x]=expf((o[x]-m)*sh);}float u=r.uni()*z;k=l;while(k){c=lo(k);k&=k-1;if((u-=o[c])<=0)break;}k=l;while(k){int x=lo(k);k&=k-1;float pr=o[x]/z;sEnt-=pr*logf(pr+1e-12f);}nS++;
           if(r.uni()>=num("anteil")){g.play(c);continue;}
           float q36[36];k=l;while(k){int x=lo(k);k&=k-1;Game y=g;y.play(x);while(!y.over()){int pp=y.turn();y.play((seat[pp]?seat[pp]:&B)->best(y,pp));}q36[mp(v,x)]=y.pts[p&1];}
           u64 ml=0;k=l;while(k){ml|=1ULL<<mp(v,lo(k));k&=k-1;}int j=0;while(ml){s.qa[j++]=q36[lo(ml)];ml&=ml-1;}}
         else{if(r.uni()<eps){int k=r.below(pc(l));u64 x=l;while(k--)x&=x-1;c=lo(x);}else{u64 k=l;while(k){int x=lo(k);k&=k-1;if(c<0||o[x]>o[c])c=x;}}}
         s.a=mp(v,c);s.legal=0;u64 k=l;while(k){s.legal|=1ULL<<mp(v,lo(k));k&=k-1;}s.ret=p&1;bu.push_back(s);g.play(c);}
       for(size_t i=st;i<bu.size();i++){int tm=(int)bu[i].ret;bu[i].ret=g.pts[tm];}
       if(ppo){float gae=0,nx=g.pts[0];for(int i=nc-1;i>=0;i--){float v0=ch[i].team?157-ch[i].v:ch[i].v;gae=nx-v0+lam*gae;nx=v0;if(ch[i].idx>=0){Smp&s=bu[ch[i].idx];s.adv=ch[i].team?-gae:gae;s.ret=s.v+s.adv;}float e=ch[i].v-g.pts[ch[i].team];sVe+=e*e;}nS+=nc;}else if(!alle)nS+=bu.size()-st;
       for(int i=0;i<nb;i++){bs[i].y=(g.pts[bt[i]]-78.5f)/40;bd.push_back(bs[i]);}}
    }
    double a1=now();roll+=a1-a0;
    std::vector<Smp*> all;for(auto&b:buf)for(auto&s:b)all.push_back(&s);double as=0;for(auto s:all)as+=s->adv*s->adv;float ia=ppo?1/(sqrt(as/all.size())+1e-6):0;double kl=0;long kn=0,qe=0;double qs=0;
    for(int e=0;e<(ppo?(int)num("ep"):1);e++){for(size_t i=all.size()-1;i>0;i--)std::swap(all[i],all[r0.below(i+1)]);int mb=num("mb");
      for(size_t b=0;b+mb<=all.size();b+=mb){
        #pragma omp parallel reduction(+:kl,kn,qs)
        {int t=omp_get_thread_num();auto&g=gP[t];auto&gv=gV[t];std::fill(g.begin(),g.end(),0);std::fill(gv.begin(),gv.end(),0);float act[2400],tmp[2400],d[36];
         #pragma omp for schedule(static)
         for(int i=0;i<mb;i++){Smp&s=*all[b+i];float*o=B.pi.fwd(s.f,s.n,s.kind*FB,act);memset(d,0,sizeof d);
           if(ppo){float m=-1e9,z=0,p[36];u64 k=s.legal;while(k){int x=lo(k);k&=k-1;m=std::max(m,o[x]);}k=s.legal;while(k){int x=lo(k);k&=k-1;z+=p[x]=expf(o[x]-m);}float H=0;k=s.legal;while(k){int x=lo(k);k&=k-1;p[x]/=z;H-=p[x]*logf(p[x]+1e-12f);}
             float lp=logf(p[s.a]+1e-12f),ra=expf(lp-s.lp),ad=s.adv*ia,c=num("clip")>0?0.2f:0.2f;kl+=s.lp-lp;kn++;bool cut=(ad>0&&ra>1+c)||(ad<0&&ra<1-c);float w=cut?0:-ad*ra;
             k=s.legal;while(k){int x=lo(k);k&=k-1;d[x]=w*((x==s.a)-p[x])+ent*p[x]*(logf(p[x]+1e-12f)+H);}
             B.pi.bwd(s.f,s.n,s.kind*FB,act,d,g.data(),tmp);
             u16 fv[200];memcpy(fv,s.f,2*s.n);memcpy(fv+s.n,s.fo,2*s.no);int n=s.n+s.no;float q=V.fwd(fv,n,s.kind*FC,act)[0];float dv=q-(s.ret-s.base)/40;V.bwd(fv,n,s.kind*FC,act,&dv,gv.data(),tmp);}
           else if(alle){ // Wahrscheinlichkeiten in Richtung der echten Punktunterschiede schieben; boden = Mindestgewicht fuer selten gespielte Karten
             int id[9],k9=0;u64 k=s.legal;float m=-1e9,z=0,p[9],w[9],W=0,wq=0,H=0,bo=num("boden");while(k){int x=lo(k);k&=k-1;id[k9++]=x;m=std::max(m,o[x]);}for(int j=0;j<k9;j++)z+=p[j]=expf(o[id[j]]-m);
             for(int j=0;j<k9;j++){p[j]/=z;H-=p[j]*logf(p[j]+1e-12f);w[j]=p[j]+(m-o[id[j]]<6?bo:0);W+=w[j];}for(int j=0;j<k9;j++)wq+=w[j]/W*s.qa[j];
             for(int j=0;j<k9;j++){float e=s.qa[j]-wq;d[id[j]]=-w[j]*e/num("temp")+ent*p[j]*(logf(p[j]+1e-12f)+H);qs+=p[j]*e*e;}kn++;B.pi.bwd(s.f,s.n,s.kind*FB,act,d,g.data(),tmp);}
           else{float y=(s.ret-s.base)/40,e=o[s.a]-y;d[s.a]=e;qs+=e*e*1600;kn++;B.pi.bwd(s.f,s.n,s.kind*FB,act,d,g.data(),tmp);}}
        }
        aP.step(B.pi,gP,1.f/mb,lr,0.5f);if(ppo)aV.step(V,gV,1.f/mb,lr*1.5f,1.f);}}
    std::vector<BidS*> ab;for(auto&b:bb)for(auto&s:b)ab.push_back(&s);for(size_t i=ab.size()-1;i>0;i--)std::swap(ab[i],ab[r0.below(i+1)]);int mbb=1024;
    for(size_t b=0;b+mbb<=ab.size();b+=mbb){
      #pragma omp parallel
      {int t=omp_get_thread_num();auto&g=gB[t];std::fill(g.begin(),g.end(),0);float act[512],tmp[512];
       #pragma omp for schedule(static)
       for(int i=0;i<mbb;i++){BidS&s=*ab[b+i];float d=B.bid.fwd(s.f,s.n,0,act)[0]-s.y;B.bid.bwd(s.f,s.n,0,act,&d,g.data(),tmp);}}
      aB.step(B.bid,gB,1.f/mbb,std::max(0.0002f,lr*2),1.f);}
    lern+=now()-a1;B.games+=G;it++;(void)qe;
    if(now()-lastLog>std::min(60.0,sek/4)||now()-t0>=sek||B.games>=maxG){lastLog=now();printf("%.2f Mio Spiele | %.0f/s | Spielen %.0f%% | Unordnung %.3f | Bewerterfehler %.1f | KL %.4f | lr %.5f | Pool %zu\n",B.games/1e6,(B.games-g0)/(now()-t0),100*roll/(roll+lern),sEnt/std::max(1L,nS),ppo?sqrt(sVe/std::max(1L,nS)):sqrt(qs/std::max(1L,kn)),kl/std::max(1L,kn),lr,pool.size());fflush(stdout);}
    if(now()-last>num("sichern")){last=now();save();scan();}
  }
  save();printf("fertig: %ld Spiele, %.0f s gesamt\n",B.games,spent+now()-t0);}
