// filin - light effects.
// No Arduino calls in here: the same file compiles on a PC for testing.
// The preview on the web page (web_page.h) repeats this math in JavaScript,
// so a change to an effect here needs the same change there.
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>

// Every light shines through all the slots of the lamp at once, so one light is
// one wing POSITION, not one feather. Moving the light along the strip swings the wing.
static const int PAIRS = 7;          // 0 = bottom light, wings raised; 6 = top light, wings flat
static const int STRIPS_PER_WING = 2;  // two strips in parallel, so real current is doubled

enum Effect : uint8_t {
  FX_STEADY, FX_RAINBOW, FX_FLYING, FX_GLIDE, FX_BREATHE, FX_EMBERS, FX_TWINKLE, FX_AURORA,
#if MIC
  FX_BEAT, FX_LEVEL,        // at the end, so that saved scenes stay valid. Without a mic they look like FX_STEADY
#endif
  FX_COUNT
};

struct RGB { uint8_t r, g, b; };    // a color as it is saved and sent
struct Fine { float r, g, b; };     // the same 0..255, with the part below 1: all light math uses this,
                                    // and only the very last step rounds. Dim light has few steps to lose

struct Look {               // everything one scene remembers
  char    name[17];
  uint8_t fx;
  uint8_t speed;            // 0..100, 50 = normal
  uint8_t depth;            // 0..100, how dark an effect gets between its peaks
  RGB     wing[2][PAIRS];   // [0] = left, [1] = right
  RGB     eye[2];
  uint8_t wingBri[2];       // 0..100
  uint8_t eyeBri;           // 0..100
  uint8_t blinkOn;
  uint8_t blinkSec;         // average seconds between blinks
};

struct Frame { Fine wing[2][PAIRS]; Fine eye[2]; };

// ---------- small math ----------
static inline float clamp01(float x) { return x < 0 ? 0 : (x > 1 ? 1 : x); }
static inline float smooth(float x) { return x * x * (3 - 2 * x); }
// position 0..1 inside a repeating period, from integer time so it stays exact for days
static inline float cycle(uint32_t t, uint32_t period) { return (float)(t % period) / period; }

static inline float hash01(uint32_t a, uint32_t b) {
  uint32_t h = a * 374761393u + b * 668265263u;
  h = (h ^ (h >> 13)) * 1274126177u;
  return (float)((h ^ (h >> 16)) & 0xFFFF) / 65535.0f;
}
// smooth random value 0..1 that wanders over time
static inline float noise(uint32_t t, uint32_t period, uint32_t seed) {
  uint32_t i = t / period;
  float f = smooth((float)(t % period) / period);
  return hash01(i, seed) * (1 - f) + hash01(i + 1, seed) * f;
}

static inline Fine fine(RGB c) { return { (float)c.r, (float)c.g, (float)c.b }; }
static inline RGB rounded(Fine c) { return { (uint8_t)(c.r + 0.5f), (uint8_t)(c.g + 0.5f), (uint8_t)(c.b + 0.5f) }; }
static inline Fine scaled(Fine c, float k) {
  k = clamp01(k);
  return { c.r * k, c.g * k, c.b * k };
}
static inline Fine mix(Fine a, Fine b, float k) {
  k = clamp01(k);
  return { a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k };
}
static inline Fine hsv(float h, float s, float v) {
  h = (h - floorf(h)) * 6;
  float c = v * s, x = c * (1 - fabsf(fmodf(h, 2) - 1)), m = v - c, r = 0, g = 0, b = 0;
  if (h < 1) { r = c; g = x; } else if (h < 2) { r = x; g = c; }
  else if (h < 3) { g = c; b = x; } else if (h < 4) { g = x; b = c; }
  else if (h < 5) { r = x; b = c; } else { r = c; b = x; }
  return { (r + m) * 255, (g + m) * 255, (b + m) * 255 };
}
static inline Fine hueShift(Fine c, float d) {
  float r = c.r / 255.0f, g = c.g / 255.0f, b = c.b / 255.0f;
  float mx = fmaxf(r, fmaxf(g, b)), mn = fminf(r, fminf(g, b)), k = mx - mn, h = 0;
  if (k < 0.001f) return c;  // grey has no hue
  if (mx == r) h = (g - b) / k; else if (mx == g) h = 2 + (b - r) / k; else h = 4 + (r - g) / k;
  return hsv(h / 6 + d, k / mx, mx);
}
// slider 0..100 to light output; squared, because eyes see steps in light unevenly
static inline float level(uint8_t pct) { float x = pct / 100.0f; return x * x; }
// the same for the main brightness, but it never gets fully dark: the lowest setting must not look
// like a lamp that is off. Wings and eyes keep level(), because their 0 means dark.
static inline float masterLevel(uint8_t pct) { return 0.02f + 0.98f * level(pct); }

