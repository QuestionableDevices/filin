#pragma once
#include "Arduino.h"
#include <fstream>
#include <sstream>
struct Preferences{ std::string f(const char*k){return std::string("nvs_")+k;}
 void begin(const char*,bool){} std::string rd(const char*k){std::ifstream i(f(k),std::ios::binary);std::stringstream s;s<<i.rdbuf();return s.str();}
 size_t getBytesLength(const char*k){return rd(k).size();} size_t getBytes(const char*k,void*b,size_t n){auto s=rd(k);memcpy(b,s.data(),std::min(n,s.size()));return s.size();}
 void putBytes(const char*k,const void*b,size_t n){std::ofstream(f(k),std::ios::binary).write((const char*)b,n);printf("SAVE %s\n",k);fflush(stdout);}
 String getString(const char*k,const char*d){auto s=rd(k);return s.empty()?String(d):String(s);} void putString(const char*k,const String&v){putBytes(k,v.data(),v.size());} uint8_t getUChar(const char*k,uint8_t d){auto s=rd(k);return s.empty()?d:(uint8_t)s[0];} void putUChar(const char*k,uint8_t v){putBytes(k,&v,1);} void remove(const char*k){::remove(f(k).c_str());}};
