#pragma once
#include "Arduino.h"
#define NEO_GRB 0
#define NEO_KHZ800 0
extern std::map<int,std::vector<int>> PX;
struct Adafruit_NeoPixel{int n,pin;std::vector<int>v;Adafruit_NeoPixel(int n,int p,int):n(n),pin(p),v(n*3){}void begin(){}void setPixelColor(int i,int r,int g,int b){v[i*3]=r;v[i*3+1]=g;v[i*3+2]=b;}void show(){PX[pin]=v;}};
