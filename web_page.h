// filin - the control page and its icon, sent to the phone as they are. Made by tools/web/build.py: do not edit.
#pragma once
#include <Arduino.h>

const char WEB_PAGE[] PROGMEM = R"PAGE(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<title>Filin</title>
<!--META-->
<meta name="theme-color" content="#0b0a0c">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Owl">
<link rel="apple-touch-icon" href="/icon.png">
<link rel="icon" href="/icon.png">
<style>
:root{color-scheme:dark;--bg:#08070b;--panel:#131118;--card:#1b1822;--up:#272331;--line:#393446;--text:#f6f3f9;--soft:#c2bbd0;--glow:#ffb52e;--g:255,181,46;--on-glow:#1a1100;--bad:#ff8f7d;--ease:cubic-bezier(.22,1,.36,1)}
*{box-sizing:border-box;min-width:0;-webkit-tap-highlight-color:transparent}
[hidden]{display:none!important}
html{-webkit-text-size-adjust:100%;background:var(--bg)}
body{margin:0;background:radial-gradient(120% 70% at 50% 0%,rgba(var(--g),.07),transparent 65%),var(--bg);color:var(--text);font:16px/1.48 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;overflow-x:clip;letter-spacing:-.006em}
@media(prefers-reduced-motion:reduce){*,*::before,*::after{animation:none!important;transition:none!important}button:active,.scene:active canvas{transform:none!important}.tap-ring{display:none}}
.wrap{max-width:540px;margin:0 auto;padding:0 14px calc(114px + env(safe-area-inset-bottom))}
#tab-design{padding-bottom:92px}
button,input,select{font:inherit;color:inherit}
button{min-height:48px;border:0;border-radius:15px;background:var(--card);padding:9px 14px;cursor:pointer;touch-action:manipulation;box-shadow:inset 0 1px 0 rgba(255,255,255,.05);transition:background .17s var(--ease),transform .15s var(--ease),box-shadow .18s var(--ease),color .16s var(--ease)}
button:active{background:var(--up);transform:scale(.965)}
button[aria-pressed=true]{background:linear-gradient(rgba(var(--g),.14),rgba(var(--g),.14)),var(--up);box-shadow:inset 0 0 0 2px var(--glow)}
button.main{background:var(--glow);color:var(--on-glow);font-weight:660;box-shadow:0 6px 20px rgba(var(--g),.28)}
button.wide{width:100%}
button.text{background:none;box-shadow:none;color:var(--soft);text-decoration:underline;text-underline-offset:3px}
button:disabled{opacity:.5}
:focus-visible{outline:3px solid #8fd0ff;outline-offset:2px}
h2{font-size:13.5px;font-weight:680;text-transform:uppercase;letter-spacing:.07em;color:var(--soft);margin:24px 2px 10px}
h3{font-size:16px;font-weight:600;margin:18px 0 6px}
p{margin:0 0 12px;color:var(--soft);font-size:15px}p b{color:var(--text);font-weight:600}
.stage{position:sticky;top:0;z-index:3;margin:0 -14px;padding:env(safe-area-inset-top) 0 8px;background:#000;border-bottom:1px solid rgba(255,255,255,.07);box-shadow:0 12px 34px rgba(0,0,0,.5)}
.bar{position:absolute;z-index:1;left:14px;right:14px;top:calc(10px + env(safe-area-inset-top));display:flex;align-items:center;justify-content:space-between;gap:8px;pointer-events:none}
#link{font-size:13px;font-weight:600;color:var(--text);background:#16141d;border:1px solid rgba(255,255,255,.1);border-radius:99px;padding:5px 12px 5px 9px;display:inline-flex;align-items:center;gap:7px}
#link::before{content:"";width:7px;height:7px;border-radius:50%;background:#6be39b;box-shadow:0 0 9px #6be39b}
#link.lost{color:var(--bad)}#link.lost::before{background:var(--bad);box-shadow:none}
)PAGE"
#if MIC
R"PAGE(#ears{background:#c62d1f;color:#fff;font-size:13px;font-weight:600;border-radius:99px;padding:6px 12px;white-space:nowrap})PAGE"
#endif
R"PAGE(
#power{pointer-events:auto;width:48px;height:48px;min-height:48px;padding:0;border-radius:50%;display:grid;place-items:center;background:#1b1822;border:1px solid rgba(255,255,255,.12)}
#power svg{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:2.3;stroke-linecap:round}
#power[aria-pressed=true]{background:var(--glow);color:var(--on-glow);border-color:transparent;box-shadow:0 0 24px rgba(var(--g),.45)}
canvas.owl{display:block;width:100%;height:auto;max-height:36vh;object-fit:contain;background:#000;cursor:pointer;-webkit-mask-image:linear-gradient(transparent,#000 14%,#000 86%,transparent);mask-image:linear-gradient(transparent,#000 14%,#000 86%,transparent)}
.tap-ring{position:absolute;width:38px;height:38px;margin:-19px 0 0 -19px;border-radius:50%;border:2px solid var(--glow);box-shadow:0 0 14px var(--glow);pointer-events:none;opacity:0;transform:scale(.35);transition:transform .24s var(--ease),opacity .24s var(--ease)}
.tap-ring.on{opacity:1;transform:scale(1.15)}
main[role=tabpanel]{animation:tabIn .2s var(--ease)}
@keyframes tabIn{from{opacity:0;transform:translateY(8px)}to{opacity:1;transform:none}}
.grid2{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px}
.grid4{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:8px}
.grid4 button{padding:9px 5px;font-size:14.5px;display:inline-flex;align-items:center;justify-content:center;gap:6px;white-space:nowrap}
#moves button{flex-direction:column;min-height:68px;padding:10px 4px;gap:6px;border-radius:16px;background:linear-gradient(180deg,var(--up),var(--card));border:1px solid rgba(255,255,255,.06);font-weight:560}
#moves button .ico-s{width:21px;height:21px;color:var(--glow)}
.grid4.two{grid-template-columns:repeat(2,minmax(0,1fr))}
#moves.two button{flex-direction:row;min-height:54px;justify-content:flex-start;padding:10px 12px;gap:8px}
.ico-s{width:18px;height:18px;flex:none;fill:none;stroke:currentColor;stroke-width:1.95;stroke-linecap:round;stroke-linejoin:round}
.scene{padding:0;text-align:left;overflow:hidden;display:flex;flex-direction:column;position:relative;border-radius:18px;background:var(--panel);border:1px solid rgba(255,255,255,.07);box-shadow:0 6px 18px rgba(0,0,0,.28)}
.scene canvas{display:block;width:100%;height:auto;background:#030304;transition:transform .22s var(--ease)}
.scene:active canvas{transform:scale(.98)}
.scene-foot{flex:1;width:100%;display:flex;align-items:center;justify-content:space-between;gap:8px;padding:10px 13px 11px;background:linear-gradient(180deg,rgba(27,24,34,.6),var(--card))}
.scene span{display:block;font-weight:590;font-size:15px;line-height:1.25;overflow-wrap:anywhere}
.scene .fx-dot{width:7px;height:7px;border-radius:50%;flex:none;background:rgba(255,255,255,.16);transition:background .18s,box-shadow .18s}
.scene.moving .fx-dot{background:rgba(255,255,255,.42)}
.scene[aria-pressed=true]{border-color:var(--glow);box-shadow:0 8px 26px rgba(var(--g),.2)}
.scene[aria-pressed=true] .fx-dot{background:var(--glow);box-shadow:0 0 9px var(--glow)}
.scene[aria-pressed=true]::after{content:"";position:absolute;inset:0;border-radius:18px;box-shadow:inset 0 0 0 2px var(--glow);pointer-events:none}
.row{display:flex;align-items:center;justify-content:space-between;gap:12px;min-height:52px}
.led button{flex:none}.led span{text-align:center}
.slider{margin:0 0 12px}
.slider label{display:flex;justify-content:space-between;font-size:14.5px;color:var(--soft);margin-bottom:2px}
.slider output{color:var(--text);font-weight:600;font-variant-numeric:tabular-nums}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:44px;margin:0;background:none;cursor:pointer}
input[type=range]::-webkit-slider-runnable-track{height:11px;border-radius:6px;background:var(--track,linear-gradient(90deg,var(--glow) var(--v,50%),var(--line) var(--v,50%)));box-shadow:inset 0 1px 2px rgba(0,0,0,.4)}
input[type=range]::-moz-range-track{height:11px;border-radius:6px;background:var(--track,linear-gradient(90deg,var(--glow) var(--v,50%),var(--line) var(--v,50%)))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:26px;height:26px;margin-top:-7.5px;border-radius:50%;background:#fff;border:3px solid var(--bg);box-shadow:0 2px 8px rgba(0,0,0,.5);transition:transform .14s var(--ease)}
input[type=range]:active::-webkit-slider-thumb{transform:scale(1.12)}
input[type=range]::-moz-range-thumb{width:22px;height:22px;border-radius:50%;background:#fff;border:3px solid var(--bg)}
.big{position:relative;margin:12px 0 0;border-radius:18px;box-shadow:0 6px 20px rgba(0,0,0,.3),inset 0 0 0 1px rgba(255,255,255,.09)}
.big label{position:absolute;inset:0;z-index:1;display:flex;align-items:center;justify-content:space-between;padding:0 18px;pointer-events:none;font-weight:660;font-size:15.5px;color:transparent;background:linear-gradient(90deg,var(--on-glow) var(--v,50%),var(--text) var(--v,50%));-webkit-background-clip:text;background-clip:text}
.big output{color:transparent;font-variant-numeric:tabular-nums}
.big input{height:58px;border-radius:18px;overflow:hidden;display:block}
.big input::-webkit-slider-runnable-track{height:58px;border-radius:18px;background:linear-gradient(90deg,var(--glow) var(--v,50%),var(--card) var(--v,50%))}
.big input::-moz-range-track{height:58px;border-radius:18px;background:linear-gradient(90deg,var(--glow) var(--v,50%),var(--card) var(--v,50%))}
.big input::-webkit-slider-thumb{width:28px;height:58px;margin:0;border:0;border-radius:0;background:none;box-shadow:none}
.big input::-moz-range-thumb{width:28px;height:58px;border:0;background:none}
input[type=text],input[type=password],select{width:100%;min-height:50px;border:1px solid var(--line);border-radius:14px;background:var(--card);padding:8px 14px;transition:border-color .15s}
input[type=text]:focus,input[type=password]:focus,select:focus{border-color:var(--glow)}
.field{margin-bottom:12px}.field label{display:block;font-size:14.5px;color:var(--soft);margin-bottom:5px}
.pick{display:flex;gap:6px;margin-bottom:12px}
.pick button{flex:1;padding:8px 4px;font-size:14.5px}
#pair{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:7px}
#pair button{display:flex;flex-direction:column;align-items:center;justify-content:center;gap:5px;min-height:52px}
#pair button i{display:block;width:22px;height:5px;border-radius:3px;background:var(--c,var(--line));box-shadow:0 0 6px var(--c,transparent)}
.sw{display:grid;grid-template-columns:repeat(6,minmax(0,1fr));gap:8px;margin-bottom:14px;background:var(--panel);padding:10px;border-radius:18px;border:1px solid rgba(255,255,255,.06)}
.sw button{min-height:44px;aspect-ratio:1;padding:0;border-radius:50%;box-shadow:inset 0 2px 4px rgba(255,255,255,.28),inset 0 -2px 5px rgba(0,0,0,.45),0 0 0 1px rgba(255,255,255,.15);transition:transform .15s var(--ease),box-shadow .15s var(--ease)}
.sw button[aria-pressed=true]{box-shadow:0 0 0 2.5px var(--panel),0 0 0 4.5px #fff;transform:scale(1.08)}
.switch{position:relative;width:58px;min-height:44px;height:44px;border-radius:22px;padding:0;flex:none;background:none;box-shadow:none;display:grid;place-items:center}
.switch::before{content:"";width:56px;height:32px;border-radius:16px;background:var(--line);transition:background .18s var(--ease)}
.switch::after{content:"";position:absolute;top:9px;left:6px;width:26px;height:26px;border-radius:50%;background:#fff;transition:transform .18s var(--ease);box-shadow:0 1px 5px rgba(0,0,0,.45)}
.switch[aria-checked=true]::before{background:var(--glow)}
.switch[aria-checked=true]::after{transform:translateX(24px)}
.tip{background:var(--card);border:1px solid rgba(255,255,255,.07);border-radius:18px;padding:16px;margin:14px 0 0}
.tip button:not(.main){background:var(--up)}.tip h2{margin:0 0 6px;text-transform:none;letter-spacing:-.01em;font-size:17px;color:var(--text)}.tip ol,.sheet ol{margin:0 0 12px;padding-left:22px;font-size:15px}.tip li,.sheet li{margin:4px 0}
.home{display:flex;align-items:center;gap:14px;margin-bottom:10px}
.home .ico{width:56px;height:56px;border-radius:14px;flex:none}
.home h2{margin:0}.home p{margin:0}
details{background:var(--panel);border:1px solid rgba(255,255,255,.07);border-radius:16px;padding:0 14px;margin-bottom:8px}
summary{min-height:54px;display:flex;align-items:center;justify-content:space-between;cursor:pointer;font-weight:580;list-style:none}
summary::-webkit-details-marker{display:none}
summary::after{content:"";width:9px;height:9px;border-right:2px solid var(--soft);border-bottom:2px solid var(--soft);transform:rotate(45deg);margin:0 4px 4px;flex:none;transition:transform .18s var(--ease)}
details[open]>summary::after{transform:rotate(-135deg);margin-bottom:-4px}
details>div{padding:2px 0 14px;animation:tabIn .18s var(--ease)}
body::after{content:"";position:fixed;left:0;right:0;bottom:0;height:88px;background:linear-gradient(180deg,transparent,var(--bg) 74%);pointer-events:none;z-index:2}
nav{position:fixed;left:12px;right:12px;bottom:calc(10px + env(safe-area-inset-bottom));z-index:4;max-width:500px;margin:0 auto;background:#15131c;border:1px solid rgba(255,255,255,.11);border-radius:20px;padding:5px;box-shadow:0 14px 38px rgba(0,0,0,.65)}
nav div{display:flex;gap:4px}
nav button{flex:1 0 auto;padding:6px 8px;background:none;box-shadow:none;color:var(--soft);min-height:48px;border-radius:15px;display:inline-flex;align-items:center;justify-content:center;gap:6px;font-size:14px}
nav button svg{width:17px;height:17px;flex:none;fill:none;stroke:currentColor;stroke-width:1.95;stroke-linecap:round;stroke-linejoin:round}
nav button[aria-selected=true]{color:var(--on-glow);font-weight:670;background:var(--glow);box-shadow:0 4px 16px rgba(var(--g),.35)}
nav button[aria-selected=true] svg{color:var(--on-glow)}
#keep{position:fixed;left:14px;right:14px;bottom:calc(76px + env(safe-area-inset-bottom));z-index:4;max-width:500px;margin:0 auto;background:#24202e;border:1px solid rgba(255,255,255,.12);border-radius:18px;padding:8px 8px 8px 16px;display:flex;align-items:center;justify-content:space-between;gap:12px;box-shadow:0 12px 34px rgba(0,0,0,.7);animation:popUp .18s var(--ease)}
#msg{position:fixed;left:14px;right:14px;bottom:calc(84px + env(safe-area-inset-bottom));z-index:9;max-width:500px;margin:0 auto;background:var(--text);color:#15121a;font-weight:580;border-radius:16px;padding:13px 16px;text-align:center;box-shadow:0 12px 32px rgba(0,0,0,.6);animation:popUp .18s var(--ease)}
@keyframes popUp{from{opacity:0;transform:translateY(10px)}to{opacity:1;transform:none}}
.sheet{position:fixed;inset:0;z-index:6;background:rgba(5,4,8,.9);overflow:auto;padding:calc(20px + env(safe-area-inset-top)) 16px calc(24px + env(safe-area-inset-bottom));display:grid;align-items:end;animation:fadeBg .18s var(--ease)}
.sheet>div{width:100%;max-width:440px;margin:0 auto;background:#15131c;border:1px solid var(--line);border-radius:24px;padding:22px;box-shadow:0 24px 64px rgba(0,0,0,.75);animation:sheetUp .22s var(--ease)}
@keyframes fadeBg{from{opacity:0}to{opacity:1}}
@keyframes sheetUp{from{opacity:0;transform:translateY(18px)}to{opacity:1;transform:none}}
.sheet h1{font-size:25px;line-height:1.15;letter-spacing:-.01em;margin:12px 0 8px;text-wrap:balance}
@media(max-height:700px){.sheet canvas.mini.ways{display:none}}
.sheet canvas.mini{display:block;width:100%;height:auto;border-radius:16px;background:#030304}
.net{display:flex;width:100%;align-items:center;justify-content:space-between;text-align:left;min-height:54px;margin-bottom:8px;font-weight:560}
.net i{display:flex;gap:3px;align-items:flex-end;height:16px;flex:none}.net i b{width:4px;border-radius:2px;background:var(--line)}.net i b.y{background:var(--glow)}
.way{display:block;width:100%;background:var(--up);border:1px solid var(--line);text-align:left;padding:15px 16px;margin-bottom:10px;line-height:1.4}.way b{display:block;font-size:17px;font-weight:660;line-height:1.25}.way span{display:block;margin-top:5px;font-size:15px;font-weight:400;color:var(--soft)}.way span b{display:inline;font-size:inherit;color:var(--text)}.way .mark{margin:0 0 7px;font-size:13px;font-weight:660;color:var(--glow)}
#ownAsk .text{background:none;box-shadow:none}
.now{display:block;margin-bottom:5px;font-size:16px;font-weight:660}
.addr{display:block;font-size:25px;font-weight:660;letter-spacing:-.01em;color:var(--glow);margin:4px 0}
.auto{font-size:14px;margin:10px 0 0}.auto button{min-height:44px;padding:10px 4px;margin:-12px 0;background:none;box-shadow:none;color:var(--text);font-weight:600;text-decoration:underline;text-underline-offset:3px}
.err{color:var(--bad);font-size:15px;margin:-4px 0 12px}
#qr canvas{display:block;margin:0 auto 12px;border-radius:14px;image-rendering:pixelated;width:232px;height:232px}
table{width:100%;border-collapse:collapse;font-size:15px}td{padding:9px 0;border-top:1px solid var(--line);vertical-align:top}td:first-child{padding-right:12px;white-space:nowrap}
@media(max-width:359px){.led{flex-wrap:wrap}.led span{order:-1;flex:1 0 100%}nav button svg{display:none}.sw{grid-template-columns:repeat(4,minmax(0,1fr))}.sw button{width:48px;margin:auto}}
@media(max-height:640px){canvas.owl{max-height:29vh}}
@media(max-height:500px) and (min-width:640px){.wrap{max-width:none;display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);gap:0 20px;align-items:start}.stage{margin:10px 0 0;height:calc(100vh - 86px);display:grid;align-items:center;border-radius:22px;border:1px solid rgba(255,255,255,.08)}canvas.owl{max-height:calc(100vh - 110px)}main{grid-column:2;padding-top:12px}}
@media(min-width:900px) and (min-height:501px){body::after{top:0;bottom:auto;height:90px;background:linear-gradient(0deg,transparent,var(--bg) 74%)}.wrap{max-width:1380px;display:grid;grid-template-columns:minmax(0,1fr) 456px;gap:0 36px;align-items:start;padding:24px 28px 40px}.stage{top:24px;margin:0;min-height:calc(100vh - 48px);padding:28px 12px;border-radius:26px;overflow:hidden;border:1px solid rgba(255,255,255,.09);display:grid;place-items:center}canvas.owl{max-height:calc(100vh - 110px)}main{grid-column:2;padding-top:72px}#tab-perform>.big{margin:0}#tab-design{padding-bottom:96px}nav{top:20px;bottom:auto;left:auto;right:max(28px,calc(50vw - 662px));width:456px;max-width:none;margin:0}#keep,#msg{left:auto;right:max(28px,calc(50vw - 662px));bottom:24px;width:456px;max-width:none;margin:0}.sheet{align-items:center}}
@media(min-width:900px) and (min-height:501px) and (hover:hover){#addTip,#addBtn{display:none}button:hover{filter:brightness(1.09)}}
</style>
</head>
<body>
<!--DEMO-->
<div class="wrap">
 <div class="stage">
  <div class="bar"><span id="link" role="status" data-t="wait">Connecting</span>)PAGE"
#if MIC
R"PAGE(<span id="ears" role="status" hidden data-t="mOn">Microphone is on</span>)PAGE"
#endif
R"PAGE(<button id="power" aria-pressed="false" data-a="light0" aria-label="Lights"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3v9M6.3 7a8 8 0 1 0 11.4 0"/></svg></button></div>
  <canvas class="owl" id="owl" width="663" height="438" role="img" data-a="prev" aria-label="Preview of the lamp and its light on the wall. Tap the light or an eye to pick its color."></canvas><i class="tap-ring" id="tapRing" aria-hidden="true"></i>
 </div>

 <main id="tab-perform" role="tabpanel">
  <div class="big"><label for="master" data-t="master">Brightness <output></output></label><input type="range" id="master" min="5" max="100"></div>
  <section class="tip" id="addTip" hidden>
   <div class="home"><img class="ico" src="/icon.png" alt=""><div><h2 data-t="addH">Keep the owl one tap away</h2><p data-t="addP">Put it on your home screen. No app store.</p></div></div>
   <ol id="addSteps"></ol>
   <button class="wide" id="addDone" data-t="addOk">Got it</button>
  </section>
  <h2 data-t="scenes">Scenes</h2>
  <div class="grid2" id="scenes"></div>
  <h2 data-t="moves">Moves</h2>
  <div class="grid4" id="moves"><button data-do="flap"><svg class="ico-s" viewBox="0 0 24 24" aria-hidden="true"><path d="M2.5 14.5c3-4.5 6.2-5.2 9.5-1.5 3.3-3.7 6.5-3 9.5 1.5"/></svg><span data-t="flap">Flap</span></button><button data-do="blink"><svg class="ico-s" viewBox="0 0 24 24" aria-hidden="true"><path d="M2.5 12c3.5-5 15.5-5 19 0-3.5 5-15.5 5-19 0z"/><circle cx="12" cy="12" r="2.4"/></svg><span data-t="blink">Blink</span></button><button data-do="wink"><svg class="ico-s" viewBox="0 0 24 24" aria-hidden="true"><path d="M3.5 12.5c1.5 2 4.5 2 6 0M13.5 12c1.6-2.4 5.4-2.4 7 0-1.6 2.4-5.4 2.4-7 0z"/><circle cx="17" cy="12" r="1.1" fill="currentColor"/></svg><span data-t="wink">Wink</span></button><button data-do="startle"><svg class="ico-s" viewBox="0 0 24 24" aria-hidden="true"><path d="M13 3L6 13.2h5.5L10.5 21 18 10.8h-5.5z"/></svg><span data-t="startle">Startle</span></button></div>
  <div class="row" style="margin-top:14px"><span id="showL" data-t="showL">Change scenes by itself</span><button class="switch" role="switch" id="show" aria-labelledby="showL"></button></div>
  <div class="slider" id="showBox"><label for="showSec" data-t="every">Every <output></output></label><input type="range" id="showSec" min="5" max="120" step="5"></div>
 </main>

 <main id="tab-design" role="tabpanel" hidden>
  <h2 style="margin-top:14px" data-t="color">Color</h2>
  <div class="pick" id="side"><button data-s="b" data-t="wings">Wings</button><button data-s="0" data-t="left">Left</button><button data-s="1" data-t="right">Right</button><button data-s="e" data-t="eyes">Eyes</button></div>
  <p id="rainbowNote" hidden data-t="rainN">Rainbow makes its own wing colors. Pick another movement to use yours.</p>
  <div class="sw" id="sw"></div>
  <div class="slider"><label for="hue" data-t="hue">Hue <output></output></label><input type="range" id="hue" min="0" max="359" style="--track:linear-gradient(90deg,red,#ff0,#0f0,#0ff,#00f,#f0f,red)"></div>
  <div class="slider"><label for="white" data-t="white">White <output></output></label><input type="range" id="white" min="0" max="100"></div>
  <div class="slider"><label for="light" data-t="light">Color brightness <output></output></label><input type="range" id="light" min="0" max="100"></div>
  <h2 data-t="move">Movement</h2>
  <div class="grid4" id="fx"></div>
  )PAGE"
#if MIC
R"PAGE(<section class="tip" id="micAsk" hidden><p data-t="mAsk">Beat and Level follow music. For that the owl needs its microphone, and it is off.</p><button class="wide" id="micYes" data-t="mYes">Turn the microphone on</button></section>
  <p id="micPrev" style="margin:12px 0 0" data-t="mPrev" hidden>The preview shows a sample beat. It cannot hear the room.</p>)PAGE"
#endif
R"PAGE(
  <div style="height:16px"></div>
  <div class="slider" id="speedBox"><label for="speed" data-t="speed">Speed <output></output></label><input type="range" id="speed" min="0" max="100"></div>
  <div class="slider" id="depthBox"><label for="depth" data-t="depth">Contrast <output></output></label><input type="range" id="depth" min="0" max="100"></div>
  <details id="single"><summary data-t="single">Color single lights</summary><div>
   <p data-t="singleP">Each wing has 7 lights. 1 raises the wing, 7 lays it flat. Pick one, then choose its color above.</p>
   <div class="pick" id="pair"></div>
   <div class="field"><label for="hex" data-t="hexL">Color code</label><input type="text" id="hex" maxlength="7" autocapitalize="characters" autocomplete="off" spellcheck="false"></div>
  </div></details>
  <details><summary data-t="bal">Balance and blinking</summary><div>
   <div class="slider"><label for="eb" data-t="eyes">Eyes <output></output></label><input type="range" id="eb" min="0" max="100"></div>
   <div class="slider"><label for="lb" data-t="wingL">Left wing <output></output></label><input type="range" id="lb" min="0" max="100"></div>
   <div class="slider"><label for="rb" data-t="wingR">Right wing <output></output></label><input type="range" id="rb" min="0" max="100"></div>
   <div class="row"><span id="blinkL" data-t="blinkL">Blink by itself</span><button class="switch" role="switch" id="blink" aria-labelledby="blinkL"></button></div>
   <div class="slider" id="blinkBox"><label for="blinkSec" data-t="about">About every <output></output></label><input type="range" id="blinkSec" min="3" max="60"></div>
  </div></details>
 </main>

 <main id="tab-setup" role="tabpanel" hidden>
  <h2 style="margin-top:14px">Wi-Fi</h2>
  <section class="tip" style="margin-top:0">
   <p id="netText"></p>
   <button class="wide" id="netBtn"></button>
   <button class="wide" id="ownBtn" style="margin-top:8px" data-t="useDir">Use it directly, without access to the home network</button>
   <div id="ownAsk" style="margin-top:12px" hidden><p role="alert" id="ownQ"></p><button id="ownYes" class="main wide" data-t="useYes">Yes, use it directly</button><button id="ownNo" class="text wide" data-t="cancel">Cancel</button></div>
  </section>
  <h2 data-t="share">Open it on another phone</h2>
  <p id="shareText"></p>
  <div id="qr" hidden><canvas width="1" height="1" data-a="qrA" aria-label="QR code"></canvas></div>
  <button id="qrBtn" class="wide" data-t="qrShow">Show the code</button>
  <button id="addBtn" class="wide" style="margin-top:8px" data-t="addBtn">Put the owl on the home screen</button>
  )PAGE"
#if MIC
R"PAGE(<section id="micBox" hidden><h2 data-t="mic">Microphone</h2>
   <div class="row"><span id="micL" data-t="mSw">Use the microphone</span><button class="switch" role="switch" id="micSw" aria-labelledby="micL"></button></div>
   <p data-t="mP1">Only for the movements Beat and Level. It listens only while one of them is showing, and then you see a red sign at the top.</p><p data-t="mP2">The owl turns the sound into loudness and beat and throws it away at once. Nothing is recorded, saved or sent.</p></section>)PAGE"
#endif
R"PAGE(
  <h2><label for="lang" data-t="lang">Language</label></h2>
  <select id="lang"></select>
  <p class="auto" hidden></p>
  <h2 data-t="more">More</h2>
  <details><summary data-t="noPh">Without a phone</summary><div>
   <p data-t="noPh1">Switch the power on, then within 3 seconds off and on again: next scene. Each quick repeat moves on.</p>
   <p id="btnNote" data-t="noPh2">Only if your owl has the extra button on pin 3. The BOOT button, through its hole in the back panel, does the same.</p>
   <table><tr><td data-t="b1">Button, 1 press</td><td data-t="b1t">Next scene</td></tr><tr><td data-t="b2">2 presses</td><td data-t="b2t">Wing flap</td></tr><tr><td data-t="b3">3 presses</td><td data-t="b3t">Lights on or off</td></tr><tr><td data-t="bH">Hold</td><td data-t="bHt">Brighter or dimmer</td></tr><tr><td data-t="b8">8 presses</td><td data-t="b8t">Reset all Wi-Fi settings</td></tr></table>
  </div></details>
  <details><summary data-t="own">The owl's own Wi-Fi</summary><div>
   <p data-t="own1">Used for the first start, when you use the owl directly, and when the home Wi-Fi is not there.</p>
   <p data-t="own2">If you change the name or password, the text on the back of the lamp is no longer right. 8 presses on the BOOT button, through its hole in the back panel, bring the old ones back.</p>
   <p id="passNote" hidden data-t="ownPw"><b>It still has its starting password.</b> Anyone who guesses it can control the lamp.</p>
   <div class="field"><label for="ssid" data-t="ssid">Name</label><input type="text" id="ssid" maxlength="31" autocapitalize="none" autocomplete="off" spellcheck="false"></div>
   <div class="field"><label for="pass" data-t="newPw">New password, at least 8 characters</label><input type="text" id="pass" maxlength="63" autocapitalize="none" autocomplete="off" spellcheck="false"></div>
   <button id="wifiSave" class="wide" data-t="wSave">Save and restart</button>
  </div></details>
  <details><summary data-t="first">First scenes</summary><div>
   <p data-t="firstP">Brings back the 8 scenes of a new owl. Wi-Fi and other settings stay.</p>
   <button id="firstBtn" class="wide" data-t="firstB">Bring back the 8 first scenes</button>
   <div id="firstAsk" hidden><p role="alert" data-t="firstQ"><b>All 8 scenes will be replaced, also the ones you made.</b> You cannot undo this.</p>
    <button id="firstYes" class="main wide" data-t="firstY">Yes, replace all 8</button><button id="firstNo" class="text wide" data-t="cancel">Cancel</button></div>
  </div></details>
  <details><summary data-t="power">Power limit</summary><div>
   <p data-t="powP">Only for weak USB adapters. If the owl flickers or restarts, choose a lower limit.</p>
   <p data-t="powN">Now: <span id="ma">0</span> mA.</p>
   <div class="field"><label for="limit" data-t="limit">Limit</label><select id="limit"><option value="500">500 mA</option><option value="1000">1000 mA</option><option value="1500">1500 mA</option><option value="2000">2000 mA</option><option value="0">No limit</option></select></div>
  </div></details>
  <details><summary data-t="test">Check the LEDs</summary><div>
   <p data-t="testP">Lights one pair at a time in white. Pair 1 should raise the wing, pair 7 should lay it flat, on the same side as in the preview. If not, use the switches below.</p>
   <div class="row led"><button id="tPrev" data-a="prevP" data-t="back" aria-label="Previous pair">Back</button><span id="tNow" data-t="tOff">Off</span><button id="tNext" data-a="nextP" aria-label="Next pair" data-t="next">Next</button></div>
   <button id="tStop" class="wide" style="margin-top:8px" hidden data-t="stop">Stop the check</button>
   <div class="row" style="margin-top:8px"><span id="swL" data-t="swLR">Swap left and right</span><button class="switch" role="switch" id="swapLR" aria-labelledby="swL"></button></div>
   <div class="row"><span id="suL" data-t="swUD">Swap up and down</span><button class="switch" role="switch" id="swapUD" aria-labelledby="suL"></button></div>
  </div></details>
 </main>
</div>

<div id="keep" hidden><span data-t="keep">Look changed</span><button class="main" id="keepBtn" data-t="keepB">Save as scene</button></div>
<div class="sheet" id="saveSheet" role="dialog" aria-modal="true" aria-labelledby="saveT" hidden><div>
 <h1 id="saveT" data-t="saveT">Save this look</h1>
 <div class="field"><label for="name" data-t="nameL">Name</label><input type="text" id="name" maxlength="16" autocomplete="off"></div>
 <div class="field"><label for="slot" data-t="slotL">In place of</label><select id="slot" aria-describedby="slotNote"></select></div>
 <p id="slotNote" role="status"></p>
 <button class="main wide" id="save" data-t="saveB">Save scene</button>
 <button class="text wide" id="saveNo" data-t="cancel">Cancel</button>
</div></div>
<div class="sheet" id="wifiSheet" role="dialog" aria-modal="true" data-a="wifiT" aria-label="Connect to Wi-Fi" hidden><div>
 <canvas class="mini" id="mini" width="663" height="300" aria-hidden="true"></canvas>
 <div id="step"></div>
 <p class="auto" hidden></p>
</div></div>
<div id="msg" role="status" hidden></div>
<nav><div role="tablist"><button role="tab" data-tab="perform"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3l2.1 5.9L20 11l-5.9 2.1L12 19l-2.1-5.9L4 11l5.9-2.1z"/></svg><span data-t="scenes">Scenes</span></button><button role="tab" data-tab="design"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3.5c0 0-6 6.7-6 11a6 6 0 0 0 12 0c0-4.3-6-11-6-11z"/><path d="M9.5 14.8a2.5 2.5 0 0 0 2.5 2.5"/></svg><span data-t="colors">Colors</span></button><button role="tab" data-tab="setup"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M4 8h8m4 0h4M4 16h4m4 0h8"/><circle cx="14" cy="8" r="2"/><circle cx="10" cy="16" r="2"/></svg><span data-t="setup">Settings</span></button></div></nav>

<script>
"use strict";
var $=function(i){return document.getElementById(i)},all=function(q){return Array.prototype.slice.call(document.querySelectorAll(q))};
// ---- languages ----
// English is the page itself: data-t="key" is a text, data-a="key" a hidden label. Texts that only the script shows stand in EN, {1} is filled in.
// A new language: add it to WORDS with all keys, nothing else. auto = the note for a language that no person has checked, [English] in it is a button.
// A typed scene name stays as it is. The first names n0 to n7 are translated only on the screen, the owl always gets the English ones.
var EN={name:"English",html:"en",
 on:"Connected",off:"No connection. Check the Wi-Fi.",noAns:"No answer from the lamp. Try again.",litOn:"Lights are on",litOff:"Lights are off",
 badP:"The Wi-Fi did not take this password. Check it and try again.",badN:"The owl could not reach {1}. Move it closer to the router, or pick another network.",typeN:"Type the name of your Wi-Fi",pw8:"A Wi-Fi password has at least 8 characters",short:"The password needs at least 8 characters",
 e1:"Name: 1 to 31 plain characters",e2:"Password: 8 to 63 plain characters",e3:"Name: 1 to 32 characters",e4:"name is too long",e5:"no scene",e6:"unknown action",e7:"colors: need 96 hex digits",e8:"colors: not hex",
 wayH:"How do you want to use the owl?",way1:"Over your home Wi-Fi",way1p:"Open it any time from any phone at home. Your phone stays online.",wayM:"Easier every day",way2:"Directly, without access to your home network",way2p:"No home password needed. Each time, first join the Wi-Fi <b>{1}</b> on your phone.",wayN:"You can change this later in Settings. Your Wi-Fi password is saved only in the owl.",
 dirH:"Done",dirP:"The owl stays on its own Wi-Fi.",dirS:"The owl stays on its own Wi-Fi for now. When {1} is there again, it goes back to it.",dirN:"Next time: join <b>{1}</b>, then open the page.",dirQ:"Page does not open? Turn off mobile data for a moment.",
 cnH:"Connect the owl to your home Wi-Fi",cnP:"You do this once. After that the owl opens like any web page.",look:"Looking for networks...",other:"Other network",none:"None found. Type the name",ghz:"Home not in the list? The owl only sees 2.4 GHz Wi-Fi.",signal:"signal {1} of 3",
 pwH:"Password for {1}",yourW:"Your Wi-Fi",pwL:"Wi-Fi password",see:"Show the password",conn:"Connect",
 joinH:"Connecting to {1}",joinP:"Watch the owl. <b>Two slow wing beats</b> mean it is connected. <b>Red eyes</b> mean it did not work.",joinL:"Your phone may lose the owl's Wi-Fi now. That is normal.",lostP:"Wing beats seen? Go back to your home Wi-Fi and open",
 okH:"The owl is on {1}",ok1:"Put your phone back on <b>{1}</b> and wait until it is connected",ok2:"Open this address in the browser",okIp:"If it does not open, try {1}.",okBtn:"Open the owl",
 netHome:"The owl is on <b>{1}</b>. Any phone on this Wi-Fi can open it at<span class=\"addr\">{2}.local</span>If a phone does not find that name, use {3}.",netOwn:"You use the owl directly, over its own Wi-Fi <b>{1}</b>.",leaveQ:"The owl leaves your home Wi-Fi and forgets its password. Then join <b>{1}</b> on your phone.",netChg:"Change Wi-Fi",netCon:"Connect to the home Wi-Fi",
 shHome:"On the same Wi-Fi, point the phone camera at this code. The page opens.",shOwn:"Point the phone camera at this code to join the owl's Wi-Fi. The page should open by itself.",qrHide:"Hide the code",wSaved:"Saved. The owl restarts and comes back in a moment.",wJoin:"Saved. Now join {1} with the new password.",
 addI:"<li>Tap <b>Share</b> in Safari</li><li>Tap <b>Add to Home Screen</b></li>",addA:"<li>Tap the <b>three dots</b> in Chrome</li><li>Tap <b>Add to Home screen</b></li>",addB:"<li>iPhone: <b>Share</b>, then <b>Add to Home Screen</b></li><li>Android: <b>three dots</b>, then <b>Add to Home screen</b></li>",
 fx0:"Steady",fx1:"Rainbow",fx2:"Flying",fx3:"Glide",fx4:"Breathe",fx5:"Embers",fx6:"Twinkle",fx7:"Aurora",
 n0:"Night owl",n1:"Flight",n2:"Glide",n3:"Snow owl",n4:"Embers",n5:"Aurora",n6:"Rainbow",n7:"Forest",
 c0:"Red",c1:"Orange",c2:"Amber",c3:"Warm white",c4:"Green",c5:"Mint",c6:"Ice blue",c7:"Blue",c8:"Violet",c9:"Pink",c10:"White",c11:"Dark",
 all:"All",both:"Both",eyeL:"Left",eyeR:"Right",lAll:"All lights",lN:"Light {1}",lUp:"Light {1}, wing raised",lFlat:"Light {1}, wing flat",hexBad:"Use six digits, like #FFB52E",
 repl:"{1} will be replaced.",latin:"Give the scene a name in Latin letters",saved:"Saved as {1}",firstOk:"The 8 first scenes are back",tL:"Left wing, pair {1}",tR:"Right wing, pair {1}",sec:"{1} s",ma:"{1} mA",noLim:"No limit")PAGE"
#if MIC
R"PAGE(,fx8:"Beat",fx9:"Level",mBtn:"The BOOT button, through its hole in the back panel:")PAGE"
#endif
R"PAGE(};
var WORDS={
ru:{name:"Русский",html:"ru",
 on:"Подключено",off:"Нет связи. Проверьте Wi-Fi.",noAns:"Филин не отвечает. Попробуйте ещё раз.",litOn:"Свет включён",litOff:"Свет выключен",
 badP:"Сеть Wi-Fi не приняла этот пароль. Проверьте его и попробуйте ещё раз.",badN:"Филин не смог подключиться к {1}. Поднесите его ближе к роутеру или выберите другую сеть.",typeN:"Введите имя вашей сети Wi-Fi",pw8:"В пароле Wi-Fi не меньше 8 символов",short:"В пароле должно быть не меньше 8 символов",
 e1:"Имя сети: от 1 до 31 символа, латинские буквы и цифры",e2:"Пароль: от 8 до 63 символов, латинские буквы и цифры",e3:"Имя сети: от 1 до 32 символов",e4:"Слишком длинное название",e5:"Нет такой сцены",e6:"Неизвестное действие",e7:"Цвета: нужно 96 шестнадцатеричных цифр",e8:"Цвета: неверный код",
 wayH:"Как вы хотите пользоваться филином?",way1:"Через домашний Wi-Fi",way1p:"Открывается в любое время с любого телефона дома. Интернет на телефоне остаётся.",wayM:"Удобнее каждый день",way2:"Напрямую, без доступа в домашнюю сеть",way2p:"Пароль от дома не нужен. Каждый раз сначала подключайте телефон к Wi-Fi <b>{1}</b>.",wayN:"Это можно изменить позже в настройках. Пароль от Wi-Fi хранится только в самом филине.",
 dirH:"Готово",dirP:"Филин остаётся в своём Wi-Fi.",dirS:"Филин пока остаётся в своём Wi-Fi. Когда сеть {1} снова появится, он вернётся в неё.",dirN:"В следующий раз подключитесь к <b>{1}</b> и откройте страницу.",dirQ:"Не открывается? Ненадолго выключите мобильный интернет.",
 cnH:"Подключите филина к домашнему Wi-Fi",cnP:"Это нужно сделать один раз. Потом филин открывается как обычная страница.",look:"Ищу сети...",other:"Другая сеть",none:"Ничего не найдено. Ввести имя",ghz:"Вашей сети нет в списке? Филин видит только Wi-Fi на 2,4 ГГц.",signal:"сигнал {1} из 3",
 pwH:"Пароль для {1}",yourW:"Ваш Wi-Fi",pwL:"Пароль Wi-Fi",see:"Показать пароль",conn:"Подключить",
 joinH:"Подключение к {1}",joinP:"Смотрите на филина. <b>Два медленных взмаха крыльев</b>: он подключился. <b>Красные глаза</b>: не получилось.",joinL:"Телефон может сейчас отключиться от Wi-Fi филина. Так и должно быть.",lostP:"Видели взмахи крыльев? Вернитесь в домашний Wi-Fi и откройте",
 okH:"Филин в сети {1}",ok1:"Верните телефон в сеть <b>{1}</b> и подождите, пока он подключится",ok2:"Откройте этот адрес в браузере",okIp:"Если не открывается, попробуйте {1}.",okBtn:"Открыть страницу филина",
 netHome:"Филин в сети <b>{1}</b>. Любой телефон в этой сети Wi-Fi может открыть его по адресу<span class=\"addr\">{2}.local</span>Если телефон не находит это имя, откройте {3}.",netOwn:"Вы управляете филином напрямую, через его Wi-Fi <b>{1}</b>.",useDir:"Напрямую, без доступа в домашнюю сеть",useYes:"Да, напрямую",leaveQ:"Филин выйдет из домашней сети и забудет её пароль. Затем подключите телефон к <b>{1}</b>.",netChg:"Сменить Wi-Fi",netCon:"Подключить к домашнему Wi-Fi",
 shHome:"В той же сети Wi-Fi отсканируйте этот QR-код камерой телефона. Страница откроется.",shOwn:"Отсканируйте этот QR-код камерой телефона, чтобы войти в Wi-Fi филина. Страница должна открыться сама.",qrHide:"Скрыть QR-код",wSaved:"Сохранено. Филин перезапустится и скоро снова будет на связи.",wJoin:"Сохранено. Теперь подключитесь к {1} с новым паролем.",
 addI:"<li>Нажмите <b>«Поделиться»</b> в Safari</li><li>Выберите <b>«На экран „Домой“»</b></li>",addA:"<li>Нажмите <b>три точки</b> в Chrome</li><li>Выберите <b>«Добавить на главный экран»</b></li>",addB:"<li>iPhone: <b>«Поделиться»</b>, затем <b>«На экран „Домой“»</b></li><li>Android: <b>три точки</b>, затем <b>«Добавить на главный экран»</b></li>",
 fx0:"Ровно",fx1:"Радуга",fx2:"Полёт",fx3:"Парение",fx4:"Дыхание",fx5:"Угли",fx6:"Искры",fx7:"Сияние",
 n0:"Ночной филин",n1:"Полёт",n2:"Парение",n3:"Белая сова",n4:"Угли",n5:"Сияние",n6:"Радуга",n7:"Лес",
 c0:"Красный",c1:"Оранжевый",c2:"Янтарный",c3:"Тёплый белый",c4:"Зелёный",c5:"Мятный",c6:"Ледяной голубой",c7:"Синий",c8:"Фиолетовый",c9:"Розовый",c10:"Белый",c11:"Без света",
 all:"Все",both:"Оба",eyeL:"Левый",eyeR:"Правый",lAll:"Все огни",lN:"Огонь {1}",lUp:"Огонь {1}, крыло поднято",lFlat:"Огонь {1}, крыло расправлено ровно",hexBad:"Нужно шесть знаков, например #FFB52E",
 repl:"Сцена «{1}» будет заменена.",latin:"Назовите сцену латинскими буквами",saved:"Сохранено: {1}",firstOk:"8 начальных сцен снова на месте",tL:"Левое крыло, пара {1}",tR:"Правое крыло, пара {1}",sec:"{1} с",ma:"{1} мА",noLim:"Без предела",
 wait:"Подключение",prev:"Предпросмотр: филин и его свет на стене. Нажмите на свет или на глаз, чтобы выбрать цвет.",light0:"Свет",
 master:"Яркость",addH:"Филин всегда под рукой",addP:"Добавьте его на главный экран. Магазин приложений не нужен.",addOk:"Понятно",
 scenes:"Сцены",moves:"Действия",flap:"Взмахнуть",blink:"Моргнуть",wink:"Подмигнуть",startle:"Вздрогнуть",showL:"Менять сцены автоматически",every:"Каждые",
 color:"Цвет",colors:"Цвета",wings:"Крылья",left:"Левое",right:"Правое",eyes:"Глаза",rainN:"«Радуга» сама выбирает цвета крыльев. Чтобы вернуть свои, выберите другое движение.",hue:"Оттенок",white:"Белый",light:"Яркость цвета",
 move:"Движение",speed:"Скорость",depth:"Контраст",single:"Цвет отдельных огней",singleP:"В каждом крыле 7 огней. 1 поднимает крыло, 7 расправляет его ровно. Выберите один, затем его цвет выше.",hexL:"Код цвета",
 bal:"Баланс и моргание",wingL:"Левое крыло",wingR:"Правое крыло",blinkL:"Моргать автоматически",about:"Примерно каждые",
 share:"Открыть на другом телефоне",qrShow:"Показать QR-код",addBtn:"Добавить филина на главный экран",lang:"Язык",more:"Ещё",
 noPh:"Без телефона",noPh1:"Включите питание, затем в течение 3 секунд выключите и включите снова: следующая сцена. Каждый быстрый повтор листает дальше.",noPh2:"Только если у вашего филина есть дополнительная кнопка на пине 3. Кнопка BOOT, через её отверстие в задней панели, делает то же самое.",
 b1:"Кнопка, 1 нажатие",b1t:"Следующая сцена",b2:"2 нажатия",b2t:"Взмах крыльев",b3:"3 нажатия",b3t:"Включить или выключить свет",bH:"Удерживать",bHt:"Ярче или темнее",b8:"8 нажатий",b8t:"Сбросить все настройки Wi-Fi",
 own:"Собственный Wi-Fi филина",own1:"Нужен для первого запуска, для управления напрямую и когда домашней сети нет.",own2:"Если изменить имя или пароль, надпись на спине филина станет неверной. 8 нажатий на кнопку BOOT, через её отверстие в задней панели, вернут старые.",ownPw:"<b>Пароль всё ещё начальный.</b> Кто его угадает, сможет управлять филином.",ssid:"Имя сети",newPw:"Новый пароль, не меньше 8 символов",wSave:"Сохранить и перезапустить",
 first:"Начальные сцены",firstP:"Возвращает 8 сцен нового филина. Wi-Fi и другие настройки сохранятся.",firstB:"Вернуть 8 начальных сцен",firstQ:"<b>Все 8 сцен будут заменены, и ваши тоже.</b> Отменить это нельзя.",firstY:"Да, заменить все 8",cancel:"Отмена",
 power:"Предел мощности",powP:"Только для слабых блоков питания USB. Если филин мигает или перезапускается, выберите предел пониже.",powN:"Сейчас: <span id=\"ma\">0</span> мА.",limit:"Предел",
 test:"Проверка светодиодов",testP:"Включает по одной паре белым светом. Пара 1 должна поднять крыло, пара 7 расправить его ровно, на той же стороне, что и в предпросмотре. Если нет, используйте переключатели ниже.",prevP:"Предыдущая пара",back:"Назад",tOff:"Выключено",nextP:"Следующая пара",next:"Дальше",stop:"Остановить проверку",swLR:"Поменять местами лево и право",swUD:"Поменять местами верх и низ",
 keep:"Вид изменён",keepB:"Сохранить сцену",saveT:"Сохраните этот вид",nameL:"Название",slotL:"Вместо сцены",saveB:"Сохранить",wifiT:"Подключение к Wi-Fi",setup:"Настройки",qrA:"QR-код")PAGE"
#if MIC
R"PAGE(,
 fx8:"Ритм",fx9:"Уровень",mOn:"Микрофон вкл.",mic:"Микрофон",mSw:"Использовать микрофон",mP1:"Нужен только для движений «Ритм» и «Уровень». Он слушает, только пока включено одно из них, и тогда вверху виден красный знак.",mP2:"Филин превращает звук в громкость и ритм и сразу его забывает. Ничего не записывается, не сохраняется и не отправляется.",mAsk:"«Ритм» и «Уровень» следуют за музыкой. Для этого филину нужен микрофон, а он выключен.",mYes:"Включить микрофон",mPrev:"Предпросмотр показывает пример ритма. Комнату он не слышит.",mBtn:"Кнопка BOOT, через её отверстие в задней панели:")PAGE"
#endif
R"PAGE(},
zh:{name:"中文",html:"zh-Hans",auto:"本页为自动翻译，未经人工校对。如果内容有误或看不懂，请切换到 [English]。",
 on:"已连接",off:"没有连接，请检查 Wi-Fi。",noAns:"猫头鹰没有回应，请再试一次。",litOn:"灯已打开",litOff:"灯已关闭",
 badP:"Wi-Fi 没有接受这个密码。请检查后再试一次。",badN:"猫头鹰连不上 {1}。请把它放得离路由器近一些，或选择其他网络。",typeN:"请输入 Wi-Fi 的名称",pw8:"Wi-Fi 密码至少有 8 个字符",short:"密码至少需要 8 个字符",
 e1:"名称：1 到 31 个英文字母、数字或符号",e2:"密码：8 到 63 个英文字母、数字或符号",e3:"名称：1 到 32 个字符",e4:"名称太长",e5:"没有这个场景",e6:"未知操作",e7:"颜色：需要 96 位十六进制数字",e8:"颜色：代码不正确",
 wayH:"你想怎样使用猫头鹰？",way1:"通过家里的 Wi-Fi",way1p:"家里的任何手机随时都能打开，手机不会断网。",wayM:"日常使用更方便",way2:"直接使用，不接入家里的网络",way2p:"不需要家里的密码。每次先让手机连接 Wi-Fi <b>{1}</b>。",wayN:"以后可以在设置中更改。Wi-Fi 密码只保存在猫头鹰里。",
 dirH:"完成",dirP:"猫头鹰会一直使用它自己的 Wi-Fi。",dirS:"猫头鹰暂时使用它自己的 Wi-Fi。等 {1} 恢复后，它会重新连接过去。",dirN:"下次先连接 <b>{1}</b>，再打开页面。",dirQ:"页面打不开？请暂时关闭移动数据。",
 cnH:"把猫头鹰连接到家里的 Wi-Fi",cnP:"只需要做一次。以后打开猫头鹰就像打开普通网页一样。",look:"正在查找网络……",other:"其他网络",none:"没有找到，手动输入名称",ghz:"列表里没有你家的网络？猫头鹰只能看到 2.4 GHz 的 Wi-Fi。",signal:"信号强度 {1}，最高 3",
 pwH:"{1} 的密码",yourW:"你的 Wi-Fi",pwL:"Wi-Fi 密码",see:"显示密码",conn:"连接",
 joinH:"正在连接 {1}",joinP:"请看猫头鹰。<b>翅膀慢慢扇动两次</b>表示连接成功。<b>眼睛变红</b>表示没有成功。",joinL:"手机现在可能会断开猫头鹰的 Wi-Fi，这是正常的。",lostP:"看到翅膀扇动了吗？请回到家里的 Wi-Fi，然后打开",
 okH:"猫头鹰已连接到 {1}",ok1:"让手机重新连接 <b>{1}</b>，并等到连接成功",ok2:"在浏览器中打开这个地址",okIp:"如果打不开，请试试 {1}。",okBtn:"打开猫头鹰的页面",
 netHome:"猫头鹰已连接到 <b>{1}</b>。连着这个 Wi-Fi 的手机都可以打开<span class=\"addr\">{2}.local</span>如果手机找不到这个名字，请用 {3}。",netOwn:"你正在通过猫头鹰自己的 Wi-Fi <b>{1}</b> 直接使用它。",useDir:"直接使用，不接入家里的网络",useYes:"是的，直接使用",leaveQ:"猫头鹰会断开家里的 Wi-Fi，并忘记它的密码。然后请让手机连接 <b>{1}</b>。",netChg:"更换 Wi-Fi",netCon:"连接家里的 Wi-Fi",
 shHome:"连上同一个 Wi-Fi，用手机相机扫这个二维码，页面就会打开。",shOwn:"用手机相机扫这个二维码，加入猫头鹰的 Wi-Fi。页面会自动打开。",qrHide:"隐藏二维码",wSaved:"已保存。猫头鹰会重启，稍后恢复连接。",wJoin:"已保存。现在请用新密码连接 {1}。",
 addI:"<li>在 Safari 中点<b>共享</b></li><li>点<b>添加到主屏幕</b></li>",addA:"<li>在 Chrome 中点<b>三个点</b></li><li>点<b>添加到主屏幕</b></li>",addB:"<li>iPhone：<b>共享</b>，然后<b>添加到主屏幕</b></li><li>Android：<b>三个点</b>，然后<b>添加到主屏幕</b></li>",
 fx0:"常亮",fx1:"彩虹",fx2:"飞行",fx3:"滑翔",fx4:"呼吸",fx5:"余烬",fx6:"闪烁",fx7:"极光",
 n0:"夜晚的猫头鹰",n1:"飞行",n2:"滑翔",n3:"雪鸮",n4:"余烬",n5:"极光",n6:"彩虹",n7:"森林",
 c0:"红色",c1:"橙色",c2:"琥珀色",c3:"暖白色",c4:"绿色",c5:"薄荷绿",c6:"冰蓝色",c7:"蓝色",c8:"紫色",c9:"粉色",c10:"白色",c11:"不亮",
 all:"全部",both:"两只",eyeL:"左眼",eyeR:"右眼",lAll:"全部灯",lN:"灯 {1}",lUp:"灯 {1}，翅膀抬起",lFlat:"灯 {1}，翅膀放平",hexBad:"请输入六位代码，例如 #FFB52E",
 repl:"“{1}”将被替换。",latin:"请用英文字母给场景取名",saved:"已保存为“{1}”",firstOk:"8 个初始场景已恢复",tL:"左翅膀，第 {1} 对",tR:"右翅膀，第 {1} 对",sec:"{1} 秒",ma:"{1} mA",noLim:"不限制",
 wait:"正在连接",prev:"预览：猫头鹰和它照在墙上的光。点光或眼睛可以选择颜色。",light0:"灯",
 master:"亮度",addH:"一点就能打开猫头鹰",addP:"把它放到主屏幕，不需要应用商店。",addOk:"知道了",
 scenes:"场景",moves:"动作",flap:"扇翅膀",blink:"眨眼",wink:"眨一只眼",startle:"受惊",showL:"自动切换场景",every:"间隔",
 color:"颜色",colors:"颜色",wings:"翅膀",left:"左",right:"右",eyes:"眼睛",rainN:"“彩虹”会自己决定翅膀的颜色。想用自己的颜色，请选择其他效果。",hue:"色相",white:"白色",light:"颜色亮度",
 move:"效果",speed:"速度",depth:"对比度",single:"单独设置每个灯的颜色",singleP:"每只翅膀有 7 个灯。1 让翅膀抬起，7 让翅膀放平。先选一个灯，再在上面选颜色。",hexL:"颜色代码",
 bal:"平衡和眨眼",wingL:"左翅膀",wingR:"右翅膀",blinkL:"自动眨眼",about:"大约间隔",
 share:"在另一部手机上打开",qrShow:"显示二维码",addBtn:"把猫头鹰放到主屏幕",lang:"语言",more:"更多",
 noPh:"不用手机",noPh1:"接通电源，然后在 3 秒内断开再接通：切换到下一个场景。快速重复可以继续往后切换。",noPh2:"仅当你的猫头鹰在引脚 3 上装了额外的按钮时才有。BOOT 按钮（通过背板上的小孔按）功能相同。",
 b1:"按钮，按 1 次",b1t:"下一个场景",b2:"按 2 次",b2t:"扇翅膀",b3:"按 3 次",b3t:"开灯或关灯",bH:"按住",bHt:"变亮或变暗",b8:"按 8 次",b8t:"重置所有 Wi-Fi 设置",
 own:"猫头鹰自己的 Wi-Fi",own1:"用于第一次启动、直接使用，以及家里的 Wi-Fi 不可用的时候。",own2:"如果更改名称或密码，猫头鹰背面印的文字就不对了。通过背板上的小孔按 BOOT 按钮 8 次，可以恢复原来的名称和密码。",ownPw:"<b>现在用的还是初始密码。</b>猜到密码的人都能控制这盏灯。",ssid:"名称",newPw:"新密码，至少 8 个字符",wSave:"保存并重启",
 first:"初始场景",firstP:"恢复新猫头鹰的 8 个场景。Wi-Fi 和其他设置不变。",firstB:"恢复 8 个初始场景",firstQ:"<b>全部 8 个场景都会被替换，包括你自己做的。</b>这个操作无法撤销。",firstY:"是的，替换全部 8 个",cancel:"取消",
 power:"功率上限",powP:"只用于功率较小的 USB 电源适配器。如果猫头鹰闪烁或重启，请选择更低的上限。",powN:"现在：<span id=\"ma\">0</span> mA。",limit:"上限",
 test:"检查 LED",testP:"每次用白光点亮一对灯。第 1 对应该让翅膀抬起，第 7 对应该让翅膀放平，并且和预览在同一侧。如果不是，请使用下面的开关。",prevP:"上一对",back:"返回",tOff:"关闭",nextP:"下一对",next:"下一个",stop:"停止检查",swLR:"左右对调",swUD:"上下对调",
 keep:"外观已更改",keepB:"保存为场景",saveT:"保存这个外观",nameL:"名称",slotL:"替换哪个场景",saveB:"保存场景",wifiT:"连接 Wi-Fi",setup:"设置",qrA:"二维码")PAGE"
#if MIC
R"PAGE(,
 fx8:"节拍",fx9:"音量",mOn:"麦克风已打开",mic:"麦克风",mSw:"使用麦克风",mP1:"只用于“节拍”和“音量”这两种效果。只有正在显示其中一种时才会听，这时页面上方会出现红色标志。",mP2:"猫头鹰把声音变成音量和节拍，然后立刻丢弃。不录音，不保存，也不发送。",mAsk:"“节拍”和“音量”会跟随音乐，需要用到猫头鹰的麦克风，而麦克风现在是关闭的。",mYes:"打开麦克风",mPrev:"预览显示的是示例节拍，它听不到房间里的声音。",mBtn:"BOOT 按钮（通过背板上的小孔按）：")PAGE"
#endif
R"PAGE(}};
function kept(k,v){try{if(v===undefined)return localStorage.getItem(k);localStorage.setItem(k,v)}catch(e){return null}}
function label(e){return e.lastElementChild&&e.lastElementChild.tagName==="OUTPUT"}   // a slider: only the text before its number
all("[data-t]").forEach(function(e){EN[e.dataset.t]=label(e)?e.firstChild.data.trim():e.innerHTML});
all("[data-a]").forEach(function(e){EN[e.dataset.a]=e.getAttribute("aria-label")});
var lang=kept("lang")||(navigator.language||"en").slice(0,2).toLowerCase();if(!WORDS[lang])lang="en";
function tr(k,a,b,c){var s=WORDS[lang]&&WORDS[lang][k]||EN[k];return s.replace(/\{(\d)\}/g,function(_,n){return [a,b,c][n-1]})}
function told(m){for(var i=1;i<9;i++)if(EN["e"+i]===m)return tr("e"+i);return m}                    // an error the owl has sent
function sceneName(s){for(var i=0;i<8;i++)if(EN["n"+i]===s)return tr("n"+i);return s}
function speak(k,keep){
 lang=k==="en"||WORDS[k]?k:"en";if(keep)kept("lang",lang);document.documentElement.lang=tr("html");$("lang").value=lang;
 all("[data-t]").forEach(function(e){var s=tr(e.dataset.t);if(label(e))e.firstChild.data=s+" ";else e.innerHTML=s});
 all("[data-a]").forEach(function(e){e.setAttribute("aria-label",tr(e.dataset.a))});
 var w=lang!=="en"&&WORDS[lang].auto;all(".auto").forEach(function(e){e.hidden=!w;e.innerHTML="";if(!w)return;
  var b=document.createElement("button");b.type="button";b.lang="en";b.textContent="English";b.onclick=function(){speak("en",true)};e.append(w.split("[English]")[0],b,w.split("[English]")[1])});
 relabel()}
["en"].concat(Object.keys(WORDS)).forEach(function(k){var o=new Option((WORDS[k]||EN).name,k);o.lang=(WORDS[k]||EN).html;$("lang").add(o)});
$("lang").onchange=function(){speak(this.value,true)};

var FXN=8)PAGE"
#if MIC
R"PAGE(+2)PAGE"
#endif
R"PAGE(,st=null,wing=[[],[]],eye=[],sel={s:"b",p:-1},tab="perform",test=-1,hold=0,touched=false;

// ---- effects: same math as effects.h ----
// these are for tuning, the same as at the top of effects.h
var GAIN=[1.61,1.34,1.12,1,1.07,1.27,1.58],BOOST=1.3,FLIGHT=11,GLIDE=12,EMBERS=340,TWINKLE=1600,EMBERS_TOP=1.75,FLAP=740,FLAP_FADE=280,SHOCK_IN=95,SHOCK_HOLD=680,SHOCK_OUT=440;
var PI=Math.PI,SPOT=.625;
function clamp01(x){return Math.max(0,Math.min(1,x))}
function smooth(x){return x*x*(3-2*x)}
function cyc(t,p){return (t%p)/p}
function hash(a,b){var h=(Math.imul(a,374761393)+Math.imul(b,668265263))|0;h=Math.imul(h^(h>>>13),1274126177);return ((h^(h>>>16))&65535)/65535}
function noise(t,p,s){var i=Math.floor(t/p),f=smooth((t%p)/p);return hash(i,s)*(1-f)+hash(i+1,s)*f}
function noise2(t,n,s){var m=Math.pow(2,32-n),p=1<<n,i=t>>>n,f=smooth((t&(p-1))/p);return hash(i,s)*(1-f)+hash((i+1)%m,s)*f}
function gained(c,g){var x=Math.max(c[0],c[1],c[2])*g;if(x>255)g*=255/x;return [c[0]*g,c[1]*g,c[2]*g]}
function scaled(c,k){k=Math.max(0,Math.min(1,k));return [c[0]*k,c[1]*k,c[2]*k]}
function mix(a,b,k){k=Math.max(0,Math.min(1,k));return [a[0]+(b[0]-a[0])*k,a[1]+(b[1]-a[1])*k,a[2]+(b[2]-a[2])*k]}
function hsv(h,s,v){h=(h-Math.floor(h))*6;var c=v*s,x=c*(1-Math.abs(h%2-1)),m=v-c,r=h<1?[c,x,0]:h<2?[x,c,0]:h<3?[0,c,x]:h<4?[0,x,c]:h<5?[x,0,c]:[c,0,x];return r.map(function(q){return (q+m)*255})}
function toHsv(c){var r=c[0]/255,g=c[1]/255,b=c[2]/255,x=Math.max(r,g,b),k=x-Math.min(r,g,b),h=0;if(k>=.001)h=x===r?(g-b)/k:x===g?2+(b-r)/k:4+(r-g)/k;return [((h/6)%1+1)%1,x?k/x:0,x]}
function hueShift(c,d){var q=toHsv(c);return q[1]*q[2]<.001?c:hsv(q[0]+d,q[1],q[2])}
function bell(d,n){var u=1-Math.abs(d)*n;return u>0?smooth(u):0}
function spot(q,n){var o=[],a=0,b=0,p;q=Math.max(0,Math.min(6,q));for(p=0;p<7;p++){a+=o[p]=bell(p-q,n);b+=bell(p,n)}return o.map(function(v){return Math.min(1,v*b/a)})}
function fastness(v){return smooth(clamp01((v-45)/33))}
function narrow(f){return SPOT-(SPOT-.19)*f}
// Flight
var BEATS=262144*FLIGHT;
function beatAt(t){var n=(t&16383)*FLIGHT;return [(t>>>14)*FLIGHT+(n>>>14),(n&16383)/16384]}
function gliding(b){var h=hash(b>>>2,17);return (b&3)===3?h<.64:(b&3)===2&&h>=.64&&hash(b>>>2,29)<.72}
function beatTop(b,f){return gliding(b)?1.95+.4*hash(b,41):.16+.44*hash(b,43)+1.05*f}
function flightPos(t,w,f){
 var q=beatAt(t),b=q[0],s=w?1:-1,x=q[1]+(noise2(t,12,53)-.5)*.022*s;if(x<0){x+=1;b=(b+BEATS-1)%BEATS}else if(x>=1){x-=1;b=(b+1)%BEATS}
 var from=beatTop(b,f),to=beatTop((b+1)%BEATS,f),k=.27*(noise2(t,12,61)-.5)*s*(1-.5*f);
 if(gliding(b))return from+(to-from)*smooth(x)+.32*Math.sin(PI*x)*(hash(b,47)-.3)+k;
 var low=(gliding((b+BEATS-1)%BEATS)?5.75+.25*hash(b,59):5.2+.78*hash(b,59))-1.15*f,down=.31+.05*hash(b,67),up=down+.08;
 if(x<down){x/=down;return from+(low-from)*smooth(x*(.4+.6*x))+k}
 return x<up?low+.07*Math.sin(PI*(x-down)/.08)+k:low+(to-low)*smooth((x-up)/(1-up))+k}
function glidePos(t,w){return Math.max(.3,Math.min(5.4,2.35+.64*(noise2(t,GLIDE,15)-.5)+.5*(noise2(t,GLIDE+1,27)-.5)+.64*(noise2(t,GLIDE,67)-.5)*(w?1:-1)+.26*(noise2(t,GLIDE-1,71+w*13)-.5)))}
// the moves, age in ms
function flapPos(a,w){var x=cyc(a+(w?16:0),FLAP);if(x<.34){x/=.34;return .18+5.64*smooth(x*(.4+.6*x))}return x<.42?5.82+.08*Math.sin(PI*(x-.34)/.08):5.82-5.64*smooth((x-.42)/.58)}
function shockGlint(k){return .48*k*k}
function shockPos(a,w,k){return 2.3-2.05*k+(a>120&&a<660?.22*smooth(clamp01((a-120)/90))*smooth(clamp01((660-a)/140))*Math.sin(2*PI*((a-120)/540*1.4+(w?.12:0))):0)}
function shockLid(a){return a<=440||a>=660?1:a<530?1-.85*smooth((a-440)/90):a<560?.15:.15+.85*smooth((a-560)/100)}
function rate(k){var r=.25*Math.pow(16,k.speed/100);return k.fx===5?Math.min(r,EMBERS_TOP):r}
function lvl(p){return p*p/1e4}
function masterLvl(p){return .02+.98*lvl(p)}
)PAGE"
#if MIC
R"PAGE(
var music={on:0,beat:0,level:0,hit:false};
function beatStep(m,beat,ms){if(beat)m.hit=true;if(m.hit){m.beat+=ms/90;if(m.beat>=1){m.beat=1;m.hit=false}}else m.beat=clamp01(m.beat-ms/380)}
function musicLights(fx,m){return spot(fx===8?6*smooth(m.beat):6*(1-m.level),SPOT).map(function(v){return 1+(v-1)*m.on})}
)PAGE"
#endif
R"PAGE(
function breath(t){var s=Math.sin(PI*cyc(t,4000));return s*s}
function fxLight(k,c,w,p,t){                              // every light has its own life
 var lv,d=k.depth/100,seed=w*7+p+1;
 switch(k.fx){
 case 1:return hsv(cyc(t,4000)+(6-p)/7,1,1);
 case 5:lv=1-d*(.75-.75*noise(t,EMBERS,seed)*(.6+.4*noise(t,900,seed+50)));return [c[0]*lv,c[1]*lv*lv,c[2]*lv*lv];
 case 6:t+=seed*397;lv=hash(Math.floor(t/TWINKLE),seed)<.4?Math.sin(PI*cyc(t,TWINKLE)):0;return mix(scaled(c,1-.85*d),[255,255,255],lv*lv*.8);
 case 7:return scaled(hueShift(c,(noise(t+p*500,1900,11+w)-.5)*.3),1-d*(.85-.85*noise(t+p*350,1300,23+w)))}
 return c}
function fxWing(k,cs,w,t){                                // the 7 lights of a wing
 var l,f=fastness(k.speed),d=k.depth/100;
 if(k.fx===2)l=spot(flightPos(t,w,f),narrow(f));
 else if(k.fx===3)l=spot(glidePos(t,w),narrow(f));
 else if(k.fx===4){l=breath(t);l=[l,l,l,l,l,l,l]}
 )PAGE"
#if MIC
R"PAGE(else if(k.fx>7)l=musicLights(k.fx,music);)PAGE"
#endif
R"PAGE(
 return cs.map(function(c,p){return l?scaled(c,1-d*(1-l[p])):fxLight(k,c,w,p,t)})}
function gain(k,p){return GAIN[p]*(k.fx===2||k.fx===3?BOOST:1)}
function fxEye(k,c,e,t){
 var lv,s=e?1:-1,q;
 if(k.fx===2){q=beatAt(t);if(gliding(q[0]))lv=.8+(.1+.08*(noise2(t,12,61)-.5)*s)*Math.sin(PI*q[1]);else{lv=q[1]<.55?Math.sin(PI*q[1]/.55):0;lv=.8+.2*lv*lv}}
 else if(k.fx===3)lv=.82+.1*noise2(t,GLIDE,83)+.08*(noise2(t,GLIDE,67)-.5)*s;
 else if(k.fx===4)lv=.35+.65*breath(t);
 else return c;
 return scaled(c,1-k.depth/100*(1-lv))}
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
cv.onclick=function(ev){if(!st||!ready)return;var b=cv.getBoundingClientRect(),o=cv.parentNode.getBoundingClientRect(),r=$("tapRing");r.style.left=ev.clientX-o.left+"px";r.style.top=ev.clientY-o.top+"px";r.classList.add("on");setTimeout(function(){r.classList.remove("on")},240);
 var k=Math.min(b.width/663,b.height/438),x=(ev.clientX-b.left-(b.width-663*k)/2)/k,y=(ev.clientY-b.top-(b.height-438*k)/2)/k;
 for(var e=0;e<2;e++)if(Math.abs(x-EYE[e][0])<16&&Math.abs(y-EYE[e][1])<18){go("design");return pick("e",e)}
 var w=x<331.5?0:1,best=0,bp=-1,mx=Math.floor((w?663-x:x)/3),my=Math.floor(y/3);
 for(var p=0;p<7;p++){var sum=0;for(var i=0;i<cell[p].length;i++){var q=cell[p][i],X=q%MW,Y=(q-X)/MW;if(Math.abs(X-mx)<=2&&Math.abs(Y-my)<=2)sum+=amt[p][i]}if(sum>best){best=sum;bp=p}}
 if(bp>=0){go("design");pick(String(w),bp)}};
)PAGE"
#if MIC
R"PAGE(
// the preview cannot hear: a sample, 100 beats a minute
var beatT=0;
function sample(dt){beatT+=dt;var hit=beatT>=600;if(hit)beatT-=600;beatStep(music,hit,dt);music.level=.2+.7*Math.exp(-beatT/260);music.on=clamp01(music.on+(st.mic?dt/500:-dt/4000))}
)PAGE"
#endif
R"PAGE(
var T=0,last=0,blinkAt=[-1e9,-1e9],flapAt=-1e9,flapMix=0,shockAt=-1e9,shockMix=0,showAt=-1e9,nextB=0,seenL=null,seenE=null,oldL,oldE,fadeAt=-1e9,live=-1,liveAt=0;
var calm=matchMedia("(prefers-reduced-motion:reduce)");     // then only the preview of the lamp itself moves
function draw(now){
 requestAnimationFrame(draw);
 if(!st||!ready||now-last<30)return;var dt=Math.min(100,now-last);last=now;
 T+=dt*rate(st);
)PAGE"
#if MIC
R"PAGE( sample(dt);
)PAGE"
#endif
R"PAGE( flapMix=clamp01(flapMix+(now-flapAt<3*FLAP-FLAP_FADE?dt:-dt)/FLAP_FADE);shockMix=clamp01(shockMix+(now-shockAt<SHOCK_HOLD?dt/SHOCK_IN:-dt/SHOCK_OUT));
 if(st.blink&&now>nextB){if(nextB)blinkAt=[now,now];nextB=now+st.blinkSec*(600+Math.random()*900)}
 var M=masterLvl(st.master),fl=smooth(flapMix),sh=smooth(shockMix),gl=shockGlint(sh),t=Math.floor(T),L=[],E=[],only=now-showAt<900&&tab==="design"?targets():null;
 for(var w=0;w<2;w++){
  var lit=st.on&&test<0&&!only,cs=lit&&fxWing(st,wing[w],w,t),fp=lit&&fl&&spot(flapPos(now-flapAt,w),SPOT),sp=lit&&sh&&spot(shockPos(now-shockAt,w,sh),.45);
  for(var p=0;p<7;p++){
   var c=[0,0,0],own;
   if(test>=0)c=w===Math.floor(test/7)&&p===test%7?[200,200,200]:c;
   else if(only){if(only.some(function(q){return q[0]===w&&q[1]===p})){c=wing[w][p];if(c[0]+c[1]+c[2]<30)c=[60,60,60]}}
   else if(lit){c=cs[p];own=st.fx===1?c:wing[w][p];
    if(fl)c=mix(c,scaled(own,fp[p]),fl);
    if(sh)c=mix(c,scaled(mix(own,[255,248,232],gl),sp[p]),sh);
    c=gained(c,lvl(w?st.rb:st.lb)*M*gain(st,p))}
   L.push(c)}}
 for(var e=0;e<2;e++){var o=lid(now-blinkAt[e]),br=lvl(st.eb),ec=fxEye(st,eye[e],e,t);
  if(fl)ec=mix(ec,eye[e],.4*fl);
  if(sh){ec=mix(ec,mix(eye[e],[255,250,235],gl*.6),sh);br+=(1-br)*sh;o+=(shockLid(now-shockAt)-o)*sh}
  E.push(only?(only.some(function(q){return q[0]==="e"&&q[1]===e})?eye[e]:[0,0,0]):st.on&&test<0?scaled(ec,br*M*o):[0,0,0])}
 if(now-fadeAt<300){var fk=smooth(clamp01((now-fadeAt)/300));L=L.map(function(c,i){return mix(oldL[i],c,fk)});E=E.map(function(c,i){return mix(oldE[i],c,fk)})}
 seenL=L;seenE=E;lamp(L,E,cx);
 // the card of the scene that is on moves too, 20 times a second, a copy of the big picture. The others stand still
 var card=tab==="perform"&&!touched&&st.on&&st.fx&&!calm.matches?st.scene:-1;
 if(card!==live){if(live>=0){picKey[live]="";thumb(live,st.scenes[live])}live=card}
 if(live>=0&&now-liveAt>48){liveAt=now;pics[live].getContext("2d").drawImage(cv,22/.6,34/.6,332/.6,210/.6,0,0,332,210)}
 if(!$("wifiSheet").hidden){var m=$("mini").getContext("2d");m.fillStyle="#030304";m.fillRect(0,0,663,300);m.drawImage(cv,0,95,663,300,0,0,663,300)}}

