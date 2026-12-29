// filin - try the microphone first, on a loose ESP32-C3 Super Mini, before it goes into the owl.
// Prints loudness and bass, nothing else: no Wi-Fi, no lights, no recording. Open the Serial Monitor at 115200.
//
//   Mic INMP441    ESP32-C3
//   SCK            3
//   SD             4
//   WS             10
//   VDD            3.3   NEVER 5V, that kills the mic
//   GND            G
//   L/R            GND, short wire on the mic board
//
// 1. Start it in a quiet room. It must say "Mic found". Without the wire on SD it must say "No mic".
// 2. In the quiet room "loud" should stay below MIC_QUIET (100). If not, write the numbers down.
// 3. Play music with a clear drum. "BEAT" should come with the drum. Then the same inside the closed owl.
// mic.h in this folder is a copy of the one the owl uses, so these are the numbers the owl works with.
#include <driver/i2s_std.h>
#include <driver/gpio.h>
#include "mic.h"

#define MIC_SCK  3
#define MIC_SD   4
#define MIC_WS  10

i2s_chan_handle_t line = nullptr;
int32_t sound[MIC_BLOCK];

int readBlock() {              // waits for the next 16 ms of sound
  size_t got = 0;
  i2s_channel_read(line, sound, sizeof(sound), &got, 100);
  return got / sizeof(sound[0]);
}

bool look() {
  MicCheck c;
  int32_t low = INT32_MAX, high = INT32_MIN;
  while (c.count < 8 * MIC_BLOCK) {
    int n = readBlock();
    if (!n) { Serial.println("No sound data at all: the I2S setup failed"); return false; }
    c.add(sound, n);
    for (int i = 0; i < n; i++) { low = min(low, sound[i]); high = max(high, sound[i]); }
  }
  Serial.printf("%s   samples that move: %u %% (a mic: 75 or more)   impossible samples: %u %% (a mic: 2 or less)   lowest %ld, highest %ld\n",
                c.real() ? "Mic found." : "No mic.   ", (unsigned)(c.moved * 100 / c.count), (unsigned)(c.wild * 100 / c.count), (long)(low >> 8), (long)(high >> 8));
  return c.real();
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  i2s_chan_config_t ch = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
  ch.dma_desc_num = 4;
  ch.dma_frame_num = MIC_BLOCK;
  i2s_std_config_t how = {};
  how.clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(MIC_RATE);
  how.slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO);
  how.gpio_cfg.mclk = how.gpio_cfg.dout = I2S_GPIO_UNUSED;
  how.gpio_cfg.bclk = (gpio_num_t)MIC_SCK;
  how.gpio_cfg.ws = (gpio_num_t)MIC_WS;
  how.gpio_cfg.din = (gpio_num_t)MIC_SD;
  ESP_ERROR_CHECK(i2s_new_channel(&ch, nullptr, &line));
  ESP_ERROR_CHECK(i2s_channel_init_std_mode(line, &how));
  gpio_pullup_dis((gpio_num_t)MIC_SD);                 // after the setup, as in the owl
  gpio_pulldown_en((gpio_num_t)MIC_SD);
  ESP_ERROR_CHECK(i2s_channel_enable(line));
  for (uint32_t t = millis(); millis() - t < 500;) readBlock();   // the mic wakes up
}

void loop() {
  static Ear ear;
  static bool there = false;
  static int blocks = 0, loud = 0, bass = 0;
  static bool beat = false;
  if (!there) { there = look(); if (!there) delay(1000); return; }
  int n = readBlock();
  if (!n) return;
  uint32_t t0 = micros();
  ear.add(sound, n);
  uint32_t us = micros() - t0;
  loud = max(loud, ear.sound.loud);
  bass = max(bass, ear.sound.bass);
  beat = beat || ear.beat;
  if (++blocks < 6) return;                            // about 10 lines a second
  char bar[41];
  int full = constrain((int)(ear.level * 40), 0, 40);
  for (int i = 0; i < 40; i++) bar[i] = i < full ? '#' : '.';
  bar[40] = 0;
  Serial.printf("loud %6d   bass %6d   %s   %s   (%u us for 16 ms of sound)\n", loud, bass, bar, beat ? "BEAT" : "    ", (unsigned)us);
  blocks = loud = bass = 0;
  beat = false;
}
