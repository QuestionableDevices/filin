#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <string>
#include <map>
#include <vector>
#include <functional>
#include <algorithm>
#include <ctype.h>
#define PROGMEM
#define LOW 0
#define HIGH 1
#define INPUT_PULLUP 5
#define ESP_ARDUINO_VERSION_MAJOR 3
extern int PINS[32];
uint32_t millis(); uint32_t micros(); inline void delay(int){}
inline void pinMode(int,int){} inline int digitalRead(int p){return PINS[p];}
inline long random(long a,long b){return a+rand()%(b-a);}
template<class T,class A,class B> T constrain(T x,A a,B b){return x<(T)a?(T)a:x>(T)b?(T)b:x;}
using std::min;using std::max;
#define isDigit isdigit
struct String:std::string{ using std::string::string; String(){} String(const std::string&s):std::string(s){} String(const char*s):std::string(s?s:""){}
 template<class T,class=std::enable_if_t<std::is_integral<T>::value>> explicit String(T v):std::string(std::to_string(v)){}
 long toInt()const{return atol(c_str());} String substring(int a,int b)const{return substr(a,b-a);} 
 bool startsWith(const char*p)const{return rfind(p,0)==0;}
 void trim(){while(size()&&isspace(back()))pop_back();while(size()&&isspace(front()))erase(0,1);} };
inline String operator+(const String&a,const String&b){return String((const std::string&)a+(const std::string&)b);}
inline String operator+(const char*a,const String&b){return String(std::string(a)+(const std::string&)b);}
inline String operator+(const String&a,const char*b){return String((const std::string&)a+b);}
#define strlcpy my_strlcpy
inline size_t my_strlcpy(char*d,const char*s,size_t n){size_t l=strlen(s);if(n){size_t c=l<n-1?l:n-1;memcpy(d,s,c);d[c]=0;}return l;}
struct Ser{void begin(int){}void println(const char*s){puts(s);}template<class...A>void printf(const char*f,A...a){::printf(f,a...);fflush(stdout);}};static Ser Serial;
struct ESPc{uint32_t getMinFreeHeap(){return 200000;}void restart(){puts("RESTART");exit(0);}};static ESPc ESP;
struct IPAddress{int a,b,c,d;IPAddress(int a,int b,int c,int d):a(a),b(b),c(c),d(d){}String toString()const{return std::to_string(a)+"."+std::to_string(b)+"."+std::to_string(c)+"."+std::to_string(d);}};

#define ESP_RST_POWERON 1
inline int esp_reset_reason(){return getenv("SOFT")?3:1;}
