// Regelheft einstellen: regeltest NETZ ANSAGEDATEI SEK SAMEN SCHRAUBENDATEI [EIN]
// Immer eine Schraube aendern; behalten, was gegen die KI mehr Punkte holt (gleiche Karten fuer beide Fassungen), danach mit neuen Karten bestaetigen.
#include "player.h"
#include "regelspieler.h"
#include <omp.h>
int main(int ac,char**av){Brain*b=getBrain(av[1]);double sek=atof(av[3]),t0=omp_get_wtime();u64 sa=atoll(av[4]);Regelheft H;if(ac>6){FILE*f=fopen(av[6],"r");int i=0,v;while(i<NS&&fscanf(f,"%d%*[^\n]",&v)==1)H.q[i++]=v;fclose(f);}
 HeftP an("-",b,av[2]);
 auto spiel=[&](const Regelheft&R,u64 s,int N,std::vector<float>&o){o.resize(N);
   #pragma omp parallel for schedule(dynamic,64)
   for(int i=0;i<N;i++){Rng r(s*0x9E3779B97ULL+i*0x1234567ULL+77);u64 h[4];deal(r,h);int f=i&3,sum=0;for(int t=0;t<2;t++){auto R_=[&](int p){return (p&1)==t;};auto bid=[&](int p,bool ps){return R_(p)?an.bid(h,f,ps):b->bestBid(h[p],ps);};int m=bid(f,false);bool ps=m==PUSH;if(ps)m=bid((f+2)&3,true);Game g;g.start(h,f,m,ps);while(!g.over())g.play(R_(g.turn())?R.karte(g):b->best(g,g.turn()));sum+=t?157-g.pts[0]:g.pts[0];}o[i]=sum/2.f;}};
 auto ms=[&](const std::vector<float>&a,double&m,double&e){m=e=0;for(float x:a)m+=x;m/=a.size();for(float x:a)e+=(x-m)*(x-m);e=sqrt(e)/a.size();};
 std::vector<float> A,C;double m,e;spiel(H,sa,40000,A);ms(A,m,e);printf("Anfang: %.2f ± %.2f eigene Punkte gegen die KI\n",m,e);int runde=0,still=0;u64 s=sa+1;
 int st0=getenv("START")?atoi(getenv("START")):0;for(int i=st0;omp_get_wtime()-t0<sek&&still<NS;i=(i+1)%NS){if(!i)printf("-- Runde %d\n",++runde);still++;const int N=16000;spiel(H,s,N,A);int alt=H.q[i],bv=alt;double bg=0;std::vector<int> K;if(SCH[i].max<=8)for(int v=0;v<=SCH[i].max;v++)K.push_back(v);else for(int v:{0,2,4,6,8,10,12,14,17,20,24,40})if(v<=SCH[i].max)K.push_back(v);
   for(int v:K)if(v!=alt){Regelheft R=H;R.q[i]=v;spiel(R,s,N,C);for(int j=0;j<N;j++)C[j]-=A[j];ms(C,m,e);if(m>2.0*e&&m>bg)bg=m,bv=v;}
   s++;if(bv!=alt){Regelheft R=H;R.q[i]=bv;spiel(H,s,N*2,A);spiel(R,s,N*2,C);for(int j=0;j<N*2;j++)C[j]-=A[j];ms(C,m,e);s++;if(m>1.5*e){H=R;still=0;printf("%s: %d -> %d  %+.3f ± %.3f\n",SCH[i].n,alt,bv,m,e);fflush(stdout);}}}
 spiel(H,sa+900000,100000,A);ms(A,m,e);printf("Ende (neue Karten): %.2f zu %.2f ± %.2f gegen die KI, %.0f s\n",m,157-m,e,omp_get_wtime()-t0);FILE*f=fopen(av[5],"w");for(int i=0;i<NS;i++)fprintf(f,"%d %s\n",H.q[i],SCH[i].n);fclose(f);}
