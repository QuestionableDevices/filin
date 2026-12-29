#pragma once
#include "WiFi.h"
// like the real one: a name that is taken in the home network gets "-2"
struct M{std::string n;bool begin(const char*s){n=s;for(auto&a:air("mdns"))if(a.p==n)n+="-2";return true;}void addService(const char*,const char*,int){}};static M MDNS;
inline int mdns_hostname_get(char*b){strcpy(b,MDNS.n.c_str());return 0;}
