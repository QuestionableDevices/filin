// Tests mic.h with made-up sounds: is a mic found, are the beats counted. Prints "ok ..." or what is wrong.
#include "../../../mic.h"
#include <cstdio>
#include <cstdlib>
#include <functional>
static int bad=0,tests=0;
static double rnd(){return rand()/(double)RAND_MAX-.5;}
static double hiss(){double a=0;for(int i=0;i<6;i++)a+=rnd();return a*530;}         // the noise of the mic itself, about 375 steps of 24 bits
static int32_t word(double v){return (int32_t)fmax(-8388608,fmin(8388607,v))*256;}
static void ok(bool c,const char*n,double a,double b=0){tests++;if(!c){bad++;printf("%s: %g %g\n",n,a,b);}}
static bool found(std::function<int32_t(int)>f){MicCheck c;int32_t s[MIC_BLOCK];for(int k=0;k<8;k++){for(int i=0;i<MIC_BLOCK;i++)s[i]=f(k*MIC_BLOCK+i);c.add(s,MIC_BLOCK);}return c.real();}
struct Heard{int beats;double low,high;};
// sec seconds of sound, the first 2 are not counted. f gives steps of 24 bits
static Heard hear(double sec,std::function<double(double)>f){Ear e;Heard h={0,9,-9};int32_t s[MIC_BLOCK];for(int k=0;k<sec*MIC_RATE/MIC_BLOCK;k++){for(int i=0;i<MIC_BLOCK;i++)s[i]=word(3000+hiss()+f((k*MIC_BLOCK+i)/(double)MIC_RATE));
  e.add(s,MIC_BLOCK);if(k<125)continue;h.beats+=e.beat;h.low=fmin(h.low,e.level);h.high=fmax(h.high,e.level);}return h;}
int main(){
 for(int r=0;r<20;r++){srand(r);
  ok(!found([](int){return 0;}),"no mic, pin at 0",r);ok(!found([](int){return -1;}),"no mic, pin at 1",r);
  for(double p:{.0003,.001,.003,.01,.02,.03,.05,.1,.3,.5})ok(!found([&](int){uint32_t v=0;for(int i=0;i<32;i++)if(rnd()+.5<p)v|=1u<<i;return (int32_t)v;}),"no mic, wrong bits taken for a mic",r,p);
  for(int a:{1,2,4,7})ok(!found([&](int){return (int32_t)(rnd()*2*a)*256;}),"no mic, small noise taken for a mic",r,a);
  for(int a:{1,3,20,63})ok(!found([&](int){return (int32_t)(rnd()*2*a);}),"no mic, noise in the lowest bits taken for a mic",r,a);
  for(double a:{0.,1e3,1e4,1e5,6e5})ok(found([&](int i){return word(3000+hiss()+a*sin(i*.17));}),"a mic was not found",r,a);}
 for(double loud:{4e3,2e4,1e5,8e5})for(int bpm:{70,100,120,150,175}){srand(bpm);
  auto h=hear(12,[&](double t){double a=fmod(t,60./bpm);return loud*(exp(-a/.08)*sin(a*2*M_PI*60)+.15*sin(t*2*M_PI*440)+.1*rnd());});double want=10*bpm/60.;
  ok(fabs(h.beats-want)<=1.5,"beats in 10 s, wanted",h.beats,want);if(loud>1e4)ok(h.high>.6&&h.low<.35,"loudness should go up and down",h.low,h.high);}
 for(double loud:{4e3,1e5,8e5}){auto h=hear(12,[&](double t){return loud*sin(t*2*M_PI*440);});ok(h.beats==0,"a steady tone has no beats",h.beats,loud);if(loud>1e4)ok(h.low>.8,"a steady tone is steady",h.low,h.high);
  h=hear(12,[&](double t){return loud*sin(t*2*M_PI*80);});ok(h.beats<=1,"a steady hum has no beats",h.beats,loud);}
 auto h=hear(12,[](double){return 0.;});ok(h.beats==0&&h.high==0,"a silent room is silent",h.beats,h.high);
 h=hear(20,[](double t){double a=fmod(t,.5);return (t<10?0:4e4)*exp(-a/.08)*sin(a*2*M_PI*60);});ok(h.beats>=18&&h.beats<=21,"music after silence",h.beats);
 h=hear(30,[](double t){double a=fmod(t,.5);return (t<10?8e5:3e4)*exp(-a/.08)*sin(a*2*M_PI*60);});ok(h.beats>=36,"music 27 times quieter than before: beats again within 10 s",h.beats);
 int32_t s[MIC_BLOCK];Ear e;for(int k=0;k<200;k++){for(auto&x:s)x=rand()&1?INT32_MAX:INT32_MIN;e.add(s,MIC_BLOCK);}ok(e.level>=0&&e.level<=1&&e.sound.loud>=0&&e.sound.bass>=0,"the loudest possible sound breaks nothing",e.level,e.sound.loud);
 if(!bad)printf("ok %d\n",tests);
 return bad>0;}