// how fast effect time runs: speed 0 = 1/4x, 50 = 1x, 100 = 4x
static inline float speedRate(uint8_t speed) { return 0.25f * powf(16.0f, speed / 100.0f); }

// ---------- wing position ----------
static const float TWO_PI_F = 6.2831853f;
// how strongly light p shines when the wing is at position pos (0..6)
static inline float spot(int p, float pos) {
  float d = fabsf(p - pos);
  return d < 2 ? powf(1 - d / 2, 1.5f) : 0;
}
// steady flapping, x = 0..1: quick stroke down, slower back up
static inline float flapPos(float x) {
  return x < 0.4f ? 3 - 3 * cosf(TWO_PI_F * x / 0.8f)
                  : 3 + 3 * cosf(TWO_PI_F * (x - 0.4f) / 1.2f);
}
// gliding: wings held up and drifting a little, two beats every 8 seconds
static inline float glidePos(uint32_t t) {
  uint32_t tt = t % 8000;
  float pos = 2.5f + 2.4f * (noise(t, 2600, 5) - 0.5f);
  if (tt < 1900) pos += 3.2f * sinf(TWO_PI_F * (float)tt / 950);
  return pos < 0 ? 0 : (pos > 6 ? 6 : pos);
}

#if MIC
// ---------- wings that follow music ----------
struct Music {
  float on;                 // 0 = the scene stands still, 1 = the music moves it. Slides, so silence is no jump
  float beat;               // 0 = wings up, 1 = down
  float level;              // loudness 0..1
  bool  hit;                // a beat came, the wings are on their way down
};
static Music music = { 0, 0, 0, false };
// down in 90 ms when a beat comes, then slower back up. A new beat starts from where the wings are
static inline void beatStep(Music &m, bool beat, float ms) {
  if (beat) m.hit = true;
  if (m.hit) { m.beat += ms / 90; if (m.beat >= 1) { m.beat = 1; m.hit = false; } }
  else m.beat = clamp01(m.beat - ms / 380);
}
static inline float musicLight(uint8_t fx, int p, const Music &m) {
  float pos = fx == FX_BEAT ? 6 * smooth(m.beat) : 6 * (1 - m.level);
  return 1 + (spot(p, pos) - 1) * m.on;
}
#endif