// ---- a small picture of each scene ----
var pics=[],picKey=[];
function thumb(i,s){var k=s.fx+s.c+ready;if(!ready||picKey[i]===k)return;picKey[i]=k;
 var c=s.c.match(/.{6}/g).map(rgb),L=[],at=s.fx===2?1.2:s.fx===3?3:-1;)PAGE"
#if MIC
R"PAGE(if(s.fx>7)at=s.fx===8?1.6:2.4;)PAGE"
#endif
R"PAGE(
 var sp=at>=0&&spot(at,SPOT);
 for(var w=0;w<2;w++)for(var p=0;p<7;p++){var q=p<3?mix(c[0],c[1],p/3):mix(c[1],c[2],(p-3)/3);
  if(s.fx===1)q=hsv((6-p)/7,1,1);if(sp)q=scaled(q,sp[p]*2);else q=scaled(q,.8);
  if(s.fx===6)q=hash(p,w+9)<.35?mix(q,[255,255,255],.7):scaled(q,.6);if(s.fx===5)q=scaled(q,.35+.65*hash(p,w+3));if(s.fx===7)q=hueShift(q,(hash(p,w+4)-.5)*.3);L.push(gained(q,GAIN[p]))}
 var g=pics[i].getContext("2d");g.save();g.setTransform(.6,0,0,.6,-22,-34);lamp(L,[c[3],c[3]],g);g.restore()}
