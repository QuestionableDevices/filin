// Measures the light movements of effects.h: jumps, and flashes per second. Prints one line for each, returns 1 if one is not ok.
//   g++ -std=gnu++17 -O2 -pthread -w motion.cpp -o motion && ./motion
// A flash: two lights beside each other (or the whole wing) get brighter and darker again by 10 % or more, WCAG 2.3.1. More than 3
// a second can be dangerous for people with epilepsy.
#define MIC 0
#include "../../../effects.h"
#include <cstdio>
#include <vector>
#include <algorithm>
#include <thread>
static const char *NAME[] = { "steady", "rainbow", "flight", "glide", "breathe", "embers", "twinkle", "aurora" };
static Look look(int fx, int speed) {
  Look k{}; k.fx = fx; k.speed = speed; k.depth = 100;
  for (int w = 0; w < 2; w++) for (int p = 0; p < PAIRS; p++) k.wing[w][p] = { 255, 112, 40 };
  k.eye[0] = k.eye[1] = { 255, 112, 40 };
  return k;
}
struct Count {   // half of the largest number of opposite changes of 10 % or more within one second
  double e = -1; int d = 1, most = 0; size_t j = 0; std::vector<int> turn;
  void add(int ms, double v) {
    if (e < 0) e = v;
    if (d > 0 ? v > e : v < e) e = v;
    else if (fabs(v - e) >= .1 && std::min(v, e) < .8) {
      turn.push_back(ms); d = v > e ? 1 : -1; e = v;
      while (turn.back() - turn[j] >= 1000) j++;
      most = std::max(most, (int)(turn.size() - j));
    }
  }
};
static char line[FX_COUNT][240];
static bool fine_[FX_COUNT];
static void measure(int fx) {
  double jump = 0, eyeJump = 0, old[2][PAIRS + 1];
  for (int speed : { 50, 100 }) {                       // an hour of effect time each; the speed changes the shape of Flight
    Look k = look(fx, speed); Fine c[PAIRS];
    for (uint32_t t = 0; t < 3600000; t++) for (int w = 0; w < 2; w++) {
      effectWing(k, w, t, c); double e = effectEye(k, w, t).r;
      for (int p = 0; p < PAIRS; p++) { if (t && fx != FX_RAINBOW) jump = std::max(jump, fabs(c[p].r - old[w][p])); old[w][p] = c[p].r; }
      if (t) eyeJump = std::max(eyeJump, fabs(e - old[w][PAIRS])); old[w][PAIRS] = e;
    }
  }
  // Rainbow changes its color and not its strength
  int two = 0, wing = 0, at = 0;
  if (fx != FX_RAINBOW) for (int speed = 0; speed <= 100; speed++) {
    Look k = look(fx, speed); double r = effectRate(k); Fine c[PAIRS];
    for (double bri : { 0., .41, 1. }) {                // the effect alone, then as it is sent: sliders at 80 and at 100, with gains and ceiling
      if (bri && speed % 5) continue;
      Count pair[PAIRS - 1], all;
      for (int ms = 0; ms < 120000; ms += 8) {
        effectWing(k, 1, (uint32_t)(ms * r), c); double v[PAIRS], sum = 0;
        for (int p = 0; p < PAIRS; p++) sum += v[p] = (bri ? gained(c[p], bri * wingGain(k, p)).r : c[p].r) / 255;
        for (int p = 0; p < PAIRS - 1; p++) pair[p].add(ms, (v[p] + v[p + 1]) / 2);
        all.add(ms, sum / PAIRS);
      }
      for (Count &q : pair) if (q.most > two) { two = q.most; at = speed; }
      wing = std::max(wing, all.most);
    }
  }
  bool ok = fine_[fx] = jump < 6 && eyeJump < 6 && two <= 6 && wing <= 6;
  snprintf(line[fx], sizeof line[fx], "%-8s largest step in 1 ms: wings %.1f, eyes %.1f of 255 (under 6). Flashes per second: two lights %.1f at speed %d, whole wing %.1f (at most 3)  %s\n", NAME[fx], jump, eyeJump, two / 2., at, wing / 2., ok ? "ok" : "NOT OK");
}
int main() {
  std::vector<std::thread> all; bool good = true;
  for (int fx = FX_RAINBOW; fx < FX_COUNT; fx++) all.emplace_back(measure, fx);
  for (std::thread &t : all) t.join();
  for (int fx = FX_RAINBOW; fx < FX_COUNT; fx++) { fputs(line[fx], stdout); good &= fine_[fx]; }
  double most[2] = {}, old[2][2 * PAIRS] = {};            // the moves Flap and Startle, as light of 255. How they slide in and out is tested in the firmware
  for (uint32_t t = 0; t < FLAP_BEATS * FLAP_BEAT * 2; t++) for (int w = 0; w < 2; w++) {
    float k = smooth(clamp01((float)t / STARTLE_IN));
    Lights l[2] = { spot(flapPos(t, w), SPOT), spot(startlePos(t, w, k), STARTLE_SPOT) };
    for (int p = 0; p < 2 * PAIRS; p++) { int m = p / PAIRS; double v = 255 * l[m].lv[p % PAIRS] * (m ? k : 1); if (t) most[m] = std::max(most[m], fabs(v - old[w][p])); old[w][p] = v; }
  }
  bool ok = most[0] < 10 && most[1] < 10; good &= ok;
  printf("moves    largest step in 1 ms: Flap %.1f, Startle %.1f of 255 (under 10, they are quick)  %s\n", most[0], most[1], ok ? "ok" : "NOT OK");
  double wrap = 0;                                        // the clock starts again after 49 days
  for (int fx : { FX_FLYING, FX_GLIDE }) for (int w = 0; w < 2; w++) {
    Look k = look(fx, 50); Fine a[PAIRS], b[PAIRS]; effectWing(k, w, 0u - 3000, a);
    for (uint32_t t = 0u - 2999; t != 3000; t++) { effectWing(k, w, t, b); for (int p = 0; p < PAIRS; p++) { wrap = std::max(wrap, (double)fabsf(b[p].r - a[p].r)); a[p] = b[p]; } }
  }
  ok = wrap < 6; good &= ok;
  printf("wrap     largest step when the clock starts again after 49 days: %.1f of 255 (under 6)  %s\n", wrap, ok ? "ok" : "NOT OK");
  float low = 9, high = 0;                                // the wing throws the same light at every position
  for (int i = 0; i <= 600; i++) { Lights l = spot(i / 100.f, SPOT); float s = 0; for (float v : l.lv) s += v; low = fminf(low, s); high = fmaxf(high, s); }
  ok = low > high * .97f; good &= ok;
  printf("equal    weakest position %.1f %% of the strongest (97 or more)  %s\n", 100 * low / high, ok ? "ok" : "NOT OK");
  return good ? 0 : 1;
}
