#pragma once
#include "WiFi.h"
// like the real one (espressif/mdns 1.9.1): started once, it answers on every Wi-Fi that is on and follows them by itself.
// A name that is taken in the home network gets "-2", as soon as the lamp is there. Each start asks for the first name again.
struct M{std::string n;int starts=0;bool begin(const char*s){n=s;starts++;check();return true;}void check(){if(WiFi.on.size())for(auto&a:air("mdns"))if(a.p==n)n+="-2";}void addService(const char*,const char*,int){}
 std::string where(){return n.empty()?"":std::string(WiFi.ap?"own":"")+(WiFi.ap&&WiFi.on.size()?"+":"")+(WiFi.on.size()?"home":"");}};static M MDNS;
inline int mdns_hostname_get(char*b){MDNS.check();strcpy(b,MDNS.n.c_str());return 0;}