// the page takes the color of the light that is on
function glow(){var c=st.on?(st.fx===1?[255,181,46]:mix(wing[0][1],wing[0][5],.5)):[179,172,184],q=toHsv(c);if(q[2]<.1)q=[.1,.8,1];
 c=hsv(q[0],Math.min(q[1],.72),1);while(.3*c[0]+.59*c[1]+.11*c[2]<150)c=mix(c,[255,255,255],.12);
 c=c.map(Math.round);document.documentElement.style.setProperty("--glow","rgb("+c+")");document.documentElement.style.setProperty("--g",c+"")}

// ---- talking to the owl ----
var queue={},busy=false,misses=0,linkIs="wait";
function call(path,data){
 var ctl=window.AbortController?new AbortController():null,tm=setTimeout(function(){if(ctl)ctl.abort()},4000);
 var o={method:data?"POST":"GET",cache:"no-store"};if(ctl)o.signal=ctl.signal;
 if(data){o.body=Object.keys(data).map(function(k){return k+"="+encodeURIComponent(data[k])}).join("&");o.headers={"Content-Type":"application/x-www-form-urlencoded"}}
 return fetch(path,o).then(function(r){clearTimeout(tm);online(true);if(!r.ok)return r.text().then(function(m){var e=new Error(m);e.told=true;throw e});return r},function(e){clearTimeout(tm);online(false);throw e})}
