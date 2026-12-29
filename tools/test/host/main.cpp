#include "Arduino.h"
#include <chrono>
#include <signal.h>
#include "Adafruit_NeoPixel.h"
int PINS[32];uint32_t SKEW=0;std::map<int,std::vector<int>>PX;
uint32_t millis(){static auto t=std::chrono::steady_clock::now();return SKEW+std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-t).count();}
uint32_t micros(){static auto t=std::chrono::steady_clock::now();return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-t).count();}
std::string(*FINE)();std::string(*AVG)();std::string(*EARS)();
#include "../../../filin.ino"
bool dnsOn(){return dns.on;}
std::string fineJson(){std::string o="[";char b[80];for(int i=0;i<16;i++){auto&c=i<14?shown.wing[i/7][i%7]:shown.eye[i-14];snprintf(b,sizeof b,"%s%.5f,%.5f,%.5f",i?",":"",(double)c.r,(double)c.g,(double)c.b);o+=b;}return o+"]";}
std::string earsJson(){char b[400];   // what no address of the real lamp tells
#if MIC
 snprintf(b,sizeof b,"{\"mic\":1,\"there\":%d,\"runs\":%d,\"down\":%d,\"starts\":%d,\"pins\":[%d,%d,%d],\"state\":%d,\"on\":%.4f,\"beat\":%.4f,\"level\":%.4f,\"loud\":%d,\"bass\":%d}",MICPIN.there,MICPIN.runs,MICPIN.down,MICPIN.starts,MICPIN.sck,MICPIN.sd,MICPIN.ws,micState,music.on,music.beat,music.level,ear.sound.loud,ear.sound.bass);
#else
 snprintf(b,sizeof b,"{\"mic\":0}");
#endif
 return b;}
double SUM[48],WEIGHT;uint32_t tallied;
void tally(){uint32_t n=micros();double d=n-tallied;tallied=n;int i=0;for(int pin:{7,6,5})for(int v:PX[pin])SUM[i++]+=v*d;WEIGHT+=d;}
std::string avgJson(){std::string o="[";for(int i=0;i<48;i++){o+=(i?",":"")+std::to_string(WEIGHT?SUM[i]/WEIGHT:0);SUM[i]=0;}WEIGHT=0;return o+"]";}
int main(){FINE=fineJson;AVG=avgJson;EARS=earsJson;signal(SIGPIPE,SIG_IGN);for(auto&p:PINS)p=1;setup();for(;;){tally();WiFi.poll();loop();}}
