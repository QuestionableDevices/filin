#pragma once
#include "Preferences.h"
struct EE{void begin(int){}void end(){}template<class T>void get(int,T&t){memset((void*)&t,0xff,sizeof t);std::ifstream i("nvs_eeprom",std::ios::binary);i.read((char*)&t,sizeof t);}};static EE EEPROM;