function online(ok){misses=ok?0:misses+1;linkIs=ok?"on":misses>1?"off":linkIs;$("link").textContent=tr(linkIs);$("link").className=!ok&&misses>1?"lost":""}
function pump(){if(busy||!Object.keys(queue).length)return;busy=true;var q=queue;queue={};
 call("/api/set",q).then(function(r){return r.json()}).then(function(j){if(!Object.keys(queue).length&&Date.now()>hold)take(j)}).catch(function(e){if(e.told)say(told(e.message));else{for(var k in q)if(!(k in queue))queue[k]=q[k]}}).then(function(){busy=false;setTimeout(pump,misses?1000:60)})}
function set(k,v){hold=Date.now()+700;queue[k]=v;pump()}
function post(path,d){return call(path,d).then(function(r){return r.json()}).then(take)}
function oops(e){say(e.told?told(e.message):tr("noAns"))}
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
var UNIT={master:"%",speed:"",depth:"%",eb:"%",lb:"%",rb:"%",blinkSec:"sec",showSec:"sec"};
function slide(id,v,txt){var e=$(id);if(document.activeElement!==e||Date.now()>hold)e.value=v;[e,e.previousElementSibling].forEach(function(x){x.style.setProperty("--v",100*(e.value-e.min)/(e.max-e.min)+"%")});e.parentNode.querySelector("output").textContent=txt===undefined?UNIT[id]==="sec"?tr("sec",e.value):e.value+(UNIT[id]||""):txt}
function speedText(v){var r=.25*Math.pow(16,v/100);return (r<1?r.toFixed(2):r.toFixed(1))+"x"}
function show(){
 glow();$("power").setAttribute("aria-pressed",!!st.on);$("power").setAttribute("aria-label",tr(st.on?"litOn":"litOff"));
 ["master","depth","eb","lb","rb","blinkSec","showSec"].forEach(function(k){slide(k,st[k])});slide("speed",st.speed,speedText(st.speed));
 $("blink").setAttribute("aria-checked",!!st.blink);$("show").setAttribute("aria-checked",!!st.show);
 $("showBox").hidden=!st.show;$("blinkBox").hidden=!st.blink;$("speedBox").hidden=!st.fx;$("depthBox").hidden=st.fx<2;$("rainbowNote").hidden=st.fx!==1;
 $("passNote").hidden=!st.defPass;$("swapLR").setAttribute("aria-checked",!!(st.layout&1));$("swapUD").setAttribute("aria-checked",!!(st.layout&2));$("limit").value=st.limit;if($("limit").selectedIndex<0){$("limit").add(new Option(tr("ma",st.limit),st.limit));$("limit").value=st.limit}
 all("#fx button").forEach(function(b,i){b.setAttribute("aria-pressed",i===st.fx)});
 st.scenes.forEach(function(s,i){var b=$("scenes").children[i];b.querySelector("span").textContent=sceneName(s.name);b.classList.toggle("moving",s.fx>0);if(i!==live)thumb(i,s);b.setAttribute("aria-pressed",i===st.scene&&!touched);
  var o=$("slot").options[i];var x=i+1+". "+sceneName(s.name);if(o.textContent!==x)o.textContent=x});slotNote();
 $("keep").hidden=!touched||tab!=="design";network();
)PAGE"
#if MIC
R"PAGE( var has=st.mic!==undefined,mus=has&&st.fx>7;all("#fx button").forEach(function(b,i){if(i>7)b.hidden=!has});$("micBox").hidden=!has;$("ears").hidden=st.mic!==2;$("micSw").setAttribute("aria-checked",!!st.mic);
 $("micAsk").hidden=!mus||!!st.mic;$("micPrev").hidden=!mus||!st.mic;if(st.fx>7)$("speedBox").hidden=true;$("btnNote").innerHTML=tr("mBtn");
)PAGE"
#endif
R"PAGE( picked()}

