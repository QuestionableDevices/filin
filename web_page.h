// filin - the control page and its icon, sent to the phone as they are. Made by tools/web/build.py: do not edit.
#pragma once
#include <Arduino.h>

const char WEB_PAGE[] PROGMEM = R"PAGE(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<title>filin</title>
<!--META-->
<meta name="theme-color" content="#0b0a0c">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Owl">
<link rel="apple-touch-icon" href="/icon.png">
<link rel="icon" href="/icon.png">
<style>
:root{color-scheme:dark;--bg:#0b0a0c;--card:#1c1a1f;--up:#2a272e;--line:#3b3740;--text:#f4f1f5;--soft:#b3acb8;--glow:#ffb52e;--on-glow:#1a1200;--bad:#ff8f7d}
*{box-sizing:border-box;min-width:0;-webkit-tap-highlight-color:transparent}
[hidden]{display:none!important}
html{-webkit-text-size-adjust:100%;background:var(--bg)}
body{margin:0;background:var(--bg);color:var(--text);font:16px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;overflow-x:clip}
@media(prefers-reduced-motion:reduce){*,*::before,*::after{animation:none!important;transition:none!important}}
.wrap{max-width:520px;margin:0 auto;padding:0 16px calc(104px + env(safe-area-inset-bottom))}
#tab-design{padding-bottom:76px}
button,input,select{font:inherit;color:inherit}
button{min-height:48px;border:0;border-radius:14px;background:var(--card);padding:8px 14px;cursor:pointer;touch-action:manipulation}
button:active{background:var(--up)}
button[aria-pressed=true]{box-shadow:inset 0 0 0 2px var(--glow)}
button.main{background:var(--glow);color:var(--on-glow);font-weight:650}
button.wide{width:100%}
button.text{background:none;color:var(--soft);text-decoration:underline;text-underline-offset:3px}
button:disabled{opacity:.5}
:focus-visible{outline:3px solid #8fd0ff;outline-offset:2px}
h2{font-size:18px;font-weight:650;margin:26px 0 10px}
h3{font-size:16px;font-weight:600;margin:20px 0 6px}
p{margin:0 0 12px;color:var(--soft);font-size:15px}p b{color:var(--text);font-weight:600}
.stage{position:sticky;top:0;z-index:2;background:var(--bg);margin:0 -16px;padding:env(safe-area-inset-top) 0 8px}
.bar{position:absolute;z-index:1;left:16px;right:16px;top:calc(8px + env(safe-area-inset-top));display:flex;align-items:center;justify-content:space-between;pointer-events:none}
#link{font-size:14px;color:var(--soft)}#link.lost{color:var(--bad)}
#power{pointer-events:auto;width:52px;height:52px;padding:0;border-radius:50%;display:grid;place-items:center;background:rgba(28,26,31,.85)}
#power svg{width:24px;height:24px;fill:none;stroke:currentColor;stroke-width:2.4;stroke-linecap:round}
#power[aria-pressed=true]{background:var(--glow);color:var(--on-glow);box-shadow:none}
canvas.owl{display:block;width:100%;height:auto;max-height:38vh;object-fit:contain;background:#030304;cursor:pointer}
.grid2{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
.grid4{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:8px}
.grid4 button{padding:8px 2px;font-size:15px}
.scene{padding:0;text-align:left;overflow:hidden;display:block;position:relative}
.scene canvas{display:block;width:100%;height:auto;background:#030304}
.scene span{display:block;padding:9px 12px 11px;font-weight:550;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.scene[aria-pressed=true]::after{content:"";position:absolute;inset:0;border-radius:14px;box-shadow:inset 0 0 0 2px var(--glow);pointer-events:none}
.row{display:flex;align-items:center;justify-content:space-between;gap:12px;min-height:52px}
.slider{margin:0 0 10px}
.slider label{display:flex;justify-content:space-between;font-size:15px}
.slider output{color:var(--soft);font-variant-numeric:tabular-nums}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:44px;margin:0;background:none;cursor:pointer}
input[type=range]::-webkit-slider-runnable-track{height:10px;border-radius:5px;background:var(--track,linear-gradient(90deg,var(--glow) var(--v,50%),var(--line) var(--v,50%)))}
input[type=range]::-moz-range-track{height:10px;border-radius:5px;background:var(--track,linear-gradient(90deg,var(--glow) var(--v,50%),var(--line) var(--v,50%)))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:28px;height:28px;margin-top:-9px;border-radius:50%;background:#fff;border:3px solid var(--bg)}
input[type=range]::-moz-range-thumb{width:24px;height:24px;border-radius:50%;background:#fff;border:3px solid var(--bg)}
.big{position:relative;margin:4px 0 0}
.big label{position:absolute;inset:0;z-index:1;display:flex;align-items:center;justify-content:space-between;padding:0 18px;pointer-events:none;font-weight:600;color:transparent;background:linear-gradient(90deg,var(--on-glow) var(--v,50%),var(--text) var(--v,50%));-webkit-background-clip:text;background-clip:text}
.big output{color:transparent}
.big input{height:58px;border-radius:16px;overflow:hidden;display:block}
.big input::-webkit-slider-runnable-track{height:58px;border-radius:16px;background:linear-gradient(90deg,var(--glow) var(--v,50%),var(--card) var(--v,50%))}
.big input::-moz-range-track{height:58px;border-radius:16px;background:linear-gradient(90deg,var(--glow) var(--v,50%),var(--card) var(--v,50%))}
.big input::-webkit-slider-thumb{width:28px;height:58px;margin:0;border:0;border-radius:0;background:none}
.big input::-moz-range-thumb{width:28px;height:58px;border:0;background:none}
input[type=text],input[type=password],select{width:100%;min-height:50px;border:1px solid var(--line);border-radius:14px;background:var(--card);padding:8px 14px}
.field{margin-bottom:12px}.field label{display:block;font-size:15px;margin-bottom:5px}
.pick{display:flex;gap:6px;margin-bottom:12px}
.pick button{flex:1;padding:8px 2px}
#pair{display:grid;grid-template-columns:repeat(4,minmax(0,1fr))}
.sw{display:grid;grid-template-columns:repeat(6,minmax(0,1fr));gap:10px;margin-bottom:12px}
.sw button{min-height:0;aspect-ratio:1;padding:0;border-radius:50%;box-shadow:inset 0 0 0 1px rgba(255,255,255,.18)}
.switch{position:relative;width:58px;min-height:34px;height:34px;border-radius:17px;padding:0;flex:none;background:var(--line)}
.switch::after{content:"";position:absolute;top:4px;left:4px;width:26px;height:26px;border-radius:50%;background:#fff;transition:transform .15s}
.switch[aria-checked=true]{background:var(--glow)}
.switch[aria-checked=true]::after{transform:translateX(24px)}
.tip{background:var(--card);border-radius:18px;padding:16px;margin:14px 0 0}
.tip button:not(.main){background:var(--up)}.tip h2{margin:0 0 6px}.tip ol,.sheet ol{margin:0 0 12px;padding-left:22px;font-size:15px}.tip li,.sheet li{margin:4px 0}
.home{display:flex;align-items:center;gap:14px;margin-bottom:10px}
.home .ico{width:56px;height:56px;border-radius:13px;flex:none}
.home h2{margin:0}.home p{margin:0}
details{border-top:1px solid var(--line)}details:last-of-type{border-bottom:1px solid var(--line)}
summary{min-height:56px;display:flex;align-items:center;justify-content:space-between;cursor:pointer;font-weight:550;list-style:none}
summary::-webkit-details-marker{display:none}
summary::after{content:"";width:9px;height:9px;border-right:2px solid var(--soft);border-bottom:2px solid var(--soft);transform:rotate(45deg);margin:0 6px 4px;flex:none}
details[open]>summary::after{transform:rotate(-135deg);margin-bottom:-4px}
details>div{padding-bottom:16px}
nav{position:fixed;left:0;right:0;bottom:0;z-index:3;background:#121014;border-top:1px solid var(--line);padding:6px 16px calc(6px + env(safe-area-inset-bottom))}
nav div{max-width:488px;margin:0 auto;display:flex;gap:8px}
nav button{flex:1;background:none;color:var(--soft);min-height:52px}
nav button[aria-selected=true]{color:var(--text);font-weight:650;background:var(--up)}
#keep{position:fixed;left:16px;right:16px;bottom:calc(76px + env(safe-area-inset-bottom));z-index:3;max-width:488px;margin:0 auto;background:var(--up);border-radius:16px;padding:8px 8px 8px 16px;display:flex;align-items:center;justify-content:space-between;gap:12px;box-shadow:0 8px 30px #000a}
#msg{position:fixed;left:16px;right:16px;bottom:calc(84px + env(safe-area-inset-bottom));z-index:9;max-width:488px;margin:0 auto;background:var(--text);color:#17141a;border-radius:14px;padding:13px 16px;text-align:center}
.sheet{position:fixed;inset:0;z-index:6;background:var(--bg);overflow:auto;padding:calc(20px + env(safe-area-inset-top)) 20px calc(24px + env(safe-area-inset-bottom))}
.sheet>div{max-width:440px;margin:0 auto}
.sheet h1{font-size:28px;line-height:1.12;letter-spacing:-.01em;margin:18px 0 8px;text-wrap:balance}
.sheet canvas.mini{display:block;width:100%;height:auto;border-radius:18px;background:#030304}
.net{display:flex;width:100%;align-items:center;justify-content:space-between;text-align:left;min-height:56px;margin-bottom:8px;font-weight:550}
.net i{display:flex;gap:3px;align-items:flex-end;height:16px;flex:none}.net i b{width:4px;border-radius:2px;background:var(--line)}.net i b.y{background:var(--text)}
.addr{display:block;font-size:26px;font-weight:650;letter-spacing:-.01em;color:var(--text);margin:2px 0}
.err{color:var(--bad);font-size:15px;margin:-4px 0 12px}
#qr canvas{display:block;margin:0 auto 12px;border-radius:12px;image-rendering:pixelated;width:232px;height:232px}
table{width:100%;border-collapse:collapse;font-size:15px}td{padding:8px 0;border-top:1px solid var(--line);vertical-align:top}td:first-child{padding-right:12px;white-space:nowrap}
@media(max-height:640px){canvas.owl{max-height:30vh}}
@media(max-height:500px) and (min-width:640px){.wrap{max-width:none;display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);gap:0 20px;align-items:start}.stage{margin:0;height:calc(100vh - 66px);display:grid;align-items:center}canvas.owl{max-height:calc(100vh - 90px)}main{grid-column:2;padding-top:12px}nav div{max-width:none}}
</style>
</head>
<body>
<!--DEMO-->
<div class="wrap">
 <div class="stage">
  <div class="bar"><span id="link" role="status">Connecting</span><button id="power" aria-pressed="false" aria-label="Lights"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3v9M6.3 7a8 8 0 1 0 11.4 0"/></svg></button></div>
  <canvas class="owl" id="owl" width="663" height="438" role="img" aria-label="Preview of the lamp and its light on the wall. Tap the light or an eye to pick its color."></canvas>
 </div>

 <main id="tab-perform" role="tabpanel">
  <div class="big"><label for="master">Brightness <output></output></label><input type="range" id="master" min="5" max="100"></div>
  <section class="tip" id="addTip" hidden>
   <div class="home"><img class="ico" src="/icon.png" alt=""><div><h2>Keep the owl one tap away</h2><p>Put it on your home screen. No app store.</p></div></div>
   <ol id="addSteps"></ol>
   <button class="wide" id="addDone">Got it</button>
  </section>
  <h2>Scenes</h2>
  <div class="grid2" id="scenes"></div>
  <h2>Moves</h2>
  <div class="grid4"><button data-do="flap">Flap</button><button data-do="blink">Blink</button><button data-do="wink">Wink</button><button data-do="startle">Startle</button></div>
  <div class="row" style="margin-top:14px"><span id="showL">Change scenes by itself</span><button class="switch" role="switch" id="show" aria-labelledby="showL"></button></div>
  <div class="slider" id="showBox"><label for="showSec">Every <output></output></label><input type="range" id="showSec" min="5" max="120" step="5"></div>
 </main>

 <main id="tab-design" role="tabpanel" hidden>
  <h2 style="margin-top:14px">Color</h2>
  <div class="pick" id="side"><button data-s="b">Wings</button><button data-s="0">Left</button><button data-s="1">Right</button><button data-s="e">Eyes</button></div>
  <p id="rainbowNote" hidden>Rainbow makes its own wing colors. Pick another movement to use yours.</p>
  <div class="sw" id="sw"></div>
  <div class="slider"><label for="hue">Hue <output></output></label><input type="range" id="hue" min="0" max="359" style="--track:linear-gradient(90deg,red,#ff0,#0f0,#0ff,#00f,#f0f,red)"></div>
  <div class="slider"><label for="white">White <output></output></label><input type="range" id="white" min="0" max="100"></div>
  <div class="slider"><label for="light">Color brightness <output></output></label><input type="range" id="light" min="0" max="100"></div>
  <h2>Movement</h2>
  <div class="grid4" id="fx"></div>
  <div style="height:16px"></div>
  <div class="slider" id="speedBox"><label for="speed">Speed <output></output></label><input type="range" id="speed" min="0" max="100"></div>
  <div class="slider" id="depthBox"><label for="depth">Contrast <output></output></label><input type="range" id="depth" min="0" max="100"></div>
  <details id="single"><summary>Color single lights</summary><div>
   <p>Each wing has 7 lights. 1 raises the wing, 7 lays it flat. Pick one, then choose its color above.</p>
   <div class="pick" id="pair"></div>
   <div class="field"><label for="hex">Color code</label><input type="text" id="hex" maxlength="7" autocapitalize="characters" autocomplete="off" spellcheck="false"></div>
  </div></details>
  <details><summary>Balance and blinking</summary><div>
   <div class="slider"><label for="eb">Eyes <output></output></label><input type="range" id="eb" min="0" max="100"></div>
   <div class="slider"><label for="lb">Left wing <output></output></label><input type="range" id="lb" min="0" max="100"></div>
   <div class="slider"><label for="rb">Right wing <output></output></label><input type="range" id="rb" min="0" max="100"></div>
   <div class="row"><span id="blinkL">Blink by itself</span><button class="switch" role="switch" id="blink" aria-labelledby="blinkL"></button></div>
   <div class="slider" id="blinkBox"><label for="blinkSec">About every <output></output></label><input type="range" id="blinkSec" min="3" max="60"></div>
  </div></details>
 </main>

 <main id="tab-setup" role="tabpanel" hidden>
  <h2 style="margin-top:14px">Wi-Fi</h2>
  <section class="tip" style="margin-top:0">
   <p id="netText"></p>
   <button class="wide" id="netBtn"></button>
  </section>
  <h2>Open it on another phone</h2>
  <p id="shareText"></p>
  <div id="qr" hidden><canvas width="1" height="1" aria-label="QR code"></canvas></div>
  <button id="qrBtn" class="wide">Show the code</button>
  <button id="addBtn" class="wide" style="margin-top:8px">Put the owl on the home screen</button>
  <h2>More</h2>
  <details><summary>Without a phone</summary><div>
   <p>Switch the power on, then within 3 seconds off and on again: next scene. Each quick repeat moves on.</p>
   <p>Only if your owl has the extra button on pin 3. The BOOT button behind the back panel does the same.</p>
   <table><tr><td>Button, 1 press</td><td>Next scene</td></tr><tr><td>2 presses</td><td>Wing flap</td></tr><tr><td>3 presses</td><td>Lights on or off</td></tr><tr><td>Hold</td><td>Brighter or dimmer</td></tr><tr><td>8 presses</td><td>Reset all Wi-Fi settings</td></tr></table>
  </div></details>
  <details><summary>The owl's own Wi-Fi</summary><div>
   <p>Used for the first start, and when the home Wi-Fi is not there.</p>
   <p>If you change the name or password, the code on the back of the lamp stops working. 8 presses on the board's BOOT button, behind the back panel, bring the old ones back.</p>
   <p id="passNote" hidden><b>It still has its starting password.</b> Anyone who guesses it can control the lamp.</p>
   <div class="field"><label for="ssid">Name</label><input type="text" id="ssid" maxlength="31" autocapitalize="none" autocomplete="off" spellcheck="false"></div>
   <div class="field"><label for="pass">New password, at least 8 characters</label><input type="text" id="pass" maxlength="63" autocapitalize="none" autocomplete="off" spellcheck="false"></div>
   <button id="wifiSave" class="wide">Save and restart</button>
  </div></details>
  <details><summary>First scenes</summary><div>
   <p>Brings back the 8 scenes of a new owl. Wi-Fi and other settings stay.</p>
   <button id="firstBtn" class="wide">Bring back the 8 first scenes</button>
   <div id="firstAsk" hidden><p role="alert"><b>All 8 scenes will be replaced, also the ones you made.</b> You cannot undo this.</p>
    <button id="firstYes" class="main wide">Yes, replace all 8</button><button id="firstNo" class="text wide">Cancel</button></div>
  </div></details>
  <details><summary>Power limit</summary><div>
   <p>Only for weak USB adapters. If the owl flickers or restarts, choose a lower limit.</p>
   <p>Now: <span id="ma">0</span> mA.</p>
   <div class="field"><label for="limit">Limit</label><select id="limit"><option value="500">500 mA</option><option value="1000">1000 mA</option><option value="1500">1500 mA</option><option value="2000">2000 mA</option><option value="0">No limit</option></select></div>
  </div></details>
  <details><summary>Check the LEDs</summary><div>
   <p>Lights one pair at a time in white. Pair 1 should raise the wing, pair 7 should lay it flat, on the same side as in the preview. If not, use the switches below.</p>
   <div class="row"><button id="tPrev" aria-label="Previous pair">Back</button><span id="tNow">Off</span><button id="tNext" aria-label="Next pair">Next</button></div>
   <button id="tStop" class="wide" style="margin-top:8px" hidden>Stop the check</button>
   <div class="row" style="margin-top:8px"><span id="swL">Swap left and right</span><button class="switch" role="switch" id="swapLR" aria-labelledby="swL"></button></div>
   <div class="row"><span id="suL">Swap up and down</span><button class="switch" role="switch" id="swapUD" aria-labelledby="suL"></button></div>
  </div></details>
 </main>
</div>

<div id="keep" hidden><span>Look changed</span><button class="main" id="keepBtn">Save as scene</button></div>
<div class="sheet" id="saveSheet" role="dialog" aria-modal="true" aria-labelledby="saveT" hidden><div>
 <h1 id="saveT">Save this look</h1>
 <div class="field"><label for="name">Name</label><input type="text" id="name" maxlength="16" autocomplete="off"></div>
 <div class="field"><label for="slot">In place of</label><select id="slot" aria-describedby="slotNote"></select></div>
 <p id="slotNote" role="status"></p>
 <button class="main wide" id="save">Save scene</button>
 <button class="text wide" id="saveNo">Cancel</button>
</div></div>
<div class="sheet" id="wifiSheet" role="dialog" aria-modal="true" aria-label="Connect to Wi-Fi" hidden><div>
 <canvas class="mini" id="mini" width="663" height="300" aria-hidden="true"></canvas>
 <div id="step"></div>
</div></div>
<div id="msg" role="status" hidden></div>
<nav><div role="tablist"><button role="tab" data-tab="perform">Scenes</button><button role="tab" data-tab="design">Colors</button><button role="tab" data-tab="setup">Settings</button></div></nav>

<script>
"use strict";
var $=function(i){return document.getElementById(i)},all=function(q){return Array.prototype.slice.call(document.querySelectorAll(q))};
var FX=["Steady","Rainbow","Flying","Glide","Breathe","Embers","Twinkle","Aurora"];
var st=null,wing=[[],[]],eye=[],sel={s:"b",p:-1},tab="perform",test=-1,hold=0,touched=false;

// ---- effects: same math as effects.h ----
var PI=Math.PI;
function smooth(x){return x*x*(3-2*x)}
function cyc(t,p){return (t%p)/p}
function hash(a,b){var h=(Math.imul(a,374761393)+Math.imul(b,668265263))|0;h=Math.imul(h^(h>>>13),1274126177);return ((h^(h>>>16))&65535)/65535}
function noise(t,p,s){var i=Math.floor(t/p),f=smooth((t%p)/p);return hash(i,s)*(1-f)+hash(i+1,s)*f}
function scaled(c,k){k=Math.max(0,Math.min(1,k));return [c[0]*k,c[1]*k,c[2]*k]}
function mix(a,b,k){k=Math.max(0,Math.min(1,k));return [a[0]+(b[0]-a[0])*k,a[1]+(b[1]-a[1])*k,a[2]+(b[2]-a[2])*k]}
function hsv(h,s,v){h=(h-Math.floor(h))*6;var c=v*s,x=c*(1-Math.abs(h%2-1)),m=v-c,r=h<1?[c,x,0]:h<2?[x,c,0]:h<3?[0,c,x]:h<4?[0,x,c]:h<5?[x,0,c]:[c,0,x];return r.map(function(q){return (q+m)*255})}
function toHsv(c){var r=c[0]/255,g=c[1]/255,b=c[2]/255,x=Math.max(r,g,b),k=x-Math.min(r,g,b),h=0;if(k>=.001)h=x===r?(g-b)/k:x===g?2+(b-r)/k:4+(r-g)/k;return [((h/6)%1+1)%1,x?k/x:0,x]}
function hueShift(c,d){var q=toHsv(c);return q[1]*q[2]<.001?c:hsv(q[0]+d,q[1],q[2])}
function spot(p,q){var d=Math.abs(p-q);return d<2?Math.pow(1-d/2,1.5):0}
function flapPos(x){return x<.4?3-3*Math.cos(2*PI*x/.8):3+3*Math.cos(2*PI*(x-.4)/1.2)}
function glidePos(t){var u=t%8000,q=2.5+2.4*(noise(t,2600,5)-.5);if(u<1900)q+=3.2*Math.sin(2*PI*u/950);return Math.max(0,Math.min(6,q))}
function lvl(p){return p*p/1e4}
function masterLvl(p){return .02+.98*lvl(p)}
function fxPixel(k,c,w,p,t){
 var lv=1,d=k.depth/100,seed=w*7+p+1,s;
 switch(k.fx){
 case 1:return hsv(cyc(t,4000)+(6-p)/7,1,1);
 case 2:lv=spot(p,flapPos(cyc(t,960)));break;
 case 3:lv=spot(p,glidePos(t));break;
 case 4:s=Math.sin(PI*cyc(t,4000));lv=s*s;break;
 case 5:lv=.25+.75*noise(t,170,seed)*(.6+.4*noise(t,900,seed+50));lv=1-d*(1-lv);return [c[0]*lv,c[1]*lv*lv,c[2]*lv*lv];
 case 6:var tt=t+seed*397;s=hash(Math.floor(tt/900),seed)<.4?Math.sin(PI*cyc(tt,900)):0;return mix(scaled(c,1-.85*d),[255,255,255],s*s*.8);
 case 7:c=hueShift(c,(noise(t+p*500,1900,11+w)-.5)*.3);lv=.15+.85*noise(t+p*350,1300,23+w);break;
 default:return c}
 return scaled(c,1-d*(1-lv))}
function lid(a){return a<120?1-smooth(a/120):a<170?0:a<300?smooth((a-170)/130):1}

// ---- the lamp on the wall: 1 canvas pixel = 1.25 mm ----
// MAPS: light on the wall from each of the 7 lights, traced through the 3D model. EYES: outline of each eye. OWL: the model from the front.
// Both are calculated from the 3D model of the owl, not measured on a real lamp.
var MW=221,MH=146,MAPS="data:image/webp;base64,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",OWL="data:image/webp;base64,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";
var cv=$("owl"),cx=cv.getContext("2d"),small=document.createElement("canvas"),sc,pic,cell=[],amt=[],owl=new Image(),ready=false,acc=new Float32Array(MW*MH*3);
small.width=MW;small.height=MH;sc=small.getContext("2d");pic=sc.createImageData(MW,MH);
(function(){var im=new Image();im.onload=function(){var c=document.createElement("canvas");c.width=MW;c.height=MH*7;var g=c.getContext("2d");g.drawImage(im,0,0);var d=g.getImageData(0,0,MW,MH*7).data;
 for(var p=0;p<7;p++){var ix=[],am=[];for(var i=0;i<MW*MH;i++){var v=d[(p*MW*MH+i)*4];if(v>9){ix.push(i);am.push(v*v/65025*Math.min(1,(v-9)/16))}}cell[p]=new Int32Array(ix);amt[p]=new Float32Array(am)}ready=true;if(st)show()};im.src=MAPS;owl.onload=function(){picKey=[];if(st)show()};owl.src=OWL})();
var LUT=new Uint8Array(16385);for(var q=0;q<=16384;q++)LUT[q]=Math.round(255*Math.pow(1-Math.exp(-q/4096*1.6),1/2.2)); // fine steps, or faint colors change their hue
function wall(L){ // L: 14 lights, left 1..7 then right 1..7; the right wing is the left one mirrored
 acc.fill(0);var k,i,j,n,r,g,b;
 for(k=0;k<14;k++){var c=L[k],p=k%7,ix=cell[p],am=amt[p];r=c[0];g=c[1];b=c[2];if(r+g+b<.5)continue;n=ix.length;
  if(k<7)for(i=0;i<n;i++){j=ix[i]*3;acc[j]+=am[i]*r;acc[j+1]+=am[i]*g;acc[j+2]+=am[i]*b}
  else for(i=0;i<n;i++){var y=Math.floor(ix[i]/MW);j=(2*y*MW+MW-1-ix[i])*3;acc[j]+=am[i]*r;acc[j+1]+=am[i]*g;acc[j+2]+=am[i]*b}}
 var o=pic.data;for(i=0,j=0;i<acc.length;i+=3,j+=4){o[j]=LUT[Math.min(16384,acc[i]*64|0)];o[j+1]=LUT[Math.min(16384,acc[i+1]*64|0)];o[j+2]=LUT[Math.min(16384,acc[i+2]*64|0)];o[j+3]=255}
 sc.putImageData(pic,0,0)}
var BOX=[280.3, 186.4, 102.0, 185.5],EYES=[[[314.8, 222.9], [315.0, 226.2], [316.0, 228.4], [318.8, 230.1], [322.5, 227.6]], [[348.1, 222.9], [340.5, 227.6], [344.0, 230.1], [346.8, 228.6], [348.0, 225.7]]],EYE=EYES.map(function(e){var x=0,y=0;e.forEach(function(q){x+=q[0]/e.length;y+=q[1]/e.length});return [x,y]});
function lamp(L,E,cx){
 wall(L);cx.imageSmoothingEnabled=true;cx.globalCompositeOperation="source-over";cx.drawImage(small,0,0,663,438);
 if(owl.complete&&owl.naturalWidth)cx.drawImage(owl,BOX[0],BOX[1],BOX[2],BOX[3]);
 for(var e=0;e<2;e++){var c=E[e],m=Math.max(c[0],c[1],c[2]),X=EYE[e][0],Y=EYE[e][1];if(m<1)continue;
  var a=Math.min(1,Math.pow(m/255,.4)),f=c.map(function(v){return Math.round(v/m*255)}),g=cx.createRadialGradient(X,Y,1,X,Y,20);
  cx.fillStyle="rgba("+f+","+a+")";cx.beginPath();EYES[e].forEach(function(q){cx.lineTo(q[0],q[1])});cx.closePath();cx.fill();
  cx.globalCompositeOperation="lighter";g.addColorStop(0,"rgba("+f+","+a*.5+")");g.addColorStop(1,"rgba("+f+",0)");cx.fillStyle=g;cx.beginPath();cx.arc(X,Y,20,0,7);cx.fill();cx.globalCompositeOperation="source-over"}}
cv.onclick=function(ev){if(!st||!ready)return;var b=cv.getBoundingClientRect(),k=Math.min(b.width/663,b.height/438),x=(ev.clientX-b.left-(b.width-663*k)/2)/k,y=(ev.clientY-b.top-(b.height-438*k)/2)/k;
 for(var e=0;e<2;e++)if(Math.abs(x-EYE[e][0])<16&&Math.abs(y-EYE[e][1])<18){go("design");return pick("e",e)}
 var w=x<331.5?0:1,best=0,bp=-1,mx=Math.floor((w?663-x:x)/3),my=Math.floor(y/3);
 for(var p=0;p<7;p++){var sum=0;for(var i=0;i<cell[p].length;i++){var q=cell[p][i],X=q%MW,Y=(q-X)/MW;if(Math.abs(X-mx)<=2&&Math.abs(Y-my)<=2)sum+=amt[p][i]}if(sum>best){best=sum;bp=p}}
 if(bp>=0){go("design");pick(String(w),bp)}};
var T=0,last=0,blinkAt=[-1e9,-1e9],flapAt=-1e9,flapMix=0,shockAt=-1e9,showAt=-1e9,nextB=0;
function draw(now){
 requestAnimationFrame(draw);
 if(!st||!ready||now-last<30)return;var dt=Math.min(100,now-last);last=now;
 T+=dt*.25*Math.pow(16,st.speed/100);
 flapMix=Math.max(0,Math.min(1,flapMix+(now-flapAt<1800?dt:-dt)/150));
 if(st.blink&&now>nextB){if(nextB)blinkAt=[now,now];nextB=now+st.blinkSec*(600+Math.random()*900)}
 var M=masterLvl(st.master),ft=(now-flapAt)/650,sx=(now-shockAt)/900,sh=sx<1?1-smooth(sx):0,t=Math.floor(T),L=[],E=[],only=now-showAt<900&&tab==="design"?targets():null;
 for(var w=0;w<2;w++)for(var p=0;p<7;p++){
  var c=[0,0,0];
  if(test>=0)c=w===Math.floor(test/7)&&p===test%7?[200,200,200]:c;
  else if(only){if(only.some(function(q){return q[0]===w&&q[1]===p})){c=wing[w][p];if(c[0]+c[1]+c[2]<30)c=[60,60,60]}}
  else if(st.on){c=fxPixel(st,wing[w][p],w,p,t);
   if(flapMix)c=mix(c,scaled(st.fx===1?c:wing[w][p],spot(p,flapPos(ft-Math.floor(ft)))),smooth(flapMix));
   if(sh)c=mix(c,[255,255,255],sh*.85);
   c=scaled(c,lvl(w?st.rb:st.lb)*M)}
  L.push(c)}
 for(var e=0;e<2;e++){var o=lid(now-blinkAt[e]),br=lvl(st.eb);if(sh){br+=(1-br)*sh;o=1}
  E.push(only?(only.some(function(q){return q[0]==="e"&&q[1]===e})?eye[e]:[0,0,0]):st.on&&test<0?scaled(eye[e],br*M*o):[0,0,0])}
 lamp(L,E,cx);
 if(!$("wifiSheet").hidden){var m=$("mini").getContext("2d");m.fillStyle="#030304";m.fillRect(0,0,663,300);m.drawImage(cv,0,95,663,300,0,0,663,300)}}

// ---- a small picture of each scene ----
var pics=[],picKey=[];
function thumb(i,s){var k=s.fx+s.c+ready;if(!ready||picKey[i]===k)return;picKey[i]=k;
 var c=s.c.match(/.{6}/g).map(rgb),L=[],at=s.fx===2?1.2:s.fx===3?3:-1;
 for(var w=0;w<2;w++)for(var p=0;p<7;p++){var q=p<3?mix(c[0],c[1],p/3):mix(c[1],c[2],(p-3)/3);
  if(s.fx===1)q=hsv((6-p)/7,1,1);if(at>=0)q=scaled(q,spot(p,at)*2);else q=scaled(q,.8);
  if(s.fx===6)q=hash(p,w+9)<.35?mix(q,[255,255,255],.7):scaled(q,.6);if(s.fx===5)q=scaled(q,.35+.65*hash(p,w+3));if(s.fx===7)q=hueShift(q,(hash(p,w+4)-.5)*.3);L.push(q)}
 var g=pics[i].getContext("2d");g.save();g.setTransform(.6,0,0,.6,-22,-34);lamp(L,[c[3],c[3]],g);g.restore()}
// the page takes the color of the light that is on
function glow(){var c=st.on?(st.fx===1?[255,181,46]:mix(wing[0][1],wing[0][5],.5)):[179,172,184],q=toHsv(c);if(q[2]<.1)q=[.1,.8,1];
 c=hsv(q[0],Math.min(q[1],.72),1);while(.3*c[0]+.59*c[1]+.11*c[2]<150)c=mix(c,[255,255,255],.12);
 document.documentElement.style.setProperty("--glow","rgb("+c.map(Math.round)+")")}

// ---- talking to the owl ----
var queue={},busy=false,misses=0;
function call(path,data){
 var ctl=window.AbortController?new AbortController():null,tm=setTimeout(function(){if(ctl)ctl.abort()},4000);
 var o={method:data?"POST":"GET",cache:"no-store"};if(ctl)o.signal=ctl.signal;
 if(data){o.body=Object.keys(data).map(function(k){return k+"="+encodeURIComponent(data[k])}).join("&");o.headers={"Content-Type":"application/x-www-form-urlencoded"}}
 return fetch(path,o).then(function(r){clearTimeout(tm);online(true);if(!r.ok)return r.text().then(function(m){var e=new Error(m);e.told=true;throw e});return r},function(e){clearTimeout(tm);online(false);throw e})}
function online(ok){misses=ok?0:misses+1;$("link").textContent=ok?"Connected":misses>1?"No connection. Check the Wi-Fi.":$("link").textContent;$("link").className=!ok&&misses>1?"lost":""}
function pump(){if(busy||!Object.keys(queue).length)return;busy=true;var q=queue;queue={};
 call("/api/set",q).then(function(r){return r.json()}).then(function(j){if(!Object.keys(queue).length&&Date.now()>hold)take(j)}).catch(function(e){if(e.told)say(e.message);else{for(var k in q)if(!(k in queue))queue[k]=q[k]}}).then(function(){busy=false;setTimeout(pump,misses?1000:60)})}
function set(k,v){hold=Date.now()+700;queue[k]=v;pump()}
function post(path,d){return call(path,d).then(function(r){return r.json()}).then(take)}
function oops(e){say(e.told?e.message:"No answer from the lamp. Try again.")}
function poll(){if(document.hidden||busy||Date.now()<hold)return;call("/api/state").then(function(r){return r.json()}).then(function(j){if(!busy&&Date.now()>hold)take(j)}).catch(function(){})}
var msgT;function say(t){$("msg").textContent=t;$("msg").hidden=false;clearTimeout(msgT);msgT=setTimeout(function(){$("msg").hidden=true},3500)}

// ---- showing the state ----
function rgb(h){return [0,2,4].map(function(i){return parseInt(h.substr(i,2),16)})}
function hex(c){return c.map(function(v){return ("0"+Math.round(v).toString(16)).slice(-2)}).join("").toUpperCase()}
function take(j){
 var old=st;st=j;
 for(var i=0;i<14;i++)wing[Math.floor(i/7)][i%7]=rgb(j.colors.substr(i*6,6));
 eye=[rgb(j.colors.substr(84,6)),rgb(j.colors.substr(90,6))];
 if(!old||old.rev!==j.rev)show();
 $("ma").textContent=j.ma}
var UNIT={master:"%",speed:"",depth:"%",eb:"%",lb:"%",rb:"%",blinkSec:" s",showSec:" s"};
function slide(id,v,txt){var e=$(id);if(document.activeElement!==e||Date.now()>hold)e.value=v;[e,e.previousElementSibling].forEach(function(x){x.style.setProperty("--v",100*(e.value-e.min)/(e.max-e.min)+"%")});e.parentNode.querySelector("output").textContent=txt===undefined?e.value+(UNIT[id]||""):txt}
function speedText(v){var r=.25*Math.pow(16,v/100);return (r<1?r.toFixed(2):r.toFixed(1))+"x"}
function show(){
 glow();$("power").setAttribute("aria-pressed",!!st.on);$("power").setAttribute("aria-label",st.on?"Lights are on":"Lights are off");
 ["master","depth","eb","lb","rb","blinkSec","showSec"].forEach(function(k){slide(k,st[k])});slide("speed",st.speed,speedText(st.speed));
 $("blink").setAttribute("aria-checked",!!st.blink);$("show").setAttribute("aria-checked",!!st.show);
 $("showBox").hidden=!st.show;$("blinkBox").hidden=!st.blink;$("speedBox").hidden=!st.fx;$("depthBox").hidden=st.fx<2;$("rainbowNote").hidden=st.fx!==1;
 $("passNote").hidden=!st.defPass;$("swapLR").setAttribute("aria-checked",!!(st.layout&1));$("swapUD").setAttribute("aria-checked",!!(st.layout&2));$("limit").value=st.limit;if($("limit").selectedIndex<0){$("limit").add(new Option(st.limit+" mA",st.limit));$("limit").value=st.limit}
 all("#fx button").forEach(function(b,i){b.setAttribute("aria-pressed",i===st.fx)});
 st.scenes.forEach(function(s,i){var b=$("scenes").children[i];b.lastChild.textContent=s.name;thumb(i,s);b.setAttribute("aria-pressed",i===st.scene&&!touched);
  var o=$("slot").options[i];if(o.textContent!==i+1+". "+s.name)o.textContent=i+1+". "+s.name});slotNote();
 $("keep").hidden=!touched||tab!=="design";network();
 picked()}

// ---- choosing and colouring ----
function targets(){var o=[];if(sel.s==="e"){[0,1].forEach(function(e){if(sel.p<0||sel.p===e)o.push(["e",e])})}
 else [0,1].forEach(function(w){if(sel.s==="b"||+sel.s===w)for(var p=0;p<7;p++)if(sel.p<0||sel.p===p)o.push([w,p])});return o}
function get(t){return t[0]==="e"?eye[t[1]]:wing[t[0]][t[1]]}
function pick(s,p){if((s==="e")!==(sel.s==="e")&&p===undefined)p=-1;sel={s:s,p:p===undefined?sel.p:p};showAt=performance.now();picked()}
function picked(){
 var ts=targets(),n=sel.s==="e"?["Both","Left","Right"]:["All","1","2","3","4","5","6","7"],box=$("pair");
 if(box.children.length!==n.length){box.innerHTML="";n.forEach(function(x,i){var b=document.createElement("button");b.textContent=x;b.onclick=function(){pick(sel.s,i-1)};box.appendChild(b)})}
 Array.prototype.forEach.call(box.children,function(b,i){b.setAttribute("aria-pressed",i-1===sel.p);if(sel.s!=="e")b.setAttribute("aria-label",i?"Light "+i+(i===1?", wing raised":i===7?", wing flat":""):"All lights")});
 all("#side button").forEach(function(b){b.setAttribute("aria-pressed",b.dataset.s===sel.s)});
 if(eye.length&&!drag)knobs(get(ts[0]))}
var drag=false,H=0;
function knobs(c){var q=toHsv(c);if(q[1]*q[2]>.01)H=q[0];slide("hue",Math.round(H*359),"");slide("white",Math.round((1-q[1])*100),Math.round((1-q[1])*100)+"%");slide("light",Math.round(q[2]*100),Math.round(q[2]*100)+"%");
 $("white").style.setProperty("--track","linear-gradient(90deg,#"+hex(hsv(H,1,1))+",#fff)");$("light").style.setProperty("--track","linear-gradient(90deg,#000,#"+hex(hsv(H,q[1],1))+")");
 if($("hex")!==document.activeElement)$("hex").value="#"+hex(c)}
function edited(){touched=true;$("keep").hidden=tab!=="design"}
function color(c){if(!st)return;edited();targets().forEach(function(t){if(t[0]==="e")eye[t[1]]=c.slice();else wing[t[0]][t[1]]=c.slice()});
 set("colors",wing[0].concat(wing[1],eye).map(hex).join(""))}
["hue","white","light"].forEach(function(id){$(id).oninput=function(){drag=true;H=$("hue").value/359;var s=1-$("white").value/100;if(id==="hue"&&s<.05){s=1;$("white").value=0}
 var v=$("light").value/100;if(id!=="light"&&v<.05){v=1;$("light").value=100}
 var c=hsv(H,s,v);color(c);$("hex").value="#"+hex(c);$("white").parentNode.querySelector("output").textContent=$("white").value+"%";$("light").parentNode.querySelector("output").textContent=$("light").value+"%";
 $("white").style.setProperty("--track","linear-gradient(90deg,#"+hex(hsv(H,1,1))+",#fff)");$("light").style.setProperty("--track","linear-gradient(90deg,#000,#"+hex(hsv(H,s,1))+")")};
 $(id).onchange=function(){drag=false}});
$("hex").onchange=function(){var m=/^#?([0-9a-f]{6})$/i.exec(this.value.trim());if(!m)return say("Use six digits, like #FFB52E");color(rgb(m[1]));this.blur();knobs(rgb(m[1]))};

["#FF2A00:Red","#FF7000:Orange","#FFB400:Amber","#FFE678:Warm white","#64FF14:Green","#00FF8C:Mint","#00D2FF:Ice blue","#0050FF:Blue","#7828FF:Violet","#FF28C8:Pink","#FFFFFF:White","#000000:Dark"].forEach(function(x){
 var a=x.split(":"),b=document.createElement("button");b.style.background=a[0];b.setAttribute("aria-label",a[1]);b.title=a[1];b.onclick=function(){var c=rgb(a[0].slice(1));color(c);knobs(c)};$("sw").appendChild(b)});
FX.forEach(function(n,i){var b=document.createElement("button");b.textContent=n;b.onclick=function(){if(!st)return;st.fx=i;edited();show();set("fx",i)};$("fx").appendChild(b)});
for(var i=0;i<8;i++)(function(i){var b=document.createElement("button");b.className="scene";pics[i]=document.createElement("canvas");pics[i].width=332;pics[i].height=210;b.appendChild(pics[i]);b.appendChild(document.createElement("span"));b.onclick=function(){touched=false;post("/api/scene",{load:i}).then(function(){$("slot").value=i;$("name").value=st.scenes[i].name}).catch(oops)};$("scenes").appendChild(b);$("slot").add(new Option(i+1,i))})(i);
Object.keys(UNIT).forEach(function(k){$(k).oninput=function(){if(!st)return;st[k]=+this.value;if(k!=="master"&&k!=="showSec")edited();slide(k,st[k],k==="speed"?speedText(st[k]):undefined);set(k,st[k])}});
["blink","show"].forEach(function(k){$(k).onclick=function(){if(!st)return;st[k]=st[k]?0:1;show();set(k,st[k])}});
$("power").onclick=function(){if(!st)return;st.on=st.on?0:1;show();set("on",st.on)};
$("swapLR").onclick=function(){if(st){st.layout^=1;show();set("layout",st.layout)}};$("swapUD").onclick=function(){if(st){st.layout^=2;show();set("layout",st.layout)}};
$("limit").onchange=function(){set("limit",this.value)};
all("#side button").forEach(function(b){b.onclick=function(){pick(b.dataset.s)}});
all("[data-do]").forEach(function(b){b.onclick=function(){var a=b.dataset.do,n=performance.now();if(a==="blink")blinkAt=[n,n];if(a==="wink")blinkAt[0]=n;if(a==="flap")flapAt=flapMix?n-(n-flapAt)%650:n;if(a==="startle")shockAt=n;post("/api/do",{a:a}).catch(oops)}});
function slotNote(){$("slotNote").textContent=st.scenes[$("slot").value].name+" will be replaced."}
$("slot").onchange=slotNote;
$("keepBtn").onclick=function(){$("slot").value=st.scene;slotNote();$("name").value=st.scenes[st.scene].name;$("saveSheet").hidden=false;$("name").focus()};
$("saveNo").onclick=function(){$("saveSheet").hidden=true};
$("save").onclick=function(){if(!st)return;var i=$("slot").value,n=$("name").value.replace(/[^\x20-\x7e]/g,"").trim();if(!n)return say("Give the scene a name in Latin letters");post("/api/scene",{save:i,name:n}).then(function(){touched=false;$("saveSheet").hidden=true;show();say("Saved as "+n)}).catch(oops)};
function askFirst(on){$("firstAsk").hidden=!on;$("firstBtn").hidden=on}
$("firstBtn").onclick=function(){askFirst(true)};$("firstNo").onclick=function(){askFirst(false)};
$("firstYes").onclick=function(){post("/api/scene",{first:1}).then(function(){touched=false;askFirst(false);show();say("The 8 first scenes are back")}).catch(oops)};

// ---- Wi-Fi and QR ----
function wifi(){return call("/api/wifi").then(function(r){return r.json()})}
$("wifiSave").onclick=function(){var n=$("ssid").value.trim(),p=$("pass").value;if(p.length<8)return say("The password needs at least 8 characters");
 call("/api/wifi",{ssid:n,pass:p}).then(function(){$("pass").value="";say(st&&st.home?"Saved. The owl restarts and comes back in a moment.":"Saved. Now join "+n+" with the new password.")}).catch(oops)};
$("qrBtn").onclick=function(){var b=this,box=$("qr"),put=function(t){drawQr(box.firstElementChild,qr(t));box.hidden=false;b.textContent="Hide the code"};
 if(!box.hidden){box.hidden=true;b.textContent="Show the code";return}
 if(st.home)return put("http://"+st.host+".local/");
 wifi().then(function(w){var e=function(s){return s.replace(/([\\;,:"])/g,"\\$1")};put("WIFI:T:WPA;S:"+e(w.ssid)+";P:"+e(w.pass)+";;")}).catch(oops)};
// QR code, byte mode, error level M, versions 1..10
function qr(text){
 var data=unescape(encodeURIComponent(text)).split("").map(function(c){return c.charCodeAt(0)});
 var EC=[0,10,16,26,18,24,16,18,22,22,26],NB=[0,1,1,1,2,2,4,4,4,5,5],v,raw,cap;
 for(v=1;v<=10;v++){raw=(16*v+128)*v+64;if(v>1){var na=Math.floor(v/7)+2;raw-=(25*na-10)*na-55;if(v>6)raw-=36}cap=(raw>>3)-EC[v]*NB[v];if(4+(v<10?8:16)+data.length*8<=cap*8)break}
 var bits=[],add=function(x,n){for(var i=n-1;i>=0;i--)bits.push(x>>>i&1)};
 add(4,4);add(data.length,v<10?8:16);data.forEach(function(b){add(b,8)});
 add(0,Math.min(4,cap*8-bits.length));while(bits.length%8)bits.push(0);
 var cw=[];for(var i=0;i<bits.length;i+=8)cw.push(parseInt(bits.slice(i,i+8).join(""),2));for(var pad=236;cw.length<cap;pad^=253)cw.push(pad);
 function mul(x,y){var z=0;for(var i=7;i>=0;i--){z=(z<<1)^((z>>>7)*285);z^=(y>>>i&1)*x}return z}
 var n=EC[v],gen=[],root=1,j;for(i=0;i<n-1;i++)gen.push(0);gen.push(1);
 for(i=0;i<n;i++){for(j=0;j<n;j++){gen[j]=mul(gen[j],root);if(j+1<n)gen[j]^=gen[j+1]}root=mul(root,2)}
 var tot=raw>>3,nb=NB[v],shorts=nb-tot%nb,sl=Math.floor(tot/nb),D=[],E=[],k=0;
 for(i=0;i<nb;i++){var d=cw.slice(k,k+sl-n+(i<shorts?0:1));k+=d.length;var r=gen.map(function(){return 0});d.forEach(function(b){var f=b^r.shift();r.push(0);gen.forEach(function(g,q){r[q]^=mul(g,f)})});D.push(d);E.push(r)}
 var out=[];for(i=0;i<=sl-n;i++)D.forEach(function(d){if(i<d.length)out.push(d[i])});for(i=0;i<n;i++)E.forEach(function(r){out.push(r[i])});
 var N=v*4+17,m=[],fn=[];for(i=0;i<N;i++){m.push(new Array(N).fill(0));fn.push(new Array(N).fill(0))}
 function put(x,y,b){if(x>=0&&y>=0&&x<N&&y<N){m[y][x]=b?1:0;fn[y][x]=1}}
 for(i=0;i<N;i++){put(6,i,i%2===0);put(i,6,i%2===0)}
 [[3,3],[N-4,3],[3,N-4]].forEach(function(c){for(var y=-4;y<=4;y++)for(var x=-4;x<=4;x++){var q=Math.max(Math.abs(x),Math.abs(y));put(c[0]+x,c[1]+y,q!==2&&q!==4)}});
 if(v>1){var A=Math.floor(v/7)+2,step=Math.floor((v*8+A*3+5)/(A*4-4))*2,ps=[6];for(i=N-7;ps.length<A;i-=step)ps.splice(1,0,i);
  ps.forEach(function(x,a){ps.forEach(function(y,b){if(a===0&&b===0||a===0&&b===A-1||a===A-1&&b===0)return;for(var q=-2;q<=2;q++)for(var w=-2;w<=2;w++)put(x+w,y+q,Math.max(Math.abs(w),Math.abs(q))!==1)})})}
 var MASK=0,f=MASK,rem=f;for(i=0;i<10;i++)rem=(rem<<1)^((rem>>>9)*1335);var fb=(f<<10|rem)^21522,g=function(i){return fb>>>i&1};
 for(i=0;i<=5;i++)put(8,i,g(i));put(8,7,g(6));put(8,8,g(7));put(7,8,g(8));for(i=9;i<15;i++)put(14-i,8,g(i));
 for(i=0;i<8;i++)put(N-1-i,8,g(i));for(i=8;i<15;i++)put(8,N-15+i,g(i));put(8,N-8,1);
 if(v>=7){rem=v;for(i=0;i<12;i++)rem=(rem<<1)^((rem>>>11)*7973);var vb=v<<12|rem;for(i=0;i<18;i++){var a=N-11+i%3,b=Math.floor(i/3);put(a,b,vb>>>i&1);put(b,a,vb>>>i&1)}}
 k=0;for(var R=N-1;R>=1;R-=2){if(R===6)R=5;for(var V=0;V<N;V++)for(j=0;j<2;j++){var x=R-j,y=(R+1&2)===0?N-1-V:V;if(!fn[y][x]){var bit=k<out.length*8?out[k>>3]>>>(7-(k&7))&1:0;k++;m[y][x]=bit^((x+y)%2===0?1:0)}}}
 return m}
function drawQr(cv,m){var N=m.length+8,z=8;cv.width=cv.height=N*z;var c=cv.getContext("2d");c.fillStyle="#fff";c.fillRect(0,0,N*z,N*z);c.fillStyle="#000";m.forEach(function(r,y){r.forEach(function(b,x){if(b)c.fillRect((x+4)*z,(y+4)*z,z,z)})})}

// ---- LED check ----
function runTest(i){test=i;$("tNow").textContent=i<0?"Off":(i<7?"Left":"Right")+" wing, pair "+(i%7+1);$("tStop").hidden=i<0;call("/api/test",i<0?{off:1}:{wing:Math.floor(i/7),pair:i%7}).catch(oops)}
$("tNext").onclick=function(){runTest((test+1)%14)};$("tPrev").onclick=function(){runTest(test<0?13:(test+13)%14)};$("tStop").onclick=function(){runTest(-1)};

// ---- tabs ----
function go(t){if(tab==="setup"&&t!=="setup"&&test>=0)runTest(-1);if(t!==tab){window.scrollTo(0,0);askFirst(false)}tab=t;
 ["perform","design","setup"].forEach(function(x){$("tab-"+x).hidden=x!==t});all("nav button").forEach(function(b){b.setAttribute("aria-selected",b.dataset.tab===t)});
 if(t==="setup"&&!$("ssid").value)wifi().then(function(w){if(!$("ssid").value)$("ssid").value=w.ssid}).catch(function(){});if(st)show()}
all("nav button").forEach(function(b){b.onclick=function(){go(b.dataset.tab)}});
// ---- home Wi-Fi: the owl joins it once, then http://filin.local always works ----
function esc(s){var d=document.createElement("i");d.textContent=s;return d.innerHTML}
var netSeen="";
function network(){var k=st.home+"|"+st.homeSsid+"|"+st.ip+"|"+st.host;if(k===netSeen)return;netSeen=k;
 $("netText").innerHTML=st.home?"The owl is on <b>"+esc(st.homeSsid)+"</b>. Any phone on this Wi-Fi can open it at<span class=\"addr\">"+esc(st.host)+".local</span>If a phone does not find that name, use "+esc(st.ip)+".":"The owl uses its own Wi-Fi, so your phone has to leave the home Wi-Fi every time.";
 $("netBtn").textContent=st.home?"Change Wi-Fi":"Connect to the home Wi-Fi";$("netBtn").className=st.home?"wide":"wide main";
 $("shareText").textContent=st.home?"On the same Wi-Fi, point the phone camera at this code. The page opens.":"Point the phone camera at this code to join the owl's Wi-Fi. The page should open by itself.";
 $("qr").hidden=true;$("qrBtn").textContent="Show the code";$("addBtn").hidden=!st.home;addTip()}
var alone=navigator.standalone||matchMedia("(display-mode:standalone)").matches,ua=navigator.userAgent,ios=/iPhone|iPad/.test(ua)||(/Macintosh/.test(ua)&&navigator.maxTouchPoints>1),droid=/Android/.test(ua);
function kept(k,v){try{if(v===undefined)return localStorage.getItem(k);localStorage.setItem(k,v)}catch(e){return null}}
function addTip(force){
 var i="<li>Tap <b>Share</b> in Safari</li><li>Tap <b>Add to Home Screen</b></li>",a="<li>Tap the <b>three dots</b> in Chrome</li><li>Tap <b>Add to Home screen</b></li>";
 $("addSteps").innerHTML=ios?i:droid?a:"<li>iPhone: <b>Share</b>, then <b>Add to Home Screen</b></li><li>Android: <b>three dots</b>, then <b>Add to Home screen</b></li>";
 $("addTip").hidden=!st.home||(!force&&(alone||!!kept("filinAdd")))}
$("addDone").onclick=function(){kept("filinAdd","1");$("addTip").hidden=true};
$("addBtn").onclick=function(){go("perform");addTip(true)};
function sheet(on){$("wifiSheet").hidden=!on}
$("netBtn").onclick=function(){sheet(true);nets()};
function step(h){$("step").innerHTML=h}
function nets(){
 step('<h1>Connect the owl to your home Wi-Fi</h1><p>You do this once. After that the owl opens like any web page.</p><div id="nets"><p role="status">Looking for networks...</p></div><button class="text wide" id="skip">'+(st&&st.home?"Cancel":"Use the owl's own Wi-Fi")+'</button>');
 $("skip").onclick=function(){sheet(false);if(!st.home)post("/api/home",{own:1}).catch(oops)};var tries=0;
 (function ask(){call("/api/scan").then(function(r){return r.json()}).then(function(j){if(!$("nets"))return;
  if(j.busy&&tries++<15)return setTimeout(ask,800);
  $("nets").innerHTML="";(j.list||[]).forEach(function(n){var b=document.createElement("button"),g=n.r>-60?3:n.r>-72?2:1;b.className="net";b.innerHTML="<span>"+esc(n.s)+"</span><i aria-label=\"signal "+g+" of 3\">"+[1,2,3].map(function(x){return "<b class=\""+(x<=g?"y":"")+"\" style=\"height:"+x*5+"px\"></b>"}).join("")+"</i>";b.onclick=function(){password(n.s,n.l)};$("nets").appendChild(b)});
  var o=document.createElement("button");o.className="net";o.textContent=(j.list||[]).length?"Other network":"None found. Type the name";o.onclick=function(){password("",1)};$("nets").appendChild(o);
  var h=document.createElement("p");h.textContent="Home not in the list? The owl only sees 2.4 GHz Wi-Fi.";$("nets").appendChild(h)}).catch(oops)})()}
function password(name,lock,err){
 step("<h1>"+(name?"Password for "+esc(name):"Your Wi-Fi")+'</h1><form id="wf">'+(name?"":'<div class="field"><label for="hs">Name</label><input type="text" id="hs" maxlength="32" autocapitalize="none" autocomplete="off" spellcheck="false"></div>')+
 (lock?'<div class="field"><label for="hp">Wi-Fi password</label><input type="password" id="hp" maxlength="63" autocapitalize="none" autocomplete="off" spellcheck="false"></div><p class="err" id="hErr" role="alert"></p><div class="row" style="margin:-8px 0 8px"><span id="seeL">Show the password</span><button type="button" class="switch" role="switch" id="see" aria-checked="false" aria-labelledby="seeL"></button></div>':'<p class="err" id="hErr" role="alert"></p>')+
 '<button class="main wide">Connect</button></form><button class="text wide" id="back">Back</button>');
 $("hErr").textContent=err||"";$("back").onclick=nets;var f=$(name?"hp":"hs");if(f)f.focus();
 if(lock)$("see").onclick=function(){var on=$("hp").type==="password";$("hp").type=on?"text":"password";this.setAttribute("aria-checked",on)};
 $("wf").onsubmit=function(e){e.preventDefault();var s=name||$("hs").value,p=lock?$("hp").value:"";if(!s)return $("hErr").textContent="Type the name of your Wi-Fi";if(lock&&p.length<8)return $("hErr").textContent="A Wi-Fi password has at least 8 characters";join(s,p,lock)}}
function join(s,p,lock){
 step("<h1>Connecting to "+esc(s)+'</h1><p role="status">Watch the owl. <b>Two slow wing beats</b> mean it is connected. <b>Red eyes</b> mean it did not work.</p><p>Your phone may lose the owl\'s Wi-Fi now. That is normal.</p><div id="lostHelp" hidden><p>Wing beats seen? Go back to your home Wi-Fi and open</p><span class="addr">'+esc(st.host)+'.local</span></div>');
 var n=0;call("/api/home",{ssid:s,pass:p}).catch(function(){}).then(function ask(){call("/api/home").then(function(r){return r.json()}).then(function(j){
  if(j.state==="ok")return joined(s,j.ip,j.host||st.host);if(j.state==="trying"&&n++<25)return setTimeout(ask,800);
  password(s,lock,j.state==="pass"?"The Wi-Fi did not take this password. Check it and try again.":"The owl could not reach "+s+". Move it closer to the router, or pick another network.")})
  .catch(function(){if($("lostHelp"))$("lostHelp").hidden=false;if(n++<25)setTimeout(ask,1500)})})}
function joined(s,ip,host){
 step("<h1>The owl is on "+esc(s)+"</h1><ol><li>Put your phone back on <b>"+esc(s)+'</b></li><li>Open this address in the browser</li></ol><span class="addr">'+esc(host)+'.local</span><p>If it does not open, try '+esc(ip)+'.</p><button class="main wide" id="open">Open the owl</button>');
 $("open").onclick=function(){location.href="http://"+host+".local/"}}

var asked=false,take0=take;take=function(j){take0(j);if(!asked){asked=true;if(!j.home&&!j.ownOk){sheet(true);nets()}}};
go("perform");poll();setInterval(poll,2000);requestAnimationFrame(draw);
</script>
</body>
</html>
)PAGE";

const uint8_t WEB_ICON[11423] PROGMEM = {
137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82,0,0,0,180,0,0,0,180,8,3,0,0,0,10,19,246,
0,0,0,22,126,99,97,66,88,0,0,22,126,106,117,109,98,0,0,0,30,106,117,109,100,99,50,112,97,0,17,0,
16,128,0,0,170,0,56,155,113,3,99,50,112,97,0,0,0,22,88,106,117,109,98,0,0,0,71,106,117,109,100,99,
50,109,97,0,17,0,16,128,0,0,170,0,56,155,113,3,117,114,110,58,99,50,112,97,58,51,52,99,57,102,50,52,
50,45,48,98,101,53,45,52,52,101,52,45,97,53,57,102,45,50,56,98,50,50,54,98,97,100,49,100,49,0,0,0,
3,147,106,117,109,98,0,0,0,41,106,117,109,100,99,50,97,115,0,17,0,16,128,0,0,170,0,56,155,113,3,99,
50,112,97,46,97,115,115,101,114,116,105,111,110,115,0,0,0,0,184,106,117,109,98,0,0,0,68,106,117,109,100,99,
98,111,114,0,17,0,16,128,0,0,170,0,56,155,113,19,99,50,112,97,46,105,110,103,114,101,100,105,101,110,116,46,
118,51,0,0,0,0,24,99,50,115,104,172,247,112,21,137,159,90,216,252,33,49,140,167,115,213,90,0,0,0,108,99,
98,111,114,163,105,100,99,58,102,111,114,109,97,116,105,105,109,97,103,101,47,112,110,103,106,105,110,115,116,97,110,99,
101,73,68,120,44,120,109,112,58,105,105,100,58,52,52,51,55,98,56,56,53,45,54,99,54,56,45,52,100,54,57,45,
57,99,102,51,45,99,97,57,97,49,48,48,52,99,48,55,99,108,114,101,108,97,116,105,111,110,115,104,105,112,104,112,
97,114,101,110,116,79,102,0,0,1,226,106,117,109,98,0,0,0,65,106,117,109,100,99,98,111,114,0,17,0,16,128,
0,0,170,0,56,155,113,19,99,50,112,97,46,97,99,116,105,111,110,115,46,118,50,0,0,0,0,24,99,50,115,104,
107,33,161,236,107,199,36,131,30,32,30,81,208,63,61,231,0,0,1,153,99,98,111,114,162,103,97,99,116,105,111,110,
115,130,162,102,97,99,116,105,111,110,107,99,50,112,97,46,111,112,101,110,101,100,106,112,97,114,97,109,101,116,101,114,
115,161,107,105,110,103,114,101,100,105,101,110,116,115,129,162,99,117,114,108,120,45,115,101,108,102,35,106,117,109,98,102,
61,99,50,112,97,46,97,115,115,101,114,116,105,111,110,115,47,99,50,112,97,46,105,110,103,114,101,100,105,101,110,116,
46,118,51,100,104,97,115,104,88,32,165,87,10,169,237,26,174,37,46,56,107,244,99,15,232,31,118,37,153,48,66,234,
195,77,239,223,187,194,90,4,106,219,164,102,97,99,116,105,111,110,120,29,99,111,109,46,97,110,116,104,114,111,112,105,
99,46,99,108,97,117,100,101,46,112,114,111,118,105,100,101,100,106,112,97,114,97,109,101,116,101,114,115,161,120,31,99,
111,109,46,97,110,116,104,114,111,112,105,99,46,111,114,105,103,105,110,45,99,111,110,102,105,100,101,110,99,101,103,117,
110,107,110,111,119,110,107,100,101,115,99,114,105,112,116,105,111,110,120,102,67,108,97,117,100,101,32,112,114,111,118,105,
100,101,100,32,116,104,105,115,32,102,105,108,101,32,97,116,32,116,104,101,32,114,101,113,117,101,115,116,32,111,102,32,
97,32,117,115,101,114,32,97,110,100,32,109,97,121,32,104,97,118,101,32,99,114,101,97,116,101,100,32,111,114,32,109,
111,100,105,102,105,101,100,32,116,104,101,32,102,105,108,101,32,99,111,110,116,101,110,116,115,46,109,115,111,102,116,119,
97,114,101,65,103,101,110,116,161,100,110,97,109,101,102,67,108,97,117,100,101,114,97,108,108,65,99,116,105,111,110,115,
73,110,99,108,117,100,101,100,245,0,0,0,200,106,117,109,98,0,0,0,64,106,117,109,100,99,98,111,114,0,17,0,
16,128,0,0,170,0,56,155,113,19,99,50,112,97,46,104,97,115,104,46,100,97,116,97,0,0,0,0,24,99,50,115,
104,169,102,92,56,129,39,83,58,160,81,114,117,247,232,0,194,0,0,0,128,99,98,111,114,165,99,97,108,103,102,115,
104,97,50,53,54,99,112,97,100,77,0,0,0,0,0,0,0,0,0,0,0,0,0,100,104,97,115,104,88,32,67,154,
211,43,196,51,228,220,173,149,69,219,219,61,38,100,81,143,9,228,1,173,134,120,192,29,164,68,49,2,189,217,100,110,
97,109,101,110,106,117,109,98,102,32,109,97,110,105,102,101,115,116,106,101,120,99,108,117,115,105,111,110,115,129,162,101,
115,116,97,114,116,24,33,102,108,101,110,103,116,104,25,22,138,0,0,2,62,106,117,109,98,0,0,0,39,106,117,109,
100,99,50,99,108,0,17,0,16,128,0,0,170,0,56,155,113,3,99,50,112,97,46,99,108,97,105,109,46,118,50,0,
0,0,2,15,99,98,111,114,165,99,97,108,103,102,115,104,97,50,53,54,105,115,105,103,110,97,116,117,114,101,120,77,
115,101,108,102,35,106,117,109,98,102,61,47,99,50,112,97,47,117,114,110,58,99,50,112,97,58,51,52,99,57,102,50,
52,50,45,48,98,101,53,45,52,52,101,52,45,97,53,57,102,45,50,56,98,50,50,54,98,97,100,49,100,49,47,99,
50,112,97,46,115,105,103,110,97,116,117,114,101,106,105,110,115,116,97,110,99,101,73,68,120,44,120,109,112,58,105,105,
100,58,53,97,98,101,54,57,53,49,45,54,50,53,48,45,52,101,49,57,45,97,99,97,50,45,48,102,56,49,100,99,
57,54,48,100,97,53,114,99,114,101,97,116,101,100,95,97,115,115,101,114,116,105,111,110,115,131,162,99,117,114,108,120,
45,115,101,108,102,35,106,117,109,98,102,61,99,50,112,97,46,97,115,115,101,114,116,105,111,110,115,47,99,50,112,97,
46,105,110,103,114,101,100,105,101,110,116,46,118,51,100,104,97,115,104,88,32,165,87,10,169,237,26,174,37,46,56,107,
244,99,15,232,31,118,37,153,48,66,234,195,77,239,223,187,194,90,4,106,219,162,99,117,114,108,120,42,115,101,108,102,
35,106,117,109,98,102,61,99,50,112,97,46,97,115,115,101,114,116,105,111,110,115,47,99,50,112,97,46,97,99,116,105,
111,110,115,46,118,50,100,104,97,115,104,88,32,65,255,220,83,126,92,68,172,90,217,5,184,243,173,235,21,190,239,80,
166,80,99,51,41,189,12,29,52,182,238,235,217,162,99,117,114,108,120,41,115,101,108,102,35,106,117,109,98,102,61,99,
50,112,97,46,97,115,115,101,114,116,105,111,110,115,47,99,50,112,97,46,104,97,115,104,46,100,97,116,97,100,104,97,
115,104,88,32,2,165,23,83,33,210,41,152,130,212,251,20,216,158,58,131,188,26,35,11,32,47,34,207,67,150,14,178,
171,202,92,194,116,99,108,97,105,109,95,103,101,110,101,114,97,116,111,114,95,105,110,102,111,163,100,110,97,109,101,111,
65,110,116,104,114,111,112,105,99,32,70,105,108,101,115,103,118,101,114,115,105,111,110,101,49,46,48,46,48,107,115,112,
101,99,86,101,114,115,105,111,110,101,50,46,52,46,48,0,0,16,56,106,117,109,98,0,0,0,40,106,117,109,100,99,
50,99,115,0,17,0,16,128,0,0,170,0,56,155,113,3,99,50,112,97,46,115,105,103,110,97,116,117,114,101,0,0,
0,16,8,99,98,111,114,210,132,89,2,18,162,1,38,24,33,89,2,10,48,130,2,6,48,130,1,141,160,3,2,1,
2,2,20,64,229,160,10,238,194,57,208,190,184,131,250,6,66,5,61,103,85,19,0,48,10,6,8,42,134,72,206,61,
4,3,3,48,73,49,23,48,21,6,3,85,4,10,19,14,65,110,116,104,114,111,112,105,99,44,32,80,66,67,49,46,
48,44,6,3,85,4,3,19,37,65,110,116,104,114,111,112,105,99,32,67,111,110,116,101,110,116,32,67,114,101,100,101,
110,116,105,97,108,115,32,82,111,111,116,32,67,65,48,30,23,13,50,54,48,56,48,55,49,56,52,51,53,54,90,23,
13,50,56,48,56,48,54,49,57,52,51,53,54,90,48,68,49,23,48,21,6,3,85,4,10,19,14,65,110,116,104,114,
111,112,105,99,44,32,80,66,67,49,41,48,39,6,3,85,4,3,19,32,65,110,116,104,114,111,112,105,99,32,67,108,
97,117,100,101,32,67,111,110,116,101,110,116,32,83,105,103,110,105,110,103,48,89,48,19,6,7,42,134,72,206,61,2,
1,6,8,42,134,72,206,61,3,1,7,3,66,0,4,152,122,10,107,203,80,24,5,20,213,52,189,66,165,57,91,68,
233,216,221,215,178,249,74,236,23,208,183,166,22,43,1,51,119,100,119,253,220,202,60,69,3,116,40,229,46,58,125,125,
63,138,22,52,85,158,230,125,191,74,23,189,55,183,147,163,88,48,86,48,14,6,3,85,29,15,1,1,255,4,4,3,
2,7,128,48,21,6,3,85,29,37,4,14,48,12,6,10,43,6,1,4,1,131,232,94,2,1,48,12,6,3,85,29,
19,1,1,255,4,2,48,0,48,31,6,3,85,29,35,4,24,48,22,128,20,206,81,226,4,129,78,100,91,35,248,227,
196,207,154,62,156,193,215,92,194,48,10,6,8,42,134,72,206,61,4,3,3,3,103,0,48,100,2,48,49,115,29,20,
158,1,122,210,203,85,142,206,70,225,61,158,138,155,108,6,78,102,127,218,2,181,242,79,1,64,101,242,171,63,60,69,
218,243,232,36,215,245,249,64,157,131,85,198,2,48,112,95,92,221,245,97,170,98,74,166,47,148,133,171,13,80,201,40,
235,215,50,95,164,147,61,251,90,221,15,4,143,44,195,143,58,50,174,137,120,232,83,250,84,81,225,189,71,9,161,99,
112,97,100,89,13,158,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,246,88,64,51,217,164,250,228,152,234,35,243,14,30,61,123,27,142,125,74,53,170,141,51,206,120,101,230,
199,189,255,214,29,208,80,232,120,182,227,105,159,131,38,213,65,80,62,8,208,157,173,227,205,237,43,152,89,74,103,148,
23,81,13,53,249,83,232,147,150,184,26,0,0,1,128,80,76,84,69,232,227,236,8,7,10,228,123,1,107,102,115,255,
193,89,141,35,10,173,169,178,56,51,64,194,151,80,222,52,10,144,99,41,255,161,42,80,21,10,183,99,2,112,66,18,
148,123,97,141,137,147,95,84,82,202,128,37,197,192,203,34,31,40,238,100,20,147,71,18,234,177,89,175,33,8,171,125,
59,254,149,16,65,49,23,29,17,11,187,66,15,176,144,102,222,150,53,173,105,28,119,75,50,236,138,30,255,178,67,111,
30,10,203,96,21,76,71,86,138,111,82,147,124,66,96,91,105,201,158,97,243,118,23,88,68,57,232,205,110,137,77,44,
117,112,127,84,48,16,128,64,17,129,77,22,155,87,18,155,150,160,209,113,2,125,111,104,169,135,90,161,82,37,168,56,
13,114,99,88,45,41,52,56,33,14,255,226,122,219,214,224,236,170,72,117,88,52,223,115,24,24,21,29,253,149,30,232,
84,16,76,56,47,190,186,193,193,130,55,131,71,5,255,138,0,175,87,21,162,112,47,188,116,32,17,11,10,137,85,26,
88,61,30,219,167,89,176,117,44,156,34,9,45,33,24,213,139,42,132,102,63,255,185,78,79,69,69,201,56,12,255,170,
55,173,151,80,61,20,10,110,74,31,157,120,74,249,134,27,169,73,17,101,51,15,181,135,65,198,81,17,204,151,70,238,
161,55,207,203,213,162,98,25,103,81,60,143,53,14,43,23,12,62,58,70,82,78,91,98,67,47,91,27,11,221,100,21,
72,36,13,206,113,25,188,151,93,244,139,13,189,97,22,224,129,28,255,202,99,127,86,40,147,82,9,215,160,74,107,92,
83,63,51,51,243,187,89,195,37,8,185,43,10,124,44,13,227,69,13,209,103,137,14,0,0,20,80,73,68,65,84,120,
218,237,157,253,95,219,70,18,135,237,226,68,177,201,185,133,19,110,72,148,66,236,224,68,103,82,108,72,154,18,153,3,
203,129,6,195,226,18,8,196,23,106,204,75,1,203,137,77,3,164,148,244,194,191,126,251,162,151,93,105,37,25,191,113,
119,159,238,47,13,69,30,61,30,125,103,119,102,86,18,129,224,255,224,8,252,5,253,23,116,139,208,224,250,184,64,203,
208,239,174,15,250,93,235,208,183,175,139,249,118,235,208,193,59,210,245,48,75,119,218,8,196,135,175,175,7,250,245,195,
54,160,165,240,135,235,96,254,16,150,218,153,242,238,132,175,65,32,82,248,78,91,243,244,7,191,207,119,99,220,241,187,
190,62,208,32,28,126,216,107,230,135,225,48,104,111,69,188,17,14,87,123,203,92,13,135,111,180,185,140,191,11,135,255,
221,211,133,17,252,59,28,126,215,110,238,241,54,28,254,210,75,232,47,225,240,219,182,19,38,168,176,112,15,151,115,120,
101,253,163,40,224,63,255,92,94,190,237,153,64,192,219,203,176,255,44,235,159,154,78,95,94,94,222,232,21,244,13,120,
178,233,14,228,211,31,160,157,203,30,9,228,29,58,215,135,14,64,3,100,168,55,2,129,226,128,3,116,162,114,57,66,
150,142,122,1,221,236,153,2,77,94,179,203,30,100,78,88,136,205,40,177,153,26,17,95,180,75,41,168,136,221,3,86,
197,160,116,249,18,9,177,67,133,237,151,203,151,112,76,7,69,89,233,22,179,146,84,131,211,240,36,151,151,95,58,4,
93,125,137,71,69,213,38,180,238,48,11,178,2,42,248,36,151,82,167,90,8,247,9,117,85,72,78,200,93,152,70,64,
82,214,20,221,51,211,193,78,65,63,36,6,239,43,66,223,68,159,218,113,57,215,228,154,34,234,142,249,208,49,104,137,
24,124,57,175,105,19,19,125,29,22,182,40,203,178,160,204,235,167,0,157,235,48,77,99,131,67,63,106,154,60,49,209,
89,97,11,144,57,169,40,63,14,225,83,52,183,28,4,154,250,106,13,132,60,52,52,166,33,87,79,76,212,58,39,108,
13,50,203,138,162,140,13,97,234,70,83,49,16,184,211,84,97,130,153,135,134,32,116,18,81,203,106,199,228,12,135,166,
40,23,216,252,203,151,77,149,54,119,2,210,159,205,104,255,8,27,29,122,175,105,48,22,225,232,19,59,199,92,131,142,
126,79,236,55,163,142,15,127,74,129,224,237,240,107,255,171,93,37,70,191,215,116,129,76,76,8,29,88,81,100,60,4,
8,253,61,177,239,127,213,193,235,240,109,20,136,55,194,127,250,175,247,187,216,104,1,65,203,132,58,217,17,57,227,40,
84,148,2,54,191,235,159,7,253,137,170,222,0,41,37,125,43,156,10,182,90,215,44,87,183,185,206,192,21,133,12,196,
172,212,177,249,74,19,181,31,42,179,3,164,104,247,149,136,68,174,223,166,102,196,34,18,182,218,174,156,73,20,26,113,
56,36,249,74,131,52,52,2,164,143,4,75,96,31,137,108,99,179,15,16,52,137,69,52,148,118,86,20,217,136,66,35,
14,183,125,164,1,27,3,164,247,68,22,23,244,21,124,36,210,64,102,83,63,106,180,64,90,94,103,4,131,25,71,33,
92,90,82,41,104,189,225,219,22,8,191,166,86,68,128,190,196,229,180,215,229,1,245,161,84,42,117,66,160,101,147,186,
149,117,198,148,179,30,133,138,114,2,77,15,213,189,76,73,211,151,72,14,128,94,198,97,187,1,37,224,94,18,137,65,
195,169,156,102,115,181,99,157,225,156,25,184,200,217,136,66,69,65,166,83,49,79,105,160,58,196,104,192,24,185,199,67,
92,157,120,165,224,89,108,121,156,64,39,45,106,107,157,81,69,65,75,38,5,219,183,80,21,24,5,138,168,58,228,108,
68,161,162,204,99,211,89,175,50,4,143,135,246,132,105,154,252,127,15,137,140,33,203,15,116,87,247,89,212,104,157,81,
69,5,242,234,131,198,70,200,250,16,68,85,53,87,20,42,10,21,229,1,178,60,230,37,13,194,230,200,242,36,82,9,
94,94,186,134,67,5,153,254,81,115,8,4,10,219,2,102,177,41,100,29,92,163,152,245,40,196,113,152,74,185,78,210,
13,29,236,173,228,76,77,73,209,13,51,45,55,137,72,200,244,177,113,122,153,166,238,179,83,99,108,7,178,38,212,104,
102,61,10,21,229,24,89,118,187,196,95,80,229,200,150,233,1,86,56,164,66,113,73,1,10,200,182,198,115,53,92,212,
29,67,112,32,107,130,44,243,28,125,129,236,22,92,146,30,92,209,216,194,141,130,6,247,47,245,242,193,37,173,77,67,
219,229,113,131,32,201,82,203,14,103,59,144,147,44,179,102,56,250,125,25,26,78,187,38,242,132,250,62,224,87,46,146,
9,253,242,136,55,103,130,92,170,92,254,222,132,232,99,169,39,52,111,104,155,155,205,40,132,41,94,185,156,202,113,79,
120,100,2,49,85,58,83,110,221,54,14,129,9,23,79,34,177,114,185,60,106,82,108,218,160,237,241,232,233,102,202,209,
202,40,52,203,155,164,171,187,67,38,244,109,247,26,241,200,132,30,170,115,174,87,22,90,207,89,32,178,157,154,141,71,
247,8,100,162,80,81,114,208,44,103,146,78,215,135,134,12,234,35,143,194,22,220,55,152,225,136,57,175,216,49,52,191,
233,238,106,214,217,110,19,29,25,23,38,243,5,52,122,236,148,70,108,72,47,193,208,212,0,188,170,241,170,197,12,235,
88,135,68,162,208,254,3,11,102,192,73,77,57,219,195,205,178,188,105,57,250,61,52,26,117,72,99,204,160,192,109,34,
239,22,66,133,130,118,102,229,18,180,31,209,60,4,66,79,126,30,110,150,147,150,163,149,8,52,42,113,107,14,131,250,
131,95,223,99,154,98,78,165,182,109,18,41,148,203,203,22,115,81,84,250,156,212,198,228,231,22,129,112,226,16,213,162,
5,189,92,46,219,38,105,105,27,167,170,6,244,180,111,179,6,236,82,204,48,35,96,35,36,93,46,199,45,102,21,14,
129,227,108,205,130,22,56,110,86,208,231,44,234,120,185,204,6,125,182,142,206,108,98,236,2,255,14,211,187,151,20,51,
28,140,220,192,105,62,191,73,51,195,145,116,137,71,23,55,107,250,199,12,234,249,124,254,148,193,138,234,39,54,28,253,
174,153,182,216,23,134,25,46,176,180,224,26,229,252,28,97,126,175,26,67,148,185,241,200,117,115,210,252,148,65,253,32,
159,167,23,96,169,144,98,161,43,205,245,242,182,89,232,84,142,54,58,153,95,178,49,195,193,145,118,82,17,53,158,152,
85,59,245,82,126,146,118,74,206,58,175,107,225,200,131,150,234,12,51,92,187,51,212,111,151,7,29,204,60,105,203,193,
96,146,43,102,59,245,224,40,101,60,3,103,18,134,186,46,53,219,53,109,216,152,203,229,19,235,179,210,41,135,217,41,
109,39,180,230,252,12,162,62,165,76,159,160,115,49,212,141,230,91,189,153,33,150,185,92,62,181,62,157,29,231,49,219,
165,109,135,78,242,62,2,169,199,173,233,169,113,74,206,101,81,15,101,174,208,159,6,187,54,102,56,86,204,223,206,115,
153,109,210,102,161,89,49,211,212,243,230,57,87,204,83,153,39,223,189,82,83,189,90,183,51,151,243,203,198,98,170,142,
31,162,49,87,116,50,8,124,104,133,67,11,45,188,127,255,126,222,168,39,171,199,249,178,157,186,94,189,218,78,64,218,
193,156,207,199,211,198,254,25,25,31,63,110,185,75,155,130,230,136,121,235,227,71,125,182,215,107,249,116,28,158,192,14,
157,190,234,246,69,140,133,206,227,49,133,87,1,65,135,94,90,92,252,184,226,38,109,19,154,35,230,149,143,139,139,75,
58,52,238,172,129,41,98,159,165,142,93,121,207,5,140,57,153,243,249,65,116,193,204,68,14,158,123,241,227,1,95,218,
58,52,71,204,7,248,99,102,10,136,164,49,152,183,65,35,234,49,112,245,141,162,42,5,157,183,6,188,100,102,30,183,
186,136,70,126,84,228,72,155,64,59,197,60,154,199,31,90,165,160,139,249,254,60,135,186,218,202,238,86,197,233,232,124,
127,127,255,1,176,242,124,228,179,197,141,179,252,171,53,135,180,17,180,83,204,175,242,103,27,139,180,163,53,13,140,66,
163,121,7,117,170,210,218,150,92,193,1,221,143,198,79,22,244,79,216,211,51,51,161,252,239,14,108,56,203,216,198,218,
239,249,208,204,76,158,113,180,166,173,98,163,14,234,169,22,247,17,165,28,143,185,68,65,15,224,75,125,54,195,193,134,
130,4,28,228,153,51,252,17,171,102,211,126,42,49,212,250,41,115,160,213,205,207,44,143,185,52,76,21,175,131,136,32,
49,131,70,104,234,85,150,113,52,227,234,236,171,169,16,62,44,129,62,49,72,85,63,195,37,30,117,214,115,243,243,200,
171,149,29,181,11,26,50,151,30,37,109,174,190,139,105,102,138,160,241,234,30,31,186,241,170,1,138,228,168,187,54,71,
107,111,74,132,154,17,72,212,171,189,127,20,128,125,144,233,15,174,215,226,196,233,232,210,11,186,79,176,110,232,99,102,
230,30,0,32,251,183,180,169,14,83,31,233,191,101,225,175,238,225,131,176,58,214,233,238,194,97,201,233,234,130,235,68,
252,1,237,120,7,72,87,105,187,194,239,255,73,167,14,230,210,0,13,253,7,130,40,97,158,42,34,11,221,125,86,33,
142,70,247,225,160,127,85,158,221,13,161,239,83,197,7,149,208,241,135,52,244,102,201,65,125,234,2,83,217,38,221,166,
64,117,215,232,41,125,225,77,140,198,90,101,138,163,84,98,155,95,113,83,31,16,12,252,107,102,102,227,238,179,40,158,
243,106,2,252,79,244,171,187,80,203,255,66,191,51,213,17,103,251,101,165,18,43,144,242,10,239,194,87,191,236,234,253,
132,221,106,0,182,172,205,174,193,88,134,35,240,198,41,235,232,89,22,250,13,114,29,138,177,39,134,55,161,51,191,154,
175,201,127,127,154,76,94,124,165,95,6,116,21,158,160,104,69,71,207,177,208,251,172,171,79,57,49,152,205,140,153,77,
16,216,246,15,144,14,176,89,250,214,99,105,251,247,4,43,52,115,98,47,201,113,117,226,108,230,137,4,192,99,125,122,
248,84,171,221,12,44,124,147,76,78,234,147,203,99,0,164,39,51,103,9,142,163,181,189,4,237,234,73,199,233,211,177,
122,202,234,129,124,49,166,188,198,75,186,107,144,42,216,5,158,61,182,196,145,216,177,65,63,194,19,239,226,221,210,231,
199,247,158,16,95,66,230,111,2,129,133,133,9,66,13,175,195,147,123,143,63,99,98,56,222,216,160,119,18,150,64,6,
179,118,25,23,232,34,119,136,52,161,3,70,127,146,45,193,79,162,172,192,163,121,195,209,137,95,108,208,3,135,171,235,
119,117,238,16,158,29,32,243,68,0,65,47,200,132,250,108,38,84,210,15,89,95,26,223,180,65,255,146,48,92,157,103,
103,186,106,244,196,86,153,235,189,92,125,113,1,219,44,52,234,9,78,210,223,186,186,172,51,39,30,217,160,55,5,56,
198,63,77,61,91,212,7,100,150,255,73,160,111,214,48,53,1,126,54,245,105,30,85,178,118,232,55,9,157,122,153,118,
84,118,242,152,41,188,112,101,14,108,43,98,133,105,27,232,133,225,20,37,240,226,62,129,254,195,6,173,8,250,184,216,
194,224,136,249,239,1,2,189,0,131,17,251,250,217,239,86,71,73,180,65,31,18,232,253,34,37,227,169,83,123,181,72,
119,64,172,101,188,81,103,28,173,175,224,241,209,138,193,45,173,34,230,196,236,128,11,52,1,223,170,161,32,52,160,81,
48,38,183,168,198,29,26,44,243,230,44,178,90,90,149,76,25,143,198,173,188,201,130,174,55,120,185,135,180,235,128,38,
19,231,114,84,50,156,157,72,108,108,156,179,253,126,193,54,112,16,154,208,40,24,21,251,96,39,143,141,141,68,194,112,
179,20,93,102,147,61,171,198,149,248,9,19,216,230,67,195,32,28,92,193,2,151,150,32,244,198,115,87,71,19,232,167,
62,208,140,62,126,129,6,19,75,152,40,187,50,104,173,48,54,104,166,125,27,112,238,111,242,160,225,212,49,18,185,7,
143,184,119,190,177,17,122,228,5,157,196,83,135,9,221,151,212,188,160,95,132,66,27,231,216,112,100,164,196,73,81,117,
234,138,87,106,74,186,172,60,102,20,133,251,75,69,0,34,27,161,207,148,172,237,204,130,86,147,105,232,90,82,240,144,
199,230,231,208,70,4,128,226,210,126,194,190,152,83,208,245,172,119,62,45,157,120,64,67,69,207,74,193,181,189,208,207,
53,87,102,164,143,127,90,208,55,57,146,166,168,127,14,237,173,5,165,217,141,68,194,3,250,68,242,109,170,199,60,161,
55,206,161,133,185,207,191,185,170,3,65,47,88,208,79,121,208,166,62,126,251,60,7,253,116,190,193,129,206,155,208,177,
38,154,234,86,65,203,99,222,216,216,131,54,214,110,125,237,238,233,36,59,229,105,238,158,126,116,107,13,122,105,15,89,
117,117,117,170,201,254,116,54,231,1,29,10,237,160,99,14,73,41,80,227,64,107,250,156,167,199,161,192,129,38,139,226,
192,33,178,180,3,67,209,29,58,151,109,182,70,212,91,174,44,116,194,128,14,13,163,99,214,176,172,255,16,120,162,158,
176,160,101,158,164,149,1,12,189,134,236,12,135,188,160,79,164,43,20,182,49,91,153,101,169,3,158,227,236,13,46,0,
221,161,101,11,58,233,14,141,203,200,55,103,4,90,167,182,65,199,174,216,128,140,187,169,3,66,159,205,5,21,5,40,
70,182,228,20,245,175,6,244,77,174,164,177,166,69,32,42,193,185,51,22,154,161,142,95,185,1,9,115,104,23,232,51,
56,6,160,152,69,141,27,135,72,212,11,86,194,196,147,180,162,8,154,162,66,246,77,100,203,77,31,185,234,213,251,30,
96,212,29,250,59,25,71,32,111,194,195,250,248,198,128,238,227,170,3,81,227,120,172,61,167,161,89,125,140,130,150,154,
53,147,46,146,134,204,242,15,216,165,124,102,65,217,52,160,5,81,241,24,47,106,136,154,47,234,201,86,59,76,184,211,
205,64,99,73,67,102,249,133,224,62,68,160,26,208,42,80,61,160,255,168,33,234,16,71,31,174,114,110,226,153,128,106,
116,244,212,17,135,136,89,30,240,96,22,197,224,2,129,126,10,239,125,243,160,222,172,25,212,12,244,233,65,180,218,230,
131,12,82,122,101,112,159,130,254,142,108,73,120,49,139,160,79,175,17,1,250,201,21,90,168,97,106,10,122,127,112,37,
45,117,234,253,30,217,173,165,17,2,77,152,251,92,153,21,17,115,18,104,69,133,255,86,221,169,107,6,53,130,30,89,
218,202,6,59,253,82,18,169,24,217,251,76,152,73,28,186,51,139,224,87,4,125,19,59,218,131,250,133,78,253,121,47,
82,148,218,124,41,9,144,164,106,53,155,109,164,211,233,74,52,186,53,185,178,18,137,44,45,13,15,239,236,108,202,222,
208,58,179,40,146,190,135,42,122,83,235,208,181,205,157,157,225,225,165,165,72,100,101,101,114,43,26,173,192,19,55,178,
217,106,85,146,0,255,57,151,202,209,81,44,182,189,93,40,156,140,141,213,235,57,151,188,148,100,30,223,25,27,131,47,
124,152,197,26,130,214,140,159,220,168,7,116,232,218,115,44,106,151,60,47,149,203,213,199,198,78,10,133,237,237,88,236,
232,168,2,160,167,27,219,246,150,7,31,154,98,182,197,161,70,7,161,104,136,122,97,193,250,81,101,22,21,187,168,9,
53,55,251,96,43,114,212,251,104,232,242,144,50,245,38,160,19,207,169,59,46,89,104,205,238,104,81,68,189,60,234,71,
221,213,130,27,52,164,118,247,180,117,79,66,70,162,53,157,46,216,119,195,29,208,207,101,87,104,210,72,160,153,197,137,
192,130,44,218,169,225,53,113,131,174,61,247,245,116,33,237,8,196,106,166,238,237,233,175,61,160,49,53,195,168,5,22,
4,59,52,188,36,138,43,244,35,111,79,215,51,85,126,223,163,114,226,234,105,72,61,251,131,201,108,159,60,112,211,70,
100,199,175,55,109,255,3,49,107,46,211,71,173,246,199,172,151,167,79,42,192,227,102,194,88,206,93,211,63,123,65,195,
196,153,101,124,58,97,131,70,204,130,43,244,185,187,166,115,177,170,95,53,94,25,115,173,16,159,187,65,147,221,114,150,
90,78,178,204,100,83,217,13,250,185,107,149,56,86,1,77,21,182,83,113,151,178,246,7,151,105,90,223,226,103,20,194,
126,5,189,0,23,56,121,30,26,47,92,170,196,212,84,182,249,59,107,162,199,92,232,111,251,8,244,0,31,58,169,137,
46,195,104,26,112,243,188,90,109,224,91,46,244,113,20,92,177,220,154,138,155,212,86,106,250,15,153,159,227,153,61,84,
133,203,44,104,46,208,23,4,250,22,167,222,138,79,101,91,72,152,64,244,212,1,29,250,154,159,227,81,13,73,14,179,
213,187,227,231,121,143,216,124,26,239,113,69,65,171,89,94,227,128,93,199,103,247,118,240,109,84,30,208,73,193,77,26,
28,73,195,218,22,137,99,120,111,150,173,17,15,26,109,165,166,210,36,42,93,70,6,87,35,91,197,53,244,229,85,116,
135,143,179,0,167,219,236,46,210,224,66,163,58,0,53,64,192,90,113,43,178,58,56,130,10,151,168,212,126,62,157,173,
218,159,112,211,60,161,89,137,208,204,26,183,120,97,159,15,172,102,187,240,102,194,226,206,15,242,166,15,52,69,205,238,
175,240,202,196,23,59,197,96,87,95,167,40,125,58,15,133,190,237,227,84,181,246,39,115,28,114,118,131,30,248,54,20,
58,255,36,117,13,250,30,218,113,129,85,232,63,52,95,104,50,247,9,246,71,93,156,208,23,191,225,178,118,118,233,94,
55,160,193,214,186,217,174,57,20,252,244,129,37,34,104,254,208,135,102,215,99,125,11,116,24,186,26,217,167,122,76,191,
104,77,64,59,30,131,226,66,63,166,250,75,251,145,106,7,161,211,203,108,191,230,252,176,53,104,39,243,248,57,219,201,
91,78,119,6,90,154,140,179,251,23,240,52,23,155,190,162,110,10,250,226,194,209,232,61,157,108,191,89,147,61,96,114,
38,221,213,111,198,91,129,118,170,99,126,206,209,50,69,235,97,182,173,151,177,70,143,249,221,222,91,226,161,191,62,252,
161,199,197,91,252,142,250,113,165,213,151,177,86,87,226,252,253,45,72,13,167,134,14,64,139,226,103,218,209,116,90,26,
95,169,182,0,157,62,97,11,1,154,250,188,8,91,71,87,135,182,51,195,142,106,241,156,191,117,129,10,128,147,244,213,
160,165,76,206,113,239,163,169,234,217,45,244,244,178,168,248,137,218,23,26,182,252,130,193,173,89,158,163,245,253,184,140,
212,60,116,53,54,85,56,57,206,157,242,92,61,251,9,203,77,116,184,250,202,208,240,139,227,192,249,52,107,49,91,208,
167,185,227,147,194,84,172,122,245,217,3,72,85,216,134,172,68,39,87,14,70,151,7,215,71,246,247,35,250,119,23,29,
174,246,133,22,236,126,54,30,128,151,34,251,251,35,235,131,203,163,7,43,147,176,249,216,200,86,37,208,149,247,79,171,
14,87,107,87,132,86,69,81,237,245,75,179,69,59,181,47,180,131,89,12,94,7,180,210,6,180,216,186,163,91,135,86,
29,174,22,188,161,157,142,238,61,52,112,184,90,241,132,102,119,20,201,30,71,239,95,4,47,218,92,13,81,188,160,217,
93,174,182,28,221,6,180,106,163,70,85,170,59,180,194,64,227,207,94,7,52,16,89,129,224,46,134,235,195,238,236,126,
98,123,234,104,231,239,4,136,172,171,49,141,11,180,32,50,208,228,34,5,175,3,90,101,92,173,243,240,161,153,125,23,
189,191,160,94,35,180,200,66,11,60,104,133,133,86,219,84,71,91,127,70,66,164,169,205,230,28,231,181,2,236,14,151,
254,101,131,215,3,173,136,148,64,76,193,58,161,109,219,114,228,223,107,215,3,45,69,40,87,83,115,176,29,90,97,183,
229,116,71,71,164,107,129,94,29,17,45,87,211,61,69,22,90,97,183,229,140,127,142,172,94,7,116,177,84,26,153,83,
12,87,43,78,87,219,4,173,67,19,71,207,141,148,74,197,222,67,75,248,241,148,253,225,121,66,173,56,169,109,130,38,
208,136,249,98,137,124,86,234,57,244,40,121,130,164,148,88,83,29,247,206,8,22,180,109,55,3,190,174,75,93,35,143,
136,148,250,71,123,13,93,52,158,123,41,69,208,35,90,246,77,9,3,218,190,151,129,30,68,139,148,140,231,90,138,189,
133,150,226,102,173,187,143,86,9,123,161,173,67,59,246,95,80,206,178,111,62,139,19,151,122,10,61,218,223,111,82,99,
127,113,168,237,130,214,23,148,162,89,121,247,183,42,144,214,160,43,70,91,1,97,227,185,11,56,101,237,16,52,89,185,
87,77,100,216,47,168,244,14,90,138,231,45,234,254,126,137,188,176,205,46,107,167,160,241,103,251,45,100,216,253,146,122,
6,125,64,247,112,250,251,183,72,38,98,23,8,87,28,193,45,10,25,221,81,218,43,232,10,243,212,109,127,255,186,158,
138,56,219,94,78,230,224,122,63,251,200,117,165,55,208,82,156,122,96,31,1,232,47,209,0,222,204,122,42,186,66,19,
183,40,144,22,160,15,232,183,12,64,236,21,235,213,137,30,208,102,206,63,201,48,231,203,7,189,128,78,179,239,70,160,
239,25,22,221,161,85,251,29,206,86,119,52,221,125,104,233,148,125,59,2,115,159,179,59,116,48,200,163,38,15,16,74,
93,135,46,176,247,56,217,238,205,118,131,14,6,121,212,186,165,66,183,161,211,204,187,85,28,247,147,171,124,104,149,119,
15,188,101,41,221,93,104,243,157,14,132,218,121,15,188,200,131,86,57,119,238,83,118,202,57,169,171,208,5,250,92,101,
222,125,251,60,104,206,97,147,140,161,66,87,161,199,232,119,239,240,159,53,112,66,115,15,163,169,61,222,30,219,9,232,
10,117,95,167,203,243,17,192,14,237,210,224,200,80,55,56,86,186,10,13,172,251,58,51,174,77,28,22,218,181,147,148,
177,238,36,5,221,157,61,204,55,29,101,60,154,56,12,180,251,113,25,223,119,23,117,8,58,171,223,22,156,241,236,226,
80,208,94,199,101,116,99,217,110,47,46,99,254,204,186,172,155,232,216,17,234,177,96,183,161,43,254,204,186,172,155,105,
141,102,82,87,15,195,22,160,225,11,123,125,153,137,172,155,106,231,66,234,28,232,126,150,23,107,130,25,203,186,185,206,
104,230,202,97,216,10,116,54,211,212,97,8,186,169,3,51,217,255,158,63,115,172,42,162,26,252,159,251,219,204,221,99,
254,235,175,96,255,5,253,127,7,253,31,150,205,199,26,208,185,135,245,0,0,0,0,73,69,78,68,174,66,96,130
};
