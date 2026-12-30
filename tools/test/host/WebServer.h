#pragma once
#include "Arduino.h"
#include "Adafruit_NeoPixel.h"
#include "WiFi.h"
#include "ESPmDNS.h"
extern bool dnsOn();
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#define HTTP_GET 1
#define HTTP_POST 2
extern uint32_t SKEW;
extern std::string(*AVG)();    // output averaged over time since the last call, as the eye sees it
extern std::string(*EARS)();   // the fake microphone and what the lamp makes of it
extern std::string(*FINE)();   // the last frame before rounding: left 7, right 7, 2 eyes
struct WebServer{int fd=-1,c=-1;std::map<std::string,std::function<void()>>h;std::function<void()>nf;std::map<std::string,String>a;std::string u,hd;
 WebServer(int){} void on(const char*p,int m,void(*f)()){h[std::string(m==1?"GET ":"POST ")+p]=f;} void onNotFound(void(*f)()){nf=f;}
 void begin(){fd=socket(AF_INET,SOCK_STREAM,0);int o=1;setsockopt(fd,SOL_SOCKET,SO_REUSEADDR,&o,4);sockaddr_in s{};s.sin_family=AF_INET;s.sin_port=htons(8099);bind(fd,(sockaddr*)&s,sizeof s);listen(fd,16);fcntl(fd,F_SETFL,O_NONBLOCK);}
 static std::string dec(std::string s){std::string o;for(size_t i=0;i<s.size();i++){if(s[i]=='%'){o+=(char)strtol(s.substr(i+1,2).c_str(),0,16);i+=2;}else o+=s[i]=='+'?' ':s[i];}return o;}
 void args(std::string q){size_t p=0;while(p<q.size()){size_t e=q.find('&',p);if(e==std::string::npos)e=q.size();auto kv=q.substr(p,e-p);size_t k=kv.find('=');if(k!=std::string::npos)a[dec(kv.substr(0,k))]=dec(kv.substr(k+1));p=e+1;}}
 bool hasArg(const char*k){return a.count(k);} String arg(const char*k){return a.count(k)?a[k]:String();} String uri(){return u;}
 void sendHeader(const char*k,const char*v){hd+=std::string(k)+": "+v+"\r\n";}
 void send(int s,const char*t,const String&b){std::string r="HTTP/1.1 "+std::to_string(s)+" X\r\nContent-Type: "+t+"\r\n"+hd+"Connection: close\r\nContent-Length: "+std::to_string(b.size())+"\r\n\r\n"+b;size_t o=0;while(o<r.size()){auto n=write(c,r.data()+o,r.size()-o);if(n<=0)break;o+=n;}}
 void send_P(int s,const char*t,const char*b){send(s,t,String(b));} void send_P(int s,const char*t,const char*b,size_t n){send(s,t,String(std::string(b,n)));}
 void handleClient(){c=accept(fd,0,0);if(c<0){usleep(300);return;}timeval tv{0,300000};setsockopt(c,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof tv);std::string r;char b[4096];size_t he;int n;size_t cl=0;
  while((n=read(c,b,sizeof b))>0){r.append(b,n);if((he=r.find("\r\n\r\n"))!=std::string::npos){auto low=r;for(auto&x:low)x=tolower(x);auto q=low.find("content-length:");cl=q!=std::string::npos&&q<he?atoi(low.c_str()+q+15):0;if(r.size()>=he+4+cl)break;}}
  if(r.empty()){close(c);return;} a.clear();hd.clear();auto m=r.substr(0,r.find(' '));auto p=r.substr(m.size()+1);p=p.substr(0,p.find(' '));auto q=p.find('?');if(q!=std::string::npos){args(p.substr(q+1));p=p.substr(0,q);}u=p;if(cl)args(r.substr(he+4,cl));
  if(p=="/__px"){String o="{";for(auto&e:PX){if(o.size()>1)o+=",";o+="\""+std::to_string(e.first)+"\":[";for(size_t i=0;i<e.second.size();i++)o+=(i?",":"")+std::to_string(e.second[i]);o+="]";}send(200,"application/json",o+"}");}
  else if(p=="/__avg")send(200,"application/json",String(AVG()));
  else if(p=="/__mic")send(200,"application/json",String(EARS()));
  else if(p=="/__fine")send(200,"application/json",String(FINE()));
  else if(p=="/__radio"){if(hasArg("phones"))WiFi.phones=arg("phones").toInt();if(hasArg("drop"))WiFi.lost(arg("drop").toInt());   // the state of the radio, and phones on the own Wi-Fi
   send(200,"application/json",String("{\"ap\":"+std::to_string(WiFi.ap)+",\"dns\":"+std::to_string(dnsOn())+",\"sleep\":"+std::to_string(WiFi.sleep)+",\"busy\":"+std::to_string(WiFi.busy)+",\"on\":\""+WiFi.on+"\",\"mdns\":\""+MDNS.n+"\",\"named\":\""+MDNS.where()+"\",\"starts\":"+std::to_string(MDNS.starts)+"}"));}
  else if(p=="/__pin"){PINS[arg("p").toInt()]=arg("v").toInt();send(200,"text/plain","ok");}
  else if(p=="/__skew"){SKEW+=arg("ms").toInt();send(200,"text/plain","ok");}
  else{auto k=h.find(m+" "+p);if(k!=h.end())k->second();else nf();} close(c);} };
