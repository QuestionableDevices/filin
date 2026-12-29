// Prints values of effects.h, math.js compares the phone page with them. Same order in both files.
// Compiled with -DMIC=0 and -DMIC=1.
#include <initializer_list>
#include "../../../effects.h"
#include <cstdio>
int main(){Look k;memset(&k,0,sizeof k);const RGB C[3]={{255,120,0},{10,60,255},{200,220,255}};
 for(int fx=0;fx<FX_COUNT;fx++)for(int d:{0,60,100})for(int w=0;w<2;w++)for(int p=0;p<PAIRS;p++)for(uint32_t t=0;t<40000;t+=977){k.fx=fx;k.depth=d;
#if MIC
  music.on=(t%5003)/5003.f;music.beat=(t%701)/701.f;music.level=(t%1103)/1103.f;
#endif
  k.wing[w][p]=C[(w+p)%3];Fine c=effectPixel(k,w,p,t);printf("%.4f\n%.4f\n%.4f\n",c.r,c.g,c.b);}
 for(int i=0;i<=100;i++)printf("%.5f\n%.5f\n%.5f\n%.5f\n",flapPos(i/101.f),masterLevel(i),level(i),speedRate(i));
 for(int t=0;t<320;t++)printf("%.5f\n",eyelid(t));
#if MIC
 Music m={0,0,0,false};for(int i=0;i<400;i++){beatStep(m,i%37==0,16+i%5);printf("%.5f\n",m.beat);}
#endif
}
