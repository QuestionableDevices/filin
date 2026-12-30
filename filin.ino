// filin - owl wall lamp: two eyes, and light wings thrown on the wall by 7 lights per side.
// Board: ESP32-C3 Super Mini. Library: Adafruit NeoPixel.
//
//   filin.ino    hardware, button, Wi-Fi, saving
//   effects.h    the light effects
//   web_page.h   the control page
//   mic.h        the optional microphone, used only with MIC 1
//
// Ways to control it:
//   1. Power switch: turn on, then within 3 seconds off and on again = next scene
//   2. Phone: http://filin.local once the owl is on the home Wi-Fi. Before that join its own
//      Wi-Fi: the page opens by itself, or go to http://4.3.2.1
//   3. Push button: BOOT on the board, or your own between BUTTON_PIN and GND
//        1 press = next scene    2 = wing flap    3 = lights on/off
//        hold = brighter or dimmer    8 presses = reset all Wi-Fi settings

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <EEPROM.h>
#include <esp_wifi.h>
#include <Adafruit_NeoPixel.h>

// ============== MICROPHONE, OPTIONAL ==============
// 1 = the owl has an INMP441 microphone inside, wires: see tools/test/mic_test. Two more movements follow music: Beat and Level.
// 0 = the normal owl: no microphone code in the program, and nothing about it on the page.
#ifndef MIC
#define MIC 0
#endif

#include "effects.h"
#include "web_page.h"
#if MIC
#include <driver/i2s_std.h>
#include <driver/gpio.h>
#include "mic.h"
#endif

// ============== HARDWARE ==============
// Pins of the ESP32-C3 Super Mini that must stay free:
//   20, 21, 0   beside the antenna: a wire there can make the Wi-Fi fail
//   2, 8, 9     read when the board starts: a wire there can stop it from starting. 9 is only for the BOOT button on the board
#define EYES_PIN    5
#define RIGHT_PIN   6
#define LEFT_PIN    7
#define BUTTON_PIN  3   // your own button, other leg to GND
#define BOARD_BUTTON 9   // BOOT button that is already on the board
#if MIC
#define MIC_SCK     3   // the mic takes the pin of your own button: BOOT stays the button
#define MIC_SD      4
#define MIC_WS     10
#endif

// Every pin is one bit: if a pin is there twice, the sum is not the same as all bits together. No function in here,
// because the Arduino IDE would then put its list of functions above the types that they need.
#define PIN_BIT(p) (1ul << (p))
#if MIC
#define OTHER_PINS(op) PIN_BIT(MIC_SCK) op PIN_BIT(MIC_SD) op PIN_BIT(MIC_WS)
#else
#define OTHER_PINS(op) PIN_BIT(BUTTON_PIN)
#endif
#define ALL_PINS(op) (PIN_BIT(EYES_PIN) op PIN_BIT(RIGHT_PIN) op PIN_BIT(LEFT_PIN) op PIN_BIT(BOARD_BUTTON) op OTHER_PINS(op))
static_assert(ALL_PINS(+) == ALL_PINS(|), "One pin is used for two things. Look at the numbers under HARDWARE in filin.ino");

// ============== WI-FI ==============
// Starting values. Change both on the page (Setup > Wi-Fi), not here:
// what is typed there stays on the board and never reaches GitHub.
// These two are printed on the back panel as text: do not change them.
#define DEFAULT_SSID  "filin"
#define DEFAULT_PASS  "filinlight"
#define HOST_NAME     "filin"   // http://filin.local, on the home Wi-Fi and on the own one. Printed in the help too: do not change it
#define WIFI_CHANNEL  1   // of the own Wi-Fi. On the home Wi-Fi it is the router's

// Some Super Mini boards have a poor antenna: the network is visible but phones
// cannot join. If that happens, set this to 1 to lower the radio power.
#define WIFI_LOW_POWER 0

// ============== DITHERING ==============
// Makes slow effects smooth when the lamp is dim, by sending to the LEDs about 500 times a second.
// If dim light flickers or blinks, set this to 0: everything else stays the same.
#define DITHER 1

// ============== STATE ==============
#define SCENES 8

struct Settings {
  uint32_t magic;
  uint8_t  on;
  uint8_t  master;       // 0..100
  uint8_t  scene;        // last scene loaded
  uint8_t  autoShow;     // change scene by itself
  uint16_t autoSec;
  uint16_t limitMa;      // 0 = no limit
  uint8_t  unused[25];   // held the remotes once. Leave it: without these bytes all saved settings are lost
  Look     look;         // what is showing now, saved scene or not
};
#define SETTINGS_MAGIC 0x46494C31  // change when the structs change

Settings S;
Look scenes[SCENES];
char wifiSsid[33], wifiPass[64];   // the owl's own Wi-Fi

struct Home { char ssid[33], pass[65]; };   // the home Wi-Fi, an empty name = none
Home home;
enum Net : uint8_t { NET_OWN, NET_TRY, NET_SEEK, NET_HOME };   // see WI-FI STATES
bool ownOnly = false;              // the user wants the own Wi-Fi and nothing else

