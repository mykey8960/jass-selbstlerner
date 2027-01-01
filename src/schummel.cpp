// Test gegen Schummeln: verdeckte Karten der anderen vertauschen -> Ansage und Karte muessen gleich bleiben.
#include "player.h"
int main(int ac,char**av){std::string s=av[1];int N=atoi(av[2]);Player*P=mk(s);Rng r(atoi(av[3]));long ok=0,bad=0,bb=0,bo=0;int chg=0;
 for(int i=0;i<N;i++){u64 h[4];deal(r,h);int f=r.below(4);
  for(int ps=0;ps<2;ps++){int p=ps?(f+2)&3:f;u64 x[4];int8_t c[27];int k=0;u64 o=ALL36&~h[p];while(o){c[k++]=lo(o);o&=o-1;}for(int j=26;j>0;j--)std::swap(c[j],c[r.below(j+1)]);x[p]=h[p];for(int d=1;d<4;d++){u64 z=0;for(int j=0;j<9;j++)z|=1ULL<<c[(d-1)*9+j];x[(p+d)&3]=z;}
   P->r=Rng(i);int a=P->bid(h,f,ps);P->r=Rng(i);int b=P->bid(x,f,ps);(a==b?bo:bb)++;}
  Game g;g.start(h,f,r.below(6),r.below(2));while(!g.over()){int p=g.turn();Game o;if(!redeal(r,g,p,o))return 1;chg+=memcmp(o.hand,g.hand,32)!=0;P->r=Rng(i*99+g.nh);int a=P->card(g);P->r=Rng(i*99+g.nh);int b=P->card(o);(a==b?ok:bad)++;
   if(r.below(2)){u64 l=g.legal();int k=r.below(pc(l));while(k--)l&=l-1;g.play(lo(l));}else g.play(a);}}
 printf("%s: Karten gleich %ld, verschieden %ld | Ansagen gleich %ld, verschieden %ld | wirklich vertauscht %d\n",s.c_str(),ok,bad,bo,bb,chg);return bad||bb;}
