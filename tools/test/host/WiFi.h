#pragma once
// A radio for the PC build. What is in the air comes from the file "air" in the folder the lamp runs in,
// one network per line: name|password|signal, an empty password = open. A line "mdns|filin" = that name is taken.
// It copies the habits of the real core (3.3.0) that can hurt: connecting while connected waits up to a second
// (logged as BLOCKED), a new try is refused while one is running, and lost tries repeat by themselves.
#include "Arduino.h"
#include <fstream>
#include <sstream>
#define WIFI_AP 2
#define WIFI_STA 1
#define WIFI_SCAN_RUNNING (-1)
#define WIFI_SCAN_FAILED (-2)
#define WIFI_AUTH_OPEN 0
#define WIFI_AUTH_WPA_PSK 2
#define WIFI_ALL_CHANNEL_SCAN 1
enum{WIFI_REASON_ASSOC_LEAVE=8,WIFI_REASON_MIC_FAILURE=14,WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT=15,WIFI_REASON_BEACON_TIMEOUT=200,WIFI_REASON_NO_AP_FOUND=201,WIFI_REASON_AUTH_FAIL=202,WIFI_REASON_HANDSHAKE_TIMEOUT=204,WIFI_REASON_NO_AP_FOUND_IN_AUTHMODE_THRESHOLD=211};
enum arduino_event_id_t{ARDUINO_EVENT_WIFI_STA_DISCONNECTED=5};
struct arduino_event_info_t{struct{uint8_t reason;}wifi_sta_disconnected;};
struct AirNet{std::string s,p;int r;};
inline std::vector<AirNet> air(const char*only=nullptr){std::vector<AirNet>v;std::ifstream f("air");std::string l;while(std::getline(f,l)){while(l.size()&&l.back()=='\r')l.pop_back();std::stringstream q(l);AirNet n;std::string r;std::getline(q,n.s,'|');std::getline(q,n.p,'|');std::getline(q,r);n.r=atoi(r.c_str());if((n.s=="mdns")==(only!=nullptr))v.push_back(n);}return v;}
struct W{
 bool ap=false,sta=false,again=true,sleep=true,first=true;int phones=0;std::string apName,apPass,want,wantPass,on;bool busy=false;uint32_t busySince=0,scanSince=0;int scan=-2;std::vector<AirNet>found;
 void(*cb)(arduino_event_id_t,arduino_event_info_t)=nullptr;
 void blocked(const char*w){printf("BLOCKED %s\n",w);fflush(stdout);}
 void event(int reason){if(cb){arduino_event_info_t i;i.wifi_sta_disconnected.reason=reason;cb(ARDUINO_EVENT_WIFI_STA_DISCONNECTED,i);}}
 void lost(int reason){busy=false;on="";event(reason);if(reason!=WIFI_REASON_ASSOC_LEAVE&&(again||first)){first=false;busy=true;busySince=millis();}}
 void poll(){   // what the real one does in its own tasks
  if(busy&&millis()-busySince>600){int why=WIFI_REASON_NO_AP_FOUND;for(auto&n:air())if(n.s==want)why=n.p==wantPass?0:n.p.empty()||wantPass.empty()?WIFI_REASON_NO_AP_FOUND_IN_AUTHMODE_THRESHOLD:WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT;if(why)lost(why);else{busy=false;first=false;on=want;}}
  if(on.size()){bool here=false;for(auto&n:air())here|=n.s==on;if(!here)lost(WIFI_REASON_BEACON_TIMEOUT);}
  if(scan==-1&&millis()-scanSince>1500){found=air();scan=found.size();}}
 void persistent(bool){} bool mode(int m){sta=m&1;ap=m&2;return true;} bool enableAP(bool b){ap=b;return true;} void setHostname(const char*){} bool setSleep(bool b){sleep=b;return true;} bool setAutoReconnect(bool b){again=b;return true;} void setMinSecurity(int){} void setScanMethod(int){}
 bool softAPConfig(IPAddress,IPAddress,IPAddress){ap=true;return true;} bool softAP(const char*s,const char*p,int){ap=true;apName=s;apPass=p;return true;} IPAddress softAPIP(){return IPAddress(4,3,2,1);} int softAPgetStationNum(){return ap?phones:0;}
 bool isConnected(){return on.size();} String SSID(){return on;} IPAddress localIP(){return on.size()?IPAddress(192,168,1,50):IPAddress(0,0,0,0);}
 void onEvent(void(*f)(arduino_event_id_t,arduino_event_info_t),arduino_event_id_t){cb=f;}
 int scanNetworks(bool async=false,bool=false,bool=false,uint32_t=300){sta=true;if(!async)blocked("scan");if(busy)return scan=-2;scan=-1;scanSince=millis();return -1;} int scanComplete(){return scan;} void scanDelete(){scan=-2;found.clear();}
 String SSID(int i){return found[i].s;} int RSSI(int i){return found[i].r;} int encryptionType(int i){return found[i].p.empty()?WIFI_AUTH_OPEN:3;}
 struct S{W*w;bool begin(){w->sta=true;return true;} bool connect(const char*s,const char*p){if(w->on.size()){w->blocked("connect while connected");w->lost(WIFI_REASON_ASSOC_LEAVE);}if(w->busy)return false;w->want=s;w->wantPass=p?p:"";w->busy=true;w->busySince=millis();return true;}}STA{this};
};static W WiFi;
inline int esp_wifi_disconnect(){if(WiFi.busy||WiFi.on.size())WiFi.lost(WIFI_REASON_ASSOC_LEAVE);return 0;}
