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

// ---------- values to tune on the real lamp. The page has the same ones ----------
// Light 4 throws the most light on the wall, lights 1 and 7 the least. These factors make the 7 equal. Calculated from
// the 3D model of draft 10, not measured
static const float WING_GAIN[PAIRS] = { 1.61f, 1.34f, 1.12f, 1.00f, 1.07f, 1.27f, 1.58f };
static const float BOOST = 1.3f;                               // Flight and Glide are this much brighter: few lights are on, so there is room
static const uint32_t FLIGHT_BEATS = 11;                       // wing beats in 16.4 s, gliding ones too
static const int GLIDE_SHIFT = 12;                             // the wind changes every 2^12 = 4096 ms. 11 = twice as fast
static const uint32_t EMBERS_MS = 340, TWINKLE_MS = 1600;      // one flicker, one star
static const float EMBERS_FASTEST = 1.75f;                     // above it Embers would flash more than 3 times a second
static const uint32_t FLAP_BEAT = 740, FLAP_BEATS = 3, FLAP_FADE = 280;
static const uint32_t STARTLE_IN = 95, STARTLE_HOLD = 680, STARTLE_OUT = 440;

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
// the same with a period of 2^shift ms, which also passes the 49-day wrap of the clock without a jump
static inline float noise2(uint32_t t, int shift, uint32_t seed) {
  uint32_t last = (1u << (32 - shift)) - 1, i = t >> shift;
  float f = smooth((float)(t & ((1u << shift) - 1)) / (1u << shift));
  return hash01(i, seed) * (1 - f) + hash01((i + 1) & last, seed) * f;
}