Adafruit_NeoPixel eyes(2, EYES_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel rightWing(PAIRS, RIGHT_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel leftWing(PAIRS, LEFT_PIN, NEO_GRB + NEO_KHZ800);

struct Out {                   // one data pin
  Adafruit_NeoPixel &strip;
  int n;                       // color channels
  uint16_t want[PAIRS * 3];    // in quarter steps
  uint8_t  sent[PAIRS * 3];
};
Out outs[3] = { { eyes, 2 * 3 }, { leftWing, PAIRS * 3 }, { rightWing, PAIRS * 3 } };

WebServer server(80);
DNSServer dns;
Preferences prefs;
const IPAddress apIP(4, 3, 2, 1);

uint32_t rev = 1;              // goes up with every change, so open pages stay in sync
uint32_t dirtyAt = 0;          // when the last unsaved change happened, 0 = all saved
uint32_t restartAt = 0;
uint32_t nowMa = 0;
uint8_t  layout = 0;           // bit 0 = swap left and right, bit 1 = swap up and down
bool     quickFlag = false;    // true while a quick off and on would change the scene

// ============== CHANGES AND SAVING ==============
void changed() {
  rev++;
  dirtyAt = millis() | 1;
}

void saveSettings() {
  prefs.putBytes("settings", &S, sizeof(S));
  dirtyAt = 0;
}

void saveScenes() { prefs.putBytes("scenes", scenes, sizeof(scenes)); }

// one key for name and password, so a power cut cannot save half of them
void saveHome() { prefs.putBytes("home", &home, sizeof(home)); }

void loadHome() {
  if (prefs.getBytesLength("home") != sizeof(home) || prefs.getBytes("home", &home, sizeof(home)) != sizeof(home))
    memset(&home, 0, sizeof(home));
  home.ssid[sizeof(home.ssid) - 1] = home.pass[sizeof(home.pass) - 1] = 0;
  ownOnly = prefs.getUChar("ownonly", 0);
}

void forgetWifi() {            // back to the name and password printed on the back panel
  for (const char *k : { "ssid", "pass", "home", "ownonly" }) prefs.remove(k);
#if MIC
  prefs.remove("mic");         // and the microphone is off again
#endif
}

void saveWhenQuiet() {         // waits for 3 calm seconds, to spare the flash
  if (dirtyAt && (int32_t)(millis() - dirtyAt) > 3000) saveSettings();   // signed: dirtyAt can be 1 ms ahead
}

// ============== STARTING SCENES ==============
RGB hexColor(uint32_t c) { return { (uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c }; }

Look makeLook(const char *name, uint8_t fx, uint8_t speed, uint8_t depth,
              uint32_t tip, uint32_t body, uint32_t eye) {
  Look k;
  memset(&k, 0, sizeof(k));
  strncpy(k.name, name, sizeof(k.name) - 1);
  k.fx = fx; k.speed = speed; k.depth = depth;
  for (int p = 0; p < PAIRS; p++)
    k.wing[0][p] = k.wing[1][p] = rounded(mix(fine(hexColor(tip)), fine(hexColor(body)), p / 6.0f));
  k.eye[0] = k.eye[1] = hexColor(eye);
  k.wingBri[0] = k.wingBri[1] = 80;
  k.eyeBri = 80;
  k.blinkOn = 1;
  k.blinkSec = 12;
  return k;
}

void defaultScenes() {
  scenes[0] = makeLook("Night owl", FX_BREATHE, 50, 60, 0x0A3CFF, 0x00C8A0, 0xFF9000);
  scenes[1] = makeLook("Flight",    FX_FLYING,  40, 100, 0xFF7800, 0xFFB43C, 0xFFA000);
  scenes[2] = makeLook("Glide",     FX_GLIDE,   50, 100, 0x30A0FF, 0xE0F0FF, 0xFFC040);
  scenes[3] = makeLook("Snow owl",  FX_TWINKLE, 45, 60, 0x4080FF, 0xC0DCFF, 0xFFC800);
  scenes[4] = makeLook("Embers",    FX_EMBERS,  50, 90, 0xFF2800, 0xFF7000, 0xFF5000);
  scenes[5] = makeLook("Aurora",    FX_AURORA,  50, 80, 0x7828FF, 0x00FF78, 0x50FFC0);
  scenes[6] = makeLook("Rainbow",   FX_RAINBOW, 50, 0,  0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
  scenes[7] = makeLook("Forest",    FX_STEADY,  50, 0,  0x1E8C14, 0x8CC828, 0xFFB000);
}

// ============== SETTINGS FROM THE OLD FIRMWARE ==============
// Same layout as the old Profile, so its saved colours survive the update.
struct OldProfile {
  uint8_t eyeL[3], eyeR[3];
  uint8_t eyesBri, rightBri, leftBri;
  uint8_t rightPairs[7][3], leftPairs[7][3];
  uint8_t mode, rainbowSpeed, flyingSpeed, flyingFactor;
  uint16_t blinkMs;
  uint16_t checksum;
};

uint8_t oldBrightness(uint8_t b) { return (uint8_t)(sqrtf(b / 255.0f) * 100 + 0.5f); }

bool importOldProfile(Look &k) {
  OldProfile o;
  EEPROM.begin(512);
  EEPROM.get(0, o);
  EEPROM.end();
  uint16_t sum = 0;
  for (size_t i = 0; i < sizeof(o) - 2; i++) sum += ((uint8_t *)&o)[i];
  if (sum != o.checksum || o.mode > 2 || o.blinkMs < 6000 || o.blinkMs > 20000) return false;
  k = makeLook("My colors", o.mode == 1 ? FX_RAINBOW : o.mode == 2 ? FX_FLYING : FX_STEADY, 50, 90, 0, 0, 0);
  for (int p = 0; p < PAIRS; p++) {
    k.wing[0][p] = { o.leftPairs[p][0], o.leftPairs[p][1], o.leftPairs[p][2] };
    k.wing[1][p] = { o.rightPairs[p][0], o.rightPairs[p][1], o.rightPairs[p][2] };
  }
  k.eye[0] = { o.eyeL[0], o.eyeL[1], o.eyeL[2] };
  k.eye[1] = { o.eyeR[0], o.eyeR[1], o.eyeR[2] };
  k.wingBri[0] = oldBrightness(o.leftBri);
  k.wingBri[1] = oldBrightness(o.rightBri);
  k.eyeBri = oldBrightness(o.eyesBri);
  k.blinkSec = o.blinkMs / 1000;
  return true;
}

void loadAll() {
  prefs.begin("filin", false);
  layout = prefs.getUChar("layout", 0);
  if (prefs.getBytesLength("scenes") != sizeof(scenes) ||
      prefs.getBytes("scenes", scenes, sizeof(scenes)) != sizeof(scenes)) {
    defaultScenes();
  }
  bool ok = prefs.getBytesLength("settings") == sizeof(S) &&
            prefs.getBytes("settings", &S, sizeof(S)) == sizeof(S) && S.magic == SETTINGS_MAGIC;
  if (!ok) {
    memset(&S, 0, sizeof(S));
    S.magic = SETTINGS_MAGIC;
    S.on = 1;
    S.master = 80;
    S.autoSec = 30;
    S.limitMa = 0;             // no limit: 28 LEDs and two eyes take about 1.8 A at most
    S.look = scenes[0];
    if (importOldProfile(S.look)) { scenes[7] = S.look; S.scene = 7; }
    saveScenes();
    saveSettings();
  }
  strlcpy(wifiSsid, prefs.getString("ssid", DEFAULT_SSID).c_str(), sizeof(wifiSsid));
  strlcpy(wifiPass, prefs.getString("pass", DEFAULT_PASS).c_str(), sizeof(wifiPass));
  loadHome();
}

// ============== ANIMATION ==============
float    fxTime = 0;           // ms, part below 1
uint32_t fxMs = 0;             // effect clock, runs faster or slower with speed
uint32_t lastTick = 0;
uint32_t blinkStart[2] = { 0, 0 };
bool     blinking[2] = { false, false };
uint32_t nextBlink = 0;
uint32_t flapStart = 0, startleStart = 0;
bool     flapping = false, startled = false;
float    flapMix = 0, startleMix = 0;   // 0 = the scene, 1 = the move; slides between them, so neither end jumps
uint32_t sceneSince = 0;
Frame    shown, fadeFrom;      // last frame sent, and the one we are fading away from
uint32_t fadeStart = 0;
bool     fading = false;
int8_t   testWing = -1, testPair = -1;   // LED test: one pair white, all else dark
uint32_t testSince = 0;
#if MIC
uint32_t frameUs = 0, micUs = 0;   // the longest frame and the longest block of sound since the start, in /api/state
void moveMusic(uint32_t now, uint32_t dt);
#endif

const uint32_t FADE_MS = 500;

void fadeFromNow() { fadeFrom = shown; fadeStart = millis(); fading = true; }

// save = false for the auto show: a flash write at every scene change is pointless wear.
// After a power cut the lamp then comes back with the last scene that was picked by hand.
void loadScene(int i, bool save = true) {
  i = (i % SCENES + SCENES) % SCENES;
  fadeFromNow();
  S.look = scenes[i];
  S.scene = i;
  S.on = 1;
  sceneSince = millis();
  if (save) changed(); else rev++;
}

void setPower(bool on) {
  if (S.on == on) return;
  fadeFromNow();
  S.on = on;
  changed();
}

void setMaster(int v) {
  v = constrain(v, 5, 100);
  if (v == S.master) return;
  S.master = v;
  changed();
}

void doBlink(bool left, bool right) {
  uint32_t now = millis();
  if (left)  { blinkStart[0] = now; blinking[0] = true; }
  if (right) { blinkStart[1] = now; blinking[1] = true; }
}
void doFlap() {
  uint32_t now = millis();
  // asked again while flapping: keep the wings where they are in the beat and start counting anew
  flapStart = flapping ? now - (now - flapStart) % FLAP_BEAT : now;
  flapping = true;
}
void updateFlap(uint32_t now, uint32_t dt) {
  if (!flapping) return;
  bool in = now - flapStart < FLAP_BEATS * FLAP_BEAT - FLAP_FADE;
  flapMix = clamp01(flapMix + (in ? 1.0f : -1.0f) * dt / FLAP_FADE);
  if (!in && flapMix <= 0) flapping = false;
}
void doStartle() {
  uint32_t now = millis();
  if (!startled) startleStart = now;
  // asked again: while it comes and holds it just goes on, on its way out it comes back from where it is
  else if (now - startleStart >= STARTLE_HOLD) startleStart = now - (uint32_t)(startleMix * STARTLE_IN);
  startled = true;
}
void updateStartle(uint32_t now, uint32_t dt) {
  if (!startled) return;
  bool in = now - startleStart < STARTLE_HOLD;
  startleMix = clamp01(startleMix + (in ? (float)dt / STARTLE_IN : -(float)dt / STARTLE_OUT));
  if (!in && startleMix <= 0) startled = false;
}

void planBlink(uint32_t now) {   // uneven gaps look alive, even ones look like a machine
  nextBlink = now + S.look.blinkSec * (uint32_t)random(600, 1500);
}

// What the lamp says by itself while the phone may have lost the page: two slow wing beats = on the home
// Wi-Fi, red eyes and dark wings = it did not work. Own colours and brightness, so it is seen in every scene,
// at the lowest brightness, and when the lights are off.
enum Signal : uint8_t { SIGNAL_NONE, SIGNAL_BEATS, SIGNAL_RED };
const uint32_t SLOW_BEAT = 1500, SIGNAL_FADE = 250, SIGNAL_DARK = 350;   // dark first and last, or a bright scene looks like more beats
const uint32_t SIGNAL_MS = 2 * SLOW_BEAT + 2 * SIGNAL_DARK;
uint8_t  signalNow = SIGNAL_NONE;
uint32_t signalStart = 0;

void startSignal(uint8_t s) { signalNow = s; signalStart = millis(); }

void addSignal(Frame &f, uint32_t now) {
  if (!signalNow) return;
  uint32_t t = now - signalStart;
  if (t >= SIGNAL_MS) { signalNow = SIGNAL_NONE; return; }
  Frame g;
  memset(&g, 0, sizeof(g));
  if (signalNow == SIGNAL_RED) g.eye[0] = g.eye[1] = { 200, 0, 0 };
  else if (t >= SIGNAL_DARK && t < SIGNAL_MS - SIGNAL_DARK) {
    const Fine warm = { 200, 120, 30 };
    float pos = signalPos(cycle(t - SIGNAL_DARK, SLOW_BEAT));
    for (int p = 0; p < PAIRS; p++) g.wing[0][p] = g.wing[1][p] = scaled(warm, signalSpot(p, pos));
    g.eye[0] = g.eye[1] = scaled(warm, 0.5f);
  }
  uint32_t edge = min(t, SIGNAL_MS - t);
  if (edge < SIGNAL_FADE) fadeFrame(g, f, smooth((float)edge / SIGNAL_FADE));
  f = g;
}

void renderScene(Frame &f, uint32_t now) {
  memset(&f, 0, sizeof(f));
  if (testWing >= 0) {
    f.wing[testWing][testPair] = { 90, 90, 90 };
    return;
  }
  if (!S.on) return;

  const Look &k = S.look;
  float master = masterLevel(S.master);

  float flap = smooth(flapMix), shock = smooth(startleMix), glint = startleGlint(shock);
  uint32_t flapAge = now - flapStart, shockAge = now - startleStart;

  for (int w = 0; w < 2; w++) {
    float bri = level(k.wingBri[w]) * master;
    Fine c[PAIRS];
    Lights beat, fright;
    effectWing(k, w, fxMs, c);
    if (flap > 0) beat = spot(flapPos(flapAge, w), SPOT);
    if (shock > 0) fright = spot(startlePos(shockAge, w, shock), STARTLE_SPOT);
    for (int p = 0; p < PAIRS; p++) {
      Fine own = k.fx == FX_RAINBOW ? c[p] : fine(k.wing[w][p]);      // the moves are in the scene's own colours
      if (flap > 0) c[p] = mix(c[p], scaled(own, beat.lv[p]), flap);
      if (shock > 0) c[p] = mix(c[p], scaled(mix(own, GLINT_WING, glint), fright.lv[p]), shock);
      f.wing[w][p] = gained(c[p], bri * wingGain(k, p));
    }
  }
  for (int e = 0; e < 2; e++) {
    float lid = 1;
    if (blinking[e]) {
      uint32_t age = now - blinkStart[e];
      if (age >= BLINK_TOTAL) blinking[e] = false; else lid = eyelid(age);
    }
    float bri = level(k.eyeBri);
    Fine c = effectEye(k, e, fxMs);
    if (flap > 0) c = mix(c, fine(k.eye[e]), 0.4f * flap);
    if (shock > 0) {                       // eyes wide open, also in the middle of a blink
      c = mix(c, mix(fine(k.eye[e]), GLINT_EYE, glint * 0.6f), shock);
      bri += (1 - bri) * shock;
      lid += (startleLid(shockAge) - lid) * shock;
    }
    f.eye[e] = scaled(c, bri * master * lid);
  }
}

void renderFrame(Frame &f, uint32_t now) {
  renderScene(f, now);
  addSignal(f, now);
}

void setOut(Out &o, const Fine *c, bool flip) {
  int lights = o.n / 3;
  for (int i = 0; i < lights; i++) {
    Fine v = c[flip ? lights - 1 - i : i];
    if (!DITHER) v = fine(rounded(v));
    o.want[i * 3] = quarters(v.r);
    o.want[i * 3 + 1] = quarters(v.g);
    o.want[i * 3 + 2] = quarters(v.b);
  }
}

// The NeoPixel library sets its transmitter up again for each pin, and how long that takes is not
// known. So the lamp times its first 60 frames, and dithers only if a round of 4 sends stays fast
// enough not to flicker. Both numbers are in /api/state.
const uint32_t SEND_EVERY_US = 1900, SEND_MAX_US = 2000;
uint32_t sendUs = 0xFFFFFFFF;  // quickest send of all three strips
uint32_t sendHz = 0;           // sends in the last full second
uint32_t lastSend = 0, hzSince = 0, hzCount = 0;
uint8_t  timedFrames = 0;
unsigned turn = 0;
bool     dithering = false;

void sendLights(bool all) {    // all = false: only the strips that change
  uint32_t t0 = lastSend = micros();
  turn++;
  for (Out &o : outs) {
    uint8_t b[PAIRS * 3];
    // neighbours take turns, so the light as a whole stays even
    for (int i = 0; i < o.n; i++) b[i] = dithering ? dithered(o.want[i], turn + i) : (o.want[i] + 2) >> 2;
    if (!all && !memcmp(b, o.sent, o.n)) continue;
    memcpy(o.sent, b, o.n);
    for (int i = 0; i < o.n / 3; i++) o.strip.setPixelColor(i, b[i * 3], b[i * 3 + 1], b[i * 3 + 2]);
    o.strip.show();
  }
  if (DITHER && timedFrames < 60) {
    uint32_t us = micros() - t0;
    if (us < sendUs) sendUs = us;
    if (++timedFrames == 60) dithering = sendUs <= SEND_MAX_US;
  }
  hzCount++;
  if (millis() - hzSince >= 1000) { hzSince = millis(); sendHz = hzCount; hzCount = 0; }
}

void ditherLights() {          // between two frames: the same light, the next turn
  if (dithering && micros() - lastSend >= SEND_EVERY_US) sendLights(false);
}

void animate() {
  uint32_t now = millis();
  uint32_t dt = now - lastTick;
  if (dt < 16) return;                     // about 60 frames a second
  lastTick = now;
  if (dt > 100) dt = 100;

  fxTime += dt * effectRate(S.look);
  uint32_t whole = (uint32_t)fxTime;
  fxMs += whole;
  fxTime -= whole;
  updateFlap(now, dt);
  updateStartle(now, dt);
#if MIC
  moveMusic(now, dt);
  uint32_t t0 = micros();
#endif

  if (S.look.blinkOn && (int32_t)(now - nextBlink) >= 0) {
    doBlink(true, true);
    planBlink(now);
  }
  if (S.autoShow && S.on && now - sceneSince >= S.autoSec * 1000UL) loadScene(S.scene + 1, false);
  if (testWing >= 0 && now - testSince > 60000) testWing = -1;

  Frame f;
  renderFrame(f, now);
  if (fading) {
    float x = (float)(now - fadeStart) / FADE_MS;
    if (x >= 1) fading = false;
    else fadeFrame(f, fadeFrom, smooth(x));
  }
  nowMa = limitCurrent(f, S.limitMa);
  shown = f;
  bool sides = layout & 1, upDown = layout & 2;
  setOut(outs[0], f.eye, sides);
  setOut(outs[1], f.wing[sides ? 1 : 0], upDown);
  setOut(outs[2], f.wing[sides ? 0 : 1], upDown);
#if MIC
  frameUs = max(frameUs, micros() - t0);
#endif
  sendLights(true);
}

#if MIC
// ============== MICROPHONE ==============
// Rules: off until the user turns it on, off again after a Wi-Fi reset. It listens only while Beat or
// Level is showing; the rest of the time it gets no clock and sleeps. The sound becomes a few numbers and is wiped at once.
// No address of the page gives out the sound or these numbers.
enum MicState : uint8_t { MIC_LOOKING, MIC_NONE, MIC_THERE };
const uint32_t MIC_WAKE = 500, MIC_LOOK_MS = 3000;     // the mic needs a quarter of a second after its clock starts
uint8_t  micState = MIC_LOOKING;
bool     micOn = false;        // the user's switch
bool     micRuns = false;      // the clock runs
uint32_t micSince = 0, heardAt = 0;
bool     micBeat = false;      // a beat since the last frame
i2s_chan_handle_t micLine = nullptr;
MicCheck micCheck;
uint8_t  micGood = 0;
Ear      ear;

bool musicFx() { return S.look.fx == FX_BEAT || S.look.fx == FX_LEVEL; }

void runMic(bool on) {
  if (on == micRuns) return;
  if (on) i2s_channel_enable(micLine); else i2s_channel_disable(micLine);
  micRuns = on;
  micSince = millis();
  ear = Ear();
  micBeat = false;
  rev++;                       // open pages show whether it listens
}

void noMic() {
  if (micLine) { runMic(false); i2s_del_channel(micLine); micLine = nullptr; }
  micState = MIC_NONE;
}

void startMic() {
  micOn = prefs.getUChar("mic", 0);
  i2s_chan_config_t line = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
  line.dma_desc_num = 4;
  line.dma_frame_num = MIC_BLOCK;
  i2s_std_config_t how = {};
  how.clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(MIC_RATE);
  how.slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO);   // L/R on GND = left
  how.gpio_cfg.mclk = how.gpio_cfg.dout = I2S_GPIO_UNUSED;
  how.gpio_cfg.bclk = (gpio_num_t)MIC_SCK;
  how.gpio_cfg.ws = (gpio_num_t)MIC_WS;
  how.gpio_cfg.din = (gpio_num_t)MIC_SD;
  if (i2s_new_channel(&line, nullptr, &micLine) != ESP_OK) { micLine = nullptr; return noMic(); }
  if (i2s_channel_init_std_mode(micLine, &how) != ESP_OK) return noMic();
  gpio_pullup_dis((gpio_num_t)MIC_SD);                 // after the setup, which could change it:
  gpio_pulldown_en((gpio_num_t)MIC_SD);                // without a mic the pin reads 0 and not noise
  runMic(true);
}

void updateMic() {
  if (micState == MIC_NONE) return;
  if (micState == MIC_THERE) runMic(micOn && S.on && musicFx() && testWing < 0);
  if (!micRuns) return;
  static int32_t sound[MIC_BLOCK];
  size_t got = 0;
  i2s_channel_read(micLine, sound, sizeof(sound), &got, 0);          // takes what is there, never waits
  int n = got / sizeof(sound[0]);
  uint32_t now = millis();
  if (n && now - micSince > MIC_WAKE) {
    uint32_t t0 = micros();
    if (micState == MIC_LOOKING) {
      micCheck.add(sound, n);
      if (micCheck.count >= 8 * MIC_BLOCK) {
        micGood = micCheck.real() ? micGood + 1 : 0;                 // twice in a row
        micCheck = MicCheck();
        if (micGood == 2) { micState = MIC_THERE; runMic(false); }
      }
    } else {
      ear.add(sound, n);
      if (ear.beat) micBeat = true;
      if (ear.heard) heardAt = now;
      micUs = max(micUs, micros() - t0);
    }
  }
  memset(sound, 0, sizeof(sound));
  if (micState == MIC_LOOKING && now - micSince > MIC_LOOK_MS) noMic();
}

void moveMusic(uint32_t now, uint32_t dt) {            // once for each frame
  bool on = micRuns && heardAt && now - heardAt < 3000;
  music.on = clamp01(music.on + (on ? dt / 500.0f : dt / -4000.0f));  // in silence slowly back to the still scene
  music.level = ear.level;
  beatStep(music, micBeat, dt);
  micBeat = false;
}

// The current goes up and down with the wings, so with music it would tell how loud the room is. Then the
// page gets the current of the scene standing still.
uint32_t calmMa() {
  if (music.on <= 0 || !musicFx()) return nowMa;
  Music now = music;
  music.on = 0;
  Frame f;
  renderScene(f, millis());
  music = now;
  return limitCurrent(f, S.limitMa);
}
#endif

// ============== POWER SWITCH ==============
// The chip cannot tell how long it was off. So: a power-on that follows a run
// shorter than 3 seconds counts as "again", and moves to the next scene.
const uint32_t QUICK_MS = 3000;

void startPowerSwitch() {
  if (esp_reset_reason() != ESP_RST_POWERON) return;   // a restart or an upload does not count
  if (prefs.getUChar("quick", 0)) {
    loadScene(S.scene + 1);
    saveSettings();                                    // now, the next flick may come soon
  }
  prefs.putUChar("quick", 1);
  quickFlag = true;
}

void updatePowerSwitch() {
  if (quickFlag && millis() > QUICK_MS) { quickFlag = false; prefs.putUChar("quick", 0); }
}

// ============== BUTTON ==============
bool     btnDown = false, btnHeld = false;
uint32_t btnEdge = 0, btnRamp = 0;
uint8_t  btnClicks = 0;
int8_t   rampDir = -1;

void updateButton() {
  uint32_t now = millis();
  bool down = digitalRead(BOARD_BUTTON) == LOW;
#if !MIC
  down = down || digitalRead(BUTTON_PIN) == LOW;
#endif
  if (down != btnDown && now - btnEdge > 25) {
    btnDown = down;
    btnEdge = now;
    if (!down) {
      if (btnHeld) { btnHeld = false; btnClicks = 0; }
      else btnClicks++;
    }
  }
  if (btnDown && !btnHeld && !btnClicks && now - btnEdge > 500) {   // hold = brightness
    btnHeld = true;
    btnRamp = now;
    rampDir = S.master >= 100 ? -1 : S.master <= 5 ? 1 : -rampDir;
  }
  if (btnHeld && now - btnRamp >= 30) { btnRamp = now; setMaster(S.master + rampDir); }

  if (!btnDown && btnClicks && now - btnEdge > 350) {
    uint8_t n = btnClicks;
    btnClicks = 0;
    if (n == 1) { if (S.on) loadScene(S.scene + 1); else setPower(true); }
    else if (n == 2) doFlap();
    else if (n == 3) setPower(!S.on);
    else if (n == 8) {
      forgetWifi();
      doBlink(true, true);
      restartAt = now + 600;
    }
  }
}

// ============== WI-FI STATES ==============
// Own:  the owl's own Wi-Fi, page at 4.3.2.1
// Try:  a new home Wi-Fi from the page. The own Wi-Fi stays on, so a wrong password locks nobody out
// Seek: a home Wi-Fi is saved but not there
// Home: on the home Wi-Fi, the own one is off
// Nothing in here waits: the light must not stop. The core would wait up to a second if told to connect
// while still connected, so the old link is always cut first.
const uint32_t TRY_MS = 18000;           // the page gives up after 20 s
const uint32_t START_MS = 30000;         // after power-on without the home Wi-Fi: own Wi-Fi on
const uint32_t GONE_MS = 120000;         // home Wi-Fi lost while running: own Wi-Fi on
const uint32_t AGAIN_MS = 120000;        // then look for home this often, only while no phone is on the own Wi-Fi
const uint32_t LOOK_MS = 20000;          // and this long
const uint32_t LEAVE_MS = 1000;          // the answer to the page has to be out before the home Wi-Fi is cut
const uint32_t OWN_OFF_MS = 60000;       // after connecting the own Wi-Fi stays, so the page can show the address

Net      net = NET_OWN;
Home     trying;
bool     ownOn = false;        // the own Wi-Fi is on
bool     cutFirst = false;     // a try was asked for, the old link has to go
bool     leaving = false;      // the user wants the own Wi-Fi from now on, the home Wi-Fi is forgotten at leaveAt
bool     askedOff = false;     // home is saved but missing, and the user chose the own Wi-Fi for now
const char *lastTry = nullptr; // "ok", "pass" or "none"
uint32_t netSince = 0, ownAt = 0, seekAt = 0, leaveAt = 0;
uint32_t joinAt = 0, joinSince = 0;
bool     joining = false;
uint8_t  badPass = 0;
volatile uint8_t lostWhy = 0;  // set by the radio, read in loop()

char     hostName[65] = HOST_NAME;   // a second owl becomes filin-2
bool     named = false;
uint32_t nameAt = 0;

bool past(uint32_t t) { return (int32_t)(millis() - t) >= 0; }

void onStaLost(arduino_event_id_t, arduino_event_info_t i) {
  uint8_t why = i.wifi_sta_disconnected.reason;
  if (why != WIFI_REASON_ASSOC_LEAVE) lostWhy = why ? why : 1;   // LEAVE = cut by us
}

bool passwordRefused(uint8_t why) {
  return why == WIFI_REASON_MIC_FAILURE || why == WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT || why == WIFI_REASON_AUTH_FAIL ||
         why == WIFI_REASON_HANDSHAKE_TIMEOUT || why == WIFI_REASON_NO_AP_FOUND_IN_AUTHMODE_THRESHOLD;
}

void cutHome() {               // also ends a try that is still running, WiFi.disconnect() would not
  esp_wifi_disconnect();
  joining = false;
  lostWhy = 0;
  joinAt = millis() + 500;     // until then the old link may still look alive
}

bool joinHome(const Home &h) { // call it again and again: true once the lamp is on h
  if (!past(joinAt)) return false;
  if (WiFi.isConnected()) {
    if (WiFi.SSID() == h.ssid) return true;
    cutHome();
    return false;
  }
  if (lostWhy) {
    if (passwordRefused(lostWhy) && badPass < 255) badPass++;
    lostWhy = 0;
    joining = false;
    joinAt = millis() + 500;
  } else if (!joining) {
    joining = WiFi.STA.begin() && WiFi.STA.connect(h.ssid, h.pass[0] ? h.pass : nullptr);
    joinSince = millis();
    if (!joining) joinAt = millis() + 1000;        // refused, for example while looking for networks
  } else if (millis() - joinSince > 12000) cutHome();
  return false;
}

void startOwn() {
  if (ownOn) return;
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  WiFi.softAP(wifiSsid, wifiPass, WIFI_CHANNEL);
  dns.start(53, "*", apIP);
  ownOn = true;
}

void stopOwn() {
  if (!ownOn) return;
  dns.stop();
  WiFi.enableAP(false);
  ownOn = false;
}

void enter(Net n) { net = n; netSince = millis(); rev++; }   // rev: open pages show the new state

void seekHome(uint32_t ownAfter) {   // ownAfter: ms until the own Wi-Fi comes on, if it is off
  enter(NET_SEEK);
  ownAt = millis() + ownAfter;
  seekAt = millis();
}

// The name filin.local, on the own Wi-Fi and on the home Wi-Fi. Started once, on the first of the two: from then on the
// mDNS part of the core follows both networks by itself, also when they come and go. It picks filin-2 only if another
// device on one of them has the name. Never start it a second time: that would ask for filin again.
void updateName() {
  if ((!ownOn && net != NET_HOME) || !past(nameAt)) return;
  nameAt = millis() + 500;
  if (!named) {
    named = MDNS.begin(HOST_NAME);
    if (named) MDNS.addService("http", "tcp", 80);
  }
  char now[65] = "";
  if (named && mdns_hostname_get(now) == ESP_OK && now[0] && strcmp(now, hostName)) { strcpy(hostName, now); rev++; }
}

void leaveHome() {             // from now on only the own Wi-Fi, also after a restart
  leaving = cutFirst = askedOff = false;
  prefs.remove("home");
  prefs.putUChar("ownonly", 1);
  memset(&home, 0, sizeof(home));
  memset(&trying, 0, sizeof(trying));
  ownOnly = true;
  lastTry = nullptr;
  cutHome();
  startOwn();
  enter(NET_OWN);
}

void updateNet() {
  updateName();
  if (leaving && past(leaveAt)) return leaveHome();
  if (net == NET_TRY) {
    if (cutFirst) { cutFirst = false; startOwn(); cutHome(); badPass = 0; netSince = millis(); return; }
    if (joinHome(trying)) {
      home = trying;           // saved only now that it works
      saveHome();
      if (ownOnly) { ownOnly = false; prefs.remove("ownonly"); }
      lastTry = "ok";
      askedOff = false;
      startSignal(SIGNAL_BEATS);
      enter(NET_HOME);
    } else if (badPass >= 2 || millis() - netSince > TRY_MS) {
      lastTry = badPass ? "pass" : "none";
      startSignal(SIGNAL_RED);
      cutHome();
      if (home.ssid[0] && !ownOnly) { seekHome(GONE_MS); badPass = 0; } else enter(NET_OWN);
    }
  } else if (net == NET_SEEK) {
    if (ownOn) {
      if (!past(seekAt)) return;
      bool over = past(seekAt + LOOK_MS);
      if (over || WiFi.softAPgetStationNum()) {      // looking disturbs the own Wi-Fi: not while a phone is on it
        if (joining) cutHome();
        seekAt = millis() + (over ? AGAIN_MS : 5000);
        return;
      }
    } else if (past(ownAt)) {
      cutHome();
      startOwn();
      seekAt = millis() + AGAIN_MS;
      return;
    }
    if (joinHome(home)) { askedOff = false; enter(NET_HOME); }
  } else if (net == NET_HOME) {
    if (!WiFi.isConnected()) { joining = false; lostWhy = 0; joinAt = millis(); seekHome(GONE_MS); }
    else if (ownOn && millis() - netSince > OWN_OFF_MS) stopOwn();
  }
}

// ============== WEB ==============
String jsonText(const char *s) {
  String o = "\"";
  for (; *s; s++) {
    if (*s == '"' || *s == '\\') { o += '\\'; o += *s; }
    else if ((uint8_t)*s >= 32) o += *s;
  }
  return o + "\"";
}
void addHex(String &o, RGB c) { char b[8]; snprintf(b, sizeof(b), "%02X%02X%02X", c.r, c.g, c.b); o += b; }

String stateJson() {
  const Look &k = S.look;
  String o;
  o.reserve(1500);
  o += "{\"rev\":" + String(rev) + ",\"on\":" + String(S.on) + ",\"master\":" + String(S.master);
  o += ",\"scene\":" + String(S.scene) + ",\"show\":" + String(S.autoShow) + ",\"showSec\":" + String(S.autoSec);
  o += ",\"layout\":" + String(layout) + ",\"limit\":" + String(S.limitMa);
#if MIC
  o += ",\"ma\":" + String(calmMa()) + ",\"frameUs\":" + String(frameUs) + ",\"micUs\":" + String(micUs);
  if (micState == MIC_THERE) o += ",\"mic\":" + String(!micOn ? 0 : micRuns ? 2 : 1);   // off, on, on and listening
#else
  o += ",\"ma\":" + String(nowMa);
#endif
  o += ",\"dither\":" + String(dithering) + ",\"sendUs\":" + String(sendUs) + ",\"sendHz\":" + String(sendHz) + ",\"heap\":" + String(ESP.getMinFreeHeap());   // least free memory since the start
  o += ",\"homeSsid\":" + jsonText(home.ssid) + ",\"ownSsid\":" + jsonText(wifiSsid) + ",\"ownOk\":" + String(ownOnly || askedOff);
  o += ",\"home\":" + String(net == NET_HOME) + ",\"ip\":\"" + (net == NET_HOME ? WiFi.localIP() : apIP).toString() + "\",\"host\":\"" + hostName + "\"";
  o += ",\"defPass\":" + String(strcmp(wifiPass, DEFAULT_PASS) == 0 ? 1 : 0);
  o += ",\"fx\":" + String(k.fx) + ",\"speed\":" + String(k.speed) + ",\"depth\":" + String(k.depth);
  o += ",\"lb\":" + String(k.wingBri[0]) + ",\"rb\":" + String(k.wingBri[1]) + ",\"eb\":" + String(k.eyeBri);
  o += ",\"blink\":" + String(k.blinkOn) + ",\"blinkSec\":" + String(k.blinkSec) + ",\"colors\":\"";
  for (int w = 0; w < 2; w++) for (int p = 0; p < PAIRS; p++) addHex(o, k.wing[w][p]);
  addHex(o, k.eye[0]);
  addHex(o, k.eye[1]);
  o += "\",\"scenes\":[";
  for (int i = 0; i < SCENES; i++) {
    if (i) o += ',';
    o += "{\"name\":" + jsonText(scenes[i].name) + ",\"fx\":" + String(scenes[i].fx) + ",\"c\":\"";
    addHex(o, scenes[i].wing[0][0]);
    addHex(o, scenes[i].wing[0][3]);
    addHex(o, scenes[i].wing[0][6]);
    addHex(o, scenes[i].eye[0]);
    o += "\"}";
  }
  return o + "]}";
}

void sendState() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", stateJson());
}
void fail(const char *why) { server.send(400, "text/plain", why); }

// reads a number from the request if it is there, and keeps it inside its range
bool takeNum(const char *key, int lo, int hi, int &out) {
  if (!server.hasArg(key)) return false;
  String v = server.arg(key);
  if (!v.length() || !(isDigit(v[0]) || v[0] == '-')) return false;
  out = constrain((int)v.toInt(), lo, hi);
  return true;
}

void handleSet() {
  int v;
  Look &k = S.look;
  if (takeNum("on", 0, 1, v)) setPower(v);
  if (takeNum("master", 5, 100, v)) S.master = v;
  if (takeNum("fx", 0, FX_COUNT - 1, v) && v != k.fx) { fadeFromNow(); k.fx = v; }
  if (takeNum("speed", 0, 100, v)) k.speed = v;
  if (takeNum("depth", 0, 100, v)) k.depth = v;
  if (takeNum("lb", 0, 100, v)) k.wingBri[0] = v;
  if (takeNum("rb", 0, 100, v)) k.wingBri[1] = v;
  if (takeNum("eb", 0, 100, v)) k.eyeBri = v;
  if (takeNum("blink", 0, 1, v)) { k.blinkOn = v; planBlink(millis()); }
  if (takeNum("blinkSec", 3, 60, v)) { k.blinkSec = v; planBlink(millis()); }
  if (takeNum("show", 0, 1, v)) { S.autoShow = v; sceneSince = millis(); }
  if (takeNum("showSec", 5, 600, v)) S.autoSec = v;
  if (takeNum("layout", 0, 3, v) && v != layout) { layout = v; prefs.putUChar("layout", v); }
  if (takeNum("limit", 0, 5000, v)) S.limitMa = (v && v < 200) ? 200 : v;
#if MIC
  if (micState == MIC_THERE && takeNum("mic", 0, 1, v) && v != micOn) { micOn = v; prefs.putUChar("mic", v); updateMic(); }
#endif
  if (server.hasArg("colors")) {           // 16 colours: left 1..7, right 1..7, two eyes
    String h = server.arg("colors");
    if (h.length() != 96) return fail("colors: need 96 hex digits");
    for (int i = 0; i < 96; i++) if (!isxdigit((unsigned char)h[i])) return fail("colors: not hex");
    for (int i = 0; i < 16; i++) {
      RGB c = hexColor(strtoul(h.substring(i * 6, i * 6 + 6).c_str(), nullptr, 16));
      if (i < 14) k.wing[i / PAIRS][i % PAIRS] = c; else k.eye[i - 14] = c;
    }
  }
  changed();
  sendState();
}

void handleDo() {
  String a = server.arg("a");
  if (a == "blink") doBlink(true, true);
  else if (a == "wink") doBlink(true, false);
  else if (a == "flap") doFlap();
  else if (a == "startle") doStartle();
  else return fail("unknown action");
  sendState();
}

void handleScene() {
  int i;
  if (takeNum("load", 0, SCENES - 1, i)) loadScene(i);
  else if (takeNum("save", 0, SCENES - 1, i)) {
    String n = server.arg("name");
    n.trim();
    if (n.length()) {
      if (n.length() > sizeof(S.look.name) - 1) return fail("name is too long");
      strlcpy(S.look.name, n.c_str(), sizeof(S.look.name));
    }
    scenes[i] = S.look;
    S.scene = i;
    saveScenes();
    changed();
  } else if (server.arg("first") == "1") {   // the 8 scenes of a new lamp again. Wi-Fi and settings stay
    defaultScenes();
    saveScenes();
    fadeFromNow();
    S.look = scenes[S.scene];                // same place, and dark stays dark
    changed();
  } else return fail("no scene");
  sendState();
}

void handleTest() {
  int w, p;
  if (takeNum("wing", 0, 1, w) && takeNum("pair", 0, PAIRS - 1, p)) {
    testWing = w; testPair = p; testSince = millis(); fading = false;
  } else testWing = -1;
  server.send(200, "text/plain", "ok");
}

// For the QR code. On the own Wi-Fi only people who have the password can ask. On the home Wi-Fi
// everybody there could, so the password stays out.
void handleWifiGet() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", "{\"ssid\":" + jsonText(wifiSsid) + (net == NET_HOME ? String("") : ",\"pass\":" + jsonText(wifiPass)) + "}");
}

bool plainText(const String &s) {
  for (size_t i = 0; i < s.length(); i++) if (s[i] < 32 || s[i] > 126) return false;
  return true;
}

void handleWifiSet() {
  String n = server.arg("ssid"), p = server.arg("pass");
  if (n.length() < 1 || n.length() > 31 || !plainText(n)) return fail("Name: 1 to 31 plain characters");
  if (p.length() < 8 || p.length() > 63 || !plainText(p)) return fail("Password: 8 to 63 plain characters");
  prefs.putString("ssid", n);
  prefs.putString("pass", p);
  if (dirtyAt) saveSettings();
  server.send(200, "text/plain", "ok");
  restartAt = millis() + 1000;
}

// The page asks again and again until the list is there. Looking runs beside the light and takes about 2 s.
void handleScan() {
  server.sendHeader("Cache-Control", "no-store");
  if (net == NET_TRY) return server.send(200, "application/json", "{\"busy\":1}");
  int n = WiFi.scanComplete();
  if (n < 0) {
    if (n != WIFI_SCAN_RUNNING) WiFi.scanNetworks(true, false, false, 150);
    return server.send(200, "application/json", "{\"busy\":1}");
  }
  if (n > 60) n = 60;
  bool done[60] = { false };
  String o = "{\"list\":[";
  for (int listed = 0; listed < 20; listed++) {      // strongest first, every name once
    int best = -1;
    for (int i = 0; i < n; i++) if (!done[i] && (best < 0 || WiFi.RSSI(i) > WiFi.RSSI(best))) best = i;
    if (best < 0) break;
    String s = WiFi.SSID(best);
    for (int i = 0; i < n; i++) if (WiFi.SSID(i) == s) done[i] = true;
    if (!s.length() || s == wifiSsid) { listed--; continue; }   // hidden, or the owl itself
    if (o[o.length() - 1] == '}') o += ',';
    o += "{\"s\":" + jsonText(s.c_str()) + ",\"r\":" + String(WiFi.RSSI(best)) + ",\"l\":" + String(WiFi.encryptionType(best) == WIFI_AUTH_OPEN ? 0 : 1) + "}";
  }
  WiFi.scanDelete();                                 // the next question looks again
  server.send(200, "application/json", o + "]}");
}

void handleHomeGet() {
  server.sendHeader("Cache-Control", "no-store");
  bool naming = lastTry && lastTry[0] == 'o' && net == NET_HOME && millis() - netSince < 1500;   // the name is sure a second after joining
  String s = net == NET_TRY || naming ? "trying" : lastTry ? lastTry : net == NET_HOME ? "ok" : "none";
  server.send(200, "application/json", "{\"state\":\"" + s + "\"" + (s == "ok" ? ",\"ip\":\"" + WiFi.localIP().toString() + "\",\"host\":\"" + hostName + "\"" : String("")) + "}");
}

void handleHomeSet() {
  if (server.arg("own") == "2") {            // leave the home Wi-Fi for good and forget it
    leaving = true;
    leaveAt = millis() + LEAVE_MS;
    return sendState();
  }
  if (server.hasArg("own")) {                // stay on the own Wi-Fi
    if (home.ssid[0]) askedOff = true;       // home is only missing for now: do not ask, but go back when it returns
    else { ownOnly = true; prefs.putUChar("ownonly", 1); }
    return sendState();
  }
  String n = server.arg("ssid"), p = server.arg("pass");
  if (n.length() < 1 || n.length() > 32) return fail("Name: 1 to 32 characters");
  if (p.length() && (p.length() < 8 || p.length() > 64 || !plainText(p))) return fail("Password: 8 to 63 plain characters");
  memset(&trying, 0, sizeof(trying));
  strlcpy(trying.ssid, n.c_str(), sizeof(trying.ssid));
  strlcpy(trying.pass, p.c_str(), sizeof(trying.pass));
  lastTry = nullptr;
  leaving = false;                           // the last wish counts
  enter(NET_TRY);
  cutFirst = true;                           // the radio starts after this answer is out
  handleHomeGet();
}

void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html", WEB_PAGE);
}

