// A microphone for the PC, only with MIC 1. The file "mic" says what is on the pin, read again and again:
//   zero   no mic, the pull-down holds the pin at 0          noise  no mic, a few wrong bits      small  no mic, very small noise
//   quiet  a mic in a silent room    tone  a steady tone     beat   a bass drum twice a second
// Without the pull-down, or if it is turned on before the I2S setup, a missing mic is a loose pin: random bits.
#pragma once
#include "../Arduino.h"
#include <fstream>
typedef int esp_err_t; typedef int gpio_num_t;
#ifndef ESP_OK
#define ESP_OK 0
#endif
#define ESP_ERR_TIMEOUT 0x107
#define I2S_NUM_0 0
#define I2S_ROLE_MASTER 0
#define I2S_GPIO_UNUSED -1
#define I2S_DATA_BIT_WIDTH_32BIT 32
#define I2S_SLOT_MODE_MONO 1
struct i2s_chan_config_t{int id,role,dma_desc_num,dma_frame_num;};
struct i2s_std_config_t{struct{int rate;}clk_cfg;struct{int bits,mode;}slot_cfg;struct{int mclk,bclk,ws,dout,din;}gpio_cfg;};
#define I2S_CHANNEL_DEFAULT_CONFIG(id,role) {id,role,6,240}
#define I2S_STD_CLK_DEFAULT_CONFIG(rate) {rate}
#define I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(bits,mode) {bits,mode}
struct FakeMic{bool there=false,setup=false,down=false,runs=false;int sck=-1,ws=-1,sd=-1,frame=0,queue=0,starts=0;double made=0;uint32_t since=0;
 std::string what(){std::ifstream f("mic");std::string s;f>>s;return s.empty()?"zero":s;}
 double noise(){double a=0;for(int i=0;i<6;i++)a+=rand()/(double)RAND_MAX-.5;return a*530;}        // about 375 steps of 24 bits
 int32_t sample(const std::string&w,double t){
  if(w=="zero"||w=="noise"||w=="small"){ if(!down){uint32_t v=0;for(int i=0;i<4;i++)v=v<<8|(rand()&255);return v;}
   if(w=="small")return (rand()%7-3)*256; uint32_t v=0;if(w=="noise")for(int i=0;i<32;i++)if(rand()%250==0)v|=1u<<i;return v;}
  double x=3000+noise();                                                                            // every mic has some offset
  if(w=="tone")x+=160000*sin(t*2*M_PI*440);
  if(w=="beat"){double a=fmod(t,.5);x+=400000*exp(-a/.08)*sin(a*2*M_PI*60)+30000*(rand()/(double)RAND_MAX-.5);}
  return (int32_t)x*256;}
 };
inline FakeMic MICPIN; typedef FakeMic*i2s_chan_handle_t;
inline int i2s_new_channel(const i2s_chan_config_t*c,i2s_chan_handle_t*,i2s_chan_handle_t*rx){MICPIN.there=true;MICPIN.frame=c->dma_frame_num;MICPIN.queue=c->dma_desc_num;*rx=&MICPIN;return ESP_OK;}
inline int i2s_channel_init_std_mode(i2s_chan_handle_t m,const i2s_std_config_t*c){m->setup=true;m->down=false;m->sck=c->gpio_cfg.bclk;m->ws=c->gpio_cfg.ws;m->sd=c->gpio_cfg.din;return ESP_OK;}   // the setup takes the pull-down away
inline int gpio_pullup_dis(gpio_num_t){return ESP_OK;} inline int gpio_pulldown_en(gpio_num_t p){if(MICPIN.setup&&p==MICPIN.sd)MICPIN.down=true;return ESP_OK;}
inline int i2s_channel_enable(i2s_chan_handle_t m){m->runs=true;m->since=micros();m->made=0;m->starts++;return ESP_OK;} inline int i2s_channel_disable(i2s_chan_handle_t m){m->runs=false;return ESP_OK;}
inline int i2s_del_channel(i2s_chan_handle_t m){m->there=false;return ESP_OK;}
inline int i2s_channel_read(i2s_chan_handle_t m,void*to,size_t size,size_t*got,uint32_t){*got=0;if(!m->runs)return -1;double now=(micros()-m->since)/1e6*16000;
 if(now-m->made>m->frame*m->queue)m->made=now-m->frame*m->queue;                                   // the oldest is lost, as on the chip
 int n=size/4;if(now-m->made<n)return ESP_ERR_TIMEOUT;static std::string w;static uint32_t at=0;if(w.empty()||micros()-at>50000){w=m->what();at=micros();}
 for(int i=0;i<n;i++)((int32_t*)to)[i]=m->sample(w,(m->made+i)/16000);m->made+=n;*got=size;return ESP_OK;}
