// Auswertung: "analyse ansage NETZ N samen" -> was wird mit welchen Haenden angesagt
#include "player.h"
#include <string>
#include <array>
static const char*MN[7]={"Schaufel","Herz","Kreuz","Ecken","Obenabe","Undenufe","Schieben"};static const char*RN[9]={"6","7","8","9","10","Bauer","Dame","König","Ass"};
int main(int ac,char**av){std::string w=av[1];
 if(w=="ansage"){Brain*b=getBrain(av[2]);int N=atoi(av[3]);Rng r(0xA11A5ULL+atoi(av[4]));long cnt[2][7]={{0}};long len[2][10][2]={{{0}}};long bn[2][4][2]={{{0}}};
  for(int i=0;i<N;i++){u64 h[4];deal(r,h);for(int ps=0;ps<2;ps++){u64 x=h[ps];int m=b->bestBid(x,ps);cnt[ps][m]++;
    for(int f=0;f<4;f++){int n=pc(x&sm(f));int bu=x>>(f*9+5)&1,ne=x>>(f*9+3)&1;len[ps][n][0]++;len[ps][n][1]+=m==f;if(n==4){bn[ps][bu*2+ne][0]++;bn[ps][bu*2+ne][1]+=m==f;}}}}
  for(int ps=0;ps<2;ps++){printf("%s:",ps?"nach Schieben":"Vorhand");for(int m=0;m<7;m++)printf(" %s %.1f%%",MN[m],100.0*cnt[ps][m]/N);printf("\n  Farbe als Trumpf gewaehlt je Laenge:");for(int n=1;n<9;n++)if(len[ps][n][0]>50)printf(" %d:%.1f%%",n,100.0*len[ps][n][1]/len[ps][n][0]);
    printf("\n  4er-Farbe: ohne Bauer/Nell %.1f%%, nur Nell %.1f%%, nur Bauer %.1f%%, Bauer+Nell %.1f%%\n",100.*bn[ps][0][1]/bn[ps][0][0],100.*bn[ps][1][1]/bn[ps][1][0],100.*bn[ps][2][1]/bn[ps][2][0],100.*bn[ps][3][1]/bn[ps][3][0]);}}
 if(w=="trumpf"){Brain*b=getBrain(av[2]);int N=atoi(av[3]);Rng r(0xA11A5ULL+atoi(av[4]));std::map<std::string,std::array<long,2>> M;
  for(int i=0;i<N;i++){u64 h[4];deal(r,h);for(int ps=0;ps<2;ps++){int m=b->bestBid(h[ps],ps);u64 x=h[ps];for(int f=0;f<4;f++){int n=pc(x&sm(f));if(n<2)continue;auto H=[&](int c){return (x>>(f*9+c))&1;};int as=0;for(int q=0;q<4;q++)if(q!=f)as+=x>>(q*9+8)&1;char k[99];
    sprintf(k,"%s %d Karten, %s, %s",ps?"Partner":"Vorhand",std::min(n,6),H(5)&&H(3)?"Bauer+Nell":H(5)?"nur Bauer ":H(3)?"nur Nell  ":"keines    ",as==0?"0 Nebenasse":as==1?"1 Nebenass":"2+ Nebenasse");auto&e=M[k];e[0]++;e[1]+=m==f;}
    for(int z=0;z<2;z++){int a=0,bb=0;for(int q=0;q<4;q++){a+=x>>(q*9+(z?0:8))&1;bb+=(x>>(q*9+(z?0:8))&1)&&(x>>(q*9+(z?1:7))&1);}char k[99];sprintf(k,"%s %s: %d %s, davon %d mit %s",ps?"Partner":"Vorhand",z?"Undenufe":"Obenabe ",a,z?"Sechser":"Asse",bb,z?"7":"Koenig");auto&e=M[k];e[0]++;e[1]+=m==4+z;}}}
  for(auto&e:M)if(e.second[0]>200)printf("%-62s n=%7ld %5.1f%%\n",e.first.c_str(),e.second[0],100.*e.second[1]/e.second[0]);}
 if(w=="haende"){std::vector<Brain*>b;for(int i=4;i<ac;i++)b.push_back(getBrain(av[i]));Rng r(0xBEEFULL+atoi(av[3]));for(int i=0;i<atoi(av[2]);i++){u64 h[4];deal(r,h);for(int f=0;f<4;f++){printf("%s:",MN[f]);for(int c=8;c>=0;c--)if(h[0]>>(f*9+c)&1)printf(" %s",RN[c]);printf(" | ");}puts("");for(auto x:b){float q[7];x->bidQ(h[0],false,q);printf("   ");for(int m=0;m<7;m++)printf("%s %.0f  ",MN[m],q[m]);printf("=> %s\n",MN[x->bestBid(h[0],false)]);}}}
}