// ---- choosing and colouring ----
function targets(){var o=[];if(sel.s==="e"){[0,1].forEach(function(e){if(sel.p<0||sel.p===e)o.push(["e",e])})}
 else [0,1].forEach(function(w){if(sel.s==="b"||+sel.s===w)for(var p=0;p<7;p++)if(sel.p<0||sel.p===p)o.push([w,p])});return o}
function get(t){return t[0]==="e"?eye[t[1]]:wing[t[0]][t[1]]}
function pick(s,p){if((s==="e")!==(sel.s==="e")&&p===undefined)p=-1;sel={s:s,p:p===undefined?sel.p:p};showAt=performance.now();picked()}
function syncPairs(){
 if(!eye.length)return;var box=$("pair");
 Array.prototype.forEach.call(box.children,function(b,i){
  var c=sel.s==="e"?(i===0?mix(eye[0],eye[1],.5):eye[i-1]):(i===0?mix(wing[0][0],wing[0][6],.5):wing[sel.s==="1"?1:0][i-1]);
  if(c)b.style.setProperty("--c","rgb("+c.map(Math.round)+")")})}
function picked(){
 var ts=targets(),n=sel.s==="e"?[tr("both"),tr("eyeL"),tr("eyeR")]:[tr("all"),"1","2","3","4","5","6","7"],box=$("pair");
 if(box.children.length!==n.length){box.innerHTML="";n.forEach(function(x,i){var b=document.createElement("button"),t=document.createElement("span");t.textContent=x;b.append(t,document.createElement("i"));b.onclick=function(){pick(sel.s,i-1)};box.appendChild(b)})}
 Array.prototype.forEach.call(box.children,function(b,i){b.setAttribute("aria-pressed",i-1===sel.p);if(sel.s!=="e")b.setAttribute("aria-label",i?tr(i===1?"lUp":i===7?"lFlat":"lN",i):tr("lAll"))});
 all("#side button").forEach(function(b){b.setAttribute("aria-pressed",b.dataset.s===sel.s)});
 syncPairs();if(eye.length&&!drag)knobs(get(ts[0]))}
