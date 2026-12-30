// Prints values of effects.h, math.js compares the phone page with them. Same order in both files.
// Compiled with -DMIC=0 and -DMIC=1.
#include <initializer_list>
#include "../../../effects.h"
#include <cstdio>
int main(){Look k;memset(&k,0,sizeof k);const RGB C[3]={{255,120,0},{10,60,255},{200,220,255}};
 for(int fx=0;fx<FX_COUNT;fx++)for(int d:{0,60,100})for(int v:{20,60,100})for(int w=0;w<2;w++){k.fx=fx;k.depth=d;k.speed=v;
  for(int p=0;p<PAIRS;p++){k.wing[w][p]=C[(w+p)%3];printf("%.5f\n",wingGain(k,p));}k.eye[w]=C[w];printf("%.5f\n",effectRate(k));
  for(uint32_t t=0;t<400000;t+=9773){
#if MIC
   music.on=(t%5003)/5003.f;music.beat=(t%701)/701.f;music.level=(t%1103)/1103.f;
#endif
   Fine c[PAIRS+1];effectWing(k,w,t,c);c[PAIRS]=effectEye(k,w,t);for(Fine x:c)printf("%.4f\n%.4f\n%.4f\n",x.r,x.g,x.b);}}
 for(int w=0;w<2;w++)for(int t=0;t<2300;t+=7)printf("%.5f\n%.5f\n%.5f\n",flapPos(t,w),startlePos(t,w,(t%100)/99.f),startleLid(t));
 for(int i=0;i<=100;i++){Lights l=spot(i*.06f,.19f+i*.004f);Fine g=gained({250,100,i*2.f},i*.03f);for(float v:l.lv)printf("%.5f\n",v);
  printf("%.4f\n%.4f\n%.4f\n%.5f\n%.5f\n%.5f\n%.5f\n",g.r,g.g,g.b,startleGlint(i/100.f),masterLevel(i),level(i),speedRate(i));}
 printf("%d\n%d\n%d\n%d\n%d\n%d\n",(int)FLAP_BEAT,(int)FLAP_BEATS,(int)FLAP_FADE,(int)STARTLE_IN,(int)STARTLE_HOLD,(int)STARTLE_OUT);
 for(int t=0;t<320;t++)printf("%.5f\n",eyelid(t));
#if MIC
 Music m={0,0,0,false};for(int i=0;i<400;i++){beatStep(m,i%37==0,16+i%5);printf("%.5f\n",m.beat);}
#endif
}