static inline Fine fine(RGB c) { return { (float)c.r, (float)c.g, (float)c.b }; }
static inline RGB rounded(Fine c) { return { (uint8_t)(c.r + 0.5f), (uint8_t)(c.g + 0.5f), (uint8_t)(c.b + 0.5f) }; }
static inline Fine scaled(Fine c, float k) {
  k = clamp01(k);
  return { c.r * k, c.g * k, c.b * k };
}
// brighter by g. A light that would go above 255 stops there and keeps its color, the others are not touched
static inline Fine gained(Fine c, float g) {
  float top = fmaxf(c.r, fmaxf(c.g, c.b)) * g;
  if (top > 255) g *= 255 / top;
  return { c.r * g, c.g * g, c.b * g };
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
static inline float effectRate(const Look &k) {
  float r = speedRate(k.speed);
  return k.fx == FX_EMBERS && r > EMBERS_FASTEST ? EMBERS_FASTEST : r;
}

// ---------- wing position ----------
static const float PI_F = 3.14159265f, TWO_PI_F = 6.2831853f;

// The chip has no floating point unit. So a position is worked out once per wing and frame, and then
// the 7 lights together. Never once per light.
struct Lights { float lv[PAIRS]; };

static const float SPOT = 0.625f;       // 1 / how many lights far the spot reaches, 1.6
static inline float bell(float d, float narrow) {
  float u = 1 - fabsf(d) * narrow;
  return u > 0 ? smooth(u) : 0;
}
// how strongly each light shines when the wing is at position pos (0..6): together always the same amount
static Lights spot(float pos, float narrow) {
  Lights o;
  float sum = 0, end = 0;
  pos = pos < 0 ? 0 : (pos > 6 ? 6 : pos);
  for (int p = 0; p < PAIRS; p++) {
    sum += o.lv[p] = bell(p - pos, narrow);
    end += bell(p, narrow);
  }
  for (int p = 0; p < PAIRS; p++) o.lv[p] = clamp01(o.lv[p] * end / sum);
  return o;
}

// 0 up to speed 45, 1 from speed 78: fast strokes are wider and shorter, or the middle of the wing would flash
static inline float fastness(uint8_t speed) { return smooth(clamp01((speed - 45.0f) / 33)); }
static inline float narrowness(float fast) { return SPOT - (SPOT - 0.19f) * fast; }

// Flight: a heavy stroke down, slower back up, no beat like the other, and every few beats a short glide.
// A block of 2^14 ms holds FLIGHT_BEATS beats, so the time stays exact for days.
static const uint32_t FLIGHT_ALL = (1u << 18) * FLIGHT_BEATS;        // beats until the clock wraps
static inline uint32_t beatAfter(uint32_t b) { return (b + 1) % FLIGHT_ALL; }
static inline uint32_t beatBefore(uint32_t b) { return (b + FLIGHT_ALL - 1) % FLIGHT_ALL; }
static inline float beatAt(uint32_t t, uint32_t &b) {                // which beat, and how far in it, 0..1
  uint32_t n = (t & 16383) * FLIGHT_BEATS;
  b = (t >> 14) * FLIGHT_BEATS + (n >> 14);
  return (n & 16383) / 16384.0f;
}
static inline bool gliding(uint32_t b) {                             // the 3rd or 4th beat of four, sometimes none
  float h = hash01(b >> 2, 17);
  return (b & 3) == 3 ? h < 0.64f : (b & 3) == 2 && h >= 0.64f && hash01(b >> 2, 29) < 0.72f;
}
static inline float beatTop(uint32_t b, float fast) {                // how high the wings are when beat b starts
  return gliding(b) ? 1.95f + 0.40f * hash01(b, 41) : 0.16f + 0.44f * hash01(b, 43) + 1.05f * fast;
}
static float flightPos(uint32_t t, int w, float fast) {
  uint32_t b;
  float side = w ? 1 : -1, x = beatAt(t, b) + (noise2(t, 12, 53) - 0.5f) * 0.022f * side;   // one wing a little ahead
  if (x < 0) { x += 1; b = beatBefore(b); } else if (x >= 1) { x -= 1; b = beatAfter(b); }
  float from = beatTop(b, fast), to = beatTop(beatAfter(b), fast);
  float bank = 0.27f * (noise2(t, 12, 61) - 0.5f) * side * (1 - 0.5f * fast);
  if (gliding(b)) return from + (to - from) * smooth(x) + 0.32f * sinf(PI_F * x) * (hash01(b, 47) - 0.30f) + bank;
  float low = (gliding(beatBefore(b)) ? 5.75f + 0.25f * hash01(b, 59) : 5.20f + 0.78f * hash01(b, 59)) - 1.15f * fast;
  float down = 0.31f + 0.05f * hash01(b, 67), up = down + 0.08f;     // a short rest at the bottom between them
  if (x < down) { x /= down; return from + (low - from) * smooth(x * (0.40f + 0.60f * x)) + bank; }
  if (x < up) return low + 0.07f * sinf(PI_F * (x - down) / 0.08f) + bank;
  return low + (to - low) * smooth((x - up) / (1 - up)) + bank;
}

// Glide: hanging in the wind, the two wings not quite the same
static float glidePos(uint32_t t, int w) {
  float pos = 2.35f + 0.64f * (noise2(t, GLIDE_SHIFT, 15) - 0.5f) + 0.50f * (noise2(t, GLIDE_SHIFT + 1, 27) - 0.5f)
            + 0.64f * (noise2(t, GLIDE_SHIFT, 67) - 0.5f) * (w ? 1 : -1) + 0.26f * (noise2(t, GLIDE_SHIFT - 1, 71 + w * 13) - 0.5f);
  return pos < 0.3f ? 0.3f : (pos > 5.4f ? 5.4f : pos);
}

// The move Flap, age in ms: 3 strokes, the right wing 16 ms ahead
static float flapPos(uint32_t age, int w) {
  float x = cycle(age + (w ? 16 : 0), FLAP_BEAT);
  if (x < 0.34f) { x /= 0.34f; return 0.18f + 5.64f * smooth(x * (0.40f + 0.60f * x)); }
  if (x < 0.42f) return 5.82f + 0.08f * sinf(PI_F * (x - 0.34f) / 0.08f);
  return 5.82f - 5.64f * smooth((x - 0.42f) / 0.58f);
}

// The move Startle: k = 0..1 how much of it is there, slides in and out. Both wings go up and tremble, a white glint,
// then a blink. Tremble and blink lie inside the time in which k is 1
static const float STARTLE_SPOT = 0.45f;
static const Fine GLINT_WING = { 255, 248, 232 }, GLINT_EYE = { 255, 250, 235 };
static inline float startleGlint(float k) { return 0.48f * k * k; }
static float startlePos(uint32_t age, int w, float k) {
  float pos = 2.30f - 2.05f * k;
  if (age > 120 && age < 660)
    pos += 0.22f * smooth(clamp01((age - 120) / 90.0f)) * smooth(clamp01((660 - age) / 140.0f)) * sinf(TWO_PI_F * ((age - 120) / 540.0f * 1.4f + (w ? 0.12f : 0)));
  return pos;
}
static float startleLid(uint32_t age) {
  if (age <= 440 || age >= 660) return 1;
  if (age < 530) return 1 - 0.85f * smooth((age - 440) / 90.0f);
  if (age < 560) return 0.15f;
  return 0.15f + 0.85f * smooth((age - 560) / 100.0f);
}

// The two slow beats when the owl has joined the home Wi-Fi. Without the gains above, like the LED check
static inline float signalPos(float x) {          // x = 0..1: quick stroke down, slower back up
  return x < 0.4f ? 3 - 3 * cosf(TWO_PI_F * x / 0.8f)
                  : 3 + 3 * cosf(TWO_PI_F * (x - 0.4f) / 1.2f);
}
static inline float signalSpot(int p, float pos) {
  float d = fabsf(p - pos);
  return d < 2 ? powf(1 - d / 2, 1.5f) : 0;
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
static inline Lights musicLights(uint8_t fx, const Music &m) {
  Lights o = spot(fx == FX_BEAT ? 6 * smooth(m.beat) : 6 * (1 - m.level), SPOT);
  for (float &lv : o.lv) lv = 1 + (lv - 1) * m.on;
  return o;
}
#endif

// ---------- effects: colours of one wing at effect time t (ms) ----------
static Fine effectLight(const Look &k, int w, int p, uint32_t t) {   // the effects in which every light has its own life
  Fine c = fine(k.wing[w][p]);
  float d = k.depth / 100.0f;
  uint32_t seed = w * 7 + p + 1;
  switch (k.fx) {
    case FX_RAINBOW:
      return hsv(cycle(t, 4000) + (6 - p) / 7.0f, 1, 1);
    case FX_EMBERS: {
      float lv = 0.25f + 0.75f * noise(t, EMBERS_MS, seed) * (0.6f + 0.4f * noise(t, 900, seed + 50));
      lv = 1 - d * (1 - lv);
      return { c.r * lv, c.g * lv * lv, c.b * lv * lv };  // dimmer = redder
    }
    case FX_TWINKLE: {
      uint32_t tt = t + seed * 397;
      float s = 0;
      if (hash01(tt / TWINKLE_MS, seed) < 0.40f) s = sinf(PI_F * cycle(tt, TWINKLE_MS));
      return mix(scaled(c, 1 - 0.85f * d), { 255, 255, 255 }, s * s * 0.8f);
    }
    case FX_AURORA: {
      float n = noise(t + p * 500, 1900, 11 + w), m = noise(t + p * 350, 1300, 23 + w);
      return scaled(hueShift(c, (n - 0.5f) * 0.30f), 1 - d * (0.85f - 0.85f * m));
    }
    default:
      return c;
  }
}
static inline float breath(uint32_t t) { float s = sinf(PI_F * cycle(t, 4000)); return s * s; }

static void effectWing(const Look &k, int w, uint32_t t, Fine out[PAIRS]) {
  Lights l;
  switch (k.fx) {
    case FX_FLYING: {
      float fast = fastness(k.speed);
      l = spot(flightPos(t, w, fast), narrowness(fast));
      break;
    }
    case FX_GLIDE:
      l = spot(glidePos(t, w), narrowness(fastness(k.speed)));
      break;
    case FX_BREATHE: {
      float b = breath(t);
      for (float &lv : l.lv) lv = b;
      break;
    }
#if MIC
    case FX_BEAT:
    case FX_LEVEL:
      l = musicLights(k.fx, music);
      break;
#endif
    default:
      for (int p = 0; p < PAIRS; p++) out[p] = effectLight(k, w, p, t);
      return;
  }
  float d = k.depth / 100.0f;
  for (int p = 0; p < PAIRS; p++) out[p] = scaled(fine(k.wing[w][p]), 1 - d * (1 - l.lv[p]));
}
// what a light gets on top of its brightness
static inline float wingGain(const Look &k, int p) {
  return WING_GAIN[p] * (k.fx == FX_FLYING || k.fx == FX_GLIDE ? BOOST : 1);
}

// ---------- the eyes take part a little: brighter in a stroke, looking around in a glide, breathing ----------
static Fine effectEye(const Look &k, int e, uint32_t t) {
  float lv, side = e ? 1 : -1;
  switch (k.fx) {
    case FX_FLYING: {
      uint32_t b;
      float x = beatAt(t, b), s;
      if (gliding(b)) lv = 0.80f + (0.10f + 0.08f * (noise2(t, 12, 61) - 0.5f) * side) * sinf(PI_F * x);
      else { s = x < 0.55f ? sinf(PI_F * x / 0.55f) : 0; lv = 0.80f + 0.20f * s * s; }
      break;
    }
    case FX_GLIDE:
      lv = 0.82f + 0.10f * noise2(t, GLIDE_SHIFT, 83) + 0.08f * (noise2(t, GLIDE_SHIFT, 67) - 0.5f) * side;
      break;
    case FX_BREATHE:
      lv = 0.35f + 0.65f * breath(t);
      break;
    default:
      return fine(k.eye[e]);
  }
  return scaled(fine(k.eye[e]), 1 - k.depth / 100.0f * (1 - lv));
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