var drag=false,H=0;
function knobs(c){var q=toHsv(c);if(q[1]*q[2]>.01)H=q[0];slide("hue",Math.round(H*359),"");slide("white",Math.round((1-q[1])*100),Math.round((1-q[1])*100)+"%");slide("light",Math.round(q[2]*100),Math.round(q[2]*100)+"%");
 $("white").style.setProperty("--track","linear-gradient(90deg,#"+hex(hsv(H,1,1))+",#fff)");$("light").style.setProperty("--track","linear-gradient(90deg,#000,#"+hex(hsv(H,q[1],1))+")");
 swatch(c);if($("hex")!==document.activeElement)$("hex").value="#"+hex(c)}
function swatch(c){var x=hex(c);all("#sw button").forEach(function(b){b.setAttribute("aria-pressed",b.dataset.x===x)})}
function edited(){touched=true;$("keep").hidden=tab!=="design"}
function color(c){if(!st)return;edited();targets().forEach(function(t){if(t[0]==="e")eye[t[1]]=c.slice();else wing[t[0]][t[1]]=c.slice()});
 syncPairs();set("colors",wing[0].concat(wing[1],eye).map(hex).join(""))}
["hue","white","light"].forEach(function(id){$(id).oninput=function(){drag=true;H=$("hue").value/359;var s=1-$("white").value/100;if(id==="hue"&&s<.05){s=1;$("white").value=0}
 var v=$("light").value/100;if(id!=="light"&&v<.05){v=1;$("light").value=100}
 var c=hsv(H,s,v);color(c);swatch(c);$("hex").value="#"+hex(c);$("white").parentNode.querySelector("output").textContent=$("white").value+"%";$("light").parentNode.querySelector("output").textContent=$("light").value+"%";
 $("white").style.setProperty("--track","linear-gradient(90deg,#"+hex(hsv(H,1,1))+",#fff)");$("light").style.setProperty("--track","linear-gradient(90deg,#000,#"+hex(hsv(H,s,1))+")")};
 $(id).onchange=function(){drag=false}});
