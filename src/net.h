// Kleines neuronales Netz: duenn besetzte Eingabe, dichte Schichten mit ReLU, lineare Ausgabe. Adam.
#pragma once
#include "game.h"
#include <cmath>
#include <cstdio>
#include <string>
#include <sys/mman.h>
#include <cstdlib>
typedef uint16_t u16;
// grosse Speicherseiten: spart Zeit beim verstreuten Zugriff auf die Eingabeschicht
template<class T>struct Huge{typedef T value_type;Huge(){}template<class U>Huge(const Huge<U>&){}T*allocate(size_t n){size_t b=(n*sizeof(T)+(1<<21)-1)>>21<<21;void*p=aligned_alloc(1<<21,b);if(!p)throw std::bad_alloc();madvise(p,b,MADV_HUGEPAGE);return(T*)p;}void deallocate(T*p,size_t){free(p);}template<class U>bool operator==(const Huge<U>&)const{return true;}template<class U>bool operator!=(const Huge<U>&)const{return false;}};
typedef std::vector<float,Huge<float>> FV;
struct Net{
  int F=0,O=0; std::vector<int> H; FV w; std::vector<size_t> oW,oB; size_t n=0; int actMax=0;
  void init(int f,std::vector<int> h,int o,Rng&r){F=f;H=h;O=o;layout();auto g=[&]{float s=0;for(int i=0;i<12;i++)s+=r.uni();return s-6;};
    for(size_t i=0;i<(size_t)F*H[0];i++)w[i]=g()*0.05f;
    for(size_t l=1;l<=H.size();l++){int a=H[l-1],b=l<H.size()?H[l]:O;float sc=l<H.size()?sqrtf(2.f/a):0.1f/sqrtf(a);for(int i=0;i<a*b;i++)w[oW[l]+i]=g()*sc;}}
  void layout(){oW.clear();oB.clear();n=0;actMax=0;oW.push_back(0);n=(size_t)F*H[0];oB.push_back(n);n+=H[0];actMax+=H[0];
    for(size_t l=1;l<=H.size();l++){int b=l<H.size()?H[l]:O;oW.push_back(n);n+=(size_t)H[l-1]*b;oB.push_back(n);n+=b;actMax+=b;}w.assign(n,0);}
  // act: alle Aktivierungen hintereinander; Rueckgabe: Zeiger auf Ausgabe
  float* fwd(const u16*ix,int k,int off,float*act)const{int h=H[0];float*__restrict y=act;const float*b=&w[oB[0]];for(int j=0;j<h;j++)y[j]=b[j];
    int i=0;for(;i+4<=k;i+=4){const float*a=&w[(size_t)(ix[i]+off)*h],*c=&w[(size_t)(ix[i+1]+off)*h],*d=&w[(size_t)(ix[i+2]+off)*h],*e=&w[(size_t)(ix[i+3]+off)*h];for(int j=0;j<h;j++)y[j]+=a[j]+c[j]+d[j]+e[j];}
    for(;i<k;i++){const float*a=&w[(size_t)(ix[i]+off)*h];for(int j=0;j<h;j++)y[j]+=a[j];}
    for(int j=0;j<h;j++)y[j]=y[j]>0?y[j]:0;
    float*x=act;for(size_t l=1;l<=H.size();l++){int a=H[l-1],m=l<H.size()?H[l]:O;float*__restrict z=x+a;const float*W=&w[oW[l]],*B=&w[oB[l]];for(int j=0;j<m;j++)z[j]=B[j];
      int id[4],q=0;for(int i=0;i<a;i++)if(x[i]!=0){id[q++]=i;if(q==4){const float*A=W+id[0]*m,*C=W+id[1]*m,*D=W+id[2]*m,*E=W+id[3]*m;float p=x[id[0]],r=x[id[1]],s=x[id[2]],t=x[id[3]];for(int j=0;j<m;j++)z[j]+=p*A[j]+r*C[j]+s*D[j]+t*E[j];q=0;}}
      while(q--){const float*A=W+id[q]*m;float p=x[id[q]];for(int j=0;j<m;j++)z[j]+=p*A[j];}
      if(l<H.size())for(int j=0;j<m;j++)z[j]=z[j]>0?z[j]:0; x=z;}
    return x;}
  // dOut = Ableitung nach Ausgabe; g = Gradientensumme; tmp mind. so gross wie act
  void bwd(const u16*ix,int k,int off,const float*act,const float*dOut,float*g,float*tmp)const{
    int L=H.size();const float*x=act;std::vector<const float*>xs;const float*xx[8];for(int l=0;l<L;l++){xx[l]=x;x+=H[l];}
    float*d=tmp;int m=O;for(int j=0;j<m;j++)d[j]=dOut[j];
    for(int l=L;l>=1;l--){int a=H[l-1];float*__restrict p=d+m;const float*in=xx[l-1];const float*W=&w[oW[l]];float*G=g+oW[l],*GB=g+oB[l];for(int j=0;j<m;j++)GB[j]+=d[j];
      for(int i=0;i<a;i++){if(in[i]==0){p[i]=0;continue;}const float*A=W+i*m;float*__restrict R=G+i*m;float s=0,v=in[i];for(int j=0;j<m;j++){s+=A[j]*d[j];R[j]+=v*d[j];}p[i]=s;}
      d=p;m=a;}
    float*GB=g+oB[0];for(int j=0;j<m;j++)GB[j]+=d[j];
    for(int i=0;i<k;i++){float*__restrict R=g+(size_t)(ix[i]+off)*m;for(int j=0;j<m;j++)R[j]+=d[j];}}
  void save(FILE*f)const{int h[2]={F,O},L=H.size();fwrite(h,4,2,f);fwrite(&L,4,1,f);fwrite(H.data(),4,L,f);std::vector<_Float16> q(n);for(size_t i=0;i<n;i++)q[i]=(_Float16)w[i];fwrite(q.data(),2,n,f);}
  bool load(FILE*f){int h[2],L;if(fread(h,4,2,f)!=2||fread(&L,4,1,f)!=1||L<1||L>7)return false;F=h[0];O=h[1];H.resize(L);if(fread(H.data(),4,L,f)!=(size_t)L)return false;layout();std::vector<_Float16> q(n);if(fread(q.data(),2,n,f)!=n)return false;for(size_t i=0;i<n;i++)w[i]=q[i];return true;}
};
struct Adam{FV m,v;long t=0;float gn=0;
  void step(Net&N,const std::vector<FV>&gs,float scale,float lr,float clip=1.0f){size_t n=N.n;if(m.size()!=n){m.assign(n,0);v.assign(n,0);t=0;}t++;
    int T=gs.size();double s2=0;const int B=4096;
    #pragma omp parallel for reduction(+:s2) schedule(static)
    for(size_t b=0;b<(n+B-1)/B;b++){size_t e=std::min(n,(b+1)*B);for(size_t i=b*B;i<e;i++){float g=0;for(int k=0;k<T;k++)g+=gs[k][i];s2+=g*g;}}
    gn=sqrt(s2)*scale;float c=scale*std::min(1.f,clip/(gn+1e-9f));float b1=1-powf(.9f,t),b2=1-powf(.999f,t),a=lr*sqrtf(b2)/b1;
    #pragma omp parallel for schedule(static)
    for(size_t b=0;b<(n+B-1)/B;b++){size_t e=std::min(n,(b+1)*B);float*__restrict M=m.data(),*__restrict V=v.data(),*__restrict W=N.w.data();
      for(size_t i=b*B;i<e;i++){float g=0;for(int k=0;k<T;k++)g+=gs[k][i];g*=c;M[i]+=.1f*(g-M[i]);V[i]+=.001f*(g*g-V[i]);W[i]-=a*M[i]/(sqrtf(V[i])+1e-7f);}}}
};
