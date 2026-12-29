// filin - what the microphone hears, turned into a few numbers. Used only with MIC 1 in filin.ino.
// No Arduino calls in here: the same file runs on a PC for testing, and in tools/test/mic_test (a copy, the PC tests compare them).
// Sound comes in blocks, becomes loudness and bass, and is thrown away. Nothing is recorded, saved or sent.
// The numbers in here are from the data sheet of the INMP441 and from made-up sounds, not from a real room.
#pragma once
#include <math.h>
#include <stdint.h>

static const int MIC_RATE = 16000, MIC_BLOCK = 256;   // 16 ms
static const int MIC_QUIET = 100;                     // loudness below this is silence, about 46 dB in the room

// Is there a microphone at all? The INMP441 sends 24 bits and then 8 empty ones. Even in a silent room its noise is
// some hundred steps, so nearly every sample is different. A pin without a mic is held at 0: all samples equal, or a few
// wrong bits when something beside it disturbs the pin.
struct MicCheck {
  uint32_t count = 0, moved = 0, wild = 0;
  int32_t last = 0;
  void add(const int32_t *s, int n) {
    for (int i = 0; i < n; i++) {
      int32_t v = s[i] >> 8, d = v - last;            // 24 bits
      if (d >= 16 || d <= -16) moved++;
      if (v > (1 << 20) || v < -(1 << 20) || (s[i] & 0x3F)) wild++;   // louder than a rock concert, or bits where none can be
      last = v;
    }
    count += n;
  }
  bool real() const { return count && moved * 4 >= count * 3 && wild * 50 <= count; }
};

// One block: loudness and bass as the average distance from the middle line. Integers only, the chip has no float unit.
struct Sound {
  int32_t middle = 0, low1 = 0, low2 = 0;
  int loud = 0, bass = 0;
  bool fresh = true;
  void add(const int32_t *s, int n) {
    if (n <= 0) return;
    if (fresh) { middle = (s[0] >> 12) * 256; fresh = false; }   // or the offset itself would sound like a drum
    uint32_t a = 0, b = 0;
    for (int i = 0; i < n; i++) {
      int32_t x = s[i] >> 12;                         // 20 bits
      middle += (x * 256 - middle) >> 8;             // the mic's own offset, and everything below 10 Hz
      x -= middle >> 8;
      low1 += ((x * 16 - low1) * 15) >> 8;          // two simple low passes at about 150 Hz
      low2 += ((low1 - low2) * 15) >> 8;
      a += x < 0 ? -x : x;
      b += (low2 < 0 ? -low2 : low2) >> 4;
    }
    loud = a / n;
    bass = b / n;
  }
};

// What the wings need. One call for each block, so 62 times a second.
struct Ear {
  Sound sound;
  float top = 0, bassTop = 0, bassMean = 0;           // automatic gain: the loudest of the last seconds is full
  float level = 0;                                    // 0..1
  int   sinceBeat = 0;                                // ms, so no beat in the first moment
  bool  beat = false, heard = false;                  // this block
  void add(const int32_t *s, int n) {
    sound.add(s, n);
    int ms = n * 1000 / MIC_RATE;
    float loud = sound.loud, bass = sound.bass;
    top = fmaxf(fmaxf(loud, top * 0.996f), MIC_QUIET * 3);          // half after about 3 s
    bassTop = fmaxf(fmaxf(bass, bassTop * 0.996f), MIC_QUIET);
    heard = loud > MIC_QUIET;
    float want = heard ? (loud - MIC_QUIET) / (top - MIC_QUIET) : 0;
    level += (want - level) * (want > level ? 0.5f : 0.15f);
    if (sinceBeat < 1000) sinceBeat += ms;
    beat = heard && sinceBeat >= 250 && bass > bassMean * 1.5f && bass > bassTop * 0.4f;
    if (beat) sinceBeat = 0;
    bassMean = bassMean > 0 ? bassMean + (bass - bassMean) / 40 : bass;   // over about 0.6 s
  }
};