$("hex").onchange=function(){var m=/^#?([0-9a-f]{6})$/i.exec(this.value.trim());if(!m)return say(tr("hexBad"));color(rgb(m[1]));this.blur();knobs(rgb(m[1]))};

"FF2A00 FF7000 FFB400 FFE678 64FF14 00FF8C 00D2FF 0050FF 7828FF FF28C8 FFFFFF 000000".split(" ").forEach(function(x){var b=document.createElement("button");b.style.background="#"+x;b.dataset.x=x;b.onclick=function(){var c=rgb(x);color(c);knobs(c)};$("sw").appendChild(b)});   // names: c0 to c11
for(var i=0;i<FXN;i++)(function(i){var b=document.createElement("button");b.onclick=function(){if(!st)return;st.fx=i;edited();show();set("fx",i)};$("fx").appendChild(b)})(i);
for(var i=0;i<8;i++)(function(i){var b=document.createElement("button");var f=document.createElement("div"),d=document.createElement("i");b.className="scene";f.className="scene-foot";d.className="fx-dot";pics[i]=document.createElement("canvas");pics[i].width=332;pics[i].height=210;f.append(document.createElement("span"),d);b.append(pics[i],f);b.onclick=function(){touched=false;if(seenL&&!calm.matches){oldL=seenL;oldE=seenE;fadeAt=performance.now()}post("/api/scene",{load:i}).then(function(){$("slot").value=i;$("name").value=st.scenes[i].name}).catch(oops)};$("scenes").appendChild(b);$("slot").add(new Option(i+1,i))})(i);
Object.keys(UNIT).forEach(function(k){$(k).oninput=function(){if(!st)return;st[k]=+this.value;if(k!=="master"&&k!=="showSec")edited();slide(k,st[k],k==="speed"?speedText(st[k]):undefined);set(k,st[k])}});
["blink","show"].forEach(function(k){$(k).onclick=function(){if(!st)return;st[k]=st[k]?0:1;show();set(k,st[k])}});
$("power").onclick=function(){if(!st)return;st.on=st.on?0:1;show();set("on",st.on)};
$("swapLR").onclick=function(){if(st){st.layout^=1;show();set("layout",st.layout)}};$("swapUD").onclick=function(){if(st){st.layout^=2;show();set("layout",st.layout)}};
$("limit").onchange=function(){set("limit",this.value)};
)PAGE"
#if MIC
R"PAGE(function mic(on){if(st)post("/api/set",{mic:on?1:0}).catch(oops)}
$("micSw").onclick=function(){mic(!st.mic)};$("micYes").onclick=function(){mic(true)};)PAGE"
#endif
R"PAGE(
all("#side button").forEach(function(b){b.onclick=function(){pick(b.dataset.s)}});
all("[data-do]").forEach(function(b){b.onclick=function(){var a=b.dataset.do,n=performance.now();if(a==="blink")blinkAt=[n,n];if(a==="wink")blinkAt[0]=n;if(a==="flap")flapAt=flapMix?n-(n-flapAt)%FLAP:n;if(a==="startle"&&!(shockMix&&n-shockAt<SHOCK_HOLD))shockAt=n-shockMix*SHOCK_IN;post("/api/do",{a:a}).catch(oops)}});
function slotNote(){$("slotNote").textContent=tr("repl",sceneName(st.scenes[$("slot").value].name))}
$("slot").onchange=slotNote;
$("keepBtn").onclick=function(){$("slot").value=st.scene;slotNote();$("name").value=st.scenes[st.scene].name;$("saveSheet").hidden=false;$("name").focus()};
$("saveNo").onclick=function(){$("saveSheet").hidden=true};
$("save").onclick=function(){if(!st)return;var i=$("slot").value,n=$("name").value.replace(/[^\x20-\x7e]/g,"").trim();if(!n)return say(tr("latin"));post("/api/scene",{save:i,name:n}).then(function(){touched=false;$("saveSheet").hidden=true;show();say(tr("saved",sceneName(n)))}).catch(oops)};
function askFirst(on){$("firstAsk").hidden=!on;$("firstBtn").hidden=on}
$("firstBtn").onclick=function(){askFirst(true)};$("firstNo").onclick=function(){askFirst(false)};
$("firstYes").onclick=function(){post("/api/scene",{first:1}).then(function(){touched=false;askFirst(false);show();say(tr("firstOk"))}).catch(oops)};