void handleIcon() {
  server.sendHeader("Cache-Control", "max-age=86400");
  server.send_P(200, "image/png", (const char *)WEB_ICON, sizeof(WEB_ICON));
}

// Phones test a new network by asking for a known address. Sending them to our
// page instead is what makes it open by itself after joining. On the home Wi-Fi 4.3.2.1 is
// somebody else's address, so there it is the start page of whatever name the phone used.
void handleOther() {
  if (server.uri().startsWith("/api/")) { server.send(404, "text/plain", "not found"); return; }
  server.sendHeader("Location", net == NET_HOME ? "/" : "http://4.3.2.1/");
  server.sendHeader("Cache-Control", "no-store");
  server.send(302, "text/plain", "");
}

void startRadio() {
  WiFi.persistent(false);
  WiFi.setHostname(HOST_NAME);
  WiFi.setSleep(false);                      // or the page feels slow
  WiFi.setAutoReconnect(false);              // updateNet() does it: the core would repeat a wrong password for ever
  WiFi.setMinSecurity(WIFI_AUTH_WPA_PSK);    // old routers too
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN); // several routers with one name: take the strongest
  WiFi.onEvent(onStaLost, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  if (home.ssid[0] && !ownOnly) { WiFi.mode(WIFI_STA); seekHome(START_MS); }
  else startOwn();
#if WIFI_LOW_POWER
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
#endif

  server.on("/", HTTP_GET, handleRoot);
  server.on("/icon.png", HTTP_GET, handleIcon);
  server.on("/api/state", HTTP_GET, sendState);
  server.on("/api/set", HTTP_POST, handleSet);
  server.on("/api/do", HTTP_POST, handleDo);
  server.on("/api/scene", HTTP_POST, handleScene);
  server.on("/api/test", HTTP_POST, handleTest);
  server.on("/api/wifi", HTTP_GET, handleWifiGet);
  server.on("/api/wifi", HTTP_POST, handleWifiSet);
  server.on("/api/scan", HTTP_GET, handleScan);
  server.on("/api/home", HTTP_GET, handleHomeGet);
  server.on("/api/home", HTTP_POST, handleHomeSet);
  server.onNotFound(handleOther);
  server.begin();

  if (ownOn) Serial.printf("Own Wi-Fi \"%s\", page http://%s\n", wifiSsid, WiFi.softAPIP().toString().c_str());
  else Serial.printf("Looking for the home Wi-Fi \"%s\"\n", home.ssid);
}

// ============== START ==============
void setup() {
  Serial.begin(115200);
#if !MIC
  pinMode(BUTTON_PIN, INPUT_PULLUP);
#endif
  pinMode(BOARD_BUTTON, INPUT_PULLUP);
  eyes.begin();
  leftWing.begin();
  rightWing.begin();
  memset(&shown, 0, sizeof(shown));

  loadAll();
  lastTick = sceneSince = millis();
  planBlink(lastTick);
  fadeFromNow();
  startPowerSwitch();
  startRadio();
#if MIC
  startMic();
#endif
}

void loop() {
  dns.processNextRequest();
  server.handleClient();
  updatePowerSwitch();
  updateButton();
  updateNet();
#if MIC
  updateMic();
#endif
  animate();
  ditherLights();
  saveWhenQuiet();
  if (restartAt && (int32_t)(millis() - restartAt) >= 0) {
    if (dirtyAt) saveSettings();
    ESP.restart();
  }
  delay(1);
}