// ---------- effects: colour of one pair at effect time t (ms) ----------
static Fine effectPixel(const Look &k, int w, int p, uint32_t t) {
  Fine c = fine(k.wing[w][p]);
  float lv = 1, d = k.depth / 100.0f;
  uint32_t seed = w * 7 + p + 1;
  switch (k.fx) {
    case FX_RAINBOW:
      return hsv(cycle(t, 4000) + (6 - p) / 7.0f, 1, 1);
    case FX_FLYING:
      lv = spot(p, flapPos(cycle(t, 960)));
      break;
    case FX_GLIDE:
      lv = spot(p, glidePos(t));
      break;
    case FX_BREATHE: {
      float s = sinf(3.14159265f * cycle(t, 4000));
      lv = s * s;
      break;
    }
    case FX_EMBERS: {
      lv = 0.25f + 0.75f * noise(t, 170, seed) * (0.6f + 0.4f * noise(t, 900, seed + 50));
      lv = 1 - d * (1 - lv);
      return { c.r * lv, c.g * lv * lv, c.b * lv * lv };  // dimmer = redder
    }
    case FX_TWINKLE: {
      uint32_t tt = t + seed * 397;
      uint32_t cell = tt / 900;
      float x = cycle(tt, 900), s = 0;
      if (hash01(cell, seed) < 0.40f) s = sinf(3.14159265f * x);
      s = s * s;
      return mix(scaled(c, 1 - 0.85f * d), { 255, 255, 255 }, s * 0.8f);
    }
    case FX_AURORA: {
      float n = noise(t + p * 500, 1900, 11 + w), m = noise(t + p * 350, 1300, 23 + w);
      c = hueShift(c, (n - 0.5f) * 0.30f);
      lv = 0.15f + 0.85f * m;
      break;
    }
#if MIC
    case FX_BEAT:
    case FX_LEVEL:
      lv = musicLight(k.fx, p, music);
      break;
#endif
    default:
      return c;
  }
  return scaled(c, 1 - d * (1 - lv));
}

// ---------- eyelids: 1 = open, 0 = closed ----------
static const uint32_t BLINK_CLOSE = 120, BLINK_HOLD = 50, BLINK_OPEN = 130;
static const uint32_t BLINK_TOTAL = BLINK_CLOSE + BLINK_HOLD + BLINK_OPEN;
static float eyelid(uint32_t age) {
  if (age < BLINK_CLOSE) return 1 - smooth((float)age / BLINK_CLOSE);
  if (age < BLINK_CLOSE + BLINK_HOLD) return 0;
  if (age < BLINK_TOTAL) return smooth((float)(age - BLINK_CLOSE - BLINK_HOLD) / BLINK_OPEN);
  return 1;
}

// ---------- scene fade: k = 0 the old frame, 1 the new one ----------
static void fadeFrame(Frame &f, const Frame &from, float k) {
  for (int w = 0; w < 2; w++) for (int p = 0; p < PAIRS; p++) f.wing[w][p] = mix(from.wing[w][p], f.wing[w][p], k);
  for (int e = 0; e < 2; e++) f.eye[e] = mix(from.eye[e], f.eye[e], k);
}

// ---------- dithering: steps between two output steps ----------
// The LEDs take whole steps only. Switching between two neighbours, 4 sends to a round, looks like
// a quarter, a half or three quarters of a step, if a round takes 10 ms or so.
static inline uint16_t quarters(float v) { return (uint16_t)(v * 4 + 0.5f); }
static inline uint8_t dithered(uint16_t q, unsigned turn) {
  static const uint8_t ORDER[4] = { 0, 2, 1, 3 };   // a half goes on, off, on, off
  return (q >> 2) + ((q & 3) > ORDER[turn & 3]);
}

// ---------- current draw ----------
// about 20 mA per colour channel at full output
static float frameMilliamps(const Frame &f) {
  float wings = 0, eyes = 0;
  for (int w = 0; w < 2; w++)
    for (int p = 0; p < PAIRS; p++) wings += f.wing[w][p].r + f.wing[w][p].g + f.wing[w][p].b;
  for (int e = 0; e < 2; e++) eyes += f.eye[e].r + f.eye[e].g + f.eye[e].b;
  return (wings * STRIPS_PER_WING + eyes) * 20 / 255;
}
// dims the whole frame if it would draw more than limit mA (0 = no limit)
static uint32_t limitCurrent(Frame &f, uint32_t limit) {
  float ma = frameMilliamps(f);
  if (!limit) return ma;
  // rounding can add half a step to each of the 90 color channels, together 3.5 mA
  float most = limit > 4 ? limit - 4 : 0;
  if (ma <= most) return ma;
  float k = most / ma;
  for (int w = 0; w < 2; w++) for (int p = 0; p < PAIRS; p++) f.wing[w][p] = scaled(f.wing[w][p], k);
  for (int e = 0; e < 2; e++) f.eye[e] = scaled(f.eye[e], k);
  return most;
}