// ---- Wi-Fi and QR ----
function wifi(){return call("/api/wifi").then(function(r){return r.json()})}
$("wifiSave").onclick=function(){var n=$("ssid").value.trim(),p=$("pass").value;if(p.length<8)return say(tr("short"));
 call("/api/wifi",{ssid:n,pass:p}).then(function(){$("pass").value="";say(st&&st.home?tr("wSaved"):tr("wJoin",n))}).catch(oops)};
$("qrBtn").onclick=function(){var b=this,box=$("qr"),put=function(t){drawQr(box.firstElementChild,qr(t));box.hidden=false;b.textContent=tr("qrHide")};
 if(!box.hidden){box.hidden=true;b.textContent=tr("qrShow");return}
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
function testText(){$("tNow").textContent=test<0?tr("tOff"):tr(test<7?"tL":"tR",test%7+1)}
function runTest(i){test=i;testText();$("tStop").hidden=i<0;call("/api/test",i<0?{off:1}:{wing:Math.floor(i/7),pair:i%7}).catch(oops)}
$("tNext").onclick=function(){runTest((test+1)%14)};$("tPrev").onclick=function(){runTest(test<0?13:(test+13)%14)};$("tStop").onclick=function(){runTest(-1)};

// ---- tabs ----
function go(t){if(tab==="setup"&&t!=="setup"&&test>=0)runTest(-1);if(t!==tab){window.scrollTo(0,0);askFirst(false)}tab=t;
 ["perform","design","setup"].forEach(function(x){$("tab-"+x).hidden=x!==t});all("nav button").forEach(function(b){b.setAttribute("aria-selected",b.dataset.tab===t)});
 if(t==="setup"&&!$("ssid").value)wifi().then(function(w){if(!$("ssid").value)$("ssid").value=w.ssid}).catch(function(){});fit();if(st)show()}
all("nav button").forEach(function(b){b.onclick=function(){go(b.dataset.tab)}});
// ---- home Wi-Fi: the owl joins it once, then http://filin.local always works ----
function esc(s){var d=document.createElement("i");d.textContent=s;return d.innerHTML}
var netSeen="";
function network(){var k=st.home+"|"+st.homeSsid+"|"+st.ip+"|"+st.host+"|"+st.ownSsid;if(k===netSeen)return;netSeen=k;
 $("netText").innerHTML='<b class="now">'+tr(st.home?"way1":"way2")+"</b>"+(st.home?tr("netHome",esc(st.homeSsid),esc(st.host),esc(st.ip)):tr("netOwn",esc(st.ownSsid)));
 $("ownQ").innerHTML=tr("leaveQ",esc(st.ownSsid));askOwn(false);
 $("netBtn").textContent=tr(st.home?"netChg":"netCon");$("netBtn").className=st.home?"wide":"wide main";
 $("shareText").textContent=tr(st.home?"shHome":"shOwn");
 $("qr").hidden=true;$("qrBtn").textContent=tr("qrShow");$("addBtn").hidden=!st.home;addTip()}
var alone=navigator.standalone||matchMedia("(display-mode:standalone)").matches,ua=navigator.userAgent,ios=/iPhone|iPad/.test(ua)||(/Macintosh/.test(ua)&&navigator.maxTouchPoints>1),droid=/Android/.test(ua);
function addTip(force){
 $("addSteps").innerHTML=tr(ios?"addI":droid?"addA":"addB");
 $("addTip").hidden=!st.home||(!force&&(alone||!!kept("filinAdd")))}
$("addDone").onclick=function(){kept("filinAdd","1");$("addTip").hidden=true};
$("addBtn").onclick=function(){go("perform");addTip(true)};
function sheet(on){$("wifiSheet").hidden=!on}
function askOwn(on){$("ownAsk").hidden=!on;$("ownBtn").hidden=on||!st.home}
$("ownBtn").onclick=function(){askOwn(true);$("ownYes").scrollIntoView({block:"center"})};$("ownNo").onclick=function(){askOwn(false)};
$("ownYes").onclick=function(){post("/api/home",{own:2}).then(function(){askOwn(false);sheet(true);direct(true)}).catch(oops)};
$("netBtn").onclick=function(){asking=false;sheet(true);nets()};
var view=null;   // draws the step that is open, again after a change of the language
function step(html,wire){view=function(){$("step").innerHTML=html();$("mini").classList.toggle("ways",!!$("way1"));if(wire)wire()};view()}
function redraw(){if(!view)return;var old=all("#step input").map(function(e){return [e.id,e.value,e.type]});view();
 old.forEach(function(o){var e=$(o[0]);if(e){e.value=o[1];e.type=o[2]}});if($("see"))$("see").setAttribute("aria-checked",$("hp").type==="text")}
var asking=false;   // the first screen is open: at home or direct
function ways(){asking=true;
 step(function(){return "<h1>"+tr("wayH")+'</h1><button class="way" id="way1"><span class="mark">'+tr("wayM")+"</span><b>"+tr("way1")+"</b><span>"+tr("way1p")+'</span></button><button class="way" id="way2"><b>'+tr("way2")+"</b><span>"+tr("way2p",esc(st.ownSsid))+"</span></button><p>"+tr("wayN")+"</p>"},
  function(){$("way1").onclick=nets;$("way2").onclick=function(){post("/api/home",{own:1}).then(direct).catch(oops)}})}
function direct(left){   // a saved home Wi-Fi that is only missing now: the owl goes back to it. left: it has just been forgotten
 step(function(){return "<h1>"+tr("dirH")+'</h1><div role="status"><p>'+(st.homeSsid&&!left?tr("dirS",esc(st.homeSsid)):tr("dirP"))+"</p><p>"+tr("dirN",esc(st.ownSsid))+"</p><p>"+tr("dirQ")+'</p></div><button class="main wide" id="dirOk">'+tr("addOk")+"</button>"},
  function(){$("dirOk").onclick=function(){sheet(false)}})}
function nets(){
 var got=null,tries=0;
 function fill(){if(!got||!$("nets"))return;var list=got.list||[];
  $("nets").innerHTML="";list.forEach(function(n){var b=document.createElement("button"),g=n.r>-60?3:n.r>-72?2:1;b.className="net";b.innerHTML="<span>"+esc(n.s)+"</span><i aria-label=\""+tr("signal",g)+"\">"+[1,2,3].map(function(x){return "<b class=\""+(x<=g?"y":"")+"\" style=\"height:"+x*5+"px\"></b>"}).join("")+"</i>";b.onclick=function(){password(n.s,n.l)};$("nets").appendChild(b)});
  var o=document.createElement("button");o.className="net";o.textContent=tr(list.length?"other":"none");o.onclick=function(){password("",1)};$("nets").appendChild(o);
  var h=document.createElement("p");h.textContent=tr("ghz");$("nets").appendChild(h)}
 step(function(){return "<h1>"+tr("cnH")+"</h1><p>"+tr("cnP")+'</p><div id="nets"><p role="status">'+tr("look")+'</p></div><button class="text wide" id="skip">'+tr(asking?"back":"cancel")+"</button>"},
  function(){$("skip").onclick=function(){if(asking)ways();else sheet(false)};fill()});
 (function ask(){call("/api/scan").then(function(r){return r.json()}).then(function(j){if(!$("nets"))return;
  if(j.busy&&tries++<15)return setTimeout(ask,800);
  got=j;fill()}).catch(oops)})()}
function password(name,lock,err){   // err: a key of the texts, and what stands for {1}
 function wrong(k,a){err=[k,a];$("hErr").textContent=k?tr(k,a):""}
 step(function(){return "<h1>"+(name?tr("pwH",esc(name)):tr("yourW"))+'</h1><form id="wf">'+(name?"":'<div class="field"><label for="hs">'+tr("ssid")+'</label><input type="text" id="hs" maxlength="32" autocapitalize="none" autocomplete="off" spellcheck="false"></div>')+
 (lock?'<div class="field"><label for="hp">'+tr("pwL")+'</label><input type="password" id="hp" maxlength="63" autocapitalize="none" autocomplete="off" spellcheck="false"></div><p class="err" id="hErr" role="alert"></p><div class="row" style="margin:-8px 0 8px"><span id="seeL">'+tr("see")+'</span><button type="button" class="switch" role="switch" id="see" aria-checked="false" aria-labelledby="seeL"></button></div>':'<p class="err" id="hErr" role="alert"></p>')+
 '<button class="main wide">'+tr("conn")+'</button></form><button class="text wide" id="back">'+tr("back")+"</button>"},function(){
  wrong.apply(null,err||[""]);$("back").onclick=nets;
  if(lock)$("see").onclick=function(){var on=$("hp").type==="password";$("hp").type=on?"text":"password";this.setAttribute("aria-checked",on)};
  $("wf").onsubmit=function(e){e.preventDefault();var s=name||$("hs").value,p=lock?$("hp").value:"";if(!s)return wrong("typeN");if(lock&&p.length<8)return wrong("pw8");join(s,p,lock)}});
 var f=$(name?"hp":"hs");if(f)f.focus()}
function join(s,p,lock){
 var lost=false,n=0;
 step(function(){return "<h1>"+tr("joinH",esc(s))+'</h1><p role="status">'+tr("joinP")+"</p><p>"+tr("joinL")+'</p><div id="lostHelp"'+(lost?"":" hidden")+"><p>"+tr("lostP")+'</p><span class="addr">'+esc(st.host)+".local</span></div>"});
 call("/api/home",{ssid:s,pass:p}).catch(function(){}).then(function ask(){call("/api/home").then(function(r){return r.json()}).then(function(j){
  if(j.state==="ok")return joined(s,j.ip,j.host||st.host);if(j.state==="trying"&&n++<25)return setTimeout(ask,800);
  password(s,lock,j.state==="pass"?["badP"]:["badN",s])})
  .catch(function(){lost=true;if($("lostHelp"))$("lostHelp").hidden=false;if(n++<25)setTimeout(ask,1500)})})}
function joined(s,ip,host){
 step(function(){return "<h1>"+tr("okH",esc(s))+"</h1><ol><li>"+tr("ok1",esc(s))+"</li><li>"+tr("ok2")+'</li></ol><span class="addr">'+esc(host)+".local</span><p>"+tr("okIp",esc(ip))+'</p><button class="main wide" id="open">'+tr("okBtn")+"</button>"},
  function(){$("open").onclick=function(){location.href="http://"+host+".local/"}})}

// ---- after a change of the language: the texts that the script has written ----
function fit(){all(".grid4").forEach(function(g){g.classList.remove("two");if(all("#"+g.id+" button").some(function(b){var r=document.createRange();r.selectNodeContents(b);return r.getBoundingClientRect().width>b.clientWidth-8}))g.classList.add("two")})}   // long words: 2 in a row
function relabel(){
 $("link").textContent=tr(linkIs);$("qrBtn").textContent=tr($("qr").hidden?"qrShow":"qrHide");testText();
 all("#fx button").forEach(function(b,i){b.textContent=tr("fx"+i)});all("#sw button").forEach(function(b,i){b.title=tr("c"+i);b.setAttribute("aria-label",b.title)});
 Array.prototype.forEach.call($("limit").options,function(o){o.textContent=+o.value?tr("ma",o.value):tr("noLim")});
 $("pair").innerHTML="";netSeen="";fit();if(st){$("ma").textContent=st.ma;show()}else picked();if(!$("wifiSheet").hidden)redraw()}
addEventListener("resize",fit);

var asked=false,take0=take;take=function(j){take0(j);if(!asked){asked=true;if(!j.home&&!j.ownOk){sheet(true);ways()}}};
speak(lang);go("perform");poll();setInterval(poll,2000);requestAnimationFrame(draw);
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
